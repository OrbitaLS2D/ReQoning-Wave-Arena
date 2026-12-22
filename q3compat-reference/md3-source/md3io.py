#
# ===========================================================================
# ReQoning Wave Arena - md3io.py
# Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
# 
# Clean-room MD3 reader used by export_obj.py and validate_md3.py.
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

"""Minimal MD3 (IDP3 version 15) reader. Reads only the file given; no external assets."""
import struct
import math
import numpy as np


def _cstr(b):
    return b.split(b'\0', 1)[0].decode('latin1')


def decode_normal(code):
    lat = ((code >> 8) & 255) / 255.0 * 2 * math.pi
    lng = (code & 255) / 255.0 * 2 * math.pi
    return np.array([math.cos(lat) * math.sin(lng), math.sin(lat) * math.sin(lng), math.cos(lng)])


def read_md3(path):
    d = open(path, 'rb').read()
    ident = d[:4]
    version, = struct.unpack_from('<i', d, 4)
    name = _cstr(d[8:72])
    flags, nf, nt, ns, nskin, ofs_frames, ofs_tags, ofs_surfaces, ofs_end = struct.unpack_from('<9i', d, 72)
    frames = []
    for i in range(nf):
        o = ofs_frames + i * 56
        v = struct.unpack_from('<10f', d, o)
        frames.append(dict(mins=v[0:3], maxs=v[3:6], origin=v[6:9], radius=v[9], name=_cstr(d[o + 40:o + 56])))
    tags = []
    for i in range(nf * nt):
        o = ofs_tags + i * 112
        tags.append(dict(name=_cstr(d[o:o + 64]), origin=struct.unpack_from('<3f', d, o + 64),
                         axis=struct.unpack_from('<9f', d, o + 76)))
    surfaces = []
    o = ofs_surfaces
    for i in range(ns):
        assert d[o:o + 4] == b'IDP3', 'bad surface ident'
        sname = _cstr(d[o + 4:o + 68])
        sflags, snf, nsh, nv, ntri, ofs_tri, ofs_sh, ofs_st, ofs_xyz, s_end = struct.unpack_from('<10i', d, o + 68)
        shaders = [_cstr(d[o + ofs_sh + k * 68:o + ofs_sh + k * 68 + 64]) for k in range(nsh)]
        tris = np.frombuffer(d, dtype='<i4', count=ntri * 3, offset=o + ofs_tri).reshape(ntri, 3)
        st = np.frombuffer(d, dtype='<f4', count=nv * 2, offset=o + ofs_st).reshape(nv, 2)
        raw = np.frombuffer(d, dtype='<i2', count=snf * nv * 4, offset=o + ofs_xyz).reshape(snf, nv, 4)
        codes = np.frombuffer(d, dtype='<u2', count=snf * nv * 4, offset=o + ofs_xyz).reshape(snf, nv, 4)[:, :, 3]
        xyz = raw[:, :, :3].astype(float) / 64.0
        normals = np.array([decode_normal(c) for c in codes[0]]) if nv else np.zeros((0, 3))
        surfaces.append(dict(name=sname, shaders=shaders, tris=tris, st=st, xyz=xyz[0], normals=normals,
                             num_verts=nv, num_tris=ntri, end=o + s_end))
        o += s_end
    return dict(ident=ident, version=version, name=name, num_frames=nf, num_tags=nt, num_surfaces=ns,
                frames=frames, tags=tags, surfaces=surfaces, ofs_end=ofs_end, size=len(d), tail_ok=(o == len(d)))
