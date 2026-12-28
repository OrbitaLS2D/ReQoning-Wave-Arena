// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: liquids
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/liquids/bloodwater
{
	qer_editorimage textures/liquids/bloodwater.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 200
	tessSize 64
	cull disable
	deformVertexes wave 100 sin 1 1 .5 .5
	{
		map textures/liquids/bloodwater1.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scroll 0 .01
	}
	{
		map textures/liquids/bloodwater2.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod scale .1 .1
		tcMod turb .1 .1 1 .01
		tcMod scroll 0 .01
	}
	{
		map textures/liquids/bloodwater.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod scale .25 .25
		tcMod scroll 0 .007
	}
}

textures/liquids/bloodwater_pj
{
	qer_editorimage textures/liquids/bloodwater.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 500
	tessSize 128
	cull disable
	deformVertexes wave 128 sin 1 1 .5 .5
	{
		map textures/liquids/bloodwater1.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scroll 0 .01
	}
	{
		map textures/liquids/bloodwater2.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod scale .1 .1
		tcMod turb .1 .1 1 .01
		tcMod scroll 0 .01
	}
	{
		map textures/liquids/bloodwater.tga
		blendFunc GL_DST_COLOR GL_SRC_COLOR
		tcMod scale .25 .25
		tcMod scroll 0 .007
	}
}

textures/liquids/calm_pool
{
	qer_editorimage textures/liquids/pool2.tga
	qer_trans .5
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool2.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/pool3.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
}

textures/liquids/calm_pool2
{
	qer_editorimage textures/liquids/pool3.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool2.tga
		blendFunc GL_one GL_src_color
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/pool3.tga
		blendFunc GL_DST_COLOR GL_one
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map $lightmap
		blendFunc GL_dst_color GL_one
		tcMod turb 0 .001 0 1
	}
	{
		map textures/liquids/pj_e3_reflection.tga
		blendFunc gl_dst_color gl_one
		tcGen environment
	}
}

