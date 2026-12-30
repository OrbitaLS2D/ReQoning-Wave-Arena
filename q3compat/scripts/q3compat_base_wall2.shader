// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_wall2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_wall2/blue_arrow_small
{
	qer_editorimage textures/base_wall2/blue_arrow_small.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/blue_arrow_small.png
		blendFunc blend
		rgbGen identity
	}
}

textures/base_wall2/blue_circle
{
	qer_editorimage textures/base_wall2/blue_circle.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/blue_circle.png
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/blue_line
{
	qer_editorimage textures/base_wall2/blue_line.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall2/blue_line_glow.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/blue_line.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall2/blue_line_glow.png
		blendFunc add
	}
}

textures/base_wall2/blue_metal
{
	qer_editorimage textures/base_wall2/blue_metal.png
	{
		map textures/base_wall/chrome_env2.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/blue_metal.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/blue_red_stripe
{
	qer_editorimage textures/base_wall2/blue_red_stripe.tga
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall2/blue_red_stripe.tga
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/blue_red_stripe.tga
		blendFunc filter
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall2/blue_red_stripe.tga
		blendFunc add
		rgbGen wave sin .25 .25 0 1
	}
}

textures/base_wall2/blue_solid
{
	qer_editorimage textures/base_wall2/blue_solid.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall2/blue_solid.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/blue_solid.png
		blendFunc filter
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall2/blue_solid.png
		blendFunc add
		rgbGen wave sin .25 .25 0 1
	}
}

