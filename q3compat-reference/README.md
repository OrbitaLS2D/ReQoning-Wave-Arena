# Q3/Q3TA compatibility reference (not packaged)

This folder is kept in the repository only. Nothing in it is packed into any
`rwapak*.pk3`. The shipped assets live in [`../q3compat/`](../q3compat/) and are
built into `rwapak5-q3compat.pk3`.

## Purpose of rwapak5-q3compat.pk3

`rwapak5-q3compat.pk3` supplies clean-room, GPL-compatible replacements for the
Quake III Arena and Team Arena map asset paths that RWA's own assets do not
cover: textures and skybox/env images, gfx effects, mapobject skins,
mapobject MD3 models, and the shaders for them. With it, maps made in the
Q3/Q3TA format can run without id Software's copyrighted assets.

Contents of the pak (from `q3compat/`):

| Path | Contents |
|---|---|
| `textures/` | replacement map textures |
| `env/` | skybox faces |
| `gfx/` | effect images |
| `models/mapobjects/` | mapobject skins and 7 MD3 models |
| `scripts/q3compat_*.shader` | 29 shader files for the paths above |
| `README-q3compat.txt` | short notice shipped at the pak root |

Audio replacements are not part of this pak yet. The 91 sound paths still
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


## Where we left off

Where we left off (Dec 30, 2026): the 1.15 beta release was reposted with the medal timing, plasma impact, grenade projectile, snow and wood footstep, OrbitaL v3 with the Eyedol skin, OrbitaL and Eyedol bots, and MOD_THAW changes folded into 1.15 beta. The last pushed work before the repost was the MOD_THAW obituaries. The 1.15 beta release now includes the OrbitaL bounding-box scaling, OrbitaL head vertex fix, Sergei blue icon fix, Xonotic player voices (OrbitaL `reptilian`, Praetor `soldier`, Grism `marine`, Neko `pyria-skadi`), and remixed footsteps. The last cleanup removed Neko's unused duplicate `.ogg` files. Later on Dec 30, 2026: v1.16-beta was released and pushed (scoreboard and EOG vote rework, Vulkan/Wayland fix, QL rules/movement/locks, Infected announcer lines and `rott` skin, ruleset removal). Next queued items: Praetor swim animation, intro audio clicks and pew sound, Practice tourney Fight button, OpenAL/HRTF scoping, `islandctf` `.aas`, ReQVM/ReQPM naming, `rkc`/`irkc`, PNG/OGG asset conversion, and Caiman/Sable + Kael/Onyx models.

PNG conversion status (Dec 29, 2026): game images are being converted to PNG in stages under the same base names. PNG stages 1 through 6 converted the compatibility textures in `textures/base_door`, `base_floor`, `base_floor2`, `base_light`, `base_object`, `base_support`, `base_trim`, `base_wall`, `base_wall2`, `common`, `ctf`, `ctf2`, `effects2`, `gothic_block`, `gothic_cath`, `gothic_ceiling`, `gothic_door`, `gothic_floor`, `gothic_light`, `gothic_trim`, `gothic_trim2`, `gothic_wall`, `liquids`, `liquids2`, `organics`, `proto2`, `sfx`, `sfx2`, `skies`, `skies2`, `skin`, `stone`, and `tim` from TGA to PNG, stages 8 and 9 converted the compatibility map-object textures (`models/mapobjects/Skull` through `xlamp/xlamp_red`), pointing their shader and MD3 references at `.png`. Stage 7 (the standalone compatibility JPG textures) is deferred with the later JPG decision. Stage 10 deleted the unreferenced capital `models/mapobjects/Bitch/` folder and converted the lowercase `models/mapobjects/bitch/` textures, including the `fembotbig.md3` internal name, to PNG. Stage 11 converted `gfx/misc/console01` and `gfx/misc/sun` to PNG, so the compatibility pak has no TGA images left. Stage 7 and the other standalone compatibility JPGs (`env/xnight2_*.jpg`, `gfx/misc/console02.jpg`, `railcorethin_mono.jpg`, `raildisc_mono2.jpg`) stay JPG with the later JPG decision. Stage 12 converted the first OpenArena texture batch (`assets/textures/acc_dm3` through `bubctf1`), including its JPG+TGA duplicate pairs, to PNG, and stage 13 converted the OpenArena textures `clown` through `detail` to PNG, and stage 14 converted `dsi` through `organics` to PNG, and stage 15 converted `proto2`, `pulchr`, and `pxl_fx` to PNG, and stage 16 converted `sfx` through `tim` to PNG, so `assets/textures` has no TGA images left. Stage 25 converted the OpenArena player skins and icons in `assets/models/players/assassin`, `beret`, `grism`, `liz`, and `neko` to PNG. Stage 26 converted the OpenArena player skins and icons in `assets/models/players/oamajor`, `penguin`, `sergei`, `skelebot`, and `smarine` to PNG. Stage 27 converted the OpenArena model textures in `assets/models/ammo`, `flags`, `gibs`, `mapobjects`, and `powerups` to PNG and updated 14 MD3 models. Stage 28 converted the OpenArena model textures in `assets/models/weaphits` and `assets/models/weapons` to PNG, including the `rlboom` JPG+TGA pairs. Stage 29 converted the OpenArena weapon textures in `assets/models/weapons2` to PNG and updated 6 MD3 models, so `assets/models` has no TGA images left. Stage 30 converted the OpenArena gfx and sprite images, including the bitmap fonts, to PNG, and `bigchars.cfg` now names the .png font images. Stage 31 converted the OpenArena icons and team icons to PNG and kept the 7 existing icon PNGs, removing their TGA copies. Stage 32 converted the OpenArena menu art and medal images to PNG. Stage 33 converted the OpenArena levelshots to PNG, using the JPG picture for the 10 pairs with different pictures, and the UI levelshot paths now name `.png`. Stage 34 converted the OpenArena skybox `env/plasky` to PNG, so no TGA game images remain in `assets/` or `q3compat/`. Next is the decision on the remaining standalone JPGs (stage 7 and stages 17 through 24, plus the other standalone JPGs). Missing map audio/videos wait until later.

