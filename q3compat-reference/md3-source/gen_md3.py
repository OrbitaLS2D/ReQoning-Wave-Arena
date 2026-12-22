#
# ===========================================================================
# ReQoning Wave Arena - gen_md3.py
# Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
# 
# Generates the 7 clean-room mapobject MD3 models from math and parameters only.
# 
# This file is part of ReQoning Wave Arena.
# 
# ReQoning Wave Arena is free software; you can redistribute it
# and/or modify it under the terms of the GNU General Public License as
# published by the Free Software Foundation; either version 2 of the License,
# or (at your option) any later version.
# 
# ReQoning Wave Arena is distributed in the hope that it will be
# useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU General Public License
# along with ReQoning Wave Arena; if not, write to the Free Software
# Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
# ===========================================================================
#

"""Stage 3: generate the 7 clean-room mapobject MD3s."""
import os, sys, math
import numpy as np
from md3write import *

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "out")
OUT = OUT.rstrip("/") + "/"

def limb(surf, p0, p1, r0, r1, rect, sides=6, caps=True):
    frustum(surf, p0, p1, r0, r1, sides, rect, cap0=caps, cap1=caps)

# ------------------------------------------------------------------ skeleton (xray)
def build_skeleton():
    s=Surf("skel01","models/mapobjects/skel/xray.tga")
    R_SKULL=(0.06,0.62,0.36,0.99)
    R_JAW=(0.20,0.86,0.36,1.0)
    R_NECK=(0.41,0.72,0.53,0.99)
    R_RIBS=(0.02,0.02,0.58,0.62)
    R_SPINE=(0.47,0.02,0.54,0.62)
    R_UARM=(0.60,0.0,0.77,0.40)
    R_FARM=(0.61,0.40,0.74,0.75)
    R_HAND=(0.65,0.75,0.84,0.98)
    R_PELVIS=(0.78,0.36,0.99,0.64)
    R_THIGH=(0.36,0.55,0.64,0.94)
    R_SHIN=(0.60,0.40,0.74,0.75)
    R_KNEE=(0.74,0.62,0.86,0.75)
    R_FOOT=(0.85,0.72,0.99,0.99)
    # skull + jaw + neck
    ellipsoid(s,(1.6,0,64.3),(3.6,3.2,4.7),R_SKULL,rings=6,segs=10)
    ellipsoid(s,(3.2,0,60.6),(2.2,2.4,1.6),R_JAW,rings=4,segs=8)
    limb(s,(0.2,0,56.5),(0.2,0,60.5),1.6,1.5,R_NECK,sides=6)
    # ribcage (wider than deep), spine behind
    ellipsoid(s,(0.6,0,50.3),(4.0,7.0,8.4),R_RIBS,rings=7,segs=10)
    limb(s,(-1.6,0,40.0),(-1.6,0,58.0),1.3,1.3,R_SPINE,sides=5)
    # pelvis
    ellipsoid(s,(0.6,0,37.6),(3.2,5.2,4.0),R_PELVIS,rings=5,segs=8)
    for sgn in (-1,1):
        # arms: shoulder -> elbow -> wrist -> hand
        sh=(0.0, sgn*7.0, 56.6); el=(0.2, sgn*10.2, 45.0); wr=(0.8, sgn*10.4, 35.6)
        ellipsoid(s,sh,(2.2,2.2,2.2),R_UARM,rings=4,segs=6)
        limb(s,sh,el,1.4,1.1,R_UARM,sides=6)
        ellipsoid(s,el,(1.6,1.6,1.6),R_UARM,rings=4,segs=6)
        limb(s,el,wr,1.1,0.9,R_FARM,sides=6)
        ellipsoid(s,(1.4, sgn*10.4, 31.4),(1.9,1.1,4.2),R_HAND,rings=4,segs=6)
        # legs
        hip=(0.3, sgn*3.4, 35.5); kn=(0.0, sgn*3.5, 19.3); an=(-1.2, sgn*3.6, 3.6)
        limb(s,hip,kn,1.9,1.4,R_THIGH,sides=6)
        ellipsoid(s,kn,(2.0,1.9,2.0),R_KNEE,rings=4,segs=6)
        limb(s,kn,an,1.5,1.0,R_SHIN,sides=6)
        # foot pointing +x
        box(s,(1.5, sgn*4.0, 1.5),(12.0,3.8,3.0),{'all':R_FOOT})
    return [s]

