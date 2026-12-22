// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: hell
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/hell/bluepad
{
	qer_editorimage textures/hell/bluepad.jpg
	q3map_surfacelight 2000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/bluepad.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/bluepad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/hell/darkness
{
	qer_editorimage textures/hell/darkness.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull back
	fogParms 0 0 0 400 256
}

textures/hell/hellbutt01
{
	qer_editorimage textures/hell/hellbutt01.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/hellbutt01.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/hellbutt01.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 0.2
	}
}

textures/hell/hellredclouds
{
	qer_editorimage env/redclouds.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 280
	{
		map env/redclouds.jpg
		tcMod scroll 0.02 0
		tcMod scale 2 2
	}
	{
		map textures/dont_use/lightningsky8_kc.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 10 10
		tcMod scroll .2 .2
	}
	{
		map env/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 3 3
		tcMod scroll 0.02 0.01
	}
}

textures/hell/hellsky2goo
{
	qer_editorimage env/redcloudsa.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 300
	skyParms env/hell2 512 -
	{
		map env/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0
		tcMod scale 2 2
	}
	{
		map env/redclouds.jpg
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scroll 0.05 0.05
		tcMod scale 1 1
	}
}

textures/hell/ironcrosslt1
{
	qer_editorimage textures/hell/ironcrosslt1.jpg
	q3map_surfacelight 7000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/ironcrosslt1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/hell/ironcrosslt1_5000
{
	qer_editorimage textures/hell/ironcrosslt1.jpg
	q3map_lightimage textures/hell/ironcrosslt1.blend.jpg
	q3map_surfacelight 5000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/ironcrosslt1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/ironcrosslt1.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/hell/killblock_b
{
	qer_editorimage textures/hell/killblock_b.jpg
	q3map_surfacelight 50
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/killblock_b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/killblock_b.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/hell/killblock_c
{
	qer_editorimage textures/hell/killblock_c.jpg
	q3map_surfacelight 50
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/killblock_c.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/killblock_c.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 0 0.2
	}
}

textures/hell/lava2z
{
	qer_editorimage textures/hell/lava2z.jpg
	surfaceparm nonsolid
	surfaceparm lava
	surfaceparm nolightmap
	q3map_surfacelight 150
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/lava2z.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/hell/lavasolid
{
	qer_editorimage textures/hell/lava2d.jpg
	q3map_globaltexture
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 450
	tessSize 64
	deformVertexes wave 100 sin 2 2 0 0.1
	{
		map textures/hell/lava2d.jpg
		tcGen environment
		tcMod turb 0 0.25 0 0.05
	}
	{
		map textures/hell/lava2d.jpg
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.05
	}
}

textures/hell/light1blue
{
	qer_editorimage textures/hell/light1blue.jpg
	q3map_surfacelight 3250
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/light1blue.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/light1blue.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 0 .2
	}
}

textures/hell/light1dark
{
	qer_editorimage textures/hell/light1dark.jpg
	q3map_surfacelight 6000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/light1dark.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/light1dark.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/hell/light1red
{
	qer_editorimage textures/hell/light1red.jpg
	q3map_surfacelight 5000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/light1red.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/hell/light1red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.1 0 .2
	}
}

textures/hell/metal2_2
{
	qer_editorimage textures/hell/metal2_2.tga
	cull twosided
	surfaceparm trans
	{
		map textures/hell/metal2_2.tga
		rgbGen identity
		alphaFunc GE128
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		depthWrite
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/hell/newhell
{
	qer_editorimage env/redcloudsa.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm sky
	q3map_surfacelight 200
	skyParms env/hell2 512 -
	{
		map env/redcloudsa.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 0.05 0
		tcMod scale 2 2
	}
	{
		map env/redclouds.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0.05 0.06
		tcMod scale 1 1
	}
}

textures/hell/skin7_teeth2
{
	qer_editorimage textures/hell/skin7_teeth2.jpg
	deformVertexes wave 100 sin 2 3 0 0.4
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/hell/skin7_teeth2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/hell/xfiretest1
{
	qer_editorimage textures/hell/firetestb.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	tessSize 64
	{
		map textures/hell/firetestb.jpg
		blendFunc gl_one gl_zero
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/hell/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/hell/firetest2.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/hell/xfiretest2
{
	qer_editorimage textures/hell/firetestb.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	tessSize 64
	{
		map textures/hell/firetest2.jpg
		blendFunc gl_one gl_zero
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/hell/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/hell/firetestb.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}