Earlier status (Dec 28, 2026): removed 3 unused exact-text OpenArena shader overlaps (keeping the 2 `mpteam8` compat shaders under their compat names and leaving OpenArena scripts untouched), updated `q3compat_sfx.shader` `letters2..5` references to `.tga`, pruned 949 unused files from `q3compat/` (leaving 1,143 files across 29 shader files), updated `q3ctf1` courtyard column front (`skullsvertgrayslot02a.tga`) and `grenammobutton.tga`, kept the darker blue hallway (`assets/textures/ctf/test2.tga` and `test2.jpg`), and rebuilt `rwapak5-q3compat.pk3` via `make compat`. The latest upper-arch reshape for `ctf_arch_r.tga` and `ctf_arch_b.tga` was dropped because it looked squished; both arches were left as the pre-squish files. Next: convert the remaining 55 JPG images in later themes if desired, and handle missing map audio/videos later.

Earlier pass (already pushed in `5d36efa`): finished tech base, map objects, scripts, and TGA for the completed themes (tech base, gothic, CTF, and map objects).

This pass finished the later tech base folders `base_support`, `base_object`, `base`, `base_door`, `base_floor2`, `base_button`, and `base_stone`. The alpha on `textures/base_door/shinymetaldoor_outside3a.tga` and `textures/base_door/shinymetaldoor_outside3b.tga` was inverted and is corrected. `textures/base_support/z_support.tga` again uses the id alpha cutout.

The completed themes are TGA. Their shaders were updated so they read those TGA files, and so the shader functions match id. Missing id shader definitions were restored, with Quake III logo stages left out.

The lion wall head `models/mapobjects/wallhead/lion.tga` is the rusty wire-and-bead mane with red eyes and a skull nose. `models/mapobjects/wallhead/lion_m.tga` is the matching redder mouth. The skull lamp streak on `models/mapobjects/slamp/slamp.tga` is fixed, and the skull torch skins `storch.tga` and `storch_tall.tga` were refit to the models.

The later tech base folders are on `sbs_techbase_stage24_base_support.png` through `sbs_techbase_stage30_base_stone.png`. The current map-object skins are on `sbs_mapobjects_finish_1.png` through `sbs_mapobjects_finish_11.png`, with the lion also on `sbs_mapobjects_finish_lion.png`. Each pair shows the id Software original on the left and the RWA replacement on the right. The id thumbnails keep the yellow id reference mark.

Restored the three obelisks on `ctf_compromise`, sitting on the floor at the flag bases, so they show in both CTF and ReQoning CTF. Hid the doubled floor-logo surfaces on `oa_bases3plus3` and `oa_bases3p3ta` by changing one red and one blue `team01` surface on each map to `textures/common/nodraw`. Added the included-map team logo shaders to `assets/scripts/team.shader`, and gave `textures/ctf2/blueteam02.tga` and `redteam02.tga` an alpha channel so the square corners can be cut away.

Removed our `textures/base/comp_panel.tga` and `textures/base/comp_panel.blend.tga`, which were made from a Xonotic texture and were not shipped by id. Id's `textures/base/comp_panel` shader is kept.

`rwapak5-q3compat.pk3` is rebuilt via `make compat`. The private test map pak `q3maps.pk3` has not been built yet.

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

## CTF team colors

Red and blue coloring should use consistent shading across textures so each
team's assets match its theme. The CTF courtyard arches, base walls, towers,
and support borders use a shared dark crimson for red and a shared dusty indigo
for blue, based on the original base wall shading. The red courtyard arch
`textures/ctf/ctf_arch_r.tga` is derived from the blue arch
`textures/ctf/ctf_arch_b.tga`: both keep the same skull motif, stone, metal,
and specular alpha, with only the colored panels and lintel background changed.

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
