// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: stone
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/stone/pjrock1_trans
{
	qer_editorimage textures/stone/pjrock1.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/stone/pjrock1.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/stone/pjrock7_trans
{
	qer_editorimage textures/stone/pjrock7.jpg
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/stone/pjrock7.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
