#
# ===========================================================================
# ReQoning Wave Arena - export_obj.py
# Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
# 
# Export clean-room MD3 mapobject models to Wavefront OBJ.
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

"""Export MD3 models to Wavefront .obj (one OBJ per MD3).

usage: python3 export_obj.py OUT_DIR MODEL.md3 [MODEL.md3 ...]

Each MD3 surface becomes "g <surface name>" + "usemtl <shader path>".
Vertex positions are in Quake units, Z up (same axes as the MD3).
Texture coordinates are written as vt = (s, 1 - t) because OBJ's V axis
points up while MD3's t axis points down. Vertex normals are the decoded
MD3 normals. MD3 tags (podium4) are written as "# tag ..." comments.
"""
import os
import sys
from md3io import read_md3


def export(path, out_dir):
    m = read_md3(path)
    base = os.path.splitext(os.path.basename(path))[0]
    lines = ["# ReQoning Wave Arena clean-room model source: %s" % m["name"],
             "# Exported from %s (MD3, %d surface(s), %d tag(s)). GPL v2 or later." % (os.path.basename(path), m["num_surfaces"], m["num_tags"]),
             "# Axes: Quake units, Z up. vt = (s, 1 - t)."]
    for t in m["tags"]:
        lines.append("# tag %s origin %.4f %.4f %.4f axis %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f %.4f"
                     % ((t["name"],) + tuple(t["origin"]) + tuple(t["axis"])))
    vbase = vtbase = vnbase = 1
    for s in m["surfaces"]:
        lines.append("g %s" % s["name"])
        lines.append("usemtl %s" % (s["shaders"][0] if s["shaders"] else s["name"]))
        for x, y, z in s["xyz"]:
            lines.append("v %.6f %.6f %.6f" % (x, y, z))
        for u, v in s["st"]:
            lines.append("vt %.6f %.6f" % (u, 1.0 - v))
        for nx, ny, nz in s["normals"]:
            lines.append("vn %.6f %.6f %.6f" % (nx, ny, nz))
        for a, b, c in s["tris"]:
            # MD3 stores triangles clockwise from outside; OBJ faces are counter-clockwise,
            # so reverse the order to keep outward-facing fronts.
            idx = [int(a), int(c), int(b)]
            lines.append("f " + " ".join("%d/%d/%d" % (vbase + i, vtbase + i, vnbase + i) for i in idx))
        vbase += s["num_verts"]
        vtbase += s["num_verts"]
        vnbase += s["num_verts"]
    out = os.path.join(out_dir, base + ".obj")
    with open(out, "w") as f:
        f.write("\n".join(lines) + "\n")
    return out


def main():
    if len(sys.argv) < 3:
        sys.stderr.write(__doc__)
        return 2
    out_dir = sys.argv[1]
    os.makedirs(out_dir, exist_ok=True)
    for p in sys.argv[2:]:
        print("wrote", export(p, out_dir))
    return 0


if __name__ == "__main__":
    sys.exit(main())
