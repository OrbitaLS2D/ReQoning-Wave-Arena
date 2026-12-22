// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: gothic_floor2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/gothic_floor2/largerblock3bwet
{
	qer_editorimage textures/gothic_floor2/largerblock3bwet.tga
	{
		map textures/gothic_floor2/largerblock3bwet.tga
		rgbGen identity
	}
	{
		map textures/effects/tinfx2c.tga
		tcGen environment
		tcMod scale 4 4
		blendFunc Add
		rgbGen identity
	}
	{
		map textures/gothic_floor2/largerblock3bwet.tga
		blendFunc Blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}
