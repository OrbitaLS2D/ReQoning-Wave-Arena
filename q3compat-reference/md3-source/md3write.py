#
# ===========================================================================
# ReQoning Wave Arena - md3write.py
# Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
# 
# Clean-room MD3 writer and primitive mesh builders (original code).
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

"""Clean-room MD3 writer + primitive mesh builders (original code)."""
import struct, math
import numpy as np

def enc_normal(n):
    n=np.asarray(n,float); L=np.linalg.norm(n)
    if L<1e-9: return 0
    n=n/L
    lng=math.acos(max(-1.0,min(1.0,n[2])))
    lat=math.atan2(n[1],n[0])
    la=int(round(lat/(2*math.pi)*255))&255
    ln=int(round(lng/(2*math.pi)*255))&255
    return (la<<8)|ln

def fixed(s, n):
    b=s.encode('latin1'); assert len(b)<n, s
    return b+b'\0'*(n-len(b))

class Surf:
    def __init__(self, name, shader):
        self.name=name; self.shader=shader
        self.v=[]; self.uv=[]; self.t=[]
    def add(self, verts, uvs, tris):
        base=len(self.v)
        self.v.extend([tuple(map(float,p)) for p in verts])
        self.uv.extend([tuple(map(float,p)) for p in uvs])
        self.t.extend([tuple(int(i)+base for i in tri) for tri in tris])
    def arrays(self):
        return np.array(self.v,float).reshape(-1,3), np.array(self.uv,float).reshape(-1,2), np.array(self.t,int).reshape(-1,3)
    def transform(self, f):
        self.v=[tuple(f(np.array(p,float))) for p in self.v]

def write_md3(path, model_name, surfaces, tags=(), frame_name="frame0"):
    """surfaces: list of Surf. tags: list of (name, origin, axis3x3).
    Triangles in Surf are CCW-from-outside; written reversed so they are CW-from-outside like Q3 MD3s."""
    allq=[]; sdata=[]
    for s in surfaces:
        V,UV,T=s.arrays()
        q=np.rint(V*64.0)
        assert np.abs(q).max()<=32767, "int16 overflow"
        allq.append(q/64.0)
        N=np.zeros_like(V)
        for a,b,c in T:
            fn=np.cross(V[b]-V[a],V[c]-V[a])
            N[a]+=fn; N[b]+=fn; N[c]+=fn
        for i in range(len(V)):
            if np.linalg.norm(N[i])<1e-9:
                N[i]=V[i]-V.mean(0) if np.linalg.norm(V[i]-V.mean(0))>1e-9 else (0,0,1)
        sdata.append((s,q.astype(int),UV,T,N))
    Vall=np.concatenate(allq)
    mins=Vall.min(0); maxs=Vall.max(0)
    corners=np.array([[x,y,z] for x in (mins[0],maxs[0]) for y in (mins[1],maxs[1]) for z in (mins[2],maxs[2])])
    radius=float(np.linalg.norm(corners,axis=1).max())
    nf=1; nt=len(tags)
    ofs_frames=108
    ofs_tags=ofs_frames+nf*56
    ofs_surfaces=ofs_tags+nf*nt*112
    body=b''
    for s,q,UV,T,N in sdata:
        nv=len(q); ntri=len(T)
        ofs_sh=108
        ofs_tri=ofs_sh+68
        ofs_st=ofs_tri+ntri*12
        ofs_xyz=ofs_st+nv*8
        ofs_end=ofs_xyz+nv*8
        sb=bytearray()
        sb+=b'IDP3'+fixed(s.name,64)
        sb+=struct.pack('<10i',0,1,1,nv,ntri,ofs_tri,ofs_sh,ofs_st,ofs_xyz,ofs_end)
        sb+=fixed(s.shader,64)+struct.pack('<i',0)
        for a,b,c in T:
            sb+=struct.pack('<3i',int(a),int(c),int(b))   # reversed -> clockwise from outside
        for u,v in UV:
            sb+=struct.pack('<2f',float(u),float(v))
        for i in range(nv):
            x,y,z=q[i]
            sb+=struct.pack('<3hH',int(x),int(y),int(z),enc_normal(N[i]))
        assert len(sb)==ofs_end
        body+=bytes(sb)
    ofs_end=ofs_surfaces+len(body)
    h=b'IDP3'+struct.pack('<i',15)+fixed(model_name,64)
    h+=struct.pack('<8i',0,nf,nt,len(surfaces),0,ofs_frames,ofs_tags,ofs_surfaces)+struct.pack('<i',ofs_end)
    fr=struct.pack('<10f',*mins,*maxs,0,0,0,radius)+fixed(frame_name,16)
    tb=b''
    for nm,org,axis in tags:
        tb+=fixed(nm,64)+struct.pack('<3f',*org)+struct.pack('<9f',*np.asarray(axis,float).reshape(-1))
    data=h+fr+tb+body
    assert len(data)==ofs_end
    with open(path,'wb') as f: f.write(data)
    return len(data)

