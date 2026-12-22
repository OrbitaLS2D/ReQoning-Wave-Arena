// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: outdoors
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/outdoors/groundtest_1
{
	qer_editorimage textures/organics/grass3.jpg
	tessSize 512
	deformVertexes wave 256 sin 5 10 0 .0000001
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/organics/grass3.jpg
		blendFunc filter
		rgbGen identity
	}
}
