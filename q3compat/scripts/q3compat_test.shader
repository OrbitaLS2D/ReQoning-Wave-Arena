// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: test
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/test/blocks10pent
{
	qer_editorimage textures/sfx/bouncepad01block18b.tga
	q3map_surfacelight 1000
	surfaceparm nodamage
	qer_lightimage textures/test/jumpadsmall.tga
	{
		map textures/sfx/bouncepad01block18b.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.tga
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/test/jumppadsmall.tga
		blendFunc gl_one gl_one
		tcMod stretch sin .6 .4 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/test/densewaterfog
{
	qer_editorimage textures/test/densewaterfog.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	fogParms 0.7 0.7 0.7 128 64
}

textures/test/electricity3
{
	qer_editorimage textures/test/fub.tga
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 64
	deformVertexes wave 100 triangle 2 2 1 0.1
	{
		map textures/test/fub.tga
		blendFunc GL_ZERO GL_ONE
		alphaFunc GT0
		tcMod scale .1 .01
		tcMod turb 0 .01 .3 .1
		alphaGen wave sin .5 .5 0 .01
		tcMod scroll .1 .1
		depthWrite
	}
	{
		map textures/liquids/pool2.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/test/electricity9.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb 0 .01 .3 10
		tcMod scale .5 .5
		tcMod rotate 1
		depthFunc equal
		tcMod scroll -.01 -.05
	}
	{
		map textures/test/electricity9.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb 0 .01 .3 10
		tcMod scale .5 .5
		tcMod rotate 1
		depthFunc equal
		tcMod scroll -.01 -.05
	}
}

textures/test/fire2
{
	qer_editorimage textures/test/fire2.tga
	{
		map textures/test/fire2.tga
	}
	{
		map textures/test/fire3.tga
		tcMod turb 0 .1 0 .7
		tcMod scroll 0 10
		rgbGen wave sin 1 2 0 1
	}
	{
		map textures/test/fire3.blend.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0 10
	}
}

textures/test/fogtestshader
{
	qer_editorimage textures/test/cloud2.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull disable
	fogParms .2 .225 .25 0 0
	tessSize 64
	{
		map textures/test/cloud2.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcGen environment
		tcMod turb .5 .5 .5 0.03
		tcMod scroll .25 .25
		tcMod scale .5 .5
	}
}

textures/test/lavacrustshader
{
	qer_editorimage textures/test/lavatest.tga
	surfaceparm trans
	surfaceparm lava
	surfaceparm nolightmap
	light 1
	q3map_surfacelight 100
	tessSize 64
	deformVertexes wave 100 sin 1 1 0 .03
	cull disable
	{
		map textures/test/lavatest.tga
		tcMod turb .25 0.1 1 0.02
		tcMod scroll .2 .2
	}
	{
		map textures/test/lavacrust.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .5 .5 5 0.01
		tcMod scroll .1 .1
		tcMod scale .1 .1
		rgbGen wave triangle 1 1 2 1
	}
	{
		map textures/test/lavacrust.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		tcMod turb .2 .01 5 .01
		tcMod scroll -.01 -.01
	}
}

textures/test/lavatest
{
	qer_editorimage textures/test/lavatest.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nolightmap
	light 1
	q3map_surfacelight 100
	tessSize 128
	cull disable
	deformVertexes wave 100 sin 5 5 .5 0.02
	{
		map textures/test/lavatest.tga
		tcMod turb .25 0.2 1 0.02
		tcMod scroll .25 .25
	}
}

textures/test/river
{
	qer_editorimage textures/test/watertest8c.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .05
	{
		map textures/test/watertest8c.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod turb .01 .01 0 0.1
		tcMod scroll -5 0
		tcMod scale .5 .5
	}
	{
		map textures/test/watertest10f.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod turb .01 .01 0 0.1
		rgbGen wave sin .8 .01 1 1
		tcMod scroll -6 0
		tcMod scale .5 .5
	}
	{
		map textures/test/watertest8e.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .01 .01 .1 .1
		tcMod scroll -10 0
	}
}

textures/test/rnd_ledm1
{
	qer_editorimage textures/test/rnd_ledm1.tga
	surfaceparm nolightmap
	surfaceparm trans
	qer_trans 0.5
	{
		map textures/test/rnd_ledm1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/test/rnd_ledm2.tga
		blendFunc GL_ZERO GL_SRC_COLOR
		rgbGen identity
	}
}

// RWA: match id shader functions.
textures/test/slimeshader
{
//	*************************************************
//	* Kevin's temp slime with electricity		*
//	*************************************************

	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm slime
	surfaceparm nolightmap

	tesssize 64
	cull disable
	deformVertexes wave 100 sin .5 .5 1 .05

	q3map_surfacelight 500

	{
	map textures/test/slimetest6.tga
	tcMod turb .25 0.1 1 0.02
	tcMod scroll  .2 .2
	}
	{
	map textures/test/slimecrust5d.tga
	blendfunc GL_DST_COLOR GL_SRC_ALPHA
	tcMod turb .5 .5 1 .02
	tcMod scroll .1 .01
	tcMod scale .1 .1
	}
	{
	map textures/test/electricslime.tga
	tcMod turb 1 1 1 .01
	tcMod scroll 1 5
	tcMod scale .5 .5
	blendfunc GL_ONE GL_ONE
	rgbGen wave sin .5 .5 0 .1
	}
	{
	map textures/test/slimecrust5d.tga
	blendfunc GL_ONE GL_SRC_ALPHA
	tcMod turb .2 .1 5 .01
	tcMod scroll  -.01 -.01
	}
	
//	FOG
	surfaceparm fog
	fogparms .2 1 .25 0 256

//	END
}

textures/test/water_trans
{
	qer_editorimage textures/test/watertest8d.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/test/watertest8d.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/test/watertest12e.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scale .2 .2
		tcMod stretch sin 1 .1 .02 .05
		rgbGen wave sin .8 .2 .02 .05
		tcMod scroll -.001 .001
	}
	{
		map textures/test/watertest12e7.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/test/watertest12e6.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scale .3 .3
		tcMod turb .1 .01 .01 .01
		tcMod stretch sin 1 .3 .015 .015
		rgbGen wave sin .7 .3 .02 .02
		tcMod scroll .001 -.001
	}
}

textures/test/waterfall
{
	qer_editorimage textures/test/watertest8e.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 16
	deformVertexes wave 100 sin 0 2 1 .1
	{
		map textures/test/watertest8e.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		tcMod turb .01 .01 0 0.1
		tcMod scroll 15 0
	}
	{
		map textures/test/watertest10f.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod turb .01 .01 0 0.1
		rgbGen wave sin .8 .01 1 1
		tcMod scroll 20 0
	}
	{
		map textures/test/watertest10c.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		tcMod scroll 17 1
		tcMod scale .5 .5
	}
}

textures/test/watertile
{
	qer_editorimage textures/paulbase/tilefloor2.tga
	cull disable
	{
		map textures/paulbase/tilefloor2.tga
	}
}

textures/test/wispy
{
	qer_editorimage env/alphaclouds.tga
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	deformVertexes wave 100 sin 0 3 0 0.1
	tessSize 64
	{
		map env/alphaclouds.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod scroll 1 0.8
		tcMod scale 0.1 0.1
		tcMod turb 0 0.3 0 0.1
	}
}

// RWA: restore missing id shader definition.
textures/sfx/kenelectric
{
	{
		map textures/sfx/kenelectric.tga
		blendFunc GL_ONE GL_ZERO
		tcmod scale 7 7
		tcMod scroll 5 -5
		tcmod rotate 360
		rgbGen identity
	}
	{
		map textures/effects/tinfx2.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
	}
}