# ---------------- primitive builders (triangles CCW seen from outside) -------------
def box(surf, center, size, uvs, rot_z=0.0):
    cx,cy,cz=center; sx,sy,sz=[s/2 for s in size]
    cz0=math.cos(rot_z); sz0=math.sin(rot_z)
    def W(p):
        x,y,z=p
        return (cx+x*cz0-y*sz0, cy+x*sz0+y*cz0, cz+z)
    faces={
      '+x':[(sx,-sy,-sz),(sx,sy,-sz),(sx,sy,sz),(sx,-sy,sz)],
      '+y':[(sx,sy,-sz),(-sx,sy,-sz),(-sx,sy,sz),(sx,sy,sz)],
      '-x':[(-sx,sy,-sz),(-sx,-sy,-sz),(-sx,-sy,sz),(-sx,sy,sz)],
      '-y':[(-sx,-sy,-sz),(sx,-sy,-sz),(sx,-sy,sz),(-sx,-sy,sz)],
      '+z':[(-sx,-sy,sz),(sx,-sy,sz),(sx,sy,sz),(-sx,sy,sz)],
      '-z':[(-sx,-sy,-sz),(-sx,sy,-sz),(sx,sy,-sz),(sx,-sy,-sz)],
    }
    for k,f in faces.items():
        n=np.cross(np.subtract(f[1],f[0]),np.subtract(f[2],f[0]))
        c=np.mean(f,axis=0)
        if np.dot(n,c)<0: faces[k]=f[::-1]
    for k,f in faces.items():
        r=uvs.get(k, uvs.get('all'))
        u0,v0,u1,v1=r
        uvs_f=[]
        for p in f:
            if k in('+z','-z'):
                uu=u0+(u1-u0)*(p[0]/sx+1)/2
                vv=v0+(v1-v0)*(1-(p[1]/sy+1)/2)
            else:
                if k=='+x': h=(p[1]/sy+1)/2
                elif k=='+y': h=(-(p[0]/sx)+1)/2
                elif k=='-x': h=(-(p[1]/sy)+1)/2
                else: h=(p[0]/sx+1)/2
                uu=u0+(u1-u0)*h
                vv=v1-(v1-v0)*(p[2]/sz+1)/2
            uvs_f.append((uu,vv))
        surf.add([W(p) for p in f], uvs_f, [(0,1,2),(0,2,3)])

