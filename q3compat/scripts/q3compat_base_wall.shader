// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: base_wall
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/base_wall/atech1_alpha
{
	qer_editorimage textures/base_wall/atech1_alpha.png
	{
		map textures/sfx/hologirl.tga
		tcMod scale 2 .4
		tcMod scroll 6 .6
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/atech1_alpha.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_wall/atechengine_ax
{
	qer_editorimage textures/base_wall/atechengine_ax.png
	q3map_lightimage textures/base_wall/atechengine_ax2.tga
	q3map_surfacelight 300
	{
		map textures/sfx/proto_zzztpink.png
		tcMod rotate 60
		tcMod turb 0 .5 0 9.6
		tcMod scale 2 2
		tcMod scroll 9 5
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/atechengine_ax.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_wall/basewall01_ow
{
	qer_editorimage textures/base_wall/basewall01_ow.png
	q3map_lightimage textures/base_wall/basewall01_owfx.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/basewall01_ow.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/basewall01_owfx.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin .5 0.5 0 .5
	}
}

textures/base_wall/basewall01bit
{
	qer_editorimage textures/base_wall/basewall01bit.png
	q3map_lightimage textures/base_wall/basewall01bitfx.png
	q3map_surfacelight 300
	{
		map textures/base_wall/basewall01bit.png
		rgbGen identity
	}
	{
		map textures/base_wall/basewall01bitfx.png
		blendFunc GL_ONE GL_ONE
		tcMod scroll 3.3 1
		rgbGen wave sin .5 0.5 0 5
	}
	{
		map textures/effects/envmap2.tga
		tcGen environment
		tcMod scale 4 4
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/base_wall/basewall01bit.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_wall/bloodstain
{
	qer_editorimage textures/base_wall/bloodstain.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/bloodstain.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/base_wall/bluecover
{
	qer_editorimage textures/base_wall/bluecover.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_wall/bluecover.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/bluemetal1c
{
	qer_editorimage textures/base_wall/bluemetal1c.tga
	{
		map textures/base_wall/chrome_env2.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetal1c.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

// RWA: match id shader functions.
textures/base_wall/bluemetal1light
{
	//surfaceparm nomarks
	q3map_surfacelight 1000
	q3map_lightimage textures/base_wall/bluemetal1light_bl.tga
	light 1
	// blue light in a metal wall
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetal1light.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetal1light_bl.tga
		rgbGen wave sin 0.5 0.1 1 0.5
		blendfunc GL_ONE GL_ONE
	}
}

textures/base_wall/bluemetalsupport2
{
	qer_editorimage textures/base_wall/bluemetalsupport2.png
	{
		map textures/base_wall/chrome_env2.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/bluemetalsupport2b
{
	qer_editorimage textures/base_wall/bluemetalsupport2b.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall/bluemetalsupport2bglow.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2b.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetalsupport2bglow.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/base_wall/bluemetalsupport2c_1vent
{
	qer_editorimage textures/base_wall/bluemetalsupport2c_1vent.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2c_1vent.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall/bluemetalsupport2clight
{
	qer_editorimage textures/base_wall/bluemetalsupport2clight.png
	surfaceparm nomarks
	q3map_surfacelight 500
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2clight.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetalsupport2clight.glow.png
		blendFunc add
		rgbGen wave sawtooth .6 .1 0 4
	}
}

textures/base_wall/bluemetalsupport2d_1
{
	qer_editorimage textures/base_wall/bluemetalsupport2d_1.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2d_1.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
}

textures/base_wall/bluemetalsupport2eye
{
	qer_editorimage textures/base_wall/bluemetalsupport2eye.png
	surfaceparm nomarks
	q3map_surfacelight 300
	q3map_lightimage textures/base_wall/bluemetalsupport2eyel.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2eye.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetalsupport2eyel.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .5 .5 0 .5
	}
}

textures/base_wall/bluemetalsupport2f
{
	qer_editorimage textures/base_wall/bluemetalsupport2f.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport2f.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/bluemetalsupport_shiny
{
	qer_editorimage textures/base_wall/bluemetalsupport_shiny.tga
	{
		map textures/base_wall/chrome_env2.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/bluemetalsupport_shiny.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/blumtlspt2b
{
	qer_editorimage textures/base_wall/blumtlspt2b.png
	q3map_surfacelight 100
	q3map_lightimage textures/base_wall/blumtlspt2bglow.tga
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/blumtlspt2b.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
	{
		map textures/base_wall/bluemetalsupport2bglow.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/base_wall/blupaintedmetal
{
	qer_editorimage textures/base_wall/blupaintedmetal.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/blupaintedmetal.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/blupaintedmetalcomp
{
	qer_editorimage textures/base_wall/blupaintedmetalcomp.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/blupaintedmetalcomp.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/c_met5_2_trans
{
	qer_editorimage textures/base_wall/c_met5_2.tga
	surfaceparm nonsolid
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/c_met5_2.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/comp3c
{
	qer_editorimage textures/base_wall/comp3c.png
	{
		map textures/base_wall/comp3env.tga
		rgbGen identity
		tcGen environment
	}
	{
		map $lightmap
		tcGen environment
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/base_wall/comp3c.png
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_wall/concrete4
{
	qer_editorimage textures/base_wall/concrete4.tga
	{
		map textures/liquids/protolava2.tga
		tcMod scale .2 .2
		tcMod scroll .04 .03
		tcMod turb 0 .1 0 .01
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/concrete4.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_wall/dooreye
{
	qer_editorimage textures/base_wall/dooreye.png
	surfaceparm nomarks
	q3map_surfacelight 300
	q3map_lightimage textures/base_wall/dooreyelight.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/dooreye.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/dooreyelight.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .5 .5 0 .5
	}
}

textures/base_wall/dooreye2
{
	qer_editorimage textures/base_wall/dooreye2.png
	surfaceparm nomarks
	q3map_surfacelight 300
	q3map_lightimage textures/base_wall/dooreyelight.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/dooreye2.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/dooreyelight.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .5 .5 0 .5
	}
}

textures/base_wall/dooreye3
{
	qer_editorimage textures/base_wall/dooreye3.png
	surfaceparm nomarks
	q3map_surfacelight 300
	q3map_lightimage textures/base_wall/dooreyelight.png
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/dooreye3.png
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/dooreyelight.png
		blendFunc GL_ONE GL_ONE
		rgbGen wave triangle .5 .5 0 .5
	}
}

textures/base_wall/future9light
{
	qer_editorimage textures/base_wall/future9light.tga
	q3map_lightimage textures/base_wall/future9light.color.tga
	q3map_surfacelight 400
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/future9light.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_wall/future9light.blend.tga
		rgbGen wave sin 0.5 0.1 1 0.5
		blendFunc GL_ONE GL_ONE
	}
}

textures/base_wall/girders1i_yellofin
{
	qer_editorimage textures/base_wall/girders1i_yellodark_fin.png
	surfaceparm metalsteps
	surfaceparm trans
	surfaceparm alphashadow
	surfaceparm playerclip
	surfaceparm nonsolid
	surfaceparm nomarks
	cull none
	nopicmip
	{
		map textures/base_wall/girders1i_yellodark_fin.png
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

textures/base_wall/glass_frame
{
	qer_editorimage textures/base_wall/glass_frame.png
	cull none
	surfaceparm alphashadow
	{
		map textures/effects/tinfx2.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		rgbGen identity
	}
	{
		map textures/base_wall/glass_frame.png
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_wall/green_con04
{
	qer_editorimage textures/base_wall/green_con04.tga
	{
		map textures/sfx/specular.tga
		tcGen environment
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/green_con04.tga
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
	}
}

textures/base_wall/green_contrim_noisey
{
	qer_editorimage textures/base_wall/green_contrim.tga
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/green_contrim.tga
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/grill
{
	qer_editorimage textures/base_wall/grill.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/grill.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/grill2
{
	qer_editorimage textures/base_wall/grill2.tga
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/base_wall/grill2.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/effects/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/base_wall/grill2.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_wall/kcgrate1
{
	qer_editorimage textures/base_wall/kcgrate1.tga
	cull disable
	{
		map textures/base_wall/kcgrate1.tga
		tcMod scale 2 2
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

textures/base_wall/medal_impressive
{
	qer_editorimage textures/base_wall/medal_impressive.png
	q3map_surfacelight 100
	{
		animMap .25 textures/base_wall/medal_impressive.png textures/base_wall/medal_gauntlet.png textures/base_wall/medal_excellent.png textures/base_wall/medal_accuracy.png textures/base_wall/medal_victory.png textures/base_wall/medal_frags.png
		rgbGen wave sawtooth 0 1 0 .25
	}
	{
		map textures/base_wall/comp3textd.tga
		blendFunc add
		tcMod scroll 5 .25
		rgbGen wave inversesawtooth 0 1 0 .25
	}
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .5 .5
		blendFunc add
		rgbGen wave triangle .5 .05 0 10
	}
	{
		map textures/base_wall/comp3frame.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_wall/metaltechgeomtrn
{
	qer_editorimage textures/base_wall/metaltechgeomtrn.png
	{
		map textures/sfx/fire_ctfblue.png
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn.png
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn2.png
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_wall/metaltechgeomtrn_red
{
	qer_editorimage textures/base_wall/metaltechgeomtrn.png
	{
		map textures/sfx/fire_ctfred.png
		tcMod scroll 0 1
		tcMod turb 0 .25 0 1.6
		tcMod scale 2 2
		blendFunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn.png
		blendFunc blend
		tcMod rotate 30
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn2.png
		blendFunc blend
		tcMod rotate 20
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map textures/base_wall/metaltechgeomtrn.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc GL_DST_COLOR GL_ONE_MINUS_DST_ALPHA
		rgbGen identity
	}
}

textures/base_wall/patch10_beat4_drip
{
	qer_editorimage textures/base_wall/patch10_beatup4_stain.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/waterdrip.tga
		blendFunc GL_ONE gl_src_alpha
		tcMod scroll 0 -.001
	}
	{
		map textures/base_wall/patch10_beatup4_stain.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
}

textures/base_wall/patch10_beatup4_shiny2
{
	qer_editorimage textures/base_wall/patch10_beatup4_shiny2.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/patch10_beatup4_shiny2.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/base_wall/patch11_shiny
{
	qer_editorimage textures/base_wall/patch11_shiny.tga
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/patch11_shiny.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}

textures/base_wall/pjrock18
{
	qer_editorimage textures/stone/pjrock18.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/stone/pjrock18.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/protobanner
{
	qer_editorimage textures/base_wall/protobanner.png
	cull disable
	surfaceparm alphashadow
	surfaceparm trans
	surfaceparm nomarks
	tessSize 64
	deformVertexes wave 30 sin 0 3 0 .2
	deformVertexes wave 100 sin 0 3 0 .7
	{
		map textures/base_wall/protobanner.png
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
		depthFunc equal
	}
}

textures/base_wall/protobanner_ow
{
	qer_editorimage textures/base_wall/protobanner_ow.png
	cull disable
	surfaceparm alphashadow
	surfaceparm trans
	surfaceparm nomarks
	deformVertexes wave 100 sin 0 1 0 .1
	deformVertexes wave 100 sin 0 1 0 .2
	{
		map textures/base_wall/protobanner_ow.png
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
		depthFunc equal
	}
}

textures/base_wall/protobanner_still
{
	qer_editorimage textures/base_wall/protobanner.png
	cull disable
	surfaceparm alphashadow
	surfaceparm trans
	surfaceparm nomarks
	tessSize 64
	{
		map textures/base_wall/protobanner.png
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc filter
		depthFunc equal
	}
}

textures/base_wall/q3tourneyscreen
{
	qer_editorimage textures/base_wall/q3tourney1.png
	q3map_surfacelight 100
	{
		animMap .25 textures/base_wall/q3tourney1.png textures/base_wall/q3tourney2.png textures/base_wall/q3tourney3.png textures/base_wall/q3tourney4.png textures/base_wall/q3tourney5.png
		rgbGen wave sawtooth 0 1 0 .25
	}
	{
		map textures/base_wall/comp3textd.tga
		blendFunc add
		rgbGen wave inversesawtooth 0 1 0 .25
		tcMod scroll 5 .25
	}
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .5 .5
		blendFunc add
		rgbGen wave triangle .5 .05 0 10
	}
	{
		map textures/base_wall/comp3frame.png
		blendFunc blend
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/shinybluemetal1b
{
	qer_editorimage textures/base_wall/shinybluemetal1b.tga
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_wall/shinybluemetal1b.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/shinygrate1_4
{
	qer_editorimage textures/base_wall/shinygrate1_4.png
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/base_wall/shinygrate1_4.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/base_wall/shinygrate1_4_glow
{
	qer_editorimage textures/base_wall/shinygrate1_4_glow.png
	q3map_lightimage textures/base_wall/shinygrate1_4_glow_light2.png
	q3map_surfacelight 100
	q3map_lightsubdivide 32
	{
		map textures/sfx/electricslime.tga
		rgbGen wave sin .5 .5 0 1
		tcMod scale .25 .25
		tcMod scroll -10 -1
	}
	{
		map textures/base_wall/shinygrate1_4_glow.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/base_wall/shinygrate1_4_glow_light2.png
		blendFunc gl_one gl_one
		rgbGen wave triangle .2 .01 0 10
	}
}

textures/base_wall/shinymetal2
{
	qer_editorimage textures/base_wall/shinymetal2.tga
	{
		map $lightmap
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_ONE GL_SRC_COLOR
	}
	{
		map textures/base_wall/shinymetal2.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/base_wall/steed1gd
{
	qer_editorimage textures/base_wall/steed1gd.png
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/steed1gd.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/steedmetal2
{
	qer_editorimage textures/base_wall/steedmetal2.tga
	{
		map textures/base_wall/chrome_env.tga
		rgbGen identity
		tcGen environment
		tcMod scale .25 .25
	}
	{
		map textures/base_wall/steedmetal2.tga
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/base_wall/symbol_bluelt1
{
	qer_editorimage textures/base_wall/symbol_bluelt1.png
	q3map_lightimage textures/base_wall/symbol_bluelt1_mask.png
	q3map_surfacelight 100
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/base_wall/symbol_bluelt1.png
		blendFunc filter
		rgbGen identity
	}
	{
		map textures/base_wall/symbol_bluelt1_mask.png
		blendFunc add
		rgbGen wave sawtooth .2 .05 0 7
	}
}

textures/base_wall/train1
{
	qer_editorimage textures/base_wall/train1.png
	{
		map textures/base_wall/chrome_env.tga
		tcGen environment
		tcMod scale .25 .1
		rgbGen identity
	}
	{
		map textures/base_wall/train1.png
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

// RWA: restore missing id shader definition.
textures/base_wall/steed1gf
{
	{
		map $lightmap
		rgbgen identity
	}
	{
		map textures/base_wall/steed1gf.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
}
