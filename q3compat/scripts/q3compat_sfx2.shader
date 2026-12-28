// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: sfx2
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/sfx2/autorain
{
	qer_editorimage textures/sfx2/autorain.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	qer_trans .5
	deformVertexes move 3 1 0 sin 0 5 0 0.2
	deformVertexes move .6 3.3 0 sin 0 5 0 0.4
	deformVertexes autoSprite2
	cull none
	{
		map textures/sfx2/autorain.tga
		tcMod Scroll .5 -8
		tcMod turb .1 .25 0 -.1
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx2/b_flame1
{
	qer_editorimage textures/sfx/b_flame1.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	{
		animMap 10 textures/sfx/b_flame1.tga textures/sfx/b_flame2.tga textures/sfx/b_flame3.tga textures/sfx/b_flame4.tga textures/sfx/b_flame5.tga textures/sfx/b_flame6.tga textures/sfx/b_flame7.tga textures/sfx/b_flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/b_flame2.tga textures/sfx/b_flame3.tga textures/sfx/b_flame4.tga textures/sfx/b_flame5.tga textures/sfx/b_flame6.tga textures/sfx/b_flame7.tga textures/sfx/b_flame8.tga textures/sfx/b_flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/b_flameball.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx2/b_smack01
{
	qer_editorimage textures/sfx2/b_smack01.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/sfx2/b_smack01.tga
		blendFunc add
		tcMod turb 0 .05 .06 .25
		rgbGen wave sin 0 1 0 .19
	}
	{
		map textures/sfx2/b_smack03.tga
		blendFunc add
		tcMod turb 0 .05 .07 .33
		rgbGen wave sin 0 1 0 7
	}
	{
		map textures/sfx2/b_smack02.tga
		blendFunc add
		tcMod turb 0 .07 .05 .4
		rgbGen wave sin 0 1 0 .5
	}
}

textures/sfx2/beam01
{
	qer_editorimage textures/sfx2/beam01.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	cull none
	nomipmaps
	{
		map textures/sfx2/beam01.tga
		tcMod Scroll .1 0
		blendFunc add
	}
}

textures/sfx2/blue_edge
{
	qer_editorimage textures/sfx2/blue_edge.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/sfx2/blue_edge.tga
		blendFunc add
		tcMod scale .2 .2
		tcMod scroll .2 .2
		rgbGen identity
	}
}

textures/sfx2/blue_jumpad05
{
	qer_editorimage textures/sfx2/jumpad05.tga
	{
		map textures/sfx2/jumpadb.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadb2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad05.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/blue_jumpad2
{
	qer_editorimage textures/sfx2/jumpad01.tga
	{
		map textures/sfx2/jumpadb.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadb2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/blue_jumpad3
{
	qer_editorimage textures/sfx2/jumpad03.tga
	{
		map textures/sfx2/jumpadb.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadb2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad03.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/blue_jumpad6
{
	qer_editorimage textures/sfx2/jumpad_tile01.tga
	q3map_surfacelight 500
	qer_lightimage textures/sfx2/jumpadb2.tga
	{
		map textures/sfx2/jumpadb.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadb2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad_tile01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/demonltblacknolight
{
	qer_editorimage textures/sfx/demonltblackfinal.tga
	q3map_lightimage textures/sfx/demonltblackfinal_glow2.tga
	surfaceparm nomarks
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/sfx/demonltblackfinal.tga
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/sfx/demonltblackfinal_glow2.tga
		blendFunc gl_one gl_one
		rgbGen wave sin .9 .1 0 5
	}
}

textures/sfx2/doubler
{
	qer_editorimage textures/sfx2/doubler.tga
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull twosided
	deformVertexes autoSprite
	{
		map textures/sfx2/doubler.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/sfx2/drizzle
{
	qer_editorimage textures/sfx2/drizzle.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap
	qer_trans .5
	deformVertexes move 3 1 0 sin 0 5 0 0.2
	deformVertexes move .6 3.3 0 sin 0 5 0 0.4
	deformVertexes wave 30 sin 0 10 0 .2
	cull none
	{
		map textures/sfx2/drizzle.tga
		tcMod Scroll .5 -8
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/sfx2/drizzle.tga
		tcMod Scroll .01 -6.3
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx2/flame_nolit_noshad
{
	qer_editorimage textures/sfx/flame1.tga
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm trans
	cull none
	{
		animMap 10 textures/sfx/flame1.tga textures/sfx/flame2.tga textures/sfx/flame3.tga textures/sfx/flame4.tga textures/sfx/flame5.tga textures/sfx/flame6.tga textures/sfx/flame7.tga textures/sfx/flame8.tga
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx2/flameanim_blue_lowlite
{
	qer_editorimage textures/sfx/b_flame7.tga
	q3map_lightimage textures/sfx/b_flame7.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	q3map_surfacelight 1000
	{
		animMap 10 textures/sfx/b_flame1.tga textures/sfx/b_flame2.tga textures/sfx/b_flame3.tga textures/sfx/b_flame4.tga textures/sfx/b_flame5.tga textures/sfx/b_flame6.tga textures/sfx/b_flame7.tga textures/sfx/b_flame8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/b_flame2.tga textures/sfx/b_flame3.tga textures/sfx/b_flame4.tga textures/sfx/b_flame5.tga textures/sfx/b_flame6.tga textures/sfx/b_flame7.tga textures/sfx/b_flame8.tga textures/sfx/b_flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/b_flameball.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx2/flameanim_red_lowlite
{
	qer_editorimage textures/sfx/r_flame3.tga
	q3map_lightimage textures/sfx/r_flame3.tga
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	cull none
	q3map_surfacelight 1000
	{
		animMap 10 textures/sfx/r_flame1.tga textures/sfx/r_flame2.tga textures/sfx/r_flame3.tga textures/sfx/r_flame4.jpg textures/sfx/r_flame5.tga textures/sfx/r_flame6.tga textures/sfx/r_flame7.jpg textures/sfx/r_flame8.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave inverseSawtooth 0 1 0 10
	}
	{
		animMap 10 textures/sfx/r_flame2.tga textures/sfx/r_flame3.tga textures/sfx/r_flame4.jpg textures/sfx/r_flame5.tga textures/sfx/r_flame6.tga textures/sfx/r_flame7.jpg textures/sfx/r_flame8.jpg textures/sfx/r_flame1.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sawtooth 0 1 0 10
	}
	{
		map textures/sfx/r_flameball.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .6 .2 0 .6
	}
}

textures/sfx2/guard
{
	qer_editorimage textures/sfx2/guard.tga
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull twosided
	deformVertexes autoSprite
	{
		map textures/sfx2/guard.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/sfx2/jumpadx
{
	qer_editorimage textures/sfx2/jumpadx.tga
	{
		map textures/sfx2/jumpadn.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadn2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpadx.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/jumportal01
{
	qer_editorimage textures/sfx2/jumportal01.tga
	surfaceparm trans
	cull none
	{
		map textures/sfx2/jumportal01.tga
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

textures/sfx2/jumportal02
{
	qer_editorimage textures/sfx2/jumportal02.tga
	surfaceparm trans
	cull none
	{
		map textures/sfx2/jumportal02.tga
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

textures/sfx2/jumppad_q1metal7_97
{
	qer_editorimage textures/sfx2/bouncepad_q1metal7_97.tga
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.tga
	q3map_surfacelight 1000
	{
		map textures/sfx2/bouncepad_q1metal7_97.tga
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
		clampMap textures/sfx/jumppadsmall.tga
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx2/jumppad_q1metal7_98
{
	qer_editorimage textures/sfx2/bouncepad_q1metal7_98.tga
	surfaceparm nodamage
	q3map_lightimage textures/sfx/jumppadsmall.tga
	q3map_surfacelight 1000
	{
		map textures/sfx2/bouncepad_q1metal7_98.tga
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
		clampMap textures/sfx/jumppadsmall.tga
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx2/kamikaze
{
	qer_editorimage textures/sfx2/kamikaze.tga
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull twosided
	deformVertexes autoSprite
	{
		map textures/sfx2/kamikaze.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/sfx2/mainbanner
{
	qer_editorimage textures/sfx2/mainbanner.tga
	{
		map textures/sfx2/mainbanner.tga
		blendFunc add
		tcMod scroll .02 0
	}
}

textures/sfx2/menuflare
{
	qer_editorimage textures/sfx2/menuflare.tga
	{
		clampMap textures/sfx2/menuflare.tga
		blendFunc add
		tcMod rotate 30
	}
}

textures/sfx2/nebula
{
	qer_editorimage textures/sfx2/nebula.tga
	cull disable
	surfaceparm trans
	surfaceparm pointlight
	surfaceparm nomarks
	{
		map textures/sfx2/nebula.tga
		tcMod scroll .008 .012
		blendFunc add
		rgbGen vertex
	}
	{
		map textures/sfx2/nebula.tga
		tcMod scroll -.01 .012
		tcMod stretch sin .8 0.10 0 .01
		blendFunc add
		rgbGen vertex
	}
}

textures/sfx2/ntrl_jumpad2
{
	qer_editorimage textures/sfx2/jumpad01.tga
	{
		map textures/sfx2/jumpadn.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadn2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/ntrl_jumpad3
{
	qer_editorimage textures/sfx2/jumpad03.tga
	{
		map textures/sfx2/jumpadn.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadn2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad03.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/padwall_ntl
{
	qer_editorimage textures/sfx2/dm3padwall_red.tga
	q3map_lightimage textures/sfx2/dm3padwallglow_ntl.tga
	{
		map textures/sfx2/dm3padwall_red.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx2/dm3padwallglow_ntl.tga
		blendFunc gl_one gl_one
		rgbGen wave sin 0 1 0 .5
		tcMod scale 1 .05
		tcMod scroll 0 1
	}
}

textures/sfx2/padwall_red
{
	qer_editorimage textures/sfx2/dm3padwall_red.tga
	q3map_lightimage textures/sfx2/dm3padwallglow_red.tga
	{
		map textures/sfx2/dm3padwall_red.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx2/dm3padwallglow_red.tga
		blendFunc gl_one gl_one
		rgbGen wave sin 0 1 0 .5
		tcMod scale 1 .05
		tcMod scroll 0 1
	}
}

textures/sfx2/padwall_red_light
{
	qer_editorimage textures/sfx2/dm3padwall_red.tga
	q3map_lightimage textures/sfx2/dm3padwallglow_red.tga
	q3map_surfacelight 100
	q3map_lightsubdivide 64
	{
		map textures/sfx2/dm3padwall_red.tga
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/sfx2/dm3padwallglow_red.tga
		blendFunc gl_one gl_one
		rgbGen wave sin 0 1 0 .5
		tcMod scale 1 .05
		tcMod scroll 0 1
	}
}

textures/sfx2/pagans
{
	qer_editorimage textures/sfx2/pagans.jpg
	{
		clampMap textures/sfx2/pagans.jpg
		blendFunc add
		rgbGen wave sin .25 0 0 0
	}
}

textures/sfx2/r_fight01
{
	qer_editorimage textures/sfx2/r_fight01.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/sfx2/r_fight01.tga
		blendFunc add
		tcMod turb 0 .05 .06 .25
		rgbGen wave sin 0 1 0 .19
	}
	{
		map textures/sfx2/r_fight02.tga
		blendFunc add
		tcMod turb 0 .05 .07 .33
		rgbGen wave sin 0 1 0 7
	}
	{
		map textures/sfx2/r_fight03.tga
		blendFunc add
		tcMod turb 0 .07 .05 .4
		rgbGen wave sin 0 1 0 .5
	}
}

textures/sfx2/red_edge
{
	qer_editorimage textures/sfx2/red_edge.tga
	cull disable
	surfaceparm trans
	surfaceparm nolightmap
	{
		map textures/sfx2/red_edge.tga
		blendFunc add
		tcMod scale .2 .2
		tcMod scroll .2 .2
		rgbGen identity
	}
}

textures/sfx2/red_jumpad05
{
	qer_editorimage textures/sfx2/jumpad05.tga
	{
		map textures/sfx2/jumpadr.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadr2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad05.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/red_jumpad2
{
	qer_editorimage textures/sfx2/jumpad01.tga
	{
		map textures/sfx2/jumpadr.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadr2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/red_jumpad3
{
	qer_editorimage textures/sfx2/jumpad03.tga
	{
		map textures/sfx2/jumpadr.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadr2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad03.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/red_jumpad6
{
	qer_editorimage textures/sfx2/jumpad_tile01.tga
	q3map_surfacelight 500
	qer_lightimage textures/sfx2/jumpadr2.tga
	{
		map textures/sfx2/jumpadr.tga
		blendFunc GL_ONE GL_ZERO
		tcMod rotate 130
		rgbGen identity
	}
	{
		map textures/sfx2/fan01.tga
		blendFunc blend
		tcMod rotate -311
		rgbGen identity
	}
	{
		clampMap textures/sfx2/jumpadr2.tga
		blendFunc Add
		tcMod rotate 130
		tcMod stretch sin 1.2 .8 0 1.4
		rgbGen wave square .5 .5 .25 1.4
	}
	{
		map textures/sfx2/jumpad_tile01.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/scout
{
	qer_editorimage textures/sfx2/scout.tga
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull twosided
	deformVertexes autoSprite
	{
		map textures/sfx2/scout.tga
		blendFunc Add
		rgbGen identity
	}
}

textures/sfx2/screen01
{
	qer_editorimage textures/sfx2/screen01.tga
	cull disable
	surfaceparm nomarks
	{
		map textures/sfx2/screen01.tga
		tcMod scroll 9 .1
		rgbGen identity
	}
	{
		map textures/effects2/tinfx_scr.tga
		blendFunc add
		tcGen environment
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/scrolling_red
{
	qer_editorimage textures/base_light/jaildr1_3.tga
	surfaceparm nomarks
	q3map_lightimage textures/base_light/jaildr1_3.blend.tga
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_light/jaildr1_3.tga
		blendFunc GL_DST_COLOR GL_ZERO
		tcMod scroll 0 -.25
		rgbGen identity
	}
	{
		map textures/base_light/jaildr1_3.blend.tga
		rgbGen wave sin 0.5 0.5 1 1
		tcMod scroll 0 -.25
		blendFunc GL_ONE GL_ONE
	}
}

textures/sfx2/senbouncenolit
{
	qer_editorimage textures/sfx/bouncepad01block18b.tga
	surfaceparm nodamage
	surfaceparm nomarks
	q3map_lightimage textures/sfx/jumppadsmall.tga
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
		clampMap textures/sfx/jumppadsmall.tga
		blendFunc gl_one gl_one
		tcMod stretch sin 1.2 .8 0 1.5
		rgbGen wave square .5 .5 .25 1.5
	}
}

textures/sfx2/swirl_b1
{
	qer_editorimage textures/sfx2/swirl_b1.tga
	deformVertexes wave 100 sin 1 2 .1 1
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull none
	{
		clampMap textures/sfx2/swirl_b1.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate -188
	}
	{
		clampMap textures/sfx2/swirl_b2.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate 333
	}
}

textures/sfx2/swirl_r1
{
	qer_editorimage textures/sfx2/swirl_r1.tga
	deformVertexes wave 100 sin 1 2 .1 1
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull none
	{
		clampMap textures/sfx2/swirl_r1.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate -188
	}
	{
		clampMap textures/sfx2/swirl_r2.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate 333
	}
}

textures/sfx2/tread2
{
	qer_editorimage textures/sfx2/tread2.tga
	{
		map textures/sfx2/tread2.tga
		blendFunc GL_ONE GL_ZERO
		tcMod scroll 0 1
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/sfx2/ven_beam
{
	qer_editorimage textures/sfx2/ven_beam_img.tga
	cull disable
	surfaceparm trans
	{
		map textures/sfx2/ven_beam.tga
		blendFunc add
		rgbGen identity
	}
}
