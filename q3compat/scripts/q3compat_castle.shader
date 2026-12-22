// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: castle
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/castle/sky_castle1
{
	qer_editorimage env/redcloudsa.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	skyParms env/castle1 512 -
	{
		map env/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0
		tcMod scale 2 2
	}
	{
		map env/redclouds.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0.05 0.05
		tcMod scale 1 1
	}
}
