// ReQoning Wave Arena - Quake III / Team Arena map compatibility shaders: map objects
// Part of rwapak5-q3compat.pk3. Original RWA definitions: the surface flags and
// rendering parameters follow stock Q3/TA behaviour so stock and third-party maps
// compile, light and play the same; every image is RWA art built from CC0, GPLv2+
// and BSD-3 sources (see PROVENANCE.json / docs/CREDITS.txt).
// Where baseq3 and missionpack define the same shader slightly differently, the
// baseq3 definition is used.

// Note: stock Q3/TA define this shader but ship no textures/effects/quadmap image, so maps that use it supply their own.
models/mapobjects/arenalogo
{
	deformVertexes wave 100 sin 0.25 0 0 0
	{
		map textures/effects/quadmap.tga
		blendfunc GL_ONE GL_ONE
		tcGen environment
		tcMod turb 0 1 0 0.2
	}
}

models/mapobjects/banner/q3banner02
{
	cull disable
	nomipmaps
	{
		map models/mapobjects/banner/q3banner02.tga
		blendFunc add
		tcmod scale 2 1
		tcmod scroll .33 0
		rgbGen wave sin .5 .5 0 .2
	}
	{
		map models/mapobjects/banner/q3banner02.tga
		blendFunc add
		tcmod scale 3 1
		tcmod scroll -.45 0
		rgbGen wave sin .5 .5 0 .2
	}
	{
		map models/mapobjects/banner/q3banner02x.tga
		blendFunc add
		tcmod scale 4 1
		tcmod scroll 1 0
	}
}

models/mapobjects/banner/q3banner04
{
	cull disable
	nomipmaps
	{
		map textures/sfx/firegorre2.tga
		blendFunc GL_ONE GL_ZERO
		tcmod scale .05 .1
		tcMod turb 0 .25 0 .6
		tcmod scroll .4 .3
	}
	{
		map textures/sfx/bolts.tga
		tcmod scale .2 .2
		tcmod rotate 999
		tcmod scroll 9 9
		blendfunc add
		rgbGen wave sin .5 .5 0 .2
	}
	{
		map textures/sfx/firegorre2.tga
		blendFunc add
		tcGen environment
		tcmod scale 5 5
		tcmod scroll 0.09 0.04
	}
}

models/mapobjects/baph/bapholamp_fx
{
	deformVertexes autoSprite
	surfaceparm trans
	cull none
	nomipmaps
	{
		clampmap models/mapobjects/baph/bapholamp_fx.tga
		blendFunc GL_ONE GL_ONE
		tcmod rotate 333
		tcMod stretch sin .9 0.1 0 7
		rgbGen identity
	}
	{
		clampmap models/mapobjects/baph/bapholamp_fx2.tga
		blendFunc GL_ONE GL_ONE
		tcmod rotate -301
		tcMod stretch sin 1 .1 0 9
		rgbGen identity
	}
}

