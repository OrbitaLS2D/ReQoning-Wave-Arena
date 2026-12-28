// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_trim
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_trim/border11_250
{
	qer_editorimage textures/base_trim/border11light.tga
	q3map_surfacelight 250
	q3map_lightimage textures/base_trim/border11light.glow.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/border11light.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/border11light.glow.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .9 .1 0 10
	}
}

textures/base_trim/border11light
{
	qer_editorimage textures/base_trim/border11light.tga
	q3map_surfacelight 500
	q3map_lightimage textures/base_trim/border11light.glow.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/border11light.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/border11light.glow.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .9 .1 0 10
	}
}

textures/base_trim/border12b
{
	qer_editorimage textures/base_trim/border12b.tga
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/border12b.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/border12bfx.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/border12b_pj
{
	qer_editorimage textures/base_trim/border12b.tga
	q3map_surfacelight 150
	q3map_lightimage textures/base_trim/border12bfx.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/border12b.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/border12bfx.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/dark_tin
{
	qer_editorimage textures/base_trim/dark_tin.tga
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_trim/dark_tin.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_trim/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/base_trim/dark_tin.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_trim/dark_tin2_trans
{
	qer_editorimage textures/base_trim/dark_tin2.tga
	surfaceparm nonsolid
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen vertex
	}
	{
		map textures/base_trim/dark_tin2.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/deeprust_trans
{
	qer_editorimage textures/base_trim/deeprust.tga
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/deeprust.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_trim/drag_glass1
{
	qer_editorimage textures/base_trim/drag_glass1.tga
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/base_trim/drag_glass1.tga
		blendFunc GL_ONE_MINUS_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/drag_glass1.tga
		alphaFunc LT128
		blendFunc GL_DST_COLOR GL_ONE
	}
}

textures/base_trim/electric_blue
{
	qer_editorimage textures/base_trim/electricwall_blue.tga
	q3map_lightimage textures/sfx/electric2.blend.tga
	q3map_globaltexture
	q3map_surfacelight 200
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/electricwall_blue.tga
		tcMod scale 0.5 0.5
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/electricwall_blue.tga
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/sfx/electric2.blend.tga
		rgbGen wave sin 0.6 1 0 2
		tcMod scale 0.5 0.5
		tcMod rotate 54
		tcMod scroll 0.53 0.43
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/electricwall
{
	qer_editorimage textures/organics/wire02a_f.tga
	light 1
	q3map_surfacelight 400
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/organics/wire02a_f.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/organics/wire02a_f.tga
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/sfx/electric2.blend.tga
		rgbGen wave sin 0.6 1 0 2
		tcMod scroll 0.53 0.43
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/panel_glo
{
	qer_editorimage textures/base_trim/panel_glo.tga
	{
		map textures/sfx/firegorre2.tga
		tcMod turb 0 .6 0 0.06
		tcMod scale .53 .61
		tcMod scroll 0 4
		blendFunc GL_ONE GL_ZERO
		rgbGen wave sin 1 1 0 .1
	}
	{
		map textures/base_trim/panel_glo.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/panel_shiny
{
	qer_editorimage textures/base_trim/panel_shiny.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_trim/panel_shiny.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/panelbrn010w
{
	qer_editorimage textures/base_trim/panelbrn010w.tga
	q3map_lightimage textures/base_trim/panelbrn010wfx.tga
	{
		map textures/base_trim/panelbrn010w.tga
	}
	{
		map textures/sfx/hologirl2.tga
		tcMod scale .4 .4
		tcMod scroll 6 2
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/base_trim/panelbrn010w.tga
		blendFunc blend
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_trim/pj_launcher
{
	qer_editorimage textures/base_trim/pj_launcher.tga
	{
		map textures/base_trim/pj_launcher2.tga
		tcMod scroll 0 2
		rgbGen identity
	}
	{
		map textures/base_trim/pj_launcher.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_trim/proto_comp
{
	qer_editorimage textures/base_trim/proto_comp.tga
	{
		map textures/base_trim/proto_comp2.tga
		tcMod scroll 0 -.2
		rgbGen wave sin .5 .5 0 3
		rgbGen identity
	}
	{
		clampMap textures/sfx/console03.tga
		tcMod rotate -33
		tcMod stretch sin .8 0 0 0
		blendFunc add
		rgbGen wave sin .6 0 0 0
	}
	{
		clampMap textures/sfx/console02.tga
		tcMod rotate -333
		tcMod stretch sin .8 0 0 0
		blendFunc add
		rgbGen wave sin .3 0 0 0
	}
	{
		map textures/effects/tinfx2c.tga
		tcGen environment
		blendFunc add
		rgbGen identity
	}
	{
		map textures/base_trim/proto_comp.tga
		blendFunc blend
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_trim/skull_monitor
{
	qer_editorimage textures/base_trim/skull_monitor.tga
	{
		map textures/base_trim/skull_monitor.tga
		tcMod turb 0 .05 0 .2
		rgbGen identity
	}
	{
		map textures/sfx/text.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll 1 0
		rgbGen identity
	}
	{
		map textures/effects/tinfx2.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/spiderbit
{
	qer_editorimage textures/base_trim/spiderbit.tga
	q3map_lightimage textures/base_trim/spiderbit_fx.tga
	q3map_surfacelight 100
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/spiderbit.tga
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/base_trim/spiderbit_fx.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .1 .5 0 7
	}
}

textures/base_trim/spiderbite
{
	qer_editorimage textures/base_trim/spiderbite.tga
	{
		map textures/sfx/proto_zzztblu2.tga
		tcMod turb 0 .3 0 .2
		tcMod scroll 6 .7
		tcMod scale .4 1
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_trim/spiderbite.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod stretch sin .8 0.4 0 .2
		tcMod scroll .3 0
		rgbGen identity
	}
	{
		map textures/base_trim/spiderbite.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod stretch sin .8 0.2 0 .1
		tcMod scroll -.5 0
		rgbGen identity
	}
	{
		map textures/base_trim/spiderbite.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/spidertrim3
{
	qer_editorimage textures/base_trim/spidertrim3.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_trim/spidertrim3.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/spidertrim4
{
	qer_editorimage textures/base_trim/spidertrim4.tga
	{
		map textures/effects/tinfx.tga
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_trim/spidertrim4.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_trim/techborder
{
	qer_editorimage textures/base_trim/techborder.tga
	q3map_surfacelight 300
	q3map_lightimage textures/base_trim/techborder_fx.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/techborder.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/techborder_fx.tga
		tcMod scroll .1 0
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/base_trim/techborder_fx.tga
		tcMod scale .1 1
		tcMod scroll .1 0
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/xborder12b
{
	qer_editorimage textures/base_trim/border12b.tga
	q3map_surfacelight 100
	q3map_lightimage textures/base_trim/border12bfx.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_trim/border12b.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_trim/border12bfx.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_trim/yellow_rustc
{
	qer_editorimage textures/base_trim/yellow_rustc.tga
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_trim/yellow_rustc.tga
		blendFunc gl_one_minus_src_alpha gl_src_alpha
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

// RWA: restore missing id shader definition.
textures/base_trim/pewter_spec
{
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_trim/pewter_spec.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