textures/base_wall2/blue_warning_light
{
	qer_editorimage textures/proto2/bluelight_off.tga
	{
		map textures/proto2/bluelight_off.tga
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/bluearrows
{
	qer_editorimage textures/base_wall2/bluearrows.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/bluearrows.png
		blendFunc add
		rgbGen identity
	}
}

textures/base_wall2/cautionstripe
{
	qer_editorimage textures/base_wall2/cautionstripe.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/cautionstripe.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/double_line_blue
{
	qer_editorimage textures/base_wall2/double_line_blue.png
	surfaceparm trans
	surfaceparm nomipmap
	surfaceparm nolightmap
	{
		map textures/base_wall2/double_line_blue.png
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/double_line_red
{
	qer_editorimage textures/base_wall2/double_line_red.png
	surfaceparm trans
	surfaceparm nomipmap
	surfaceparm nolightmap
	{
		map textures/base_wall2/double_line_red.png
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/floorvent01_kc
{
	qer_editorimage textures/base_wall2/floorvent01_kc.tga
	surfaceparm nomipmap
	surfaceparm alphashadow
	{
		map textures/base_wall2/floorvent01_kc.tga
		blendFunc blend
		rgbGen identity
	}
}

textures/base_wall2/icon_pagans
{
	qer_editorimage textures/base_wall2/icon_pagans.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/icon_pagans.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/icon_stroggs
{
	qer_editorimage textures/base_wall2/icon_stroggs.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/icon_stroggs.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/jumppad_blue_kc
{
	qer_editorimage textures/base_wall2/jumppad_blue_kc.png
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/base_wall2/jumppad_blue_kc.png
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map textures/sfx2/jumpadb.png
		blendFunc GL_ONE GL_ZERO
		depthFunc equal
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.png
		blendFunc blend
		depthFunc equal
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadb2.png
		blendFunc Add
		depthFunc equal
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.png
		blendFunc blend
		depthFunc equal
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		depthFunc equal
		rgbGen identity
	}
	{
		map textures/base_wall2/jumppad_shadow.png
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/jumppad_ntrl_kc
{
	qer_editorimage textures/base_wall2/jumppad_blue_kc.png
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/base_wall2/jumppad_blue_kc.png
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map textures/sfx2/jumpadn.png
		blendFunc GL_ONE GL_ZERO
		depthFunc equal
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.png
		blendFunc blend
		depthFunc equal
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadn2.png
		blendFunc Add
		depthFunc equal
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.png
		blendFunc blend
		depthFunc equal
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		depthFunc equal
		rgbGen identity
	}
	{
		map textures/base_wall2/jumppad_shadow.png
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/jumppad_red_kc
{
	qer_editorimage textures/base_wall2/jumppad_red_kc.png
	surfaceparm trans
	surfaceparm nomarks
	{
		map textures/base_wall2/jumppad_red_kc.png
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map textures/sfx2/jumpadr.png
		blendFunc GL_ONE GL_ZERO
		depthFunc equal
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.png
		blendFunc blend
		depthFunc equal
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadr2.png
		blendFunc Add
		depthFunc equal
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.png
		blendFunc blend
		depthFunc equal
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		depthFunc equal
		rgbGen identity
	}
	{
		map textures/base_wall2/jumppad_shadow.png
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/name_vortex
{
	qer_editorimage textures/base_wall2/name_vortex.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/name_vortex.png
		blendFunc blend
		rgbGen identity
	}
}

textures/base_wall2/red_arrow_small
{
	qer_editorimage textures/base_wall2/red_arrow_small.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/red_arrow_small.png
		blendFunc blend
		rgbGen identity
	}
}

textures/base_wall2/red_circle
{
	qer_editorimage textures/base_wall2/red_circle.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/red_circle.png
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/red_line
{
	qer_editorimage textures/base_wall2/red_line.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall2/red_line_glow.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/red_line.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall2/red_line_glow.png
		blendFunc add
	}
}

textures/base_wall2/red_metal
{
	qer_editorimage textures/base_wall2/red_metal.png
	{
		map textures/base_wall/chrome_env2.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/red_metal.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall2/red_solid
{
	qer_editorimage textures/base_wall2/red_solid.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall2/red_solid.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall2/red_solid.png
		blendFunc filter
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall2/red_solid.png
		blendFunc add
		rgbGen wave sin .25 .25 0 1
	}
}

textures/base_wall2/redarrows
{
	qer_editorimage textures/base_wall2/redarrows.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/redarrows.png
		blendFunc add
		rgbGen identity
	}
}

textures/base_wall2/redrust
{
	qer_editorimage textures/base_wall2/redrust.tga
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/base_wall2/redrust.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/runway_blue
{
	qer_editorimage textures/base_wall2/runway_blue.tga
	q3map_lightimage textures/base_light/runway_blue_glow.tga
	surfaceparm nomarks
	q3map_surfacelight 400
	{
		map textures/base_wall2/runway_blue_glow.tga
		tcMod scale 1 .25
		rgbGen wave square -1 2 .5 8
		tcMod scroll 0 .5
	}
	{
		map textures/base_wall2/runway_blue.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
	{
		map textures/base_wall2/runwayb_blue.tga
		blendFunc add
		rgbGen identity
	}
}

textures/base_wall2/runway_red
{
	qer_editorimage textures/base_wall2/runway_red.tga
	q3map_lightimage textures/base_light/runway_red_glow.tga
	surfaceparm nomarks
	q3map_surfacelight 400
	{
		map textures/base_wall2/runway_red_glow.tga
		tcMod scale 1 .25
		rgbGen wave square -1 2 .5 8
		tcMod scroll 0 .5
	}
	{
		map textures/base_wall2/runway_red.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
	{
		map textures/base_wall2/runwayb_red.tga
		blendFunc add
		rgbGen identity
	}
}

textures/base_wall2/space_panel
{
	qer_editorimage textures/base_wall2/space_panel.tga
	{
		map textures/base_wall2/space_panel.tga
		rgbGen identity
		tcMod scale .5 .5
	}
	{
		map textures/base_wall2/space_panel_alt.tga
		blendFunc filter
		rgbGen wave sin .5 0 0 0
	}
	{
		map textures/base_wall2/lensflare.png
		blendFunc add
		tcGen environment
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_wall2/yellow_arrow
{
	qer_editorimage textures/base_wall2/yellow_arrow.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/yellow_arrow.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}

textures/base_wall2/yellow_circle
{
	qer_editorimage textures/base_wall2/yellow_circle.png
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	{
		map textures/base_wall2/yellow_circle.png
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identity
	}
}
