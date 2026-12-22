// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_object
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_object/boxq3_1
{
	qer_editorimage textures/base_object/boxq3_1.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/boxq3_1.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/base_object/boxq3_2
{
	qer_editorimage textures/base_object/boxq3_2.tga
	q3map_surfacelight 200
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/boxq3_2.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_object/boxq3_2.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/base_object/boxq3_3
{
	qer_editorimage textures/base_object/boxq3_3.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/boxq3_3.tga
		rgbGen identity
		alphaGen lightingSpecular
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
	}
}

textures/base_object/boxq3_4
{
	qer_editorimage textures/base_object/boxq3_4.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/boxq3_4.tga
		rgbGen identity
		alphaGen lightingSpecular
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
	}
}

textures/base_object/hastesign_1
{
	qer_editorimage textures/base_object/hastesign1.jpg
	q3map_lightimage textures/base_object/hastesign1.blend.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/hastesign1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_object/hastesign1.blend.jpg
		rgbGen wave triangle 0.5 0.5 0.5 0.15
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_object/plasmalogo_1
{
	qer_editorimage textures/base_object/plasmalogo_1.jpg
	q3map_lightimage textures/base_object/plasmalogo.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/plasmalogo_1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_object/plasmalogo.jpg
		rgbGen wave triangle 0.5 0.5 0.5 0.15
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_object/quadsign_1
{
	qer_editorimage textures/base_object/quadsign1.jpg
	q3map_lightimage textures/base_object/quadsign1.blend.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_object/quadsign1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_object/quadsign1.blend.jpg
		rgbGen wave triangle 0.5 0.5 0.5 0.15
		blendFunc GL_ONE GL_ONE
	}
}
