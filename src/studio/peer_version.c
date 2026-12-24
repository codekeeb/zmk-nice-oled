/*
 * SPDX-License-Identifier: MIT
 *
 * CODEKEEB: firmware version of the right half.
 *
 * The right half publishes it in the standard Device Information Service
 * (see BT_DIS_FW_REV in Kconfig) and the left half, which is its GATT
 * client, reads it a few seconds after each connection. Nothing is added
 * to ZMK's own split protocol, so halves with different versions still
 * talk to each other, which is precisely when this matters.
 */

#include <string.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#include <zmk/codekeeb_peer_version.h>
#include <zmk/workqueue.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

/* After ZMK's own discovery of the split service, so as not to slow the
 * first key presses down. */
#define READ_DELAY K_SECONDS(5)
#define READ_TRIES 5

static char version[16];
static struct k_spinlock lock;
static struct bt_uuid_16 fw_rev_uuid = BT_UUID_INIT_16(BT_UUID_DIS_FIRMWARE_REVISION_VAL);
static struct bt_gatt_read_params read_params;
static struct bt_conn *peer; /* owned while a read may be in flight */
static atomic_t reading;
static uint8_t tries;

static void read_work_cb(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(read_work, read_work_cb);

static void again(void) {
    if (++tries < READ_TRIES) {
        k_work_reschedule_for_queue(zmk_workqueue_lowprio_work_q(), &read_work, READ_DELAY);
    }
}

static uint8_t on_read(struct bt_conn *conn, uint8_t err, struct bt_gatt_read_params *params,
                       const void *data, uint16_t length) {
    if (err == 0 && data != NULL) {
        k_spinlock_key_t key = k_spin_lock(&lock);
        size_t n = MIN(length, sizeof(version) - 1);

        memcpy(version, data, n);
        version[n] = '\0';
        k_spin_unlock(&lock, key);
    }

    /* An older right half has no such characteristic: not worth retrying. */
    atomic_clear(&reading);
    return BT_GATT_ITER_STOP;
}

static void read_work_cb(struct k_work *work) {
    if (peer == NULL) {
        return;
    }
    if (!atomic_cas(&reading, 0, 1)) {
        again();
        return;
    }

    memset(&read_params, 0, sizeof(read_params));
    read_params.func = on_read;
    read_params.handle_count = 0;
    read_params.by_uuid.start_handle = BT_ATT_FIRST_ATTRIBUTE_HANDLE;
    read_params.by_uuid.end_handle = BT_ATT_LAST_ATTRIBUTE_HANDLE;
    read_params.by_uuid.uuid = &fw_rev_uuid.uuid;

    int err = bt_gatt_read(peer, &read_params);

    if (err) {
        LOG_WRN("Could not ask the right half for its version (%d)", err);
        atomic_clear(&reading);
        again();
    }
}

/* This half is central only towards the other half; the computers connect
 * to it the other way round. */
static bool is_peer(struct bt_conn *conn) {
    struct bt_conn_info info;

    return bt_conn_get_info(conn, &info) == 0 && info.role == BT_CONN_ROLE_CENTRAL;
}

static void on_connected(struct bt_conn *conn, uint8_t err) {
    if (err || !is_peer(conn) || peer != NULL) {
        return;
    }

    peer = bt_conn_ref(conn);
    tries = 0;
    k_work_reschedule_for_queue(zmk_workqueue_lowprio_work_q(), &read_work, READ_DELAY);
}

static void on_disconnected(struct bt_conn *conn, uint8_t reason) {
    if (conn != peer) {
        return;
    }

    struct k_work_sync sync;

    k_work_cancel_delayable_sync(&read_work, &sync);
    bt_conn_unref(peer);
    peer = NULL;

    /* It may come back with another firmware. */
    k_spinlock_key_t key = k_spin_lock(&lock);
    version[0] = '\0';
    k_spin_unlock(&lock, key);
}

BT_CONN_CB_DEFINE(codekeeb_peer_version_cb) = {
    .connected = on_connected,
    .disconnected = on_disconnected,
};

void codekeeb_peer_version(char *out, size_t size) {
    k_spinlock_key_t key = k_spin_lock(&lock);

    strncpy(out, version, size - 1);
    out[size - 1] = '\0';
    k_spin_unlock(&lock, key);
}
