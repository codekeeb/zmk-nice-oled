import re,sys
NEW={
"HEATMAP":("heatmap","""        /* Ember, red, orange, yellow, a touch of white and blue: the last
         * two are the keys hot enough to light the ones next to them. */
        colors = <HSL(0, 100, 6) HSL(0, 100, 25) HSL(6, 100, 45) HSL(16, 100, 50)
                  HSL(34, 100, 52) HSL(40, 100, 80) HSL(195, 100, 60) HSL(200, 100, 55)>;
        heat-per-press = <22>;
        cooling = <2500>;
"""),
"FIRE":("noise","""        colors = <HSL(0, 100, 0) HSL(0, 100, 20) HSL(8, 100, 48)
                  HSL(20, 100, 50) HSL(36, 100, 55)>;
        angle = <270>; /* upwards */
        scale = <28>;
        drift = <70>;
        change = <900>;
        slope = <90>;
        contrast = <110>;
"""),
"OCEAN":("noise","""        colors = <HSL(225, 100, 14) HSL(215, 100, 35) HSL(190, 100, 45)
                  HSL(170, 100, 50) HSL(180, 100, 68)>;
        angle = <0>;
        scale = <55>;
        drift = <18>;
        change = <3000>;
        contrast = <150>;
""")}
def patch(s):
    nl="\r\n" if "\r\n" in s else "\n"; s=s.replace("\r\n","\n")
    for name,(comp,props) in NEW.items():
        m=re.search(r'(    fx_\w+: fx_\w+ \{\n        compatible = "zmk,rgb-fx-)[\w-]+(";\n        display-name = "%s";\n        pixels = <[^>]*>;\n).*?(    \};\n)'%name,s,re.S)
        s=s[:m.start()]+m[1]+comp+m[2]+props+m[3]+s[m.end():]
    return s.replace("\n",nl)
if __name__=="__main__":
    for p in sys.argv[1:]:
        t=open(p,encoding="utf8",newline="").read(); open(p,"w",encoding="utf8",newline="").write(patch(t))
