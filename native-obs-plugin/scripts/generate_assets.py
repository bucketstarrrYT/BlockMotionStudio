#!/usr/bin/env python3
"""Generate transparent PNG poses for the Kodari native OBS source."""
from pathlib import Path
import argparse
from PIL import Image, ImageDraw

W, H = 440, 540
S = 3

def pts(values):
    return [(int(x*S), int(y*S)) for x, y in values]

def polygon(d, values, fill, outline="#121A2A", width=3):
    p = pts(values)
    d.polygon(p, fill=fill)
    if outline:
        d.line(p + [p[0]], fill=outline, width=max(1, int(width*S)), joint="curve")

def rounded(d, box, radius, fill, outline=None, width=2):
    d.rounded_rectangle(tuple(int(v*S) for v in box), radius=int(radius*S),
                        fill=fill, outline=outline, width=max(1, int(width*S)))

def line(d, values, fill, width=2):
    d.line(pts(values), fill=fill, width=max(1, int(width*S)), joint="curve")

def hand(d, side, active=False, mouse=False, offset=0):
    x = (48 if side == "left" else 328) + offset
    y = 469
    flip = side == "right"
    def mirror(poly_points):
        return [(440-a, b) for a,b in poly_points] if flip else poly_points
    palm = [(x,y+34),(x+7,y+4),(x+26,y-12),(x+50,y-8),(x+66,y+14),(x+57,y+39),(x+15,y+41)]
    polygon(d, mirror(palm), "#EFC09C", "#754D40", 2)
    if active or mouse:
        finger = [(x+18,y+4),(x+22,y-21),(x+35,y-24),(x+43,y+14),(x+34,y+23)]
        polygon(d, mirror(finger), "#F6CCAA", "#754D40", 2)
        line(d, mirror([(x+29,y+5),(x+34,y+17)]), "#B77D65", 2)
    else:
        for i in range(3):
            fx=x+8+i*15
            rounded(d, (fx,y+5,fx+13,y+32), 6, "#F6CCAA", "#754D40", 1)
    line(d, mirror([(x+15,y+28),(x+49,y+28)]), "#B77D65", 2)

def draw_pose(name, output):
    im = Image.new("RGBA", (W*S,H*S), (0,0,0,0))
    d = ImageDraw.Draw(im)
    # Small tilted gold crown behind the cyan hair.
    polygon(d, [(137,117),(111,72),(139,80),(143,35),(177,67),(185,14),(211,61),(235,39),(247,89),(277,78),(268,128)], "#F5D52C", "#725716", 3)
    polygon(d, [(139,77),(143,42),(174,68),(184,21),(211,67),(235,45),(245,95),(265,87),(258,117),(153,115)], "#FFE35A", None)
    # Light-blue hoodie body and sleeves.
    polygon(d, [(117,299),(154,286),(286,286),(326,300),(377,341),(414,492),(365,514),(74,514),(26,493),(61,350)], "#45B4EA", "#15243A", 4)
    polygon(d, [(112,313),(68,325),(35,368),(13,483),(38,506),(105,500),(136,392)], "#7CCCF4", "#15243A", 4)
    polygon(d, [(325,312),(372,325),(410,370),(434,484),(409,506),(341,500),(304,392)], "#7CCCF4", "#15243A", 4)
    polygon(d, [(129,293),(174,280),(267,280),(313,297),(337,509),(104,509)], "#2498D7", "#15243A", 3)
    polygon(d, [(142,303),(185,292),(220,303),(220,506),(119,506)], "#6AC7EF", None)
    polygon(d, [(224,303),(259,292),(300,303),(321,506),(224,506)], "#48ADE5", None)
    line(d, [(220,305),(220,506)], "#E8F8FF", 3)
    line(d, [(145,358),(165,379),(173,423)], "#AFE6FA", 2)
    line(d, [(296,361),(277,387),(270,423)], "#167FC0", 2)
    polygon(d, [(181,383),(194,370),(207,387),(198,411)], "#F6FDFF", None)
    polygon(d, [(206,389),(221,373),(235,391),(222,411)], "#F6FDFF", None)
    # Dark sleeveless vest.
    polygon(d, [(103,300),(129,291),(163,301),(188,354),(158,510),(105,510),(126,392)], "#101723", "#080D15", 4)
    polygon(d, [(337,300),(311,291),(278,301),(251,354),(281,510),(335,510),(314,392)], "#101723", "#080D15", 4)
    polygon(d, [(110,321),(136,313),(159,332),(141,370),(120,379)], "#28384B", None)
    polygon(d, [(330,321),(304,313),(281,332),(299,370),(320,379)], "#28384B", None)
    # Face, neck and ears.
    rounded(d, (183,257,257,320), 14, "#C98567", "#71483F", 3)
    rounded(d, (108,126,332,306), 44, "#EFC09C", "#754D40", 4)
    # Spiky vivid cyan hair.
    hair=[(97,213),(70,198),(84,174),(58,161),(86,143),(71,113),(107,119),(101,87),(138,106),(154,73),(180,98),(205,65),(223,99),(258,77),(266,111),(302,96),(298,128),(337,127),(321,157),(353,170),(326,194),(337,222),(310,242),(125,243)]
    polygon(d,hair,"#05C5E9","#0879AF",4)
    polygon(d,[(92,176),(81,145),(112,153),(125,116),(150,149),(176,105),(192,156),(222,109),(237,151),(271,114),(275,158),(318,142),(300,184),(325,208),(277,202),(245,226),(193,216),(148,227),(115,213)],"#13D9F2",None)
    polygon(d,[(119,132),(142,108),(170,125),(154,160)],"#31E9F8",None)
    polygon(d,[(195,121),(219,91),(235,131),(220,164)],"#28E1F4",None)
    polygon(d,[(262,128),(292,111),(299,151),(278,174)],"#2EDFF2",None)
    polygon(d,[(111,199),(149,176),(166,212),(191,166),(207,216),(238,172),(254,211),(286,174),(306,209),(287,238),(131,240)],"#08C8EE","#0879AF",3)
    # Distinct solid black sunglasses and simple frown.
    rounded(d,(111,205,218,259),9,"#03070C","#05080D",2)
    rounded(d,(222,205,329,259),9,"#03070C","#05080D",2)
    polygon(d,[(211,215),(229,215),(225,261),(215,265)],"#03070C",None)
    line(d,[(183,290),(203,280),(222,277),(241,286)],"#251A1A",4)
    # Hand poses.
    if name == "idle":
        hand(d,"left"); hand(d,"right")
    elif name == "left":
        hand(d,"left",True); hand(d,"right")
    elif name == "left_alt":
        hand(d,"left",False,offset=8); hand(d,"right",False,offset=-2)
    elif name == "right":
        hand(d,"left"); hand(d,"right",True)
    elif name == "right_alt":
        hand(d,"left",False,offset=-2); hand(d,"right",False,offset=9)
    elif name == "both":
        hand(d,"left",True); hand(d,"right",True)
    elif name == "mouse":
        hand(d,"left"); hand(d,"right",False,True)
    im.resize((W,H), Image.Resampling.LANCZOS).save(output, optimize=True)

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument("output", nargs="?", default="data/assets")
    out=Path(ap.parse_args().output)
    out.mkdir(parents=True, exist_ok=True)
    for pose in ("idle","left","left_alt","right","right_alt","both","mouse"):
        draw_pose(pose,out/f"{pose}.png")
    print(f"Generated 7 transparent Kodari poses: {out}")

if __name__ == "__main__":
    main()
