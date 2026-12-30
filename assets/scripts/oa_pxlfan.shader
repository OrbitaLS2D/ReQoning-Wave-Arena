// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

textures/pxl_light/wsupprt1_noflare
{
	qer_editorimage textures/base_light/wsupprt1_12.tga
	q3map_lightimage textures/base_light/wsupprt1_12.tga
	surfaceparm nomarks
	q3map_surfacelight 100
	{
		map textures/base_light/wsupprt1_12.tga
		rgbGen identity
	}
}

textures/pxl_fx/jumpcircle1
{
	qer_editorimage textures/pxl_fx/jumpcircle.jpg
	surfaceparm nodlight
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull disable
	nomipmaps
	deformVertexes move 0 0 32 sawtooth 0 1 0 1.5 
	{
		clampmap textures/pxl_fx/jumpcircle.jpg
		blendfunc add
		tcMod stretch sawtooth 0.25 0.5 0 1.5 
		tcMod rotate 120
	}
}

textures/pxl_fx/jumpcircle2
{
	qer_editorimage textures/pxl_fx/jumpcircle.jpg
	surfaceparm nodlight
	surfaceparm noimpact
	surfaceparm nolightmap
	surfaceparm nonsolid
	surfaceparm trans
	cull disable
	nomipmaps
	deformVertexes move 0 0 32 sawtooth 0 1 0.5 1.5 
	{
		clampmap textures/pxl_fx/jumpcircle.jpg
		blendfunc add
		tcMod stretch sawtooth 0.25 0.5 0.5 1.5 
		tcMod rotate -120
	}
}

textures/pxl_fx/letter_a
{
	surfaceparm nolightmap
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm trans
	polygonoffset
	{
		map textures/pxl_fx/letter_a.png
		blendfunc blend
		rgbGen Vertex
	}
}

textures/pxl_fx/letter_b
{
	surfaceparm nolightmap
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm trans
	polygonoffset
	{
		map textures/pxl_fx/letter_b.png
		blendfunc blend
		rgbGen Vertex
	}
}

textures/pxl_fx/weaponbase_iconrl
{
	qer_editorimage textures/pxl_fx/weaponbase_spin_fx_rl.png
	q3map_lightimage textures/pxl_fx/weaponbase_spin_fx_rl.png
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm trans
	nomipmaps
	polygonoffset
	{
		clampmap icons/iconw_rocket.png
		blendfunc blend
		rgbGen wave sin 0.5 0.5 0 1 
		tcMod rotate -90
		tcMod stretch sawtooth 0.15 0 0 1 
	}
	{
		clampmap textures/pxl_fx/weaponbase_spin_fx_rl.png
		blendfunc blend
		tcMod rotate 90
	}
}

textures/pxl_fx/weaponbase_iconlg
{
	qer_editorimage textures/pxl_fx/weaponbase_spin_fx_lg.png
	q3map_lightimage textures/pxl_fx/weaponbase_spin_fx_lg.png
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm trans
	nomipmaps
	polygonoffset
	{
		clampmap icons/iconw_lightning.png
		blendfunc blend
		rgbGen wave sin 0.5 0.5 0 1 
		tcMod rotate -90
		tcMod stretch sawtooth 0.15 0 0 1 
	}
	{
		clampmap textures/pxl_fx/weaponbase_spin_fx_lg.png
		blendfunc blend
		tcMod rotate 90
	}
}

textures/pxl_fx/weaponbase_iconrg
{
	qer_editorimage textures/pxl_fx/weaponbase_spin_fx_rg.png
	q3map_lightimage textures/pxl_fx/weaponbase_spin_fx_rg.png
	surfaceparm nomarks
	surfaceparm nonsolid
	surfaceparm trans
	nomipmaps
	polygonoffset
	{
		clampmap icons/iconw_railgun.png
		blendfunc blend
		rgbGen wave sin 0.5 0.5 0 1 
		tcMod rotate -90
		tcMod stretch sawtooth 0.15 0 0 1 
	}
	{
		clampmap textures/pxl_fx/weaponbase_spin_fx_rg.png
		blendfunc blend
		tcMod rotate 90
	}
}
