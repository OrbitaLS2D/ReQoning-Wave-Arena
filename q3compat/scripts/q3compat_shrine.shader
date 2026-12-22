// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: shrine
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/shrine/ceil1_6
{
	qer_editorimage textures/shrine/ceil1_6.jpg
	q3map_surfacelight 5000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/ceil1_6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/core1_1
{
	qer_editorimage textures/shrine/core1_1.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/core1_1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/reflt3_10
{
	qer_editorimage textures/shrine/reflt3_10.jpg
	q3map_surfacelight 6000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/reflt3_10.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/reflt3_5
{
	qer_editorimage textures/shrine/reflt3_5.jpg
	q3map_surfacelight 3000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/reflt3_5.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/reflt3_9
{
	qer_editorimage textures/shrine/reflt3_9.jpg
	q3map_surfacelight 6000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/reflt3_9.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/rlight1_2
{
	qer_editorimage textures/shrine/rlight1_2.jpg
	q3map_surfacelight 150
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/shrine/rlight1_2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/shrine/stained15d
{
	qer_editorimage textures/shrine/stained15d.blend.tga
	surfaceparm trans
	{
		map textures/shrine/stained15d.blend.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
	}
}
