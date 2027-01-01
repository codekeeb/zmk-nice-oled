import re,ctypes,subprocess,os,random,sys
from PIL import Image,ImageDraw,ImageFont,ImageFilter
sys.path.insert(0,"sim"); from patch_ov import patch
H=os.path.abspath("sim")
def nodes(t):
    px=[(int(a),int(b)) for a,b in re.findall(r"<&pixel (\d+) (\d+)>",t)]
    keys=[int(x) for x in re.search(r"key-pixels\s*=\s*<([^>]*)>",t)[1].split()]
    fx={}
    for m in re.finditer(r'fx_\w+: fx_\w+ \{\s*compatible = "zmk,rgb-fx-([\w-]+)";(.*?)\n    \};',t,re.S):
        body=re.sub(r"/\*.*?\*/","",m[2],flags=re.S); n=re.search(r'display-name = "(\w+)"',body)
        if not n: continue
        fx[n[1]]=(m[1].replace("-","_"),{k.replace("-","_"):v.strip() for k,v in re.findall(r"([\w-]+) = <([^>]*)>;",body)})
    return px,keys,fx
DEF={"use_rgb_interpolation":"0","gradient_width":"360","angle":"0","reach":"25","slope":"0","contrast":"100"}
def build(root,t,name,tag):
    px,keys,fx=nodes(t); comp,props=fx[name]; props={**DEF,**props}; d=f"out/{tag}"; os.makedirs(d,exist_ok=True)
    c="#define HSL(h, s, l) ((h) + ((s) << 16) + ((l) << 24))\n"
    for k,v in props.items():
        it=re.findall(r"HSL\([^)]*\)|[\d]+",v); arr=k in("pixels","colors")
        c+=f"#define P_{k} {'{'+', '.join(it)+'}' if arr else it[0]}\n#define L_{k} {len(it)}\n"
    c+="#define PX "+", ".join("{%d, %d}"%p for p in px)+"\n#define KEYS {"+", ".join(map(str,keys))+"}\n"
    open(d+"/cfg.h","w").write(c)
    subprocess.run(["gcc","-shared","-fPIC","-O1","-w","-std=gnu11",f"-I{d}","-Isim/stubs",f"-I{root}/include",f"{root}/src/fx/{comp}.c",f"{root}/src/color.c","sim/harness.c","-lm","-o",d+"/fx.so"],check=True)
    return ctypes.CDLL(os.path.abspath(d+"/fx.so")),px,keys
OV={s:open(f"sim/{s}.overlay").read() for s in("left","right")}
ROW={"qwert":13,"asdfg":25,"zxcvb":37,"yuiop":18,"hjkl":30,"nm":44}
POS={c:b+i for r,b in ROW.items() for i,c in enumerate(r)}; POS[" "]=55; 
def side(p): return "left" if (p<48 and p%12<6 and p<36) or 36<=p<=42 or 50<=p<=54 else "right"
def run(name,new,presses,frames,idle=None):
    res={}
    for s in("left","right"):
        t=patch(OV[s]) if new else OV[s]
        lib,px,keys=build("." if new else "old",t,name,f"{name}_{new}_{s}"); buf=(ctypes.c_uint8*(3*len(px)))()
        lib.sim_start(777 if s=="left" else 4242); fr=[]; rc=[]
        for f in range(frames):
            if idle and f==idle[0]: lib.sim_idle(); ctypes.memset(buf,0,len(buf))
            if idle and f==idle[1]: lib.sim_wake()
            for pf,p in presses:
                if pf==f and side(p)==s: rc.append(lib.sim_press(p))
            lib.sim_tick(buf); fr.append(bytes(buf))
        res[s]=(fr,px,keys,rc)
    return res