def frustum(surf, p0, p1, r0, r1, sides, rect, scale=(1,1), cap0=True, cap1=True, phase=0.0, up_hint=None, rect_caps=None):
    p0=np.asarray(p0,float); p1=np.asarray(p1,float)
    ax=p1-p0; L=np.linalg.norm(ax); ax/=L
    up=np.array([0,0,1.0]) if up_hint is None else np.asarray(up_hint,float)
    if abs(np.dot(up,ax))>0.99: up=np.array([1.0,0,0])
    e1=np.cross(up,ax); e1/=np.linalg.norm(e1)
    e2=np.cross(ax,e1)
    r0=(r0,r0) if np.isscalar(r0) else r0
    r1=(r1,r1) if np.isscalar(r1) else r1
    u0,v0,u1,v1=rect
    def ring(c,r,h):
        pts=[]; uvs=[]
        for i in range(sides):
            a=phase+2*math.pi*i/sides
            pts.append(c+e1*math.cos(a)*r[0]*scale[0]+e2*math.sin(a)*r[1]*scale[1])
            uvs.append((u0+(u1-u0)*i/sides, v1-(v1-v0)*h))
        return pts,uvs
    A,UA=ring(p0,r0,0.0); B,UB=ring(p1,r1,1.0)
    A.append(A[0]); B.append(B[0]); UA.append((u1,UA[0][1])); UB.append((u1,UB[0][1]))
    verts=[]; uvs=[]; tris=[]
    for i in range(sides):
        base=len(verts)
        verts+= [A[i],A[i+1],B[i+1],B[i]]
        uvs+=[UA[i],UA[i+1],UB[i+1],UB[i]]
        n=np.cross(verts[base+1]-verts[base],verts[base+2]-verts[base])
        mid=(verts[base]+verts[base+1]+verts[base+2]+verts[base+3])/4
        cc=(p0+p1)/2
        radial=mid-cc; radial=radial-ax*np.dot(radial,ax)
        if np.dot(n,radial)<0: tris+=[(base,base+2,base+1),(base,base+3,base+2)]
        else: tris+=[(base,base+1,base+2),(base,base+2,base+3)]
    surf.add(verts,uvs,tris)
    rc=rect_caps or rect
    for do,ringpts,c,outdir in [(cap0,A[:-1],p0,-ax),(cap1,B[:-1],p1,ax)]:
        if not do: continue
        cu=(rc[0]+rc[2])/2; cv=(rc[1]+rc[3])/2
        base_v=[c]+list(ringpts)
        base_uv=[(cu,cv)]+[(cu+(rc[2]-rc[0])*0.45*math.cos(2*math.pi*i/sides), cv+(rc[3]-rc[1])*0.45*math.sin(2*math.pi*i/sides)) for i in range(sides)]
        tt=[]
        for i in range(sides):
            tt.append((0,1+i,1+(i+1)%sides))
        a,b,cc2=base_v[tt[0][0]],base_v[tt[0][1]],base_v[tt[0][2]]
        n=np.cross(b-a,cc2-a)
        if np.dot(n,outdir)<0: tt=[(x,z,y) for x,y,z in tt]
        surf.add(base_v,base_uv,tt)

def ellipsoid(surf, center, radii, rect, rings=6, segs=10, phase=0.0):
    c=np.asarray(center,float); R=np.asarray(radii,float)
    u0,v0,u1,v1=rect
    verts=[]; uvs=[]
    for j in range(rings+1):
        th=math.pi*j/rings
        for i in range(segs+1):
            ph=phase+2*math.pi*i/segs
            n=np.array([math.sin(th)*math.cos(ph), math.sin(th)*math.sin(ph), math.cos(th)])
            verts.append(c+n*R)
            uvs.append((u0+(u1-u0)*i/segs, v0+(v1-v0)*j/rings))
    tris=[]
    for j in range(rings):
        for i in range(segs):
            a=j*(segs+1)+i; b=a+1; cc=a+segs+1; d=cc+1
            for tri in [(a,cc,b),(b,cc,d)]:
                p,q,r=[verts[k] for k in tri]
                n=np.cross(q-p,r-p)
                cen=(p+q+r)/3-c
                if np.linalg.norm(n)<1e-9: continue
                if np.dot(n,cen)<0: tri=(tri[0],tri[2],tri[1])
                tris.append(tri)
    surf.add(verts,uvs,tris)

def quad(surf, corners, uvs):
    surf.add(corners, uvs, [(0,1,2),(0,2,3)])

def fit_bounds(surfaces, target_min, target_max):
    """Affine per-axis fit so overall bounds equal the target bounds (quantized later to 1/64)."""
    V=np.concatenate([s.arrays()[0] for s in surfaces])
    mn=V.min(0); mx=V.max(0)
    tmin=np.asarray(target_min,float); tmax=np.asarray(target_max,float)
    sc=(tmax-tmin)/(mx-mn)
    for s in surfaces:
        s.v=[tuple((np.array(p)-mn)*sc+tmin) for p in s.v]
    return sc
