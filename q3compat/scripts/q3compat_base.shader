// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base/bluegoal
{
	qer_editorimage textures/base/bluegoal.jpg
	{
		map textures/base/bluegoal.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.05
	}
}

textures/base/bluemet1
{
	qer_editorimage textures/base/bluemet1.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/bluemet1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base/border11light
{
	qer_editorimage textures/base/border11light.jpg
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/border11light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base/border11light.blend.jpg
		rgbGen wave sin 0.5 0.5 0 .2
		blendFunc GL_ONE GL_ONE
	}
}

textures/base/ceil1_3
{
	qer_editorimage textures/base/ceil1_3.jpg
	light 1
	q3map_surfacelight 5000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/ceil1_3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base/ceil1_4
{
	qer_editorimage textures/base/ceil1_4.jpg
	light 1
	q3map_surfacelight 5000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/ceil1_4.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base/ceil1_8
{
	qer_editorimage textures/base/ceil1_8.jpg
	light 1
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/ceil1_8.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base/comp_panel
{
	qer_editorimage textures/base/comp_panel.tga
	surfaceparm trans
	light 1
	q3map_surfacelight 500
	{
		map textures/base/comp_panel.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
	{
		map textures/base/comp_panel.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/base/electricwall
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
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/organics/wire02a_f.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/base/electric.blend.jpg
		tcMod scroll 1 1 10 20
		rgbGen wave sin 1 2 0 1
		blendFunc GL_ONE GL_ONE
	}
}

textures/base/q1met_redpad
{
	qer_editorimage textures/base/q1met_redpad.jpg
	q3map_surfacelight 1500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base/q1met_redpad.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base/q1met_redpad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/base/redgoal
{
	qer_editorimage textures/base/redgoal.jpg
	{
		map textures/base/redgoal.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.05
	}
}
