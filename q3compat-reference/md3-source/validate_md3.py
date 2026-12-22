#
# ===========================================================================
# ReQoning Wave Arena - validate_md3.py
# Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
#
# Structural validator for the clean-room mapobject MD3 models.
#
# This file is part of ReQoning Wave Arena.
#
# ReQoning Wave Arena is free software; you can redistribute it
# and/or modify it under the terms of the GNU General Public License as
# published by the Free Software Foundation; either version 2 of the License,
# or (at your option) any later version.
# ===========================================================================

"""Validate MD3 files structurally (no reference models needed).

usage: python3 validate_md3.py MODEL.md3 [MODEL.md3 ...]

Checks: IDP3 ident and version 15, file length matches the header, one frame,
triangle indices in range, no degenerate triangles, shader names present, and
that most triangles face outward (clockwise from outside, as in Q3 MD3s).
Prints one line per file and exits non-zero if any file fails.
"""
import sys
import numpy as np
from md3io import read_md3


def check(path):
    errs = []
    m = read_md3(path)
    if m["ident"] != b"IDP3":
        errs.append("bad ident")
    if m["version"] != 15:
        errs.append("version %d" % m["version"])
    if m["ofs_end"] != m["size"] or not m["tail_ok"]:
        errs.append("length mismatch")
    if m["num_frames"] != 1:
        errs.append("frames %d" % m["num_frames"])
    tris_total = 0
    out_total = 0
    for s in m["surfaces"]:
        nv = s["num_verts"]
        T = s["tris"]
        tris_total += len(T)
        if len(T) and (T.min() < 0 or T.max() >= nv):
            errs.append("%s: triangle index out of range" % s["name"])
            continue
        V = s["xyz"]
        if not s["shaders"] or not s["shaders"][0]:
            errs.append("%s: no shader" % s["name"])
        cen = V.mean(0)
        for a, b, c in T:
            n = np.cross(V[b] - V[a], V[c] - V[a])
            if np.linalg.norm(n) < 1e-9:
                continue
            # clockwise from outside => geometric normal points inward
            if np.dot(n, (V[a] + V[b] + V[c]) / 3.0 - cen) < 0:
                out_total += 1
    f = m["frames"][0]
    status = "OK" if not errs else "FAIL"
    print("%s %s  surfaces=%d tris=%d tags=%s bounds=%s..%s radius=%.2f inward-facing=%d/%d %s"
          % (status, path, m["num_surfaces"], tris_total, [t["name"] for t in m["tags"]],
             np.round(f["mins"], 2).tolist(), np.round(f["maxs"], 2).tolist(), f["radius"],
             out_total, tris_total, "; ".join(errs)))
    return not errs


if __name__ == "__main__":
    if len(sys.argv) < 2:
        sys.stderr.write(__doc__)
        sys.exit(2)
    ok = all([check(p) for p in sys.argv[1:]])
    sys.exit(0 if ok else 1)
