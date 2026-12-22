// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: common
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/common/energypad
{
	qer_editorimage textures/common/bluegoal.jpg
	surfaceparm nolightmap
	cull twosided
	{
		map textures/common/bluegoal.jpg
		blendFunc GL_ONE GL_SRC_ALPHA
		tcGen environment
		tcMod turb 0 0.25 0 0.05
	}
}

textures/common/nightsky
{
	qer_editorimage textures/bwhtest/tileclouds.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	skyParms env/blue 512 -
	{
		map textures/bwhtest/tileclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.02 0.02
		tcMod scale 2 2
	}
}

textures/common/nightsky2
{
	qer_editorimage env/purpleclouds.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 30
	skyParms env/night 512 -
	{
		map env/purpleclouds.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.01 0.01
		tcMod scale 2 2
	}
	{
		map env/clouds.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0.05 0.05
		tcMod scale 3 3
	}
}

textures/common/noimpact
{
	qer_editorimage textures/common/noimpact.jpg
	surfaceparm noimpact
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/common/noimpact.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/common/nolightmap
{
	qer_editorimage textures/common/nolightmap.jpg
	surfaceparm nolightmap
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/common/nolightmap.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/common/pwclip
{
	qer_editorimage textures/common/pwclip.jpg
	qer_trans 0.40
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nodraw
}

textures/common/sky1
{
	qer_editorimage textures/common/sky1.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 50
	surfaceparm nolightmap
	skyParms env/unit1 512 -
}

textures/common/sky_100
{
	qer_editorimage textures/common/sky_100.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 100
	skyParms env/unit1 512 -
}

textures/common/sky_1000
{
	qer_editorimage textures/common/sky_1000.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	skyParms env/unit1 512 -
}

textures/common/sky_150
{
	qer_editorimage textures/common/sky_150.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 150
	skyParms env/unit1 512 -
}

textures/common/sky_30
{
	qer_editorimage textures/common/sky_30.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 30
	surfaceparm nolightmap
	skyParms env/unit1 512 -
}

textures/common/sky_300
{
	qer_editorimage textures/common/sky_300.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 300
	surfaceparm nolightmap
	skyParms env/unit1 512 -
}

textures/common/sky_500
{
	qer_editorimage textures/common/sky_500.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 500
	surfaceparm nolightmap
	skyParms env/unit1 512 -
}

textures/common/sky_u2
{
	qer_editorimage textures/common/sky_u2.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 50
	surfaceparm nolightmap
	skyParms env/unit2 512 -
}

textures/common/teleporter
{
	qer_editorimage textures/sfx/powerupshit.jpg
	surfaceparm nolightmap
	surfaceparm noimpact
	q3map_lightimage textures/sfx/powerupshit.jpg
	q3map_surfacelight 800
	{
		map textures/sfx/powerupshit.jpg
		tcGen environment
		tcMod turb 0 0.015 0 0.3
	}
}

textures/common/transwater
{
	qer_editorimage textures/common/water1.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 34
	deformVertexes wave 100 sin 0 2 0 0.1
	{
		map textures/common/water1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
	}
}
