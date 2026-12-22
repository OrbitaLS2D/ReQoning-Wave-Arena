// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: dont_use
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/dont_use/flameshader
{
	qer_editorimage textures/dont_use/flameshader.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull none
	fogParms .3 .1 .1 0 32
	tessSize 16
	deformVertexes wave 100 sin 2.5 5 10 .1
}

textures/dont_use/foggentest_shader
{
	qer_editorimage textures/dont_use/foggentest_shader.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	fogParms .2 .1 .3 0 0
	cull backsided
}

textures/dont_use/foglightshader
{
	qer_editorimage textures/dont_use/fogkc.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull backsided
	{
		map textures/dont_use/fogkc.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll 1 1
		tcMod scale .25 .25
		tcMod turb .1 .1 .1 .1
	}
}

textures/dont_use/metal2_2kc
{
	qer_editorimage textures/dont_use/metal2_2kc.tga
	surfaceparm nolightmap
	cull none
	{
		map textures/dont_use/metal2_2kc.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		depthWrite
	}
}

textures/dont_use/nightsky_kc
{
	qer_editorimage textures/dont_use/strangesky3_kc.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 200
	{
		map textures/dont_use/strangesky3_kc.jpg
		tcMod scroll .03 .03
	}
	{
		map textures/dont_use/strangesky.jpg
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scroll .05 .05
	}
	{
		map textures/dont_use/strangesky2_kc.jpg
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod scroll 0.01 0.01
		tcMod scale .5 .5
	}
}

textures/dont_use/nightsky_kcold
{
	qer_editorimage textures/dont_use/tileclouds3_kc.jpg
	surfaceparm sky
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 200
	{
		map textures/dont_use/tileclouds3_kc.jpg
		tcMod scroll 0.01 0.01
		tcMod scale 2 2
	}
	{
		map textures/dont_use/tileclouds4_kc.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scroll .04 .05
	}
	{
		map textures/dont_use/lightningsky8_kc.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scroll .1 .1
		tcMod scale 4 4
	}
	{
		map textures/dont_use/tileclouds3b_kc.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scroll 0.01 .02
	}
}

textures/dont_use/openwindow
{
	qer_editorimage textures/dont_use/openwindow.tga
	surfaceparm nolightmap
	cull none
	{
		map textures/dont_use/openwindow.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		depthWrite
	}
}

textures/dont_use/rustysupport
{
	qer_editorimage textures/dont_use/rustysupport.tga
	surfaceparm nolightmap
	cull none
	{
		map textures/dont_use/rustysupport.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		depthWrite
	}
}

textures/dont_use/shader2
{
	qer_editorimage textures/dont_use/shader2.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nolightmap
	{
		map textures/dont_use/shader2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod turb .2 .01 0 .1
		tcMod scroll 0 0
	}
}

textures/dont_use/shader3
{
	qer_editorimage textures/dont_use/blood2.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nolightmap
	tessSize 64
	deformVertexes wave 100 sin 2 2 10 .01
	{
		map textures/dont_use/blood2.jpg
		tcMod turb .1 .1 0 0.02
		tcMod scroll .1 .1
	}
}

textures/dont_use/shader4
{
	qer_editorimage textures/dont_use/slimetest7c.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nolightmap
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	q3map_surfacelight 100
	{
		map textures/dont_use/slimetest7c.jpg
		blendFunc GL_ONE_MINUS_DST_COLOR GL_ZERO
		tcMod turb .01 .2 10 0.01
		tcMod scroll .2 .1
	}
	{
		map textures/dont_use/bubbleslimeelectricc.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .5 .5 10 0.01
		tcMod scroll .2 .2
		tcMod scale .1 .1
	}
}

textures/dont_use/shader5
{
	qer_editorimage textures/dont_use/firetestb.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nolightmap
	tessSize 64
	{
		map textures/dont_use/firetestb.jpg
		blendFunc gl_one gl_one
		tcMod scroll 5 15
		tcMod scale .25 .25
		tcMod turb .2 .2 .1 1
	}
	{
		map textures/dont_use/firetest.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scroll 0 10
		tcMod scale .1 .1
		tcMod turb .2 .1 .1 1
		rgbGen wave SIN .5 .5 1 .1
	}
	{
		map textures/dont_use/firetest2.jpg
		blendFunc GL_dst_color gl_one
		tcMod scroll 10 50
		tcMod turb .1 .1 .5 .5
		rgbGen wave SIN .5 .5 1 .1
	}
}

textures/dont_use/shader5old
{
	qer_editorimage textures/dont_use/firetestb.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nolightmap
	tessSize 64
	{
		map textures/dont_use/firetestb.jpg
		blendFunc gl_one gl_one
		tcMod scroll 5 15
		tcMod scale .25 .25
		tcMod turb .2 .2 .1 1
	}
	{
		map textures/dont_use/firetest.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scroll 0 10
		tcMod scale .1 .1
		tcMod turb .2 .1 .1 1
	}
	{
		map textures/dont_use/firetest2.jpg
		blendFunc GL_dst_color gl_one
		tcMod scroll 10 50
		tcMod turb .1 .1 .5 .5
	}
}

textures/dont_use/sign_test_glow
{
	qer_editorimage textures/dont_use/sign_test_glow.jpg
	surfaceparm trans
	surfaceparm nolightmap
	q3map_surfacelight 100
	{
		map textures/dont_use/sign_test.jpg
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/dont_use/sign_test_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 1 .1
	}
}

textures/dont_use/sky_test
{
	qer_editorimage textures/dont_use/sky_test.jpg
	surfaceparm sky
	surfaceparm noimpact
	q3map_surfacelight 100
	surfaceparm nolightmap
	skyParms textures/dont_use/sky_test 512 -
}

textures/dont_use/train1kc_shader
{
	qer_editorimage textures/common/pjrock5b.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/common/pjrock5b.jpg
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		rgbGen identity
		detail
		tcMod scale 9.1 9.2
	}
	{
		map textures/common/pjrock5.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/dont_use/web
{
	qer_editorimage textures/dont_use/web.tga
	surfaceparm nolightmap
	cull twosided
	{
		map textures/dont_use/web.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		depthWrite
	}
}