textures/liquids/calm_pool_bgtess
{
	qer_editorimage textures/liquids/pool2.tga
	qer_trans .5
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 256
	deformVertexes wave 256 sin 1 1 1 .1
	{
		map textures/liquids/pool2.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/pool3.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
}

textures/liquids/calm_pool_nolight
{
	qer_editorimage textures/liquids/pool3d_4b.tga
	q3map_globaltexture
	qer_trans .75
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool3d_5c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
	{
		map textures/liquids/pool3d_4b2.tga
		blendFunc add
		tcMod scale .125 .125
		rgbGen identity
	}
}

textures/liquids/calm_poollight2
{
	qer_editorimage textures/liquids/pool3d_4b.tga
	q3map_globaltexture
	qer_trans .75
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 50
	cull disable
	tessSize 512
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool3d_5c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
	{
		map textures/liquids/pool3d_4b2.tga
		blendFunc add
		tcMod scale .125 .125
		rgbGen identity
	}
}

textures/liquids/clear_ripple1_q3dm1
{
	qer_editorimage textures/liquids/pool3d_3.tga
	qer_trans .5
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
	deformVertexes wave 64 sin .5 .5 0 .5
	{
		map textures/liquids/pool3d_5.tga
		blendFunc GL_dst_color GL_one
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6.tga
		blendFunc GL_dst_color GL_one
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3.tga
		blendFunc GL_dst_color GL_one
		rgbGen identity
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
	{
		map $lightmap
		blendFunc GL_dst_color GL_zero
		rgbGen identity
	}
}

textures/liquids/flatripplewater_1500
{
	qer_editorimage textures/liquids/pool2.tga
	q3map_globaltexture
	q3map_lightsubdivide 32
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nolightmap
	q3map_surfacelight 500
	cull disable
	deformVertexes wave 100 sin 3 2 .1 0.1
	{
		map textures/liquids/pool2.tga
		tcMod turb 0 .2 0 .1
	}
}

textures/liquids/jello
{
	qer_editorimage textures/liquids/jello.tga
	q3map_globaltexture
	q3map_lightimage textures/liquids/proto_pool3.tga
	q3map_globaltexture
	q3map_surfacelight 240
	surfaceparm slime
	{
		map textures/liquids/jello.tga
		tcMod scale .5 .6
		tcMod turb .1 .25 0 -.1
	}
	{
		map textures/liquids/jello2.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod turb .1 .25 0 .07
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/sfx/bolts2.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod scroll 5 5
		tcMod rotate 296
	}
}

textures/liquids/lavacrust
{
	qer_editorimage textures/liquids/lavacrust.tga
	q3map_globaltexture
	surfaceparm trans
	q3map_surfacelight 50
	q3map_lightimage textures/liquids/lava.tga
	{
		map textures/liquids/lava.tga
		tcMod turb 0 0.1 0 0.02
		rgbGen wave triangle .9 .1 0 1
		tcMod scroll -.02 -.02
	}
	{
		map textures/liquids/lavacrust.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		tcMod turb 0 .5 0 .005
		rgbGen identity
	}
	{
		map $lightmap
		blendFunc gl_dst_color gl_zero
		rgbGen identity
	}
}

textures/liquids/mercury
{
	qer_editorimage textures/liquids/mercury.tga
	tessSize 128
	deformVertexes wave 100 sin 5 5 0 0.4
	{
		rgbGen identity
		map $lightmap
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/liquids/mercury.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map textures/base_trim/tinfx.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
	{
		map textures/liquids/mercury.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/liquids/pool
{
	qer_editorimage textures/liquids/pool.tga
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_globaltexture
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool2.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/pool.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scale .2 .2
		tcMod stretch sin 1 .1 0 .05
		rgbGen wave sin .5 .5 0 .05
		tcMod scroll -.001 .001
	}
	{
		map textures/liquids/pool3.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/liquids/pool4.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod scale .3 .3
		tcMod turb .1 .01 0 .01
		tcMod stretch sin 1 .3 0 .015
		rgbGen wave sin .5 .5 0 .07
		tcMod scroll .001 -.001
	}
}

textures/liquids/proto_gruel
{
	qer_editorimage textures/liquids/proto_gruel.tga
	q3map_globaltexture
	qer_trans 80
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm nomarks
	surfaceparm water
	cull disable
	{
		map textures/liquids/proto_gruel.tga
		tcMod scale 1 1
		tcMod scroll .02 .02
	}
	{
		map textures/liquids/proto_gruel.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .5 .6
		tcMod scroll .06 .04
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/liquids/proto_pool3
{
	qer_editorimage textures/liquids/proto_pool3.tga
	q3map_globaltexture
	qer_trans .80
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	q3map_surfacelight 50
	cull disable
	{
		map textures/liquids/proto_pool3.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale 1 1
		tcMod scroll .02 .02
	}
	{
		map textures/liquids/proto_poolpass2.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .5 .6
		tcMod scroll .06 .04
	}
	{
		map textures/liquids/proto_poolpass.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod scroll .05 .05
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/liquids/proto_slime
{
	qer_editorimage textures/liquids/proto_slime.tga
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
	{
		map textures/liquids/proto_slime.tga
		alphaFunc GE128
		depthWrite
		tcMod scale 1 1
		tcMod scroll .02 .02
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/liquids/proto_spec
{
	qer_editorimage textures/liquids/proto_spec.tga
	cull disable
	{
		map $lightmap
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scale .25 .25
		rgbGen identity
	}
	{
		map textures/liquids/proto_spec.tga
		tcMod scroll .01 .02
		blendFunc GL_ONE_MINUS_SRC_ALPHA GL_SRC_ALPHA
		rgbGen identity
	}
	{
		map textures/liquids/proto_gruel2.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod scroll .01 .02
	}
	{
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/liquids/ps_bloodwater1
{
	qer_editorimage textures/liquids/ps_bloodwater1.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 50
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/ps_bloodwater1.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/ps_bloodwater1.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
}

textures/liquids/ripplewater2
{
	qer_editorimage textures/liquids/ripplewater2.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	surfaceparm fog
	fogParms ( .5 .12 1 ) 200
	tessSize 64
	deformVertexes wave 100 triangle 2 2 1 0.1
	{
		map textures/liquids/ripplewater3.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .05 .05
		tcGen environment
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/ripplewater2.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/liquids/ripplewater.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .07 .1 .01
		tcMod scale .5 .5
		tcMod stretch sin 1 .1 0 .01
		tcMod scroll 0 .025
	}
}

textures/liquids/ripplewater2a
{
	qer_editorimage textures/liquids/ripplewater2.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 128
	deformVertexes wave 100 triangle 2 2 1 0.1
	{
		map textures/liquids/ripplewater3.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .05 .05
		tcGen environment
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/ripplewater2.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/liquids/ripplewater.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .07 .1 .01
		tcMod scale .5 .5
		tcMod stretch sin 1 .1 0 .01
		tcMod scroll 0 .025
	}
}

textures/liquids/watertest
{
	qer_editorimage textures/liquids/pool3d_3b.tga
	qer_trans .5
	q3map_globaltexture
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	cull disable
	tessSize 32
	deformVertexes normal .1 .5
	{
		map textures/liquids/pool3d_3f.tga
		blendFunc add
		tcGen environment
		rgbGen wave sin .25 0 0 0
		tcMod scale 2 1
		tcMod scroll .05 .05
	}
}

textures/liquids/x_calm_pool_nolight
{
	qer_editorimage textures/liquids/pool3d_4b.tga
	q3map_globaltexture
	qer_trans .75
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	cull disable
	tessSize 256
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool3d_5c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 1.5 0 1.5 1 1 2
		tcMod scroll -.05 .001
	}
	{
		map textures/liquids/pool3d_6c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .5 .5
		tcMod transform 0 1.5 1 1.5 2 1
		tcMod scroll .025 -.001
	}
	{
		map textures/liquids/pool3d_3c2.tga
		blendFunc GL_dst_color GL_zero
		rgbGen identity
		tcMod scale .25 .5
		tcMod scroll .001 .025
	}
	{
		map textures/liquids/pool3d_4b2.tga
		blendFunc add
		tcMod scale .125 .125
		rgbGen identity
	}
}

textures/liquids/xctf_painwater
{
	qer_editorimage textures/liquids/pool2.tga
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	q3map_surfacelight 450
	cull disable
	tessSize 64
	deformVertexes wave 100 sin 1 1 1 .1
	{
		map textures/liquids/pool2.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .03 .03
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/pool3.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/sfx/bolts.tga
		blendFunc GL_ONE GL_ONE
		tcMod scale .2 .2
		tcMod scroll .1 .1
		tcMod rotate 290
	}
}

textures/liquids/xripplewater2
{
	qer_editorimage textures/liquids/ripplewater2.tga
	q3map_surfacelight 600
	q3map_globaltexture
	qer_trans .5
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm water
	surfaceparm nolightmap
	tessSize 64
	deformVertexes wave 100 triangle 2 2 1 0.1
	surfaceparm fog
	fogParms ( 0.3 0.3 1.0 ) 512
	{
		map textures/liquids/ripplewater3.tga
		blendFunc GL_ONE GL_SRC_COLOR
		tcMod scale .05 .05
		tcGen environment
		tcMod scroll .001 .001
	}
	{
		map textures/liquids/ripplewater2.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .1 0 .01
		tcMod scale .5 .5
		tcMod scroll -.025 .02
	}
	{
		map textures/liquids/ripplewater.tga
		blendFunc GL_DST_COLOR GL_ONE
		tcMod turb .1 .07 .1 .01
		tcMod scale .5 .5
		tcMod stretch sin 1 .1 0 .01
		tcMod scroll 0 .025
	}
}

// RWA: restore missing id shader definition.
// RWA: match id shader functions.
textures/liquids/protolava
{
	
	q3map_globaltexture
	surfaceparm trans
	//surfaceparm nonsolid
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nolightmap
	q3map_surfacelight 600
	cull disable
	
	tesssize 128
	cull disable
	deformVertexes wave 100 sin 3 2 .1 0.1
	
        {
		map textures/liquids/protolava2.tga
                tcmod scale .2 .2
                tcmod scroll .04 .03
                tcMod turb 0 .1 0 .01
                blendFunc GL_ONE GL_ZERO
                rgbGen identity
	}
	{
		map textures/liquids/protolava.tga
                blendfunc blend
		tcMod turb 0 .2 0 .1
	}

}