# ---- checks
log=open("out_checks.txt","w")
def say(*a): print(*a); print(*a,file=log)
lum=lambda b:sum(b)
for new in(0,1):
    say("== new" if new else "== old")
    burst=[(10,13+i%5+12*(i//5)) for i in range(14)]+[(100,26)]
    r=run("RIPPLE",new,burst,140)["left"]; say("ripple: 14 keys at once, return codes",sorted(set(r[3])),"| light 90 frames later, on a new key:",max(lum(x) for x in r[0][101:130]))
    r=run("SOLID",new,[],400,(100,130))["left"]; say("solid after idle: distinct colours in 270 frames:",len(set(r[0][131:])))
    r=run("SPARKLE",new,[],600)["left"][0]; n=[0,0]
    for x in r:
        for i in range(0,len(x),3):
            a=x[i:i+3]
            if max(a)>150: n[a[0]>a[1]]+=1
    say("sparkle: bright samples cyan/pink side:",n)
k=30
F=POS["f"]; r=run("HEATMAP",1,[(10+4*i,F) for i in range(8)],900)["left"]; px=r[1]; f=r[2][F]
lit=[i for i in range(len(px)) if any(max(x[3*i:3*i+3])>12 for x in r[0])]
say("heatmap: keys alight after hammering F:",[(px[i],round(((px[i][0]-px[f][0])**2+(px[i][1]-px[f][1])**2)**.5)) for i in lit])
say("heatmap: F after each press:",[tuple(r[0][10+4*i][3*f:3*f+3]) for i in range(8)])
say("heatmap: all dark at frame",max([i for i,x in enumerate(r[0]) if any(x)],default=0)+1,"(last press at 38)")
say("heatmap: frames still drawn when cold:",len([1 for x in r[0][-5:] if any(x)]))
# ---- video
pr=None
def ripdbg():
    p=typed("las ondas ahora se cruzan bien",.5,6,random.Random(3))[0]
    L=[pf for pf,q in p if side(q)=="left"]; say("left presses at",L)
    for v in(0,1):
        r=run("RIPPLE",v,p,240)["left"]; say(v,"codes",r[3]); say(" ".join(str(lum(x)) for x in r[0][:130]))
W,HH=1080,1350; S=3.72; TOP={0:330,1:850}; BG=(14,15,18)
fn=lambda n,b=False:ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans%s.ttf"%("-Bold" if b else ""),n)
def disp(c): return tuple(int(255*(v/255)**(1/2.2)) for v in c)
def board(img,y0,res,f,pressed):
    glow=Image.new("RGB",(W//4,420//4)); g=ImageDraw.Draw(glow); caps=[]
    for s in("left","right"):
        fr,px,keys,_=res[s]; own={keys[p] for p in range(58) if side(p)==s}
        for i,(x,y) in enumerate(px):
            X=50+(x+(23 if s=="right" else 0))*S; Y=45+y*S; c=disp(fr[f][3*i:3*i+3])
            g.ellipse([X/4-15,Y/4-15,X/4+15,Y/4+15],fill=tuple(v//2 for v in c)) if max(c)>25 else None
            if i in own: caps.append((X,Y,c,any(keys[p]==i and side(p)==s for p in pressed)))
    img.paste(glow.filter(ImageFilter.GaussianBlur(7)).resize((W,420)),(0,y0)); d=ImageDraw.Draw(img)
    for X,Y,c,hit in caps:
        m=tuple(max(26,int(v*.95)) for v in c); d.rounded_rectangle([X-32,y0+Y-32,X+32,y0+Y+32],12,fill=m,outline=(240,240,240) if hit else (46,48,54),width=4 if hit else 2)
def typed(text,start,cps,rng):
    t=start; out=[]
    for c in text:
        out.append((int(t*30),POS[c])); t+=rng.uniform(.6,1.4)/cps
    return out,t
ripdbg(); rng=random.Random(5); T=[]
a,t=typed("el fuego sube cuando escribes de verdad y las teclas que mas usas se calientan",0.6,7.5,rng)
a+=[(int((t+.5+i/7)*30),POS["f"]) for i in range(9)]+[(int((t+2.3+i/7)*30),POS["j"]) for i in range(9)]
T.append(("HEATMAP","heat",a,int((t+13)*30)))
for n,sub in(("FIRE","Llamas de verdad, no un degradado"),("OCEAN","Agua que se mueve"),("RIPPLE","Las ondas ya no se tapan al cruzarse"),("SPARKLE","Ahora salen los dos colores")):
    p=typed("las ondas ahora se cruzan bien",.5,6,random.Random(3))[0] if n=="RIPPLE" else []; T.append((n,sub,p,240))
ff=subprocess.Popen("ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgb24 -s 1080x1350 -r 30 -i - -c:v libx264 -crf 19 -pix_fmt yuv420p -movflags +faststart out_video.mp4".split(),stdin=subprocess.PIPE)
for n,sub,p,N in T:
    R=[run(n,v,p,N) for v in(0,1)]
    for f in range(N):
        im=Image.new("RGB",(W,HH),BG); 
        for v in(0,1): board(im,TOP[v],R[v],f,[q for pf,q in p if pf<=f<pf+4])
        d=ImageDraw.Draw(im); d.text((60,60),n,font=fn(64,1),fill=(245,245,245)); d.text((62,150),sub if sub!="heat" else "Cada pulsación calienta la tecla" if f<t*30 else "Muy caliente: azul, y prende las de al lado" if f<(t+4)*30 else "Sin escribir, se enfría",font=fn(34),fill=(170,175,185))
        d.text((62,265),"ANTES",font=fn(36,1),fill=(150,155,165)); d.text((62,785),"PROPUESTA",font=fn(36,1),fill=(245,245,245)); d.text((62,1290),"Simulación con el código real · Sofle Choc",font=fn(24),fill=(110,115,125))
        ff.stdin.write(im.tobytes())
        if f in(N//2-30,) or (n=="HEATMAP" and f in(int((t)*30),int((t+1.9)*30),int((t+3.7)*30),int((t+7)*30))): im.save(f"out_{n}_{f:04d}.png")
ff.stdin.close(); assert ff.wait()==0
