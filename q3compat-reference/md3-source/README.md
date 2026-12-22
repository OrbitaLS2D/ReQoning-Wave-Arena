# MD3 source for the clean-room mapobject models

GPL v2 or later, Pew Pew Productions / OrbitaLS2D. Not packed into any pk3.

| Model in rwapak5-q3compat.pk3 | OBJ source |
|---|---|
| `models/mapobjects/bitch/fembotbig.md3` | `fembotbig.obj` |
| `models/mapobjects/jets/jets01.md3` | `jets01.obj` |
| `models/mapobjects/pipe/pipe02.md3` | `pipe02.obj` |
| `models/mapobjects/pipe/pipe02b.md3` | `pipe02b.obj` |
| `models/mapobjects/podium/podium4.md3` | `podium4.obj` (+ `podium4_tags.txt`) |
| `models/mapobjects/skel/xray.md3` | `xray.obj` |
| `models/mapobjects/skel/xraybig.md3` | `xraybig.obj` |

## OBJ format

- Quake units, Z up, same axes and origin as the MD3.
- `vt = (s, 1 - t)`: OBJ's V axis points up, MD3's t axis points down.
- Faces are counter-clockwise from outside (OBJ convention). MD3 stores them
  clockwise from outside.
- One `g <surface name>` and `usemtl <shader path>` per MD3 surface.
- OBJ cannot store MD3 tags. The three podium4 tags are listed in
  `podium4_tags.txt` and as `# tag` comments at the top of `podium4.obj`.

## Rebuilding the MD3 files

Needs Python 3 and numpy.

    python3 gen_md3.py OUT_DIR

This writes the 7 models under `OUT_DIR/models/mapobjects/...` with the same
paths and file names as in the pak. Without `OUT_DIR`, it writes to `./out`.
The generator builds every mesh from math and parameters in `gen_md3.py` and
`md3write.py`; it reads no other files.

Check and re-export:

    python3 validate_md3.py OUT_DIR/models/mapobjects/*/*.md3
    python3 export_obj.py OBJ_DIR OUT_DIR/models/mapobjects/*/*.md3
