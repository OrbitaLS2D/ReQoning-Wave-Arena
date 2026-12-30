// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

dflareShader
{
	{
		clampmap textures/flares/flarey.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -3
	}
	{
		clampmap textures/flares/flarey.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 7
	}
}

flareShader-glow
{
	{
		clampmap textures/flares/largeglow.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -3
	}
	{
		clampmap textures/flares/largeglow.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 7
	}
}

flareShader-wide
{
	{
		clampmap textures/flares/wide.png
		blendfunc add
		rgbGen Vertex
	}
}

textures/sfx/flameflare
{
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 57
	}
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -95
	}
}

textures/flares/lava
{
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 12
	}
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -5
	}
}

flareShader-lava
{
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 12
	}
	{
		clampmap textures/flares/lava.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -5
	}
}

flareShader-portal
{
	{
		clampmap textures/flares/portalflare.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 9
		tcMod stretch sin 0.5 -0.5 0 0.2 
	}
	{
		clampmap textures/flares/portalflare.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -17
		tcMod stretch sin 0 1 0 0.2 
	}
	{
		clampmap textures/flares/flarey.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 1
	}
}

flareShader-twilightflare
{
	{
		clampmap textures/flares/twilightflare.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate 12
	}
	{
		clampmap textures/flares/twilightflare.png
		blendfunc add
		rgbGen Vertex
		tcMod rotate -5
	}
}

flareShader-subtle
{
	{
		clampmap textures/flares/twilightflare.png
		blendfunc add
		rgbGen oneMinusVertex
		tcMod rotate 12
	}
}