# ------------------------------------------------------------------ hologirl (fembotbig)
def build_hologirl():
    s=Surf("hologirl01","models/mapobjects/bitch/hologirl.tga")
    R_HEAD=(0.02,0.74,0.28,0.99)
    R_HAIR=(0.03,0.76,0.27,0.98)
    R_NECK=(0.22,0.55,0.40,0.70)
    R_TORSO=(0.03,0.16,0.29,0.56)
    R_CHEST=(0.03,0.14,0.30,0.50)
    R_UARM=(0.385,0.17,0.475,0.43)
    R_FARM=(0.51,0.07,0.69,0.23)
    R_HIPS=(0.21,0.54,0.41,0.72)
    R_THIGH=(0.80,0.30,0.95,0.55)   # transparent area of our skin: legs are alpha-cut like the original
    R_SHIN=(0.80,0.30,0.95,0.55)
    R_BOOT=(0.80,0.30,0.95,0.55)
    # head with hair mass behind
    ellipsoid(s,(2.2,0,85.3),(3.4,3.1,5.0),R_HEAD,rings=6,segs=10)
    ellipsoid(s,(0.6,0,86.0),(3.2,3.4,5.0),R_HAIR,rings=5,segs=8)
    limb(s,(0.8,0,73.0),(1.4,0,83.0),2.3,2.0,R_NECK,sides=6)
    # torso: chest, waist, hips (female silhouette)
    ellipsoid(s,(2.4,0,69.0),(4.6,7.6,8.0),R_CHEST,rings=6,segs=10)
    frustum(s,(1.0,0,52.0),(2.2,0,66.0),(4.0,6.6),(4.2,7.2),8,R_TORSO,cap0=False,cap1=False)
    ellipsoid(s,(0.6,0,52.5),(4.0,7.6,4.2),R_HIPS,rings=5,segs=10)
    # one visible upper-thigh stub hanging under the hips (the other leg is alpha-cut, as on the original)
    limb(s,(0.2,4.2,50.0),(-0.6,4.6,33.0),3.4,2.6,R_HIPS,sides=7)
    for sgn in (-1,1):
        sh=(0.6, sgn*6.6, 73.0); el=(-0.2, sgn*9.6, 61.5); wr=(0.4, sgn*10.4, 50.0)
        ellipsoid(s,sh,(3.0,3.0,3.2),R_UARM,rings=4,segs=6)
        limb(s,sh,el,2.4,2.0,R_UARM,sides=6)
        limb(s,el,wr,2.0,1.6,R_FARM,sides=6)
        ellipsoid(s,(0.8, sgn*10.8, 47.6),(1.8,1.3,3.0),R_FARM,rings=4,segs=6)
        hip=(0.3, sgn*4.3, 51.5); kn=(-1.0, sgn*3.8, 27.5); an=(-1.6, sgn*3.4, 7.0)
        limb(s,hip,kn,3.6,2.6,R_THIGH,sides=7)
        ellipsoid(s,kn,(2.6,2.5,2.6),R_THIGH,rings=4,segs=6)
        limb(s,kn,an,2.6,2.2,R_SHIN,sides=7)
        box(s,(-1.6, sgn*3.4, 4.6),(8.2,4.6,5.4),{'all':R_BOOT})
    return [s]

# ------------------------------------------------------------------ jets01
def build_jets():
    a=Surf("Default_02","models/mapobjects/jets/jet_1.tga")
    # inverted cone: narrow at top (z=14), wide at bottom (z=-181.67), open
    frustum(a,(0,0,-181.67),(0,0,14.0),30.6,10.9,12,(0.0,0.0,1.0,1.0),cap0=False,cap1=False,phase=0.0)
    b=Surf("Default_1_02","models/mapobjects/jets/jet_as.tga")
    x0,x1=-11.36,10.86; z0,z1=-106.73,13.77; y=0.2
    quad(b,[(x0,y,z0),(x1,y,z0),(x1,y,z1),(x0,y,z1)],[(0,1),(1,1),(1,0),(0,0)])
    quad(b,[(x0,y,z0),(x1,y,z0),(x1,y,z1),(x0,y,z1)][::-1],[(0,1),(0,0),(1,0),(1,1)])
    surfs=[a,b]
    fit_bounds(surfs,(-30.88,-29.88,-181.67),(31.41,30.16,14.0))
    return surfs

