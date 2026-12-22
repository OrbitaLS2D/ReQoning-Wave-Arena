# Q3/Q3TA compatibility reference (not packaged)

This folder is kept in the repository only. Nothing in it is packed into any
`rwapak*.pk3`. The shipped assets live in [`../q3compat/`](../q3compat/) and are
built into `rwapak5-q3compat.pk3`.

## Purpose of rwapak5-q3compat.pk3

`rwapak5-q3compat.pk3` supplies clean-room, GPL-compatible replacements for the
Quake III Arena and Team Arena map asset paths that RWA's own assets do not
cover: textures and skybox/env images, gfx effects, sprites, mapobject skins,
mapobject MD3 models, and the shaders for them. With it, maps made in the
Q3/Q3TA format can run without id Software's copyrighted assets.

Contents of the pak (from `q3compat/`):

| Path | Contents |
|---|---|
| `textures/` | replacement map textures |
| `env/` | skybox faces |
| `gfx/` | effect images |
| `sprites/` | sprite frames |
| `models/mapobjects/` | mapobject skins and 7 MD3 models |
| `scripts/q3compat_*.shader` | shaders for the paths above |
| `README-q3compat.txt` | short notice shipped at the pak root |

Audio replacements are not part of this pak yet. The 93 sound paths still
missing are listed in [`missing-audio.txt`](missing-audio.txt).

## Why the comparison sheets exist

`comparison-sheets/` holds side-by-side sheets: the id Software original on the
left of each pair and the RWA clean-room replacement on the right. They are
visual proof that the replacements are new work that fits each path's size,
layout, and palette, not copies. The left-hand thumbnails are small, low-res
id Software references, each marked with a small yellow "id reference"
watermark. They are kept out of every shipped pak.

The gothic_block sheets were re-rendered from the final textures so they show
the later paired-texture seam fixes. Those fixes are also shown assembled in
the `sbs_paired_fit_*` sheets.

## License and provenance of the shipped assets

- Original procedural textures, skyboxes, effects, skins, and the modeled MD3s:
  Pew Pew Productions, GPL v2 or later (CC0 where noted).
- Verified upstream open-source texture bases:
  - ambientCG, CC0 1.0
  - Poly Haven, CC0 1.0
  - Xonotic PhillipK PK01/PK02 texture sets, GPL v2 or later
  - Warfork free textures, CC0 files only
- Some sign plates composite medal and powerup icons that RWA already ships;
  those keep the credits in [`../docs/CREDITS.txt`](../docs/CREDITS.txt).

id Software assets were used only as read-only references for path names,
image sizes, alpha use, shader structure, and model bounds, origins, and UV
layout. No id pixels or model data are in the shipped files.

## Emblemless policy

The Quake "Q" and Quake III logos and trademarks are never recreated on any
texture, banner, medallion, or map object. Those areas are left emblemless: a
clean matching surface with no substitute emblem or logo.

## md3-source/

`md3-source/` holds the GPL v2 or later sources for the 7 clean-room MD3
mapobject models, following OpenArena's practice of sharing model sources in
the repository. It is excluded from all pk3 packs.

- `*.obj`: Wavefront OBJ exports of `fembotbig`, `jets01`, `pipe02`, `pipe02b`,
  `podium4`, `xray`, and `xraybig`, with vertex positions, UVs, normals, and
  `g <surface>` / `usemtl <shader path>` groups.
- `podium4_tags.txt`: the `tag_first`, `tag_second`, and `tag_third` transforms.
- `gen_md3.py` + `md3write.py`: standalone generator and MD3 writer. They build
  the models from math and parameters only.
- `export_obj.py`, `md3io.py`, `validate_md3.py`: OBJ export and structural MD3 checks.

See [`md3-source/README.md`](md3-source/README.md) for rebuild steps.
