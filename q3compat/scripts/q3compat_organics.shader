// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: organics
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/organics/dirt_trans
{
	qer_editorimage textures/organics/dirt.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/organics/dirt.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/organics/wire02_f2
{
	qer_editorimage textures/organics/wire02_f2.tga
	light 1
	q3map_surfacelight 400
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/organics/wire02_f2.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/organics/wire02a_f
{
	qer_editorimage textures/organics/wire02a_f.tga
	light 1
	q3map_surfacelight 200
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/organics/wire02a_f.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}
