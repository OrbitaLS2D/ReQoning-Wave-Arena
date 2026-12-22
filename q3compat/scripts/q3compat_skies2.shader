// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: skies2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/skies2/hell1
{
	qer_editorimage textures/skies2/hell1.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightimage textures/skies/stars.jpg
	q3map_sun 1 1 1 55 -58 58
	q3map_surfacelight 400
	skyParms textures/skies2/env/hell1 - -
}

textures/skies2/hell2
{
	qer_editorimage textures/skies2/hell2.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightimage textures/skies/stars.jpg
	q3map_sun .75 .37 .19 90 315 40
	q3map_surfacelight 80
	skyParms textures/skies2/env/hell2 - -
}

textures/skies2/hell3
{
	qer_editorimage textures/skies2/hell3.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightimage textures/skies/stars.jpg
	q3map_sun .75 .37 .19 90 315 40
	q3map_surfacelight 80
	skyParms textures/skies2/env/hell3 - -
}

textures/skies2/mpterra2
{
	qer_editorimage textures/skies/toxicbluesky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_sun 1 1 1 200 180 85
	q3map_surfacelight 90
	skyParms - 1024 -
	{
		map textures/skies/bluedimclouds.jpg
		tcMod scale 3 2
		tcMod scroll 0.0355 0.0355
		depthWrite
	}
	{
		map textures/skies/topclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.0125 0.0125
	}
}

textures/skies2/xhell1_nolight
{
	qer_editorimage textures/skies2/hell1.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_lightimage textures/skies/stars.jpg
	q3map_sun 1 1 1 55 -58 58
	skyParms textures/skies2/env/hell1 - -
}
