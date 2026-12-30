// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_door
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_door/shinymetaldoor_outside3a
{
	qer_editorimage textures/base_door/shinymetaldoor_outside3a.tga
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_door/shinymetaldoor_outside3a.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_door/shinymetaldoor_outside3a2
{
	qer_editorimage textures/base_door/shinymetaldoor_outside3a2.png
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_door/shinymetaldoor_outside3a2.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
	{
		map textures/base_door/shinymetaldoor_outside3glow.png
		blendFunc add
		rgbGen wave sin .9 .1 0 5
	}
}

textures/base_door/shinymetaldoor_outside3b
{
	qer_editorimage textures/base_door/shinymetaldoor_outside3b.tga
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_door/shinymetaldoor_outside3b.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

// RWA: restore id shader definitions that were missing. Quake III sign stages omitted so the logo is not recreated.
textures/base_door/shinymetaldoor
{
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcmod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_door/shinymetaldoor.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbgen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_door/shinymetaldoor_outside
{
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcmod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_door/shinymetaldoor_outside.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbgen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