# ------------------------------------------------------------------ pipe02 / pipe02b
def build_pipe(variant_b=False):
    a=Surf("Auto_02","models/mapobjects/pipe/pipe02.tga")
    R_CAP=(0.0,0.0,0.30,0.48)
    R_BACK=(0.55,0.0,0.99,0.99)
    R_SIDE=(0.32,0.0,0.52,0.99)
    # wall plate at the back (+y)
    box(a,(-2.5, 27.6, 6.75),(27.0,3.6,144.3),{'all':R_BACK})
    # top and bottom housings (chamfered look: stacked boxes)
    for zc, top in ((62.0, True), (-48.0, False)):
        box(a,(-2.5, 2.0, zc),(41.0,54.0,22.0),{'all':R_CAP, '+y':R_BACK, '-y':R_CAP})
        box(a,(-2.5, 0.0, zc + (16.0 if top else -16.0)),(34.0,44.0,11.0),{'all':R_CAP})
    # side rails framing the glowing tube
    for x in (-13.5, 8.5):
        box(a,(x, -17.5, 6.7),(3.2,7.0,78.0),{'all':R_SIDE})
    g=Surf("Default_02","models/mapobjects/pipe/pipe02x.tga")
    box(g,(-2.5, -14.6, 6.65),(7.17,11.87,87.58),{'all':(0.0,0.0,1.0,1.0)})
    surfs=[a,g]
    fit_bounds(surfs,(-23.06,-26.06,-65.41),(18.03,29.42,78.92))
    if variant_b:
        for s in surfs:
            s.transform(lambda p: np.array([p[0], -p[1]-12.95, p[2]]))
            # mirroring flips orientation: reverse triangle winding back to CCW-outside
            s.t=[(t[0],t[2],t[1]) for t in s.t]
        fit_bounds(surfs,(-23.06,-42.38,-65.41),(18.03,13.11,78.92))
    return surfs

