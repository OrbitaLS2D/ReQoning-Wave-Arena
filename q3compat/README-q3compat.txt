rwapak5-q3compat.pk3 - ReQoning Wave Arena Q3/Q3TA compatibility assets
=====================================================================

This pak holds clean-room, GPL-compatible replacement assets for Quake III
Arena, Team Arena, and Threewave map paths not already covered by RWA's
OpenArena assets: textures, skybox/env images, gfx effects, mapobject skins,
7 mapobject MD3 models, and 29 shader files (scripts/q3compat_*.shader).
They let maps made in the Q3/Q3TA format run without id Software's
copyrighted assets.

All assets in this pak are original work by Pew Pew Productions (GPL v2 or
later, or CC0), or are derived from these freely licensed upstream sources:

  ambientCG          CC0 1.0            https://ambientcg.com
  Poly Haven         CC0 1.0            https://polyhaven.com
  Xonotic PhillipK   GPL v2 or later    PhillipK PK01/PK02 texture sets
  Warfork            CC0 1.0            Warfork free textures (CC0 files only)

No id Software image, model, or sound data is included. Quake "Q" and
Quake III logos and emblems are not recreated; those areas are left
emblemless.

The GPL MD3 model sources (md3-source/), the provenance notes, and the
watermarked side-by-side comparison checks (comparison-sheets/) are kept in
the source repository, not in this pak:

  https://github.com/OrbitaLS2D/ReQoning-Wave-Arena
  folder: q3compat-reference/

Current status (where we left off, Dec 30, 2026):
- The 1.15 beta release was reposted with the medal timing, plasma impact,
  grenade projectile, snow and wood footstep, OrbitaL v3 with the Eyedol
  skin, OrbitaL and Eyedol bots, and MOD_THAW changes folded into 1.15 beta.
  The last pushed work before the repost was the MOD_THAW obituaries. The 1.15 beta release now includes the Xonotic player voices for OrbitaL
  (reptilian), Praetor (soldier), Grism (marine), and Neko (pyria-skadi),
  and remixed footsteps. The last cleanup removed Neko's unused duplicate
  .ogg files.
- Later on Dec 30, 2026: v1.16-beta was released and pushed (scoreboard and
  EOG vote rework, Vulkan/Wayland fix, QL rules/movement/locks, Infected
  announcer lines and rott skin, ruleset removal). Next queued items: Praetor
  swim animation, intro audio clicks/pew sound, Practice tourney Fight button,
  OpenAL/HRTF scoping, islandctf .aas, ReQVM/ReQPM naming, rkc/irkc, PNG/OGG
  asset conversion, and Caiman/Sable + Kael/Onyx models.

PNG conversion status (Dec 29, 2026):
- Converting game images to PNG in stages, same base names. Stage 1 converted
  the compatibility textures in textures/base_door, base_floor, base_floor2,
  base_light, base_object, base_support, and base_trim from TGA to PNG,
  stage 2 converted base_wall, base_wall2, common, ctf, ctf2, and effects2,
  stage 3 converted gothic_block, gothic_cath, gothic_ceiling, gothic_door,
  gothic_floor, and gothic_light, stage 4 converted gothic_trim,
  gothic_trim2, gothic_wall, liquids, liquids2, and organics, stage 5
  converted proto2, and stage 6 converted sfx, sfx2, skies, skies2, skin,
  stone, and tim, and stages 8 and 9 converted the map-object textures
  (models/mapobjects/Skull through xlamp/xlamp_red). Stage 10 deleted the
  unreferenced capital models/mapobjects/Bitch/ folder and converted the
  lowercase models/mapobjects/bitch/ textures. The shaders and MD3 models
  that name them now use .png. Stage 7 (the standalone compatibility JPG
  textures) is deferred with the later JPG decision. Stage 11 converted
  gfx/misc/console01 and gfx/misc/sun to PNG, so the compatibility pak has
  no TGA images left; the standalone compatibility JPGs stay JPG for now.
  Stage 12 converted the first OpenArena texture batch
  (assets/textures/acc_dm3 through bubctf1) to PNG, and stage 13
  converted the OpenArena textures clown through detail, and stage 14
  converted dsi through organics, and stage 15 converted
  proto2, pulchr, and pxl_fx, and stage 16 converted sfx
  through tim, so assets/textures has no TGA images left.
  Stage 25 converted the OpenArena player skins and icons in
  assets/models/players/assassin, beret, grism, liz, and neko to PNG.
  Stage 26 converted the OpenArena player skins and icons in
  assets/models/players/oamajor, penguin, sergei, skelebot, and
  smarine to PNG.
  Stage 27 converted the OpenArena model textures in
  assets/models/ammo, flags, gibs, mapobjects, and powerups to PNG
  and updated 14 MD3 models.
  Stage 28 converted the OpenArena model textures in
  assets/models/weaphits and assets/models/weapons to PNG,
  including the rlboom JPG+TGA pairs.
  Stage 29 converted the OpenArena weapon textures in
  assets/models/weapons2 to PNG and updated 6 MD3 models, so
  assets/models has no TGA images left.
  Stage 30 converted the OpenArena gfx and sprite images,
  including the bitmap fonts, to PNG, and bigchars.cfg now names
  the .png font images.
  Stage 31 converted the OpenArena icons and team icons to
  PNG and kept the 7 existing icon PNGs, removing their TGA copies.
  Stage 32 converted the OpenArena menu art and medal images
  to PNG.
  Stage 33 converted the OpenArena levelshots to PNG, using
  the JPG picture for the 10 pairs with different pictures, and
  the UI levelshot paths now name .png.
  Stage 34 converted the OpenArena skybox env/plasky to PNG, so
  no TGA game images remain in assets/ or q3compat/.
  Next is the decision on the remaining standalone JPGs (stage 7
  and stages 17 through 24, plus the other standalone JPGs).
  Earlier TGA notes
  below are history.

Earlier status (Dec 28, 2026):
- Removed 3 unused exact-text OpenArena shader overlaps; kept the 2 mpteam8
  compat shaders under their compat names.
- Pruned 949 unused compat files (extra JPG siblings, unreferenced images,
  unshipped images only referenced by unused shaders, and 20 completely
  unused shader files), leaving 1,143 files.
- Updated q3ctf1 courtyard column front (skullsvertgrayslot02a.tga) to match
  OpenArena's bronze stacked-skull column sides and updated
  grenammobutton.tga. Dropped the latest arch reshape for ctf_arch_r.tga and
  ctf_arch_b.tga because it looked squished; left both arches as the
  pre-squish files.
- Next: remaining 55 JPG images in later themes, and missing map
  audio/videos.

License: GNU General Public License v2 or later (see docs/COPYING.txt in
rwapak1-scripts.pk3), except CC0 source material, which stays CC0.
