/*
===========================================================================
ReQoning Wave Arena - tr_help.h
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

This file is part of ReQoning Wave Arena.

ReQoning Wave Arena is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
// Editable engine help text for renderer cvars (shared by OpenGL and Vulkan).
// Format: first line is the short description; remaining lines are full help.

#ifndef TR_HELP_H
#define TR_HELP_H

#define help_r_mode \
"display resolution mode index\n" \
S_COLOR_VAL "   -2 " S_COLOR_HELP "= Desktop native resolution\n" \
S_COLOR_VAL "   -1 " S_COLOR_HELP "= Custom resolution (" S_COLOR_CVAR "r_customwidth " S_COLOR_HELP "x " S_COLOR_CVAR "r_customheight" S_COLOR_HELP ")\n" \
S_COLOR_VAL "    0+ " S_COLOR_HELP "= Built-in video mode preset\n" \
"Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_fullscreen \
"toggles fullscreen vs windowed display\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Windowed\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Fullscreen\n" \
"Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_noborder \
"removes the window title bar and border in windowed mode\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Normal window border\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Borderless window"

#define help_r_swapInterval \
"vertical synchronization (V-Sync)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled (lowest input lag)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled (sync to monitor refresh)"

#define help_r_picmip \
"world texture detail level (higher = lower resolution, smoother surfaces)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Maximum detail\n" \
S_COLOR_VAL "    1..16 " S_COLOR_HELP "= Progressively lower texture detail\n" \
"Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_gamma \
"display brightness / gamma curve\n" \
"Default is " S_COLOR_VAL "1.0" S_COLOR_HELP "; higher values brighten dark areas."

#define help_r_overBrightBits \
"brightens the rendered scene by shifting color range\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Standard overbright (recommended)\n" \
"Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_mapOverBrightBits \
"lightmap brightness multiplier for map geometry\n" \
"Default is " S_COLOR_VAL "2" S_COLOR_HELP ". Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_intensity \
"texture brightness multiplier\n" \
"Default is " S_COLOR_VAL "1.0" S_COLOR_HELP ". Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_vertexLight \
"switches map lighting from lightmaps to faster vertex lighting\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Lightmaps (higher visual quality)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Vertex lighting (brighter, flatter look)\n" \
"Requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP "."

#define help_r_dynamiclight \
"enables dynamic lights from rockets, plasma, explosions, and powerups\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_r_fastsky \
"replaces skybox shaders with a solid color for visibility and speed\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Normal skybox\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Fast solid sky"

#define help_r_ext_multisample \
"multisample anti-aliasing (MSAA) sample count\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    2, 4, 8 " S_COLOR_HELP "= MSAA sample count (requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP ")"

#define help_r_ext_max_anisotropy \
"anisotropic texture filtering level\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    2..16 " S_COLOR_HELP "= Sharper textures at oblique angles (requires " S_COLOR_CMD "vid_restart" S_COLOR_HELP ")"

#define help_r_textureMode \
"OpenGL/Vulkan texture filtering mode\n" \
S_COLOR_VAL "    GL_LINEAR_MIPMAP_LINEAR  " S_COLOR_HELP "= Trilinear (best quality)\n" \
S_COLOR_VAL "    GL_LINEAR_MIPMAP_NEAREST " S_COLOR_HELP "= Bilinear\n" \
S_COLOR_VAL "    GL_NEAREST               " S_COLOR_HELP "= Nearest neighbor (crisp/pixelated)"

#define help_r_bloom \
"enables bloom post-processing glow on bright surfaces\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled (requires " S_COLOR_CVAR "r_fbo 1" S_COLOR_HELP ")"

#define help_r_fbo \
"enables framebuffer object (FBO) offscreen rendering\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled (needed for MSAA, bloom, and HDR/gamma)"

#define help_r_flares \
"renders lens flares around bright light sources\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_r_lodbias \
"geometric level-of-detail bias for models\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Highest detail\n" \
S_COLOR_VAL "    1..2 " S_COLOR_HELP "= Lower polygon detail at distance"

#define help_r_subdivisions \
"curve tessellation detail (lower = smoother curved surfaces)\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= High detail (default)\n" \
S_COLOR_VAL "    20 " S_COLOR_HELP "= Low detail"

#define help_r_drawSun \
"renders the map's sun sprite in the sky\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#endif // TR_HELP_H