models/mapobjects/baph/baphomet
{
	{
		map textures/sfx/firewalla.tga
		tcmod scroll 0.1 1
		rgbGen identity
	}
	{
		map models/mapobjects/baph/baphomet.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/baph/baphomet_gold
{
	{
		map textures/sfx/firewalla.tga
		tcmod scroll 0.1 1
		rgbGen identity
	}
	{
		map models/mapobjects/baph/baphomet_gold.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/baph/wrist
{
	cull none
	nomipmaps
	surfaceparm trans
	{
		map models/mapobjects/baph/wrist.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 2 1
		tcmod scroll 3 0
		rgbGen identity
	}
	{
		map models/mapobjects/baph/wrist.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 1
		tcmod scroll -5 0
		rgbGen identity
	}
}

models/mapobjects/barrel/barrel2
{
	{
		Map models/mapobjects/barrel/barrel2.tga
		rgbgen vertex
	}
	{
		clampmap models/mapobjects/barrel/barrel2fx.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate 403
	}
	{
		clampmap models/mapobjects/barrel/barrel2fx.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate -100
	}
}

models/mapobjects/bat/bat
{
	deformVertexes wave 10 sin 0 3 0 3
	deformVertexes move 500 0 0 sawtooth 0 5 0 .1
	deformVertexes move 0 0 7 sin 0 5 0 .5
	cull disable
	{
		map models/mapobjects/bat/bat.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
}

models/mapobjects/bitch/bitch02
{
	cull none
	{
		Map models/mapobjects/bitch/bitch02.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcMod scroll 0 0.3
	}
}

models/mapobjects/bitch/forearm
{
	{
		map models/mapobjects/bitch/forearm.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/bitch/forearm01.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll 2.2 0
	}
	{
		map models/mapobjects/bitch/forearm02.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll -1.1 0
	}
}

models/mapobjects/bitch/hologirl
{
	cull none
	deformVertexes move 0 0 .7 sin 0 5 0 0.2
	{
		map models/mapobjects/bitch/hologirl.tga
		alphaFunc GE128
		depthWrite
		rgbGen lightingdiffuse
	}
	{
		map models/mapobjects/bitch/hologirl2.tga
		tcgen environment
		tcMod scroll -6 -.2
		tcMod scale 1 1
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/bitch/orb
{
	deformVertexes autoSprite
	q3map_surfacelight 70
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		clampmap models/mapobjects/bitch/orb.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate 30
	}
}

models/mapobjects/chain/chain
{
	cull disable
	{
		map models/mapobjects/chain/chain.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/chain/chain2
{
	cull disable
	deformVertexes autoSprite2
	{
		map models/mapobjects/chain/chain2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/chain/chain2_end
{
	cull disable
	deformVertexes autoSprite2
	{
		map models/mapobjects/chain/chain2_end.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/chain/chain3
{
	{
		map $whiteimage
		rgbGen identity
	}
	{
		map models/mapobjects/chain/chain3.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen identity
		alphaGen lightingSpecular
	}
	{
		map models/mapobjects/chain/chain3.tga
		blendFunc GL_DST_COLOR GL_ZERO
		rgbGen identity
	}
}

models/mapobjects/colua0/colua0_flare
{
	deformVertexes autoSprite
	q3map_surfacelight 1000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		Map models/mapobjects/colua0/colua0_flare.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/colua0/colua0_lght
{
	surfaceparm trans
	{
		map textures/effects/tinfx2b.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/console/centercon
{
	cull disable
	{
		map models/mapobjects/console/scrolltext.tga
		blendFunc add
		tcmod scroll 0 -.3
		rgbGen vertex
	}
	{
		clampmap models/mapobjects/console/centercon.tga
		blendFunc add
		tcMod stretch sin .9 0.1 0 .2
		tcmod rotate 40
		rgbGen vertex
	}
}

models/mapobjects/console/console
{
	cull disable
	{
		map textures/effects/tinfx2c.tga
		blendFunc GL_ONE GL_ZERO
		tcGen environment
		rgbGen vertex
	}
	{
		map models/mapobjects/console/console.tga
		blendFunc blend
		rgbGen vertex
	}
	{
		map models/mapobjects/console/console2.tga
		blendFunc add
		rgbGen vertex
		rgbGen wave sin .5 .5 0 .2
	}
}

models/mapobjects/console/jacobs
{
	cull disable
	{
		map textures/effects/tinfxb.tga
		blendFunc add
		tcGen environment
		rgbGen identity
	}
}

models/mapobjects/console/rotate
{
	cull disable
	{
		clampmap models/mapobjects/console/rotate.tga
		blendFunc add
		tcmod rotate 40
		rgbGen vertex
	}
}

models/mapobjects/console/scrolltext
{
	cull disable
	{
		map models/mapobjects/console/scrolltext.tga
		blendFunc add
		tcmod scroll 0 -.3
		rgbGen vertex
	}
}

models/mapobjects/console/sphere
{
	cull disable
	{
		map models/mapobjects/console/spherex2.tga
		blendFunc add
		tcmod rotate 40
		tcGen environment
		tcmod scroll 5 .4
		rgbGen wave sin .5 .5 0 .2
	}
	{
		map models/mapobjects/console/spherex.tga
		blendFunc add
		tcmod rotate 40
		tcGen environment
		tcmod scroll 5 .4
		rgbGen wave sin .5 .5 0 -.2
	}
}

models/mapobjects/console/sphere2
{
	cull disable
	deformVertexes autoSprite
	{
		map models/mapobjects/console/sphere3.tga
		blendFunc add
		rgbGen wave sin .5 .5 0 .2
	}
	{
		map models/mapobjects/console/sphere4.tga
		blendFunc add
		rgbGen wave sin .5 .5 0 -.2
	}
	{
		clampmap models/mapobjects/console/sphere2.tga
		alphaFunc GE128
		tcmod rotate 40
		rgbGen identity
	}
}

models/mapobjects/console/under
{
	cull disable
	surfaceparm alphashadow
	{
		clampmap models/mapobjects/console/under.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/corpse/chain
{
	cull disable
	{
		map models/mapobjects/corpse/chain.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/corpse/corpse
{
	deformVertexes wave 100 sin 0 .2 0 .2
	{
		map models/mapobjects/corpse/corpse.tga
		rgbGen exactVertex
	}
}

models/mapobjects/corpse/intestine
{
	cull disable
	{
		map models/mapobjects/corpse/intestine.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/corpse/intestine2
{
	cull disable
	deformVertexes wave 100 sin 0 .6 0 .2
	{
		map models/mapobjects/corpse/intestine2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/corpse/spine
{
	cull disable
	{
		map models/mapobjects/corpse/spine.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/corpse/torso
{
	deformVertexes wave 100 sin 0 .2 0 .2
	{
		map textures/liquids/proto_grueldark.tga
		blendFunc GL_ONE GL_ZERO
		tcmod scale 4 4
		tcMod scroll 0 -.09
		tcMod turb 0 0.05 0 .05
	}
	{
		map models/mapobjects/corpse/torso.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen vertex
	}
}

models/mapobjects/cross/cross
{
	q3map_lightimage models/mapobjects/cross/cross_light.tga
	q3map_surfacelight 300
	{
		map textures/sfx/firewalla.tga
		tcmod scale 4 4
		tcmod scroll 0.1 2
		rgbGen identity
	}
	{
		map models/mapobjects/cross/cross.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/cross/cross_skull
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/cross/cross_skull.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/flag/banner02
{
	cull disable
	surfaceparm nolightmap // RWA: keep directive on one line
	deformVertexes wave 100 sin 0 2 0 .7
	{
		map models/mapobjects/flag/banner02.tga
	}
}

models/mapobjects/flag/banner_strgg
{
	cull disable
	surfaceparm nolightmap // RWA: keep directive on one line
	surfaceparm alphashadow
	deformVertexes wave 100 sin 0 3 0 .7
	sort banner
	{
		map models/mapobjects/flag/banner_strgg.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
		alphaFunc GE128
		rgbGen vertex
	}
}

models/mapobjects/flares/electric
{
	q3map_surfacelight 200
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		clampmap models/mapobjects/flares/electric.tga
		blendFunc GL_ONE GL_ONE
		rgbgen wave triangle .8 2 0 9
		tcMod rotate 360
	}
	{
		clampmap models/mapobjects/flares/electric.tga
		blendFunc GL_ONE GL_ONE
		rgbgen wave triangle 1 1.4 0 9.5
		tcMod rotate -202
	}
}

models/mapobjects/gratelamp/gratelamp
{
	cull disable
	{
		map models/mapobjects/gratelamp/gratelamp.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/gratelamp/gratelamp_flare
{
	deformVertexes autoSprite
	q3map_surfacelight 300
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		Map models/mapobjects/gratelamp/gratelamp_flare.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/gratelamp/gratetorch
{
	cull disable
	{
		map models/mapobjects/gratelamp/gratetorch.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/gratelamp/gratetorch2b
{
	cull disable
	{
		map models/mapobjects/gratelamp/gratetorch2b.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/grenadel/grenadelx
{
	surfaceparm trans
	surfaceparm nomarks
	cull none
	nopicmip
	{
		clampmap models/mapobjects/grenadel/grenadelx.tga
		tcMod rotate 10
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		depthWrite
		rgbGen identity
	}
}

models/mapobjects/hand
{
	deformVertexes wave 100 sin 0 .3 0 .2
	{
		map models/mapobjects/hand.tga
		rgbGen vertex
	}
}

models/mapobjects/horned/horned
{
	{
		map textures/sfx/firewalla.tga
		tcmod scroll 0.1 1
	}
	{
		map models/mapobjects/horned/horned.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/jesus/jesuswall
{
	deformVertexes wave 100 sin 0 .2 0 .2
	cull none
	{
		map $lightmap
	}
	{
		map models/mapobjects/jesus/jesuswall.tga
		blendFunc GL_DST_COLOR GL_SRC_ALPHA
		rgbGen vertex
		alphaGen lightingSpecular
	}
}

models/mapobjects/jets/jet_1
{
	surfaceparm trans
	nomipmaps
	cull disable
	{
		map models/mapobjects/jets/jet_1.tga
		blendFunc add
		tcmod scale .5 1
		tcmod scroll 6 0
		rgbGen identity
	}
	{
		map models/mapobjects/jets/jet_2.tga
		blendFunc add
		tcmod scroll 3 -.5
		rgbGen wave inversesawtooth -.3 1.3 0 .5
	}
}

models/mapobjects/jets/jet_as
{
	deformVertexes autoSprite2
	deformVertexes wave 100 sin 0 1 0 9
	surfaceparm trans
	nomipmaps
	{
		map models/mapobjects/jets/jet_as.tga
		blendFunc add
		rgbGen identity
	}
}

models/mapobjects/kmlamp_white
{
	surfaceparm trans
	{
		map textures/effects/tinfxb.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/lamplight_y
{
	q3map_surfacelight 10000 light 1
	cull disable
	{
		map textures/effects/envmapmach.tga
		blendfunc GL_ONE GL_ONE
		tcGen environment
		rgbGen identity
	}
}

models/mapobjects/lamplight_ys
{
	{
		map models/mapobjects/lamplight_ys.tga
		blendfunc GL_ONE GL_ONE
	}
}

models/mapobjects/lamps/beam
{
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap // RWA: keep directive on one line
	deformVertexes move 0 0 2 sin 0 5 0 0.3
	deformVertexes move .6 .8 0 sin 0 9 0 0.1
	cull none
	{
		map models/mapobjects/lamps/beam.tga
		tcMod Scroll .3 0
		blendFunc GL_ONE GL_ONE
	}
	{
		map models/mapobjects/lamps/beam.tga
		tcMod Scroll -.3 0
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/lamps/bot_flare
{
	deformVertexes autoSprite
	deformVertexes move 0 0 3 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		clampmap models/mapobjects/lamps/bot_flare.tga
		blendFunc GL_ONE GL_ONE
		tcMod rotate 20
	}
}

models/mapobjects/lamps/bot_flare2
{
	deformVertexes move 0 0 3 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	deformVertexes wave 100 sin 0 1 0 9
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		map models/mapobjects/lamps/bot_flare2.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/lamps/bot_lamp
{
	deformVertexes move 0 0 3 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	{
		map models/mapobjects/lamps/bot_lamp.tga
		rgbGen vertex
	}
}

models/mapobjects/lamps/bot_lamp2
{
	deformVertexes move 0 0 3 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	{
		map models/mapobjects/lamps/bot_lamp2.tga
		rgbGen vertex
	}
}

models/mapobjects/lamps/bot_lamp2b
{
	cull disable
	deformVertexes move 0 0 2 sin 0 5 0 0.3
	deformVertexes move .6 .8 0 sin 0 9 0 0.1
	{
		map models/mapobjects/lamps/bot_lamp2b.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/lamps/bot_light
{
	cull disable
	q3map_surfacelight 200
	deformVertexes move 0 0 2 sin 0 5 0 0.3
	deformVertexes move .6 .8 0 sin 0 9 0 0.1
	{
		map models/mapobjects/lamps/bot_light.tga
		rgbGen identity
	}
}

models/mapobjects/lamps/bot_wing
{
	deformVertexes move 0 0 3 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	deformVertexes wave 100 sin 0 .5 0 .5
	cull disable
	{
		map models/mapobjects/lamps/bot_wing.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/lamps/bot_wing2
{
	deformVertexes move 0 0 2 sin 0 5 0 0.3
	deformVertexes move .6 .8 0 sin 0 9 0 0.1
	deformVertexes wave 100 sin 0 .5 0 .5
	cull disable
	{
		map models/mapobjects/lamps/bot_wing2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/lamps/flare03
{
	deformVertexes autoSprite
	q3map_surfacelight 200
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		Map models/mapobjects/lamps/flare03.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/lightning/blu/blu01
{
	deformVertexes wave 100 sin 0 1 0 5
	q3map_surfacelight 3000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		animMap 15 models/mapobjects/lightning/blu/blu01.tga models/mapobjects/lightning/blu/blu02.tga models/mapobjects/lightning/blu/blu03.tga models/mapobjects/lightning/blu/blu04.tga models/mapobjects/lightning/blu/blu05.tga models/mapobjects/lightning/blu/blu06.tga models/mapobjects/lightning/blu/blu07.tga models/mapobjects/lightning/blu/blu08.tga
		blendFunc GL_ONE GL_ONE
		rgbGen vertex
	}
}

models/mapobjects/lightning/red/red01
{
	deformVertexes wave 100 sin 0 1 0 5
	q3map_surfacelight 3000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		animMap 15 models/mapobjects/lightning/red/red01.tga models/mapobjects/lightning/red/red02.tga models/mapobjects/lightning/red/red03.tga models/mapobjects/lightning/red/red04.tga models/mapobjects/lightning/red/red05.tga models/mapobjects/lightning/red/red06.tga models/mapobjects/lightning/red/red07.tga models/mapobjects/lightning/red/red08.tga
		blendFunc GL_ONE GL_ONE
		rgbGen vertex
	}
}

models/mapobjects/lightning/white/white1
{
	deformVertexes wave 100 sin 0 1 0 5
	q3map_surfacelight 3000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		animMap 15 models/mapobjects/lightning/white/white1.tga models/mapobjects/lightning/white/white2.tga models/mapobjects/lightning/white/white3.tga models/mapobjects/lightning/white/white4.tga models/mapobjects/lightning/white/white5.tga models/mapobjects/lightning/white/white6.tga models/mapobjects/lightning/white/white7.tga models/mapobjects/lightning/white/white8.tga
		blendFunc GL_ONE GL_ONE
		rgbGen vertex
	}
}

models/mapobjects/lightning/yel/yel01
{
	deformVertexes wave 100 sin 0 1 0 5
	q3map_surfacelight 3000
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		animMap 15 models/mapobjects/lightning/yel/yel01.tga models/mapobjects/lightning/yel/yel02.tga models/mapobjects/lightning/yel/yel03.tga models/mapobjects/lightning/yel/yel04.tga models/mapobjects/lightning/yel/yel05.tga models/mapobjects/lightning/yel/yel06.tga models/mapobjects/lightning/yel/yel07.tga models/mapobjects/lightning/yel/yel08.tga
		blendFunc GL_ONE GL_ONE
		rgbGen vertex
	}
}

models/mapobjects/meteor
{
	deformVertexes move 0 0 10 sin 0 5 0 0.1
	deformVertexes move 2 2 0 sin 0 9 0 0.05
	{
		map models/mapobjects/meteor.tga
		rgbGen vertex
		tcMod scale 4.90 2.234
	}
}

models/mapobjects/pipe/pipe02
{
	{
		map textures/effects/tinfx2d.tga
		tcGen environment
		rgbGen identity
	}
	{
		map models/mapobjects/pipe/pipe02.tga
		blendfunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/pipe/pipe02x
{
	q3map_lightimage textures/sfx/electricslime_old.tga
	q3map_surfacelight 150
	cull disable
	{
		map textures/effects/tinfx2b.tga
		tcGen environment
		tcmod scale 1 2
		blendfunc add
		rgbGen identity
	}
	{
		map textures/sfx/electricslime_old.tga
		tcmod scroll 7.2 1
		blendfunc add
		rgbGen identity
	}
}

models/mapobjects/pitted_rust_ps
{
	cull disable
	{
		map models/mapobjects/pitted_rust_ps.tga
		rgbGen vertex
	}
}

models/mapobjects/pj_light
{
	cull none
	{
		map textures/effects/tinfx2.tga
		tcGen environment
		blendFunc GL_ONE GL_ONE
		rgbGen vertex
	}
	{
		map models/mapobjects/pj_light.tga
		blendfunc GL_ONE GL_ONE
		rgbGen vertex
	}
}

models/mapobjects/podium/podium
{
	{
		map models/mapobjects/podium/podium.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen lightingDiffuse
	}
	{
		map textures/sfx/specular.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcmod scroll .2 0.01
		rgbGen identity
	}
	{
		map models/mapobjects/podium/podium.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingDiffuse
	}
	{
		map models/mapobjects/podium/podiumglo.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 1 1 0 .2
	}
}

models/mapobjects/podium/podiumfx1
{
	cull none
	surfaceparm trans
	{
		map models/mapobjects/podium/podiumfx1.tga
		blendFunc GL_ONE GL_ONE
		tcmod scroll 2 -.3
		rgbGen wave inversesawtooth 0 1 .35 .3
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scroll -1.7 -.3
		rgbGen wave inversesawtooth 0 1 .35 .3
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scroll -1.1 -.3
		rgbGen wave inversesawtooth 0 1 .35 .3
	}
}

models/mapobjects/podium/podiumfx2
{
	cull none
	surfaceparm trans
	{
		map models/mapobjects/podium/podiumfx1.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .5
		tcmod scroll .8 -.3
		rgbGen wave inversesawtooth 0 1 .7 .6
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .5
		tcmod scroll -1.7 -.3
		rgbGen wave inversesawtooth 0 1 .7 .6
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .5
		tcmod scroll -1.1 -.3
		rgbGen wave inversesawtooth 0 1 .7 .6
	}
}

models/mapobjects/podium/podiumfx3
{
	cull none
	surfaceparm trans
	{
		map models/mapobjects/podium/podiumfx1.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .1
		tcmod scroll 1 -.3
		rgbGen wave inversesawtooth 0 1 1.1 .9
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .1
		tcmod scroll -1.7 -.3
		rgbGen wave inversesawtooth 0 1 1.1 .9
	}
	{
		map models/mapobjects/podium/podiumfx1b.tga
		blendFunc GL_ONE GL_ONE
		tcmod scale 1 .1
		tcmod scroll -1.1 -.3
		rgbGen wave inversesawtooth 0 1 1.1 .9
	}
}

models/mapobjects/podium/podskull
{
	{
		map models/mapobjects/podium/podskull.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen lightingDiffuse
	}
	{
		map textures/sfx/specular.tga
		blendFunc GL_ONE GL_ONE
		tcGen environment
		tcmod scroll .2 0.03
		rgbGen identity
	}
	{
		map models/mapobjects/podium/podskull.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen lightingDiffuse
	}
	{
		map models/mapobjects/podium/podskullfx.tga
		blendFunc GL_ONE GL_ONE
		rgbGen wave sin 1 1 0 .2
	}
}

models/mapobjects/portal_2/portal_3
{
	{
		map models/mapobjects/portal_2/portal_3.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/portal_2/portal_3_glo.tga
		blendfunc gl_one gl_one
		rgbgen wave inversesawtooth 0 1 .2 .5
	}
}

models/mapobjects/portal_2/portal_3_edge
{
	{
		map models/mapobjects/portal_2/portal_3_edge.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/portal_2/portal_3_edge_glo.tga
		blendFunc GL_ONE GL_ONE
		tcMod scroll 9.7 .5
	}
}

models/mapobjects/scoreboard/s_name
{
	sort additive
	cull disable
	deformVertexes text0
	{
		map gfx/2d/bigchars.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
}

models/mapobjects/scoreboard/s_score
{
	sort additive
	cull disable
	deformVertexes text1
	{
		map gfx/2d/bigchars.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen identity
	}
}

models/mapobjects/signs/bioh
{
	cull disable
	{
		map models/mapobjects/signs/bioh.tga
		rgbGen vertex
	}
}

models/mapobjects/skel/skel
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/skel/skel.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/skel/xray
{
	deformVertexes move 0 0 .7 sin 0 5 0 0.2
	cull disable
	q3map_surfacelight 300
	{
		map models/mapobjects/skel/xray.tga
		blendfunc add
		rgbGen wave sin 1 .8 0 .3
	}
	{
		map models/mapobjects/bitch/hologirl2.tga
		tcMod scroll -6 -.2
		tcgen environment
		blendFunc GL_ONE GL_ONE
		rgbGen identity
	}
}

models/mapobjects/skull/monkeyhead
{
	cull disable
	nomipmaps
	{
		map models/mapobjects/skull/monkeyhead.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/skull/monkeyheadb.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen wave sin 0 1 1 .1
		rgbGen vertex
	}
}

models/mapobjects/skull/monkeyhead2
{
	cull disable
	surfaceparm trans
	nomipmaps
	{
		map models/mapobjects/skull/monkeyhead2.tga
		blendfunc blend
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/skull/ribcage
{
	sort underwater
	cull disable
	{
		map models/mapobjects/skull/ribcage.tga
		alphaFunc GE128
		rgbGen vertex
	}
}

models/mapobjects/slamp/slamp2
{
	cull disable
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	{
		map models/mapobjects/slamp/slamp2.tga
		blendFunc GL_ONE GL_ONE
	}
	{
		map textures/effects/envmapdimb.tga
		tcGen environment
		blendfunc GL_ONE GL_ONE
	}
}

models/mapobjects/slamp/slamp3
{
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	q3map_surfacelight 100
	{
		map models/mapobjects/slamp/slamp3.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/spotlamp/beam
{
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	nomipmaps
	{
		map models/mapobjects/spotlamp/beam.tga
		tcMod Scroll .3 0
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/spotlamp/spotlamp
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/spotlamp/spotlamp.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/spotlamp/spotlamp_l
{
	cull disable
	q3map_surfacelight 200
	{
		map models/mapobjects/spotlamp/spotlamp_l.tga
		rgbGen identity
	}
}

models/mapobjects/standlamp2
{
	{
		map textures/effects/tinfx2.tga
		tcGen environment
		rgbGen identity
	}
	{
		map models/mapobjects/standlamp2.tga
		blendfunc blend
		rgbGen vertex
	}
}

models/mapobjects/teleporter/energy
{
	cull disable
	{
		map models/mapobjects/teleporter/energy.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll 2.2 1.3
		rgbGen wave inversesawtooth -.3 1.3 0 1.3
	}
	{
		map models/mapobjects/teleporter/energy2.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll -1 .5
		rgbGen wave inversesawtooth -.2 1.2 0 .5
	}
	{
		map models/mapobjects/teleporter/energy3.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll 3 0
		rgbGen wave triangle 1 1 0 5.3
	}
}

models/mapobjects/teleporter/teleporter_edge
{
	{
		map models/mapobjects/teleporter/teleporter_edge.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/teleporter/teleporter_edge2.tga
		blendfunc GL_ONE GL_ONE
		rgbgen wave inversesawtooth 0 1 .2 1.5
	}
}

models/mapobjects/teleporter/transparency
{
	cull disable
	{
		map models/mapobjects/teleporter/transparency.tga
		blendfunc GL_ONE GL_ONE
	}
	{
		map models/mapobjects/teleporter/transparency2.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll .1 .2
	}
}

models/mapobjects/teleporter/transparency2
{
	cull disable
	{
		map models/mapobjects/teleporter/transparency2.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll .1 .2
	}
}

models/mapobjects/teleporter/widget
{
	cull disable
	{
		map models/mapobjects/teleporter/widget.tga
		blendfunc GL_ONE GL_ONE
	}
	{
		map models/mapobjects/teleporter/transparency2.tga
		blendfunc GL_ONE GL_ONE
		tcMod scroll -.1 -.2
	}
}

models/mapobjects/timlamp/timlamp
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/timlamp/timlamp.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/tree/branch
{
	cull disable
	deformVertexes wave 100 sin 0 .1 0 .2
	surfaceparm trans
	{
		map models/mapobjects/tree/branch.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/wallhead/femhead
{
	deformVertexes wave 100 sin 0 .7 0 .2
	cull disable
	{
		map models/mapobjects/wallhead/femhead3.tga
		rgbGen vertex
	}
	{
		map models/mapobjects/wallhead/femhead4.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		alphaGen wave sin 0 1 1 .1
		rgbGen vertex
	}
}

models/mapobjects/wallhead/lion_m
{
	{
		map models/mapobjects/wallhead/lion_m.tga
		blendFunc GL_ONE GL_ZERO
		rgbGen vertex
	}
	{
		map textures/sfx/firewalla.tga
		blendFunc GL_ONE GL_ONE
		tcmod scroll 0.1 1
	}
	{
		map models/mapobjects/wallhead/lion_m.tga
		blendFunc GL_SRC_ALPHA GL_ONE_MINUS_SRC_ALPHA
		rgbGen vertex
	}
}

models/mapobjects/wallhead/wallhead
{
	{
		map models/mapobjects/wallhead/wallhead.tga
		rgbGen vertex
	}
}

models/mapobjects/wallhead/wallhead_eye
{
	{
		animMap 0.2 models/mapobjects/wallhead/wallhead_eye.tga models/mapobjects/wallhead/wallhead_eye2.tga
		rgbGen vertex
	}
}

models/mapobjects/weeds/weed01
{
	sort additive
	cull disable
	surfaceparm nolightmap // RWA: keep directive on one line
	deformVertexes wave 100 sin 0 2 0 .7
	{
		map models/mapobjects/weeds/weed01.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
	}
}

models/mapobjects/weeds/weed02
{
	sort underwater
	cull disable
	surfaceparm nolightmap // RWA: keep directive on one line
	deformVertexes wave 100 sin 0 2 0 .7
	{
		map models/mapobjects/weeds/weed02.tga
		blendfunc gl_src_alpha gl_one_minus_src_alpha
	}
}

models/mapobjects/flagbase/base_s
{
	surfaceparm nodraw
}

models/mapobjects/flagbase/beam_blue
{
	surfaceparm trans
	nomipmaps
	cull disable
	{
		map models/mapobjects/flagbase/beam_blue.tga
		blendFunc add
		tcmod scroll -.5 0
		rgbGen wave sin .5 .5 0.5 0.09
	}
}

models/mapobjects/flagbase/beam_ntrl
{
	surfaceparm trans
	nomipmaps
	cull disable
	{
		map models/mapobjects/flagbase/beam_ntrl.tga
		blendFunc add
		tcmod scroll -.5 0
		rgbGen wave sin .5 .5 0.5 0.09
	}
}

models/mapobjects/flagbase/beam_red
{
	surfaceparm trans
	nomipmaps
	cull disable
	{
		map models/mapobjects/flagbase/beam_red.tga
		blendFunc add
		tcmod scroll -.5 0
		rgbGen wave sin .5 .5 0.5 0.09
	}
}

models/mapobjects/flagbase/env_blue
{
	{
		map models/mapobjects/flagbase/env_blue.tga
		tcGen environment
		blendfunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_e.tga
		blendfunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/flagbase/env_ntrl
{
	{
		map models/mapobjects/flagbase/env_ntrl.tga
		tcGen environment
		blendfunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_e.tga
		blendfunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/flagbase/env_red
{
	{
		map models/mapobjects/flagbase/env_red.tga
		tcGen environment
		blendfunc GL_ONE GL_ZERO
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_e.tga
		blendfunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/flagbase/swirl_blue
{
	{
		map models/mapobjects/flagbase/swirl_blue.tga
		blendFunc GL_ONE GL_ZERO
		tcmod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/swirl_blue.tga
		blendFunc Add
		tcmod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_r.tga
		blendFunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/flagbase/swirl_ntrl
{
	{
		map models/mapobjects/flagbase/swirl_ntrl.tga
		blendFunc GL_ONE GL_ZERO
		tcmod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/swirl_ntrl.tga
		blendFunc Add
		tcmod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_r.tga
		blendFunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/flagbase/swirl_red
{
	{
		map models/mapobjects/flagbase/swirl_red.tga
		blendFunc GL_ONE GL_ZERO
		tcmod rotate 130
		tcMod stretch sin .8 0.2 0 .2
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/swirl_red.tga
		blendFunc Add
		tcmod rotate 80
		tcMod stretch sin .8 0.2 0 .1
		rgbGen identity
	}
	{
		map models/mapobjects/flagbase/base_r.tga
		blendFunc blend
		rgbGen lightingdiffuse
	}
}

models/mapobjects/gratelamp/gratelight
{
	cull disable
	surfaceparm trans
	nopicmip
	{
		map models/mapobjects/gratelamp/gratelight.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/gratelamp/gratelight_flare
{
	deformVertexes autoSprite
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		Map models/mapobjects/gratelamp/gratelight_flare.tga
		blendFunc Add
		rgbGen wave sin .5 .2 0 0
	}
}

models/mapobjects/gratelamp/lightbulb
{
	surfaceparm trans
	{
		map models/mapobjects/gratelamp/lightbulb.tga
		tcGen environment
		blendFunc Add
		rgbGen identity
	}
}

models/mapobjects/horned/horned_blu
{
	{
		map textures/sfx2/blufirewall.tga
		tcmod scroll 0.1 1
	}
	{
		map models/mapobjects/horned/horned_blu.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/misc/bellcone
{
	cull disable
	nomipmaps
	{
		clampmap models/mapobjects/misc/bellcone.tga
		tcMod stretch sin .6 0.5 0 .1
		tcmod rotate 730
		blendfunc Add
		rgbGen identity
	}
}

models/mapobjects/nateleaf1/tree2
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/nateleaf1/tree2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/slamp/slamp3x
{
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	surfaceparm nolightmap // RWA: keep directive on one line
	cull none
	{
		map models/mapobjects/slamp/slamp3x.tga
		blendFunc GL_ONE GL_ONE
	}
}

models/mapobjects/spawn/spawn3
{
	cull disable
	{
		clampmap models/mapobjects/spawn/spawn3_b.tga
		tcmod rotate 222
		rgbGen identity
	}
	{
		clampmap models/mapobjects/spawn/spawn3.tga
		blendfunc Blend
		rgbGen vertex
	}
}

models/mapobjects/spawn/spawn3_r
{
	cull disable
	{
		clampmap models/mapobjects/spawn/spawn3_r.tga
		tcmod rotate 222
		rgbGen identity
	}
	{
		clampmap models/mapobjects/spawn/spawn3.tga
		blendfunc Blend
		rgbGen vertex
	}
}

models/mapobjects/statues/flagbits_stat
{
	cull none
	{
		map models/mapobjects/statues/flagbits_stat.tga
		alphaFunc GE128
		rgbGen lightingDiffuse
		depthWrite
	}
}

models/mapobjects/techlamp/techlamp02lt
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/techlamp/techlamp02lt.tga
		BlendFunc Add
		rgbGen wave sin 0 1 0 .5
	}
}

models/mapobjects/techlamp/techlamp02trn
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/techlamp/techlamp02trn.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/techlamp/techlamp_pole
{
	deformVertexes normal .1 .03
	{
		map models/mapobjects/techlamp/techlamp_pole2.tga
		tcmod Scale 1 2
		tcGen environment
		tcmod scroll 0 .3
		rgbGen identity
	}
	{
		map models/mapobjects/techlamp/techlamp_pole.tga
		blendFunc blend
		rgbGen Vertex
	}
}

models/mapobjects/techlamp/techlamp_rail
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/techlamp/techlamp_rail.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/techlamp/techlamp_rail2
{
	deformVertexes move 0 0 2 sin 0 4 0 0.33
	surfaceparm alphashadow
	cull disable
	{
		map models/mapobjects/techlamp/techlamp_rail2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/techlamp/techlamp_rail2b
{
	deformVertexes move 0 0 2 sin 0 4 0.5 0.33
	surfaceparm alphashadow
	cull disable
	{
		map models/mapobjects/techlamp/techlamp_rail2b.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/terrastone/magicstone01
{
	deformVertexes move 0 0 1.5 sin 0 5 0 .4
	{
		map textures/stone/pjrock9b_2.tga
		rgbGen vertex
	}
}

models/mapobjects/terrastone/magicstone02
{
	deformVertexes move 0 0 1.5 sin 0 5 0 .3
	{
		map textures/stone/pjrock9b_2.tga
		rgbGen vertex
	}
}

models/mapobjects/terrastone/magicstone03
{
	deformVertexes move 0 0 1.5 sin 0 5 0 .2
	{
		map textures/stone/pjrock9b_2.tga
		rgbGen vertex
	}
}

models/mapobjects/terrastone/magicstone04
{
	deformVertexes move 0 0 1.5 sin 0 5 0 .25
	{
		map textures/stone/pjrock9b_2.tga
		rgbGen vertex
	}
}

models/mapobjects/tree2/branch2
{
	surfaceparm nolightmap // RWA: keep directive on one line
	surfaceparm trans
	surfaceparm nomarks
	cull none
	sort 10
	{
		clampmap models/mapobjects/tree2/branch2.tga
		blendFunc GL_ZERO GL_ONE_MINUS_SRC_COLOR
	}
}

models/mapobjects/wallhead2/demonhead1
{
	{
		map textures/sfx/firegorre.tga
		blendFunc GL_ONE GL_ZERO
		tcmod scroll 0.1 1
		rgbGen identity
	}
	{
		map models/mapobjects/wallhead2/demonhead1.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/wallhead2/wallhead2_1
{
	{
		map textures/sfx/firegorre.tga
		blendFunc GL_ONE GL_ZERO
		tcmod scroll 0.1 1
		rgbGen vertex
	}
	{
		map models/mapobjects/wallhead2/wallhead2_1.tga
		blendFunc blend
		rgbGen vertex
	}
}

models/mapobjects/wallhead2/wallhead2_eye
{
	cull disable
	surfaceparm trans
	deformVertexes autoSprite
	{
		clampmap models/mapobjects/wallhead2/wallhead2_eye.tga
		blendFunc add
		tcmod rotate 160
		rgbGen wave sin .5 .2 0 0
	}
}

models/mapobjects/wallhead2/wallhead2_h1
{
	cull disable
	surfaceparm trans
	{
		map models/mapobjects/wallhead2/wallhead2_h1.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/wallhead2/wallhead2_h2
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/wallhead2/wallhead2_h2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/wallhead2/wallhead2_h3
{
	cull disable
	surfaceparm alphashadow
	{
		map models/mapobjects/wallhead2/wallhead2_h3.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/weeds2/weeds2
{
	cull disable
	surfaceParm Trans
	{
		map models/mapobjects/weeds2/weeds2.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/xlamp/xlamp
{
	cull disable
	surfaceParm Trans
	{
		map textures/effects2/envmap_sky.tga
		tcGen environment
		rgbGen vertex
	}
	{
		map models/mapobjects/xlamp/xlamp.tga
		blendFunc Blend
		rgbGen vertex
	}
}

models/mapobjects/xlamp/xlamp_blue
{
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	cull none
	{
		map models/mapobjects/xlamp/xlamp_blue.tga
		blendFunc add
		rgbGen identity
	}
}

models/mapobjects/xlamp/xlamp_grate
{
	cull disable
	surfaceParm Trans
	{
		map models/mapobjects/xlamp/xlamp_grate.tga
		alphaFunc GE128
		depthWrite
		rgbGen vertex
	}
}

models/mapobjects/xlamp/xlamp_ntrl
{
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	cull none
	{
		map models/mapobjects/xlamp/xlamp_ntrl.tga
		blendFunc add
		rgbGen identity
	}
}

models/mapobjects/xlamp/xlamp_red
{
	deformVertexes autoSprite2
	surfaceparm trans
	surfaceparm nomarks
	cull none
	{
		map models/mapobjects/xlamp/xlamp_red.tga
		blendFunc add
		rgbGen identity
	}
}