# ------------------------------------------------------------------ podium4
def build_podium():
    P=Surf("Auto_03","models/mapobjects/podium/podium.tga")
    R_TOP=(0.0,0.0,0.30,0.25)
    R_TOP2=(0.30,0.0,0.58,0.25)
    R_SIDE=(0.0,0.25,0.30,0.48)
    R_SIDE2=(0.30,0.25,0.58,0.48)
    def platform(cx, cy, sx, sy, ztop, zbot, rt, rs):
        h=ztop-zbot
        box(P,(cx,cy,(ztop+zbot)/2),(sx,sy,h),{'all':rs,'+z':rt,'-z':rs})
        # rim lip
        box(P,(cx,cy,ztop-1.2),(sx+3.0,sy+3.0,2.4),{'all':rs,'+z':rt})
    # first place (center, highest)
    platform(-1.0, 0.0, 44.0, 46.0, 50.3, 20.6, R_TOP, R_SIDE)
    box(P,(-1.0,0.0,36.0),(38.0,42.0,31.0),{'all':R_SIDE})
    # third place (negative y)
    platform(-10.0, -60.5, 38.0, 42.0, 30.8, 14.2, R_TOP2, R_SIDE2)
    # second place (positive y, lowest)
    platform(-20.5, 59.0, 37.0, 45.0, 20.4, 6.8, R_TOP2, R_SIDE2)
    # two skull ornaments flanking the center podium along +/-y
    K=Surf("Auto_04","models/mapobjects/podium/podskull.tga")
    R_SKULL=(0.50,0.27,0.99,0.75)
    R_SIDE=(0.37,0.22,0.66,0.81)
    R_BACK=(0.0,0.25,0.30,0.66)
    for sgn in (-1,1):
        cy=sgn*23.5
        ellipsoid(K,(0.0,cy,51.3),(6.9,8.6,14.0),R_SKULL,rings=6,segs=10)
        ellipsoid(K,(1.5,cy+sgn*1.0,42.5),(4.6,5.6,5.2),R_BACK,rings=4,segs=8)   # jaw
        box(K,(-1.0,cy-sgn*9.0,45.0),(8.0,4.0,16.0),{'all':R_SIDE})              # neck/support toward center
    fx=[]
    for nm, sh, (x0,x1,y0,y1,zt) in [
        ("Default_1_1_03","models/mapobjects/podium/podiumfx1.tga",(-9.08,8.94,-9.73,11.12,37.12)),
        ("Default_1_02","models/mapobjects/podium/podiumfx2.tga",(-18.89,-0.86,-69.48,-48.61,16.58)),
        ("Default_1_1_04","models/mapobjects/podium/podiumfx3.tga",(-29.62,-11.58,49.58,70.45,7.22))]:
        f=Surf(nm,sh)
        frustum(f,((x0+x1)/2,(y0+y1)/2,-0.19),((x0+x1)/2,(y0+y1)/2,zt),((x1-x0)/2,(y1-y0)/2),((x1-x0)/2*0.9,(y1-y0)/2*0.9),8,(0.0,0.0,1.0,1.0),cap0=False,cap1=True)
        fx.append(f)
    order={n:i for i,n in enumerate(['Default_1_02','Default_1_1_03','Default_1_1_04'])}
    fx.sort(key=lambda f: order[f.name])
    surfs=[P,K]+fx
    # pin extreme vertices so the overall bounds equal the original exactly
    V=np.concatenate([x.arrays()[0] for x in surfs])
    pins=[(0,True,-40.53),(0,False,23.72),(1,True,-83.73),(1,False,83.61),(2,True,-0.19),(2,False,65.31)]
    for ax,ismin,val in pins:
        allv=[p[ax] for x in surfs for p in x.v]
        ext=min(allv) if ismin else max(allv)
        for x in surfs:
            nv=[]
            for p in x.v:
                p=list(p)
                if abs(p[ax]-ext)<0.05: p[ax]=val
                nv.append(tuple(p))
            x.v=nv
    return surfs

PODIUM_TAGS=[("tag_first",(-0.92,0.23,50.33),np.eye(3)),
             ("tag_second",(-19.84,59.97,20.59),np.eye(3)),
             ("tag_third",(-10.36,-59.72,29.88),np.eye(3))]

def main():
    os.makedirs(OUT+"models/mapobjects/skel",exist_ok=True)
    jobs=[]
    sk=build_skeleton()
    fit_bounds(sk,(-4.61,-11.38,-0.09),(7.55,11.48,69.03))
    jobs.append(("models/mapobjects/skel/xray.md3",sk,[]))
    skb=build_skeleton()
    fit_bounds(skb,(-4.61,-11.38,-0.09),(7.55,11.48,69.03))
    for s in skb: s.transform(lambda p: p*1.3406+np.array([0.719,-0.0005,0.111]))
    fit_bounds(skb,(-5.45,-15.25,-0.03),(10.84,15.39,92.61))
    jobs.append(("models/mapobjects/skel/xraybig.md3",skb,[]))
    hg=build_hologirl()
    fit_bounds(hg,(-5.67,-13.77,1.89),(9.11,13.62,91.02))
    jobs.append(("models/mapobjects/bitch/fembotbig.md3",hg,[]))
    jobs.append(("models/mapobjects/jets/jets01.md3",build_jets(),[]))
    jobs.append(("models/mapobjects/pipe/pipe02.md3",build_pipe(False),[]))
    jobs.append(("models/mapobjects/pipe/pipe02b.md3",build_pipe(True),[]))
    jobs.append(("models/mapobjects/podium/podium4.md3",build_podium(),PODIUM_TAGS))
    for rel,surfs,tags in jobs:
        path=OUT+rel
        os.makedirs(os.path.dirname(path),exist_ok=True)
        n=write_md3(path, rel, surfs, tags, frame_name="(from ASE)" if False else "frame0")
        print("wrote",rel,n,"bytes; tris",sum(len(s.t) for s in surfs))

if __name__=="__main__":
    main()
