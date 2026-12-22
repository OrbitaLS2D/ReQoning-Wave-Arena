// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: tim
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/tim/blue_flagbase
{
	qer_editorimage textures/tim/flagbase.tga
	{
		map textures/tim/swirl_blue.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		tcMod stretch sin .7 0.5 0 .2
		rgbGen identity
	}
	{
		map textures/tim/swirl_blue.jpg
		blendFunc Add
		tcMod rotate 80
		tcMod stretch sin .7 0.5 0 .1
		rgbGen identity
	}
	{
		map textures/tim/flagbase.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/tim/red_flagbase
{
	qer_editorimage textures/tim/flagbase.tga
	{
		map textures/tim/swirl_red.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		tcMod stretch sin .7 0.5 0 .2
		rgbGen identity
	}
	{
		map textures/tim/swirl_red.jpg
		blendFunc Add
		tcMod rotate 80
		tcMod stretch sin .7 0.5 0 .1
		rgbGen identity
	}
	{
		map textures/tim/flagbase.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/tim/rmetaltechgeomtrn
{
	qer_editorimage textures/tim/rmetaltechgeomtrn.tga
	{
		map textures/sfx/fire_ctfred.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/tim/rmetaltechgeomtrn.tga
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn2.tga
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/tim/rmetaltechgeomtrn.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/tim/symbol_redlt1
{
	qer_editorimage textures/tim/symbol_redlt1.jpg
	q3map_lightimage textures/tim/symbol_redlt1_mask.jpg
	q3map_surfacelight 100
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/tim/symbol_redlt1.jpg
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/tim/symbol_redlt1_mask.jpg
		blendFunc add
		rgbGen wave sawtooth .2 .05 0 7
	}
}

textures/tim/timborder11c
{
	qer_editorimage textures/base_trim/border11c.jpg
	q3map_surfacelight 300
	q3map_lightimage textures/tim/tim11c_pulse1.jpg
	{
		map textures/base_trim/border11c.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/base_trim/border11c_light.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin 1 .1 0 5
	}
	{
		map textures/tim/tim11c_pulse1.jpg
		blendFunc gl_one gl_one
		tcMod scale .035 1
		tcMod scroll -0.65 0
	}
}
