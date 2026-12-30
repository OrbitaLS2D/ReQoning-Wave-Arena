// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

lowShotgunFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/shotgun/shotgun_flash.png
		blendfunc add
	}
}

lowMachgunFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/machinegun/f_machinegun.tga
		blendfunc add
	}
}

lowPlasmaaFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/plasma/f_plasma.tga
		blendfunc add
	}
}

lowRocketlFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/rocketl/f_rocketl.tga
		blendfunc add
	}
}

lowGrenadeFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/grenadel/f_grenadel.tga
		blendfunc add
	}
}

lowRailgunFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/railgun/f_railgun2.tga
		blendfunc add
		rgbGen entity
	}
}

lapscrn
{
	tessSize 64
	{
		map models/mapobjects/laptop/lapscrn.tga
	}
	{
		map models/mapobjects/laptop/invert.tga
		blendfunc gl_one_minus_dst_color gl_one_minus_src_color
		tcGen environment 
	}
}

lowLightnnFlash
{
	deformVertexes autosprite
	{
		map models/weapons2/lightning/f_lightning.tga
		blendfunc add
		tcMod rotate 675756
	}
}

LightnnFlash
{
	cull disable
	{
		animmap 20 models/weapons2/lightning/muzzle1.png models/weapons2/lightning/muzzle2.png models/weapons2/lightning/muzzle3.png 
		blendfunc gl_one gl_src_alpha
		rgbGen wave inversesawtooth 0 1 0 20 
	}
	{
		animmap 20 models/weapons2/lightning/muzzle2.png models/weapons2/lightning/muzzle3.png models/weapons2/lightning/muzzle1.png 
		blendfunc gl_one gl_src_alpha
		rgbGen wave sawtooth 0 1 0 20 
	}
}

textures/effects/jumpcirc
{
	q3map_lightimage textures/effects/jumpcirc.png
	q3map_surfacelight 466
	{
		clampmap textures/effects/jumpcirc.png
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate 75
	}
	{
		clampmap textures/effects/jumpcirc.png
		blendfunc add
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate -120
	}
}

textures/effects/jumpcircblue
{
	q3map_lightimage textures/effects/jumpcircblue.png
	q3map_surfacelight 466
	{
		clampmap textures/effects/jumpcircblue.png
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate 75
	}
	{
		clampmap textures/effects/jumpcircblue.png
		blendfunc add
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate -120
	}
}

textures/effects/jumpcircred
{
	q3map_lightimage textures/effects/jumpcircred.png
	q3map_surfacelight 466
	{
		clampmap textures/effects/jumpcircred.png
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate 75
	}
	{
		clampmap textures/effects/jumpcircred.png
		blendfunc add
		tcMod stretch sawtooth 0.5 1 0 1 
		tcMod rotate -120
	}
}

textures/base_wall/glass01
{
	surfaceparm trans
	cull disable
	{
		map textures/effects/tinfx.png
		blendfunc add
		rgbGen identity
		tcGen environment 
	}
	{
		map textures/detail/d_met2.png
		blendfunc gl_dst_color gl_src_color
		tcMod scale 4 4
		detail
	}
	{
		map $lightmap 
		blendfunc filter
		rgbGen identity
		tcGen lightmap 
	}
}

redArmor
{
	{
		map models/powerups/armor/redarmor.png
		rgbGen lightingDiffuse
	}
	{
		map gfx/fx/spec/spots.tga
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		alphaGen lightingSpecular
	}
	{
		map gfx/fx/detail/d_met2.tga
		blendfunc gl_dst_color gl_src_color
		tcMod scale 4 4
		detail
	}
}

yellowArmor
{
	{
		map models/powerups/armor/yellowarmor.png
		rgbGen lightingDiffuse
	}
	{
		map gfx/fx/spec/spots.tga
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		alphaGen lightingSpecular
	}
	{
		map gfx/fx/detail/d_met2.tga
		blendfunc gl_dst_color gl_src_color
		tcMod scale 4 4
		detail
	}
}

