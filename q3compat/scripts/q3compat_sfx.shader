// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: sfx
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/sfx/0
{
	qer_editorimage textures/sfx/0.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/0.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/1
{
	qer_editorimage textures/sfx/1.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/1.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/2
{
	qer_editorimage textures/sfx/2.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/2.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/3
{
	qer_editorimage textures/sfx/3.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/3.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/4
{
	qer_editorimage textures/sfx/4.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/4.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/5
{
	qer_editorimage textures/sfx/5.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/5.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/6
{
	qer_editorimage textures/sfx/6.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/6.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/7
{
	qer_editorimage textures/sfx/7.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/7.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/8
{
	qer_editorimage textures/sfx/8.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/8.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/9
{
	qer_editorimage textures/sfx/9.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/9.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/beam_dusty
{
	qer_editorimage textures/sfx/beam_3.jpg
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	qer_trans .3
	cull none
	surfaceparm nomipmaps
	{
		map textures/sfx/beam_3.jpg
		tcMod turb 0 0.015 0.5 0.07
		tcMod Scroll .15 0
		blendFunc add
	}
}

textures/sfx/beam_water
{
	qer_editorimage textures/sfx/beam_cyan4.jpg
	q3map_surfacelight 20
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	qer_trans .3
	cull none
	surfaceparm nomipmaps
	{
		map textures/sfx/beam_cyan4.jpg
		tcMod turb 0 0.025 0.5 0.03
		tcMod Scroll .15 0
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/sfx/beam_cyan5.jpg
		tcMod turb 0 0.025 0.5 0.03
		tcMod Scroll .15 .15
		blendFunc add
	}
}

textures/sfx/beam_water2
{
	qer_editorimage textures/sfx/beam_cyan5.jpg
	q3map_surfacelight 10
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	qer_trans .3
	cull none
	surfaceparm nomipmaps
	{
		map textures/sfx/beam_cyan5.jpg
		tcMod turb 0 0.045 0.5 0.03
		tcMod Scroll .15 .015
		blendFunc add
	}
}

textures/sfx/beam_waterlight1
{
	qer_editorimage textures/sfx/beam_waterlight.jpg
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	q3map_surfacelight 50
	cull none
	surfaceparm nomipmaps
	{
		map textures/sfx/beam_waterlight.jpg
		tcMod scale 0.35 0.35
		tcMod turb 0 0.015 0.5 0.07
		tcMod Scroll .15 0
		blendFunc add
	}
	{
		map textures/sfx/beam_cyan5.jpg
		tcMod scale 0.5 0.5
		tcMod turb 0 0.025 0.5 0.03
		tcMod Scroll .15 .15
		blendFunc add
	}
}

textures/sfx/blocks11b_himom
{
	qer_editorimage textures/gothic_block/blocks11b.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		rgbGen identity
		map textures/gothic_block/blocks11b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/sfx/himom.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
	}
}

textures/sfx/blocks11b_jumppad
{
	qer_editorimage textures/gothic_block/blocks11b.jpg
	surfaceparm nodamage
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks11b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/jumppad.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
		tcMod stretch sin 0.80 0.20 0 1
	}
}

textures/sfx/blocks11bjumppad
{
	qer_editorimage textures/sfx/blocks11bjumppad.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/blocks11bjumppad.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/blocks17final_pent
{
	qer_editorimage textures/sfx/blocks17final_pent.jpg
	{
		map textures/sfx/blocks17final_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/blocks17g_jumpad
{
	qer_editorimage textures/sfx/blocks17g_jumpad.tga
	surfaceparm nodamage
	q3map_surfacelight 400
	{
		map textures/sfx/blocks17g_jumpad.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/blocks18ccomputer
{
	qer_editorimage textures/sfx/blocks18ccomputer.jpg
	surfaceparm nodamage
	q3map_surfacelight 200
	{
		map textures/sfx/blocks18ccomputer.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		animMap 2 textures/sfx/compscreen/letters1.jpg textures/sfx/compscreen/letters2.jpg textures/sfx/compscreen/letters3.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters4.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters5.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 2
	}
}

textures/sfx/blocks18ccomputer_offset
{
	qer_editorimage textures/sfx/blocks18ccomputer_offset.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/computer8.jpg
	q3map_surfacelight 200
	{
		map textures/sfx/blocks18ccomputer_offset.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/computer8.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .3 0 3
	}
}

textures/sfx/bluegoal
{
	qer_editorimage textures/sfx/powerupshit.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull twosided
	{
		map textures/sfx/powerupshit.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.5
	}
}

textures/sfx/bluestripe
{
	qer_editorimage textures/sfx/bluestripe.jpg
	surfaceparm nolightmap
	{
		map textures/sfx/bluestripe.jpg
		blendFunc GL_ONE GL_ZERO
		rgbGen wave sin 0.75 0.25 0 .7
	}
}

textures/sfx/border11c
{
	qer_editorimage textures/base_trim/border11c.jpg
	q3map_surfacelight 300
	q3map_lightimage textures/base_trim/border11c_pulse1.jpg
	{
		map textures/base_trim/border11c.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/base_trim/border11c_light.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin 1 .1 0 5
	}
	{
		map textures/base_trim/border11c_pulse1b.jpg
		blendFunc gl_one gl_one
		tcMod scale .035 1
		tcMod scroll -0.65 0
	}
}

textures/sfx/bounce_dirt
{
	qer_editorimage textures/sfx/bounce_dirt.tga
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bounce_dirt.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc add
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc add
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bounce_largeblock3
{
	qer_editorimage textures/sfx/bounce_largeblock3.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bounce_largeblock3.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bounce_metalbridge04
{
	qer_editorimage textures/sfx/bounce_metalbridge04.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bounce_metalbridge04.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bounce_xq1metalbig
{
	qer_editorimage textures/sfx/bounce_xq1metalbig.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bounce_xq1metalbig.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bouncepad01_metalbridge06b
{
	qer_editorimage textures/sfx/bouncepad01_metalbridge06b.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bouncepad01_metalbridge06b.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bouncepad01_xarch
{
	qer_editorimage textures/sfx/bouncepad01_xarch.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bouncepad01_xarch.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bouncepad01b_metalbridge06c
{
	qer_editorimage textures/sfx/bouncepad01b_metalbridge06c.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bouncepad01b_metalbridge06c.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bouncepad01bgoopy7_98d
{
	qer_editorimage textures/sfx/bouncepad01bgoopy7_98d.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/bouncepad01bgoopy7_98d.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/bullseye
{
	qer_editorimage textures/sfx/bullseye.jpg
	cull disable
	surfaceparm nomarks
	surfaceparm nolightmap
	deformVertexes autosprite
	{
		clampMap textures/sfx/bullseye.jpg
		tcMod stretch sin .8 0.2 0 .2
		tcMod rotate 200
		blendFunc add
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		tcMod stretch sin .8 0.2 0 .3
		tcMod rotate 70
		alphaFunc GE128
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		tcMod stretch sin .8 0.2 0 .2
		tcMod rotate 50
		alphaFunc GE128
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		tcMod stretch sin .8 0.2 0 .1
		tcMod rotate 30
		alphaFunc GE128
		rgbGen identity
	}
}

textures/sfx/computer_blocks17
{
	qer_editorimage textures/sfx/computer_blocks17.jpg
	surfaceparm nodamage
	q3map_surfacelight 200
	{
		map textures/sfx/computer_blocks17.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		animMap 2 textures/sfx/compscreen/letters1.jpg textures/sfx/compscreen/letters2.jpg textures/sfx/compscreen/letters3.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters4.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters5.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 2
	}
}

textures/sfx/computerblocks11b
{
	qer_editorimage textures/sfx/computerblocks11b.jpg
	surfaceparm nodamage
	q3map_surfacelight 200
	{
		map textures/sfx/computerblocks11b.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		animMap 2 textures/sfx/compscreen/letters1.jpg textures/sfx/compscreen/letters2.jpg textures/sfx/compscreen/letters3.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters4.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters5.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 2
	}
}

textures/sfx/computerblocks15
{
	qer_editorimage textures/sfx/computerblocks15.jpg
	surfaceparm nodamage
	q3map_surfacelight 200
	{
		map textures/sfx/computerblocks15.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		animMap 2 textures/sfx/compscreen/letters1.jpg textures/sfx/compscreen/letters2.jpg textures/sfx/compscreen/letters3.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters4.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters5.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 2
	}
}

textures/sfx/computerpurptileb
{
	qer_editorimage textures/sfx/computerpurptileb.jpg
	surfaceparm nodamage
	q3map_surfacelight 200
	{
		map textures/sfx/computerpurptileb.jpg
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		animMap 2 textures/sfx/compscreen/letters1.jpg textures/sfx/compscreen/letters2.jpg textures/sfx/compscreen/letters3.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters4.jpg textures/sfx/compscreen/letters5.jpg textures/sfx/compscreen/letters5.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 2
	}
}

textures/sfx/console01
{
	qer_editorimage textures/sfx/console01.jpg
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	qer_trans .5
	q3map_surfacelight 150
	q3map_lightimage textures/sfx/console01.jpg
	cull none
	{
		clampMap textures/sfx/console01.jpg
		tcMod rotate 20
		blendFunc GL_ONE GL_ONE
	}
	{
		clampMap textures/sfx/console02.jpg
		tcMod rotate -200
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/console03
{
	qer_editorimage textures/sfx/console03.jpg
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	q3map_surfacelight 150
	q3map_lightimage textures/sfx/console03.jpg
	cull none
	{
		clampMap textures/sfx/console01.jpg
		tcMod rotate 20
		blendFunc GL_ONE GL_ONE
	}
	{
		clampMap textures/sfx/console02.jpg
		tcMod rotate -400
		blendFunc GL_ONE GL_ONE
	}
	{
		clampMap textures/sfx/console03.jpg
		tcMod rotate 40
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx/dclogo
{
	qer_editorimage textures/gothic_floor/largerblock3b.jpg
	nomipmaps
	{
		map textures/base_floor/clangdark.jpg
		rgbGen identity
		tcMod scale 4 4
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		clampMap textures/effects/dreamcast-logo2.jpg
		blendFunc gl_one gl_one
		tcMod rotate -75
		rgbGen wave sin .75 .25 0 .5
	}
}

textures/sfx/demonltblackfinal
{
	qer_editorimage textures/sfx/demonltblackfinal.jpg
	q3map_lightimage textures/sfx/demonltblackfinal_glow2.jpg
	q3map_surfacelight 100
	surfaceparm nomarks
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/demonltblackfinal.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/demonltblackfinal_glow2.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .9 .1 0 5
	}
}

textures/sfx/diamondredpad
{
	qer_editorimage textures/base_floor/diamond2c.jpg
	q3map_surfacelight 1500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_floor/diamond2c.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/redpad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 1
		tcMod stretch sin 0.80 0.20 0 1
	}
}

textures/sfx/donna
{
	qer_editorimage textures/sfx/donna.jpg
	deformVertexes autoSprite
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/sfx/donna.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 2 0 7
	}
	{
		map textures/sfx/donna.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 1 2 0 8
	}
}

textures/sfx/dust_puppy2
{
	qer_editorimage textures/sfx/dust_puppy2.tga
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/sfx/dust_puppy2.tga
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/fan
{
	qer_editorimage textures/sfx/fan.tga
	surfaceparm trans
	surfaceparm nomarks
	cull none
	nopicmip
	{
		clampMap textures/sfx/fan.tga
		tcMod rotate 256
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/fan2
{
	qer_editorimage textures/sfx/fan2.tga
	surfaceparm trans
	surfaceparm nomarks
	cull disable
	nopicmip
	{
		clampMap textures/sfx/fan2.tga
		tcMod rotate 256
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaFunc GT0
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/fan3
{
	qer_editorimage textures/sfx/fan3.tga
	cull disable
	surfaceparm alphashadow
	sort 6
	{
		map textures/sfx/fan3.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/sfx/fan3blade
{
	qer_editorimage textures/sfx/fan3blade.tga
	cull disable
	surfaceparm trans
	{
		clampMap textures/sfx/fan3blade.tga
		alphaFunc GE128
		tcMod rotate 90
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/fan3bladeb
{
	qer_editorimage textures/sfx/fan3bladeb.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	sort 5
	{
		clampMap textures/sfx/fan3bladeb.tga
		blendFunc blend
		tcMod rotate 999
		rgbGen identity
	}
}

textures/sfx/fan_grate2
{
	qer_editorimage textures/sfx/fan_grate2.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm metalsteps
	cull none
	nopicmip
	{
		map textures/sfx/fan_grate2.tga
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/firetest2
{
	qer_editorimage textures/sfx/firetest2.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	tessSize 64
	{
		map textures/sfx/firetestb.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/sfx/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/sfx/firetest2.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/sfx/firetestnolight
{
	qer_editorimage textures/sfx/firetestb.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	tessSize 64
	{
		map textures/sfx/firetestb.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/sfx/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/sfx/firetest2.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/sfx/firewall
{
	qer_editorimage textures/sfx/firetestb.jpg
	surfaceparm nonsolid
	surfaceparm nolightmap
	q3map_surfacelight 6000
	tessSize 64
	{
		map textures/sfx/firetestb.jpg
		blendFunc GL_ONE GL_ZERO
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/sfx/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/sfx/firetest2.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/sfx/fishy
{
	qer_editorimage textures/sfx/fishy.tga
	tessSize 32
	deformVertexes wave 10 sin 0 3 0 .5
	cull disable
	surfaceparm nolightmap
	surfaceparm nomarks
	{
		clampMap textures/sfx/fishy.tga
		alphaFunc GE128
		tcMod stretch sin .8 0.10 0 .07
		depthWrite
	}
}

textures/sfx/flame1_hell
{
	qer_editorimage textures/sfx/flame1.tga
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm trans
	cull none
	q3map_surfacelight 600
	{
		animMap 10 textures/sfx/flame1.tga textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga textures/sfx/flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/flameball.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx/flametest
{
	qer_editorimage textures/sfx/flametest.jpg
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	q3map_surfacelight 150
	cull none
	{
		map textures/sfx/flametest.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
}

textures/sfx/fog_mkcdm4
{
	qer_editorimage textures/sfx/fog_grey.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	fogParms ( .5 0 0 ) 96
}

textures/sfx/fog_mptimctf1
{
	qer_editorimage textures/sfx/fog_mptimctf1.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	fogParms ( .729 .729 .780 ) 300
}

textures/sfx/gimmickdiamondarrow
{
	qer_editorimage textures/sfx/goopq1metal7_98darrow.jpg
	q3map_lightimage textures/sfx/pitted_rust3arrow.blend.jpg
	q3map_surfacelight 500
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_floor/diamond2c.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/pitted_rust3arrow.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod scroll 0 1
	}
}

textures/sfx/glass
{
	qer_editorimage textures/base_wall/oldwindow.tga
	surfaceparm trans
	cull none
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		blendFunc gl_one gl_one
	}
	{
		map textures/base_wall/oldwindow.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
	}
}

textures/sfx/goopq1metal7_98d_pent_256
{
	qer_editorimage textures/gothic_floor/goopq1metal7_98d.jpg
	{
		map textures/gothic_floor/goopq1metal7_98d.jpg
	}
	{
		map textures/sfx/pentfloor_256.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
	}
}

textures/sfx/goopq1metal7_98darrow
{
	qer_editorimage textures/sfx/goopq1metal7_98darrow.jpg
	q3map_lightimage textures/sfx/pitted_rust3arrow.blend.jpg
	q3map_surfacelight 2000
	q3map_surfacelight 500
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/gothic_floor/goopq1metal7_98dlarge.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/pitted_rust3arrow.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod scroll 0 1
	}
}

textures/sfx/goopq1metal7_98dhuge_pent
{
	qer_editorimage textures/sfx/goopq1metal7_98dhuge_pent.jpg
	{
		map textures/sfx/goopq1metal7_98dhuge_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red3.glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/goopq1metal7_98dnodamage
{
	qer_editorimage textures/gothic_floor/goopq1metal7_98d.jpg
	surfaceparm nodamage
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/goopq1metal7_98dnodamage.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/sfx/goopq1metal7_98dstripe
{
	qer_editorimage textures/gothic_floor/goopq1metal7_98d.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/goopq1metal7_98d.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/orangestripes.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
	}
}

textures/sfx/gothgrate1
{
	qer_editorimage textures/sfx/gothgrate1.tga
	surfaceparm metalsteps
	cull none
	{
		map textures/sfx/gothgrate1.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
		alphaFunc GE128
		depthWrite
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
		depthFunc equal
	}
}

textures/sfx/grid
{
	qer_editorimage textures/sfx/grid.tga
	surfaceparm trans
	{
		map textures/sfx/grid.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
}

textures/sfx/healthfloor
{
	qer_editorimage textures/sfx/healthfloor.tga
	{
		map textures/sfx/proto_zzztblu2.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		clampMap textures/sfx/healthfloor.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx/jacobs_x
{
	qer_editorimage textures/sfx/jacobs_x.jpg
	deformVertexes wave 100 sin 0 1 0 5
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/sfx/jacobs_x.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 2 0 7
	}
}

textures/sfx/largerblock3_pent
{
	qer_editorimage textures/gothic_floor/largerblock3_pent.jpg
	{
		map textures/gothic_floor/largerblock3_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/largerblock3b3_pent
{
	qer_editorimage textures/sfx/largerblock3b3_pent.jpg
	{
		map textures/sfx/largerblock3b3_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/largerblock3b3x128_pent
{
	qer_editorimage textures/sfx/largerblock3b3x128_pent.jpg
	q3map_lightimage textures/sfx/pentagramfloor_blue3glowtest.jpg
	q3map_surfacelight 100
	surfaceparm nomarks
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/largerblock3b3x128_pent.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/pentagramfloor_blue3glowtest.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .9 .1 0 5
	}
}

textures/sfx/largerblock3b3x128_pentred
{
	qer_editorimage textures/sfx/largerblock3b3x128_pent.jpg
	q3map_lightimage textures/gothic_floor/pent_glow.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/largerblock3b3x128_pent.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/gothic_floor/pent_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 0.5
	}
}

textures/sfx/lightmap
{
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nodrop
	surfaceparm fog
	fogParms ( .7 .1 .1 ) 64
	{
		map $lightmap
		blendFunc GL_dst_color GL_one
		tcMod scale 1 .01
		tcMod scroll 1 -2
	}
}

textures/sfx/metalbridge06c_big_pentagram
{
	qer_editorimage textures/gothic_floor/metalbridge06c_big_pentagram.jpg
	{
		map textures/gothic_floor/metalbridge06c_big_pentagram.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/metalfloor_glass
{
	qer_editorimage textures/sfx/metalfloor_wall_15glass.tga
	qer_trans 0.4
	surfaceparm trans
	cull disable
	{
		map textures/sfx/metalfloor_wall_15glass.tga
		rgbGen identity
		rgbGen vertex
		blendFunc GL_ONE_MINUS_DST_COLOR GL_ZERO
	}
	{
		map textures/sfx/metalfloor_wall_15glass.tga
		alphaFunc GT0
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ONE
	}
}

textures/sfx/metalfloor_wall_14b_glow
{
	qer_editorimage textures/sfx/metalfloor_wall_14b.tga
	q3map_lightimage textures/sfx/metalfloor_wall_14bglow.jpg
	q3map_surfacelight 100
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/metalfloor_wall_14b.tga
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/metalfloor_wall_14bglow.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 1 0.1
	}
}

textures/sfx/metalfloor_wall_15b_glow
{
	qer_editorimage textures/sfx/metalfloor_wall_15b.jpg
	q3map_lightimage textures/sfx/metalfloor_wall_15bglow.jpg
	q3map_surfacelight 100
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/metalfloor_wall_15b.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/metalfloor_wall_15bglow.jpg
		rgbGen wave sin .1 .05 1 1
		blendFunc gl_one gl_one
	}
}

textures/sfx/metalfloor_wall_5_glow
{
	qer_editorimage textures/sfx/metalfloor_wall_5_glow.jpg
	q3map_lightimage textures/sfx/metalfloor_wall_5bglowblu.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/metalfloor_wall_5.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/metalfloor_wall_5_glow.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .1 .4 1 0.3
	}
}

textures/sfx/metaltech12darkfinal_blueglow
{
	qer_editorimage textures/sfx/metaltech01blueglow.jpg
	q3map_lightimage textures/sfx/metaltech01blueglow.jpg
	q3map_surfacelight 100
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/metaltech12darkfinal.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/metaltech01blueglow.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .1 .1 1 0.1
	}
}

textures/sfx/metaltech12darkfinal_bounce
{
	qer_editorimage textures/sfx/metaltech12darkfinal_bounce.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/metaltech12darkfinal_bounce.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/metaltech12final_bounce
{
	qer_editorimage textures/sfx/metaltech12final_bounce.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/metaltech12final_bounce.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/metaltechfloor01final_bounce
{
	qer_editorimage textures/sfx/metaltechfloor01final_bounce.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/metaltechfloor01final_bounce.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/metaltechfloor01final_bounce.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/metaltechfloor02final_bounce
{
	qer_editorimage textures/sfx/metaltechfloor02final_bounce.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/metaltechfloor02final_bounce.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/metaltechfloor02final_bounce.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/metaltechfloor02final_pent
{
	qer_editorimage textures/sfx/metaltechfloor02final_pent.jpg
	{
		map textures/sfx/metaltechfloor02final_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/mkc_fog_dm1
{
	qer_editorimage textures/sfx/fog_timdm1.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull back
	fogParms 0 0 0 400 1
}

textures/sfx/mkc_fog_dm1a
{
	qer_editorimage textures/sfx/fog_timdm1.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull back
	fogParms 0 0 0 400 0
}

textures/sfx/mkc_fog_dm4
{
	qer_editorimage textures/sfx/fog_timdm1.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	cull back
	fogParms 64 0 0 256 1
}

textures/sfx/omm
{
	qer_editorimage textures/sfx/omm.tga
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm nomarks
	cull none
	{
		map textures/sfx/omm.tga
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
}

textures/sfx/pentagramfloor
{
	qer_editorimage textures/sfx/pentagramfloor.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/xhugefloor2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod rotate -60
	}
}

textures/sfx/pentagramfloor_q1metal7_99
{
	qer_editorimage textures/sfx/pentagramfloor.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metalhuge.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod rotate -60
	}
}

textures/sfx/pentagramfloor_red
{
	qer_editorimage textures/sfx/pentagramfloor_red.tga
	polygonOffset
	{
		map textures/sfx/pentagramfloor_red.tga
		alphaFunc GT0
		depthWrite
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/pentagramfloor_red3test
{
	qer_editorimage textures/sfx/pentagramfloor_red3test.jpg
	{
		map textures/sfx/pentagramfloor_red3test.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red3glowtest.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/pentagramfloor_rotating
{
	qer_editorimage textures/sfx/pentagramfloor.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/xhugefloor2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/pentagramfloor.red.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod rotate -60
	}
}

textures/sfx/pentagramfloor_rotating2
{
	qer_editorimage textures/sfx/pentagramfloor.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metalhuge.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod rotate -60
	}
}

textures/sfx/pentfloor_diamond2c
{
	qer_editorimage textures/sfx/pentfloor_diamond2c.jpg
	{
		map textures/sfx/pentfloor_diamond2c.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/pitted_rust3arrowbase
{
	qer_editorimage textures/sfx/pitted_rust3arrow.jpg
	q3map_lightimage textures/sfx/pitted_rust3arrow.blend.jpg
	q3map_surfacelight 2000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/pitted_rust3arrow.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/pitted_rust3arrow.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/sfx/pitted_rust3arrowblocks
{
	qer_editorimage textures/sfx/pitted_rust3arrow.jpg
	q3map_lightimage textures/sfx/pitted_rust3arrow.blend.jpg
	q3map_surfacelight 2000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/pitted_rust3arrow.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 1
	}
}

textures/sfx/pittedrust3stripes
{
	qer_editorimage textures/gothic_trim/pitted_rust3.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_trim/pitted_rust3.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/orangestripes.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
	}
}

textures/sfx/pj_a1_fog1
{
	qer_editorimage textures/sfx/fog_pjteam1.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	surfaceparm nodrop
	q3map_surfacelight 30
	fogParms ( .5 .5 .5 ) 512
}

textures/sfx/portal2_sfx
{
	qer_editorimage textures/sfx/portal_sfx3.tga
	portal
	surfaceparm nolightmap
	deformVertexes wave 100 sin 0 2 0 .5
	{
		map textures/sfx/portal_sfx3.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		depthWrite
	}
	{
		map textures/sfx/portal_sfx1.jpg
		blendFunc gl_dst_color gl_zero
		tcMod rotate 360
	}
	{
		map textures/sfx/portal_sfx.jpg
		blendFunc gl_one gl_one
		rgbGen wave inversesawtooth 0 .5 .2 .5
	}
	{
		map textures/sfx/portalfog.tga
		blendFunc gl_src_alpha gl_one_minus_src_alpha
		rgbGen identityLighting
		tcMod turb sin 0 .5 0 1
		tcMod rotate .1 .1
		tcMod scroll .01 .03
	}
}

textures/sfx/powerupshit
{
	qer_editorimage textures/sfx/powerupshit.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/sfx/powerupshit.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.5
	}
}

textures/sfx/pureblack
{
	qer_editorimage textures/skies/blacksky.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	{
		map textures/skies/blacksky.jpg
	}
}

textures/sfx/q1met_redpad
{
	qer_editorimage textures/sfx/q1met_redpad.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/q1met_redpad.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/q1met_redpad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/sfx/q1metal7_98d_pent_256
{
	qer_editorimage textures/sfx/q1metal7_98d_pent_256.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/q1metal7_98d_pent_256.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/sfx/pentagramfloor_256x256.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .5
	}
}

textures/sfx/q1metal7_98dstripe
{
	qer_editorimage textures/gothic_floor/q1metal7_98d.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metal7_98d.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/orangestripes.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
	}
}

textures/sfx/q1teleporter
{
	qer_editorimage textures/sfx/q1teleporter.jpg
	q3map_surfacelight 500
	surfaceparm noimpact
	surfaceparm nomarks
	surfaceparm nolightmap
	tessSize 128
	cull disable
	deformVertexes wave 100 sin 3 2 .1 0.1
	{
		map textures/sfx/q1teleporter.jpg
		tcMod turb 0 .3 0 .2
	}
}

textures/sfx/redgoal
{
	qer_editorimage textures/sfx/redgoal.jpg
	surfaceparm nolightmap
	surfaceparm trans
	cull twosided
	{
		map textures/sfx/redgoal.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.5
	}
}

textures/sfx/redpadblocks17
{
	qer_editorimage textures/sfx/redpad.jpg
	q3map_lightimage textures/sfx/redpad.blend.jpg
	q3map_surfacelight 2000
	surfaceparm nodamage
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		clampMap textures/sfx/redpad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 1
		tcMod stretch sin 0.80 0.20 0 1
	}
}

textures/sfx/redstripe
{
	qer_editorimage textures/sfx/redstripe.jpg
	surfaceparm nolightmap
	{
		map textures/sfx/redstripe.jpg
		blendFunc GL_ONE GL_ZERO
		rgbGen wave sin 0.75 0.25 0 .7
	}
}

textures/sfx/small_smoke1_1
{
	qer_editorimage textures/sfx/small_smoke1_1.jpg
	deformVertexes autoSprite
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		animMap 10 textures/sfx/small_smoke1_1.jpg textures/sfx/small_smoke1_2.jpg textures/sfx/small_smoke1_3.jpg textures/sfx/small_smoke1_4.jpg textures/sfx/small_smoke1_5.jpg textures/sfx/small_smoke1_6.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/small_smoke1_2.jpg textures/sfx/small_smoke1_3.jpg textures/sfx/small_smoke1_4.jpg textures/sfx/small_smoke1_5.jpg textures/sfx/small_smoke1_6.jpg textures/sfx/small_smoke1_1.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
}

textures/sfx/smallerblock3b3dim_pent
{
	qer_editorimage textures/sfx/smallerblock3b3dim_pent.jpg
	{
		map textures/sfx/smallerblock3b3dim_pent.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/pentagramfloor_red_glow.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 .5 0 .5
		depthFunc equal
	}
}

textures/sfx/spawn_floor
{
	qer_editorimage textures/sfx/spawn_floor.tga
	{
		map textures/sfx/firegorre2.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/sfx/spawn_floor.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx/spawn_floord2c
{
	qer_editorimage textures/sfx/spawn_floord2c.tga
	{
		map textures/sfx/proto_zzztblu.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 5.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/sfx/spawn_floord2c.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx/spawn_floord2c_red
{
	qer_editorimage textures/sfx/spawn_floord2c.tga
	{
		map textures/sfx/proto_zzzt.jpg
		tcMod scroll 0 1
		tcMod turb 0 .25 0 5.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		clampMap textures/gothic_block/blocks18cgeomtrn2.tga
		blendFunc blend
		tcMod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/sfx/spawn_floord2c.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx/spawnpad
{
	qer_editorimage textures/gothic_block/blocks17.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_block/blocks17.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/spawnpad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
	}
}

textures/sfx/steam_01
{
	qer_editorimage textures/sfx/steam_01.jpg
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull disable
	{
		map textures/sfx/steam_01.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale 1 .4
		tcMod scroll 0 .3
	}
	{
		map textures/sfx/steam_01.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale -1 .2
		tcMod scroll 0 .3
	}
}

textures/sfx/surface6jumppad
{
	qer_editorimage textures/base_stone/surface6.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_stone/surface6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/sfx/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/sfx/swirl_b1
{
	qer_editorimage textures/sfx/swirl_b1.jpg
	deformVertexes wave 100 sin 1 2 .1 1
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull none
	{
		clampMap textures/sfx/swirl_b1.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate -188
	}
	{
		clampMap textures/sfx/swirl_b2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate 333
	}
}

textures/sfx/swirl_r1
{
	qer_editorimage textures/sfx/swirl_r1.jpg
	deformVertexes wave 100 sin 1 2 .1 1
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	cull none
	{
		clampMap textures/sfx/swirl_r1.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate -188
	}
	{
		clampMap textures/sfx/swirl_r2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate 333
	}
}

textures/sfx/teslacoil2
{
	qer_editorimage textures/sfx/tesla1.jpg
	cull none
	deformVertexes wave 100 triangle 0 5 1 1
	{
		map textures/sfx/lightningcoil.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 0 0 0
		tcMod scroll 5 5
	}
}

textures/sfx/teslacoil3blue
{
	qer_editorimage textures/sfx/teslacoil.jpg
	cull none
	q3map_lightimage textures/sfx/tesla1blue.jpg
	q3map_surfacelight 100
	surfaceparm nolightmap
	{
		map textures/sfx/cabletest2.tga
		blendFunc blend
	}
	{
		map textures/sfx/electricslimeblue.jpg
		blendFunc add
		rgbGen wave square .25 .25 0 2.5
		tcMod scale 1 1
		tcMod scroll 1 1
	}
	{
		map textures/sfx/tesla1blue.jpg
		blendFunc add
		rgbGen wave square 0 1 0 3
		tcMod scale 1 1
		tcMod scroll -2 1
	}
}

textures/sfx/teslacoiltrans
{
	qer_editorimage textures/sfx/tesla1.jpg
	surfaceparm trans
	surfaceparm nonsolid
	cull none
	deformVertexes wave 100 triangle 0 5 1 1
	{
		map textures/sfx/lightningcoil.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 0 0 0
		tcMod scroll 5 5
	}
}

textures/sfx/testconstantfog
{
	qer_editorimage textures/sfx/hellfog.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	surfaceparm nodrop
	q3map_surfacelight 100
	fogParms ( 0 1 0 ) 300
}

textures/sfx/x_conduit
{
	qer_editorimage textures/sfx/x_conduit.jpg
	q3map_lightimage textures/sfx/x_conduit.jpg
	surfaceparm nomarks
	q3map_surfacelight 100
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/x_conduit.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		animMap 10 textures/sfx/x_conduit2.jpg textures/sfx/x_conduit3.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		map textures/sfx/x_conduit2.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale -1 1
		rgbGen wave sin .5 0.5 0 7
	}
	{
		map textures/sfx/x_conduit3.jpg
		blendFunc GL_ONE GL_ONE
		tcMod scale -1 1
		rgbGen wave triangle .2 1 0 9
	}
}

textures/sfx/xbluefogx128
{
	qer_editorimage textures/sfx/xdensegreyfog.tga
	q3map_surfacelight 300
	q3map_lightsubdivide 128
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	qer_nocarve
	fogParms ( 0.3 0.3 0.9 ) 128
}

textures/sfx/xclang_floor2_bouncy
{
	qer_editorimage textures/sfx/xclang_floor2_bouncy.jpg
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.jpg
	q3map_surfacelight 400
	{
		map textures/sfx/xclang_floor2_bouncy.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/bouncepad01b_layer1.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .5 .5 0 1.5
	}
	{
		clampMap textures/sfx/jumppadsmall.jpg
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx/xfinalfoginvert
{
	qer_editorimage textures/sfx/xdensegreyfog.tga
	qer_nocarve
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	qer_nocarve
	fogParms ( 0 0 0 ) 256
}

textures/sfx/xfiretest1
{
	qer_editorimage textures/sfx/firetestb.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	tessSize 64
	{
		map textures/sfx/firetestb.jpg
		blendFunc gl_one gl_zero
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/sfx/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/sfx/firetest2.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/sfx/xfiretest2
{
	qer_editorimage textures/sfx/firetestb.jpg
	surfaceparm noimpact
	surfaceparm nolightmap
	q3map_surfacelight 1000
	tessSize 64
	{
		map textures/sfx/firetest2.jpg
		blendFunc gl_one gl_zero
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
	}
	{
		map textures/sfx/firetest.jpg
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		tcMod turb .2 .1 .1 1
		tcMod scale .1 .1
		tcMod scroll 0 1.0
	}
	{
		map textures/sfx/firetestb.jpg
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 .5 .5
		tcMod scroll 1 5.0
	}
}

textures/sfx/xflame1
{
	qer_editorimage textures/sfx/flame1.tga
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	q3map_surfacelight 7500
	{
		animMap 10 textures/sfx/flame1.tga textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga textures/sfx/flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/flameball.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx/xflame1side
{
	qer_editorimage textures/sfx/flame1.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		animMap 10 textures/sfx/flame1.tga textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga textures/sfx/flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/flameball.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx/xflamebright
{
	qer_editorimage textures/sfx/flame1.tga
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	q3map_surfacelight 3000
	{
		animMap 10 textures/sfx/flame1.tga textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga textures/sfx/flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/flameball.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx/xfog_1024
{
	qer_editorimage textures/sfx/fog_grey.tga
	qer_nocarve
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	fogParms ( .729 .729 .780 ) 4000
}

textures/sfx/xgoopjumpypad
{
	qer_editorimage textures/sfx/xgoopq1metal.jpg
	q3map_surfacelight 100
	q3map_lightimage textures/sfx/surface6jumppad.blend.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/xgoopq1metal.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
		tcMod stretch sin 0.80 0.20 0 1
	}
}

textures/sfx/xgoopy_pentagram
{
	qer_editorimage textures/sfx/xgoopq1metal.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/xgoopq1metal.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate -60
	}
}

textures/sfx/xian_dm3padwall_light
{
	qer_editorimage textures/sfx/xian_dm3padwall.jpg
	q3map_surfacelight 100
	q3map_lightsubdivide 64
	q3map_lightimage textures/sfx/xian_dm3padwallglow.jpg
	{
		map textures/sfx/xian_dm3padwall.jpg
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx/xian_dm3padwallglow.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin 0 1 0 .5
		tcMod scale 1 .05
		tcMod scroll 0 1
	}
}

textures/sfx/xlargeblockfloor3_pent
{
	qer_editorimage textures/sfx/xlargeblockfloor3_pent.jpg
	q3map_lightimage textures/sfx/pentagramfloor_blue3glowtest.jpg
	q3map_surfacelight 100
	surfaceparm nomarks
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/xlargeblockfloor3_pent.jpg
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/pentagramfloor_blue3glowtest.jpg
		blendFunc gl_one gl_one
		rgbGen wave sin .9 .1 0 5
	}
}

textures/sfx/xq1metalbig_jumppad
{
	qer_editorimage textures/gothic_floor/q1metal7_98d_256x256.jpg
	surfaceparm nodamage
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/gothic_floor/q1metal7_98d_256x256.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/sfx/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
		tcMod stretch sin 0.80 0.20 0 1
	}
}

textures/sfx/yellowstripe
{
	qer_editorimage textures/sfx/yellowstripe.jpg
	surfaceparm nolightmap
	{
		map textures/sfx/yellowstripe.jpg
		blendFunc GL_ONE GL_ZERO
		rgbGen wave sin 0.75 0.25 0 .7
	}
}

textures/sfx/zap_ball
{
	qer_editorimage textures/sfx/zap_ball.jpg
	deformVertexes autoSprite
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		clampMap textures/sfx/zap_ball.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 2 0 7
		tcMod rotate 103
	}
	{
		clampMap textures/sfx/zap_ball2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 1 2 0 8
		tcMod rotate -180
	}
}

textures/sfx/zap_scroll1000
{
	qer_editorimage textures/sfx/zap_scroll.jpg
	q3map_surfacelight 1000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		map textures/sfx/zap_scroll.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .8 2 0 7
		tcMod scroll 0 1
	}
	{
		map textures/sfx/zap_scroll.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 1.4 0 5
		tcMod scale -1 1
		tcMod scroll 0 1
	}
	{
		map textures/sfx/zap_scroll2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 1.4 0 6.3
		tcMod scale -1 1
		tcMod scroll 2 1
	}
	{
		map textures/sfx/zap_scroll2.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle 1 1.4 0 7.7
		tcMod scroll -1.3 1
	}
}
