// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: eerie
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).

textures/eerie/blackness
{
	qer_editorimage gfx/colors/black.jpg
	surfaceparm nolightmap
	surfaceparm noimpact
	{
		map gfx/colors/black.jpg
	}
}

textures/eerie/blocks11b_jumppad
{
	qer_editorimage textures/castle/blocks11b.jpg
	surfaceparm nodamage
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/castle/blocks11b.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/eerie/jumppad.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
	}
}

textures/eerie/blocks11b_jumppad_smaller
{
	qer_editorimage textures/eerie/blocks11b_jumppad_smaller.jpg
	surfaceparm nodamage
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/blocks11b_jumppad_smaller.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/jumppad_smaller.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/eerie/blocks15b_jumppad
{
	qer_editorimage textures/eerie/blocks15b_jumppad.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/blocks15b_jumppad.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/jumppad.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/eerie/bluegoal
{
	qer_editorimage textures/eerie/bluegoal.jpg
	q3map_surfacelight 200
	{
		map textures/eerie/bluegoal.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.05
	}
}

textures/eerie/border11light
{
	qer_editorimage textures/eerie/border11light.jpg
	q3map_surfacelight 1000
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/border11light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/border11light.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/borderlight_500
{
	qer_editorimage textures/eerie/border11light.jpg
	q3map_surfacelight 500
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/border11light.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/border11light.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/cross_1000
{
	qer_editorimage textures/eerie/cross_1000.jpg
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/cross_1000.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/cross_1000.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/cross_2500
{
	qer_editorimage textures/eerie/cross_2500.jpg
	q3map_surfacelight 2500
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/cross_2500.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/cross_2500.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/darkness
{
	qer_editorimage textures/eerie/darkness.jpg
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
	surfaceparm nodrop
	cull back
	fogParms 0 0 0 128 128
}

textures/eerie/firewall
{
	qer_editorimage textures/eerie/firewall.jpg
	surfaceparm nonsolid
	surfaceparm nolightmap
	q3map_surfacelight 6000
	tessSize 64
	{
		map textures/eerie/firewalla.jpg
		blendFunc gl_one gl_zero
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
		tcMod scroll 5 15
	}
	{
		map textures/eerie/firewallb.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scale .1 .1
		tcMod turb .2 .1 .1 1
		tcMod scroll 0 10
	}
	{
		map textures/eerie/firewall.jpg
		blendFunc GL_dst_color gl_one
		tcMod turb .1 .1 .5 .5
		tcMod scroll 10 40
	}
}

textures/eerie/floor3_3dark
{
	qer_editorimage textures/eerie/floor3_3dark.jpg
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/floor3_3dark.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/eerie/gkcspine
{
	qer_editorimage textures/eerie/gkcspine.jpg
	deformVertexes wave 100 sin 2 3 0 0.4
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/gkcspine.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

textures/eerie/iron01_d_flicker
{
	qer_editorimage textures/eerie/iron01_d_flicker.jpg
	tessSize 32
	surfaceparm nolightmap
	{
		map textures/eerie/iron01_d_flicker.jpg
	}
	{
		map textures/eerie/firewalla.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scroll 5 15
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
	}
	{
		map textures/eerie/firewallb.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scale .1 .1 0 10
		tcMod turb .2 .1 .1 1
		tcMod scroll 0 10
	}
}

textures/eerie/iron01_e_flicker
{
	qer_editorimage textures/eerie/iron01_e_flicker.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/iron01_e_flicker.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/firewalla.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
		tcMod scroll -15 -5
	}
	{
		map textures/eerie/firewallb.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scale 0.1 0.1
		tcMod turb .2 .1 .1 1
		tcMod scroll -10 0
	}
}

textures/eerie/iron01_g_flicker
{
	qer_editorimage textures/eerie/iron01_g_flicker.jpg
	tessSize 32
	surfaceparm nolightmap
	{
		map textures/eerie/iron01_g_flicker.jpg
	}
	{
		map textures/eerie/firewalla.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
		tcMod scroll 5 15
	}
	{
		map textures/eerie/firewallb.jpg
		blendFunc GL_dst_color gl_src_alpha
		tcMod scale 0.1 0.1
		tcMod turb .2 .1 .1 1
		tcMod scroll 0 10
	}
}

textures/eerie/jesus
{
	qer_editorimage textures/eerie/jesus.jpg
	{
		rgbGen identity
		map $lightmap
	}
	{
		map textures/eerie/jesus.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/jesus_mask3.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/lavafogshader
{
	qer_editorimage textures/eerie/lavafogshader.tga
	surfaceparm trans
	surfaceparm nonsolid
	surfaceparm fog
	surfaceparm nolightmap
}

textures/eerie/lavahell
{
	qer_editorimage textures/eerie/lavahell.jpg
	qer_nocarve
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nonsolid
	surfaceparm nolightmap
	q3map_surfacelight 500
	tessSize 256
	cull disable
	deformVertexes wave 100 sin 5 5 .5 0.02
	fogParms 0.8519142 0.309723 0.0 128 128
	{
		map textures/eerie/lavahell.jpg
		tcMod turb .25 0.4 0 0.09
	}
}

textures/eerie/lavahell2
{
	qer_editorimage textures/eerie/lavahell.jpg
	qer_nocarve
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nolightmap
	q3map_surfacelight 3000
	tessSize 256
	cull disable
	deformVertexes wave 100 sin 5 5 .5 0.02
	fogParms 0.8519142 0.309723 0.0 128 128
	{
		map textures/eerie/lavahell.jpg
		tcMod turb .25 0.2 1 0.02
		tcMod scroll 0.1 0.1
	}
}

textures/eerie/lavahell_goddamnbright
{
	qer_editorimage textures/eerie/lavahell.jpg
	qer_nocarve
	surfaceparm noimpact
	surfaceparm lava
	surfaceparm nolightmap
	q3map_surfacelight 7000
	tessSize 256
	cull disable
	deformVertexes wave 100 sin 5 5 .5 0.02
	fogParms 0.8519142 0.309723 0.0 128 128
	{
		map textures/eerie/lavahell.jpg
		tcMod turb .25 0.2 1 0.02
		tcMod scroll 0.1 0.1
	}
}

textures/eerie/light1
{
	qer_editorimage textures/eerie/light1.jpg
	q3map_surfacelight 2000
	q3map_lightimage textures/eerie/light1.blend.jpg
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/light1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/light1.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/light1_5000
{
	qer_editorimage textures/eerie/light1.jpg
	q3map_lightimage textures/eerie/light1.blend.jpg
	q3map_surfacelight 5000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/light1.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/light1.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/light2
{
	qer_editorimage textures/eerie/light2.jpg
	q3map_surfacelight 4000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/light2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/light2.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/light3_8
{
	qer_editorimage textures/eerie/light3_8.jpg
	q3map_surfacelight 4000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/light3_8.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/light3_8.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/lightcone
{
	qer_editorimage textures/eerie/lightcone.jpg
	{
		map textures/eerie/lightcone.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/metal3_3
{
	qer_editorimage textures/eerie/metal3_3.jpg
	surfaceparm metalsteps
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/metal3_3.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
}

textures/eerie/pentagramfloor
{
	qer_editorimage textures/eerie/pentagramfloor.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/pentagramfloor.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .5
	}
}

textures/eerie/pentagramfloor_rotating
{
	qer_editorimage textures/eerie/pentagramfloor.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/xhugefloor2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/eerie/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 0.5
		tcMod rotate -60
	}
}

textures/eerie/powerupshit
{
	qer_editorimage textures/eerie/powerupshit.jpg
	surfaceparm nolightmap
	surfaceparm nonsolid
	cull twosided
	{
		map textures/eerie/powerupshit.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.5
	}
}

textures/eerie/q1metal7_97b_mirror
{
	qer_editorimage textures/eerie/q1metal7_97b_mirror.tga
	surfaceparm nolightmap
	portal
	{
		map textures/eerie/q1metal7_97b_mirror.tga
		blendFunc GL_ONE GL_SRC_ALPHA
		depthWrite
	}
}

textures/eerie/q1metal7_98d_flicker
{
	qer_editorimage textures/eerie/q1metal7_98d.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/q1metal7_98d.jpg
		rgbGen identity
		blendFunc gl_dst_color gl_zero
	}
	{
		map textures/eerie/firewalla.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scroll -15 -5
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
	}
}

textures/eerie/q1metal7_98d_pent_256
{
	qer_editorimage textures/eerie/q1metal7_98d_pent_256.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/q1metal7_98d_pent_256.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/pentagramfloor_256x256.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .5
	}
}

textures/eerie/redgoal
{
	qer_editorimage textures/eerie/redgoal.jpg
	q3map_surfacelight 200
	{
		map textures/eerie/redgoal.jpg
		tcGen environment
		blendFunc GL_ONE GL_ONE
		tcMod turb 0 0.25 0 0.05
	}
}

textures/eerie/surface6jumppad
{
	qer_editorimage textures/eerie/surface6.jpg
	{
		rgbGen identity
		map $lightmap
	}
	{
		rgbGen identity
		map textures/eerie/surface6.jpg
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/eerie/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}

textures/eerie/tesla_cable
{
	qer_editorimage textures/eerie/tesla_cable.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/tesla_cable.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/electricslime.jpg
		tcMod turb .2 .2 1 .1
		tcMod scroll 0 15
		tcMod scale .1 .1
		blendFunc GL_DST_COLOR GL_ONE
	}
}

textures/eerie/teslacoil
{
	qer_editorimage textures/eerie/cabletest2.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/cabletest2.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/electricgrade3.jpg
		rgbGen wave sin .25 .25 0.25 .25
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll -.5 -1.2
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/eerie/electricslime.jpg
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll .5 1.5
		blendFunc GL_DST_COLOR GL_ONE
	}
}

textures/eerie/uberiron
{
	qer_editorimage textures/eerie/uberiron.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/uberiron.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/firewall_light.jpg
		blendFunc gl_dst_color gl_zero
		tcMod scroll 5 15
		tcMod scale 0.25 0.25
		tcMod turb .2 .2 .1 1
	}
}

textures/eerie/xblocks11be
{
	qer_editorimage textures/eerie/blocks11b.jpg
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/blocks11b.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/eerie/electricgrade3.jpg
		rgbGen wave sin .25 .25 0.25 .25
		tcMod turb .2 .2 .1 1
		tcMod scale .25 .25
		tcMod scroll -.5 -1.2
		blendFunc GL_DST_COLOR GL_ONE
	}
}

textures/eerie/xgoopjumpypad
{
	qer_editorimage textures/eerie/xgoopq1metal.jpg
	q3map_surfacelight 100
	q3map_lightimage textures/eerie/surface6jumppad.blend.jpg
	{
		rgbGen identity
		map $lightmap
	}
	{
		rgbGen identity
		map textures/eerie/xgoopq1metal.jpg
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		clampMap textures/eerie/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
	}
}

textures/eerie/xgoopy_pentagram
{
	qer_editorimage textures/eerie/xgoopq1metal.jpg
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/xgoopq1metal.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/eerie/pentagramfloor.red.blend.jpg
		blendFunc GL_ONE GL_ONE
		tcMod rotate -60
	}
}

textures/eerie/xian_light3_7
{
	qer_editorimage textures/eerie/xian_light3_7.jpg
	q3map_surfacelight 5000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/xian_light3_7.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/eerie/xian_light3_7.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/xian_rune11
{
	qer_editorimage textures/eerie/xian_rune11.jpg
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/xian_rune11.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		map textures/eerie/xian_rune11.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/xian_rune21
{
	qer_editorimage textures/eerie/xian_rune21.jpg
	q3map_surfacelight 1000
	light 1
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/xian_rune21.jpg
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/eerie/xian_rune21.blend.jpg
		blendFunc GL_ONE GL_ONE
	}
}

textures/eerie/xq1metalbig_jumppad
{
	qer_editorimage textures/eerie/q1metal7_98d_256x256.jpg
	surfaceparm nodamage
	q3map_surfacelight 250
	{
		map $lightmap
		rgbGen identity
	}
	{
		map textures/eerie/q1metal7_98d_256x256.jpg
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
	{
		clampMap textures/eerie/surface6jumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.75 0.25 0 .2
	}
}

textures/eerie/xq1metalbig_nojumppad
{
	qer_editorimage textures/eerie/xq1metalbig_nojumppad.jpg
	surfaceparm nodamage
	{
		map $lightmap
		rgbGen identity
	}
	{
		rgbGen identity
		map textures/eerie/xq1metalbig_nojumppad.jpg
		blendFunc GL_DST_COLOR GL_ZERO
	}
	{
		map textures/eerie/xq1metalbig_nojumppad.blend.jpg
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 0.5 0.5 0 .2
	}
}