textures/base_floor/metfloor1
{
	surfaceparm metalsteps
	{
		map textures/base_floor/metfloor1.tga
		rgbGen const ( 1 1 1 )
	}
	{
		clampmap textures/base_wall/chrome_env2.tga
		blendfunc add
		rgbGen const ( 0.188235 0.188235 0.188235 )
		tcGen environment 
	}
	{
		map textures/base_floor/metfloor1.tga
		blendfunc filter
		rgbGen const ( 0.737255 0.737255 0.737255 )
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
}

textures/base_trim/tinfx
{
	{
		map textures/base_trim/tinfx.tga
		tcGen environment 
	}
	{
		map $lightmap 
		blendfunc filter
		tcGen lightmap 
	}
}

grassobj
{
	cull disable
	{
		map models/mapobjects/out/grass.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
}

ameatygib
{
	{
		map models/gibs/genericgibmeat.png
		rgbGen lightingDiffuse
	}
	{
		map gfx/fx/detail/d_sand.tga
		blendfunc gl_dst_color gl_src_color
		rgbGen lightingDiffuse
		tcMod scale 8 8
		alphaGen lightingSpecular
		detail
	}
	{
		map models/gibs/gibmeatspec.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

oalogo
{
	{
		map textures/oa/water.tga
		tcMod scroll 0.01 0.01
	}
	{
		map textures/oa/water.tga
		blendfunc add
		tcMod scroll 0.04 0.01
	}
	{
		map textures/oa/water.tga
		blendfunc add
		tcMod scroll -0.01 -0.02
	}
	{
		map textures/oa/flamelet.tga
		tcMod scroll -0.2 0.4
	}
	{
		map textures/oa/flamelet.tga
		blendfunc add
		tcMod scroll 0.2 0.7
	}
	{
		map textures/oa/flamelet.tga
		blendfunc add
		tcMod scroll 0 0.6
	}
}

menubacknologo_blueish
{
	{
		map gfx/fx/detail/d_sand.tga
		rgbGen const ( 0.627451 0.666667 0.796079 )
		tcMod scroll 0.1 0.1
	}
	{
		map gfx/fx/detail/d_sand.tga
		blendfunc gl_dst_color gl_src_color
		rgbGen const ( 0.247059 0.803922 0.721569 )
		tcMod scroll -0.04 0.1
		tcMod scale -1.1 0.8
	}
	{
		map gfx/fx/detail/d_ice.tga
		blendfunc gl_dst_color gl_src_color
		tcMod scale 2 2
	}
	{
		map $whiteimage 
		blendfunc filter
		rgbGen const ( 0.121569 0.12549 0.152941 )
		tcMod scale 0.5 1
	}
}

menuback_blueish
{
	{
		map gfx/fx/detail/d_sand.tga
		rgbGen const ( 0.627451 0.666667 0.796079 )
		tcMod scroll 0.1 0.1
	}
	{
		map gfx/fx/detail/d_sand.tga
		blendfunc gl_dst_color gl_src_color
		rgbGen const ( 0.247059 0.803922 0.721569 )
		tcMod scroll -0.04 0.1
		tcMod scale -1.1 0.8
	}
	{
		map gfx/fx/detail/d_ice.tga
		blendfunc gl_dst_color gl_src_color
		tcMod scale 2 2
	}
	{
		map textures/sfx/logo256.png
		blendfunc filter
		tcMod scale 0.5 1
	}
}

boomzor
{
	deformVertexes autosprite
	{
		animmap 8 models/weaphits/rlboom/rlboom_1.png models/weaphits/rlboom/rlboom_2.png models/weaphits/rlboom/rlboom_3.png models/weaphits/rlboom/rlboom_4.png models/weaphits/rlboom/rlboom_5.png models/weaphits/rlboom/rlboom_6.png models/weaphits/rlboom/rlboom_7.png models/weaphits/rlboom/rlboom_8.png 
		blendfunc gl_one gl_src_alpha
		rgbGen wave inversesawtooth 0 1 0 8 
	}
	{
		animmap 8 models/weaphits/rlboom/rlboom_2.png models/weaphits/rlboom/rlboom_3.png models/weaphits/rlboom/rlboom_4.png models/weaphits/rlboom/rlboom_5.png models/weaphits/rlboom/rlboom_6.png models/weaphits/rlboom/rlboom_7.png models/weaphits/rlboom/rlboom_8.png models/weaphits/rlboom/rlboom_8.png 
		blendfunc gl_one gl_src_alpha
		rgbGen wave sawtooth 0 1 0 8 
	}
	{
		clampmap textures/oa/fiar.tga
		blendfunc add
		rgbGen wave inversesawtooth 0 1 0 1 
		tcMod rotate 77
		tcMod stretch sin 0.3 0.4 0 0.4 
	}
	{
		clampmap textures/oa/fiar2.tga
		blendfunc add
		rgbGen wave inversesawtooth 0 1 0 1 
		tcMod rotate 33
		tcMod stretch sin 0.8 -0.4 0 0.1 
	}
	{
		clampmap textures/oa/fiar.tga
		blendfunc add
		rgbGen wave inversesawtooth 0 1 0 1 
		tcMod rotate -17
		tcMod stretch sawtooth 0 1.2 0 0.5 
	}
	{
		clampmap textures/oa/fiar2.tga
		blendfunc add
		rgbGen wave inversesawtooth 0 1 0 1 
		tcMod rotate -77
	}
}

sprites/plasma1
{
	{
		clampmap sprites/plasmaa.tga
		blendfunc gl_src_alpha gl_one
		tcMod rotate -145
	}
	{
		clampmap sprites/plasmaa.tga
		blendfunc gl_src_alpha gl_one
		tcMod rotate 177
	}
}

bfgshot
{
	cull disable
	deformVertexes autosprite
	{
		clampmap textures/oafx/bfgfx.png
		blendfunc add
		tcMod rotate -700
	}
	{
		clampmap textures/oafx/bfgfx2.png
		blendfunc add
		tcMod rotate 54
	}
	{
		clampmap textures/oafx/bfgfx2.png
		blendfunc add
		tcMod rotate -14
	}
}

bfgsho
{
	cull disable
	deformVertexes autosprite
	{
		clampmap textures/oafx/bfgfx3.png
		blendfunc add
		tcMod rotate 64
	}
}

explode11
{
	{
		map textures/sfx/130boom/dpexplosion4_0000.png
		blendfunc add
	}
}

explode12
{
	{
		map textures/sfx/130boom/dpexplosion4_0001.png
		blendfunc add
	}
}

explode13
{
	{
		map textures/sfx/130boom/dpexplosion4_0002.png
		blendfunc add
	}
}

explode14
{
	{
		map textures/sfx/130boom/dpexplosion4_0003.png
		blendfunc add
	}
}

explode15
{
	{
		map textures/sfx/130boom/dpexplosion4_0004.png
		blendfunc add
	}
}

explode16
{
	{
		map textures/sfx/130boom/dpexplosion4_0005.png
		blendfunc add
	}
}

explode17
{
	{
		map textures/sfx/130boom/dpexplosion4_0006.png
		blendfunc add
	}
}

explode18
{
	{
		map textures/sfx/130boom/dpexplosion4_0007.png
		blendfunc add
	}
}

explode19
{
	{
		map textures/sfx/130boom/dpexplosion4_0008.png
		blendfunc add
	}
}

explode110
{
	{
		map textures/sfx/130boom/dpexplosion4_0009.png
		blendfunc add
	}
}

explode111
{
	{
		map textures/sfx/130boom/dpexplosion4_0010.png
		blendfunc add
	}
}

explode112
{
	{
		map textures/sfx/130boom/dpexplosion4_0011.png
		blendfunc add
	}
}

explode113
{
	{
		map textures/sfx/130boom/dpexplosion4_0012.png
		blendfunc add
	}
}

explode114
{
	{
		map textures/sfx/130boom/dpexplosion4_0013.png
		blendfunc add
	}
}

explode115
{
	{
		map textures/sfx/130boom/dpexplosion4_0014.png
		blendfunc add
	}
}

explode116
{
	{
		map textures/sfx/130boom/dpexplosion4_0015.png
		blendfunc add
	}
}

explode117
{
	{
		map textures/sfx/130boom/dpexplosion4_0016.png
		blendfunc add
	}
}

explode118
{
	{
		map textures/sfx/130boom/dpexplosion4_0017.png
		blendfunc add
	}
}

explode119
{
	{
		map textures/sfx/130boom/dpexplosion4_0018.png
		blendfunc add
	}
}

explode120
{
	{
		map textures/sfx/130boom/dpexplosion4_0019.png
		blendfunc add
	}
}

explode121
{
	{
		map textures/sfx/130boom/dpexplosion4_0020.png
		blendfunc add
	}
}

explode122
{
	{
		map textures/sfx/130boom/dpexplosion4_0021.png
		blendfunc add
	}
}

explode123
{
	{
		map textures/sfx/130boom/dpexplosion4_0022.png
		blendfunc add
	}
}

explode124
{
	{
		map textures/sfx/130boom/dpexplosion4_0023.png
		blendfunc add
	}
}

lightningBoltNew
{
	cull disable
	{
		animmap 30 textures/oafx/lbeam3.png textures/oafx/lbeam4.png textures/oafx/lbeam5.png textures/oafx/lbeam6.png textures/oafx/lbeam7.png textures/oafx/lbeam8.png textures/oafx/lbeam5.png textures/oafx/lbeam7.png 
		blendfunc add
		tcMod scale 0.5 1
		tcMod scroll -1 0
	}
	{
		animmap 40 textures/oafx/lbeam8.png textures/oafx/lbeam7.png textures/oafx/lbeam4.png textures/oafx/lbeam5.png textures/oafx/lbeam6.png textures/oafx/lbeam3.png textures/oafx/lbeam7.png textures/oafx/lbeam4.png 
		blendfunc add
		tcMod scale 0.2 1
		tcMod scroll -0.3 0
	}
}
