// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

models/players/assassin/upper
{
	cull disable
	{
		map models/players/assassin/upper.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/assassin/upper.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/lower
{
	cull disable
	{
		map models/players/assassin/lower.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/assassin/lower.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/upper-blue
{
	cull disable
	{
		map models/players/assassin/upper-blue.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/assassin/upper-blue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/lower-blue
{
	cull disable
	{
		map models/players/assassin/lower-blue.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/assassin/lower-blue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/upper-red
{
	cull disable
	{
		map models/players/assassin/upper-red.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/assassin/upper-red.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/lower-red
{
	cull disable
	{
		map models/players/assassin/lower-red.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/assassin/lower-red.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/assassin/upper_ghost
{
	{
		map models/players/assassin/upper_ghost.png
		blendfunc blend
		rgbGen wave sin 0.8 0.2 0 0.5 
	}
	{
		map textures/effects/envmap2.png
		blendfunc add
		rgbGen wave sin 0.9 0.1 0 0.05 
		tcMod scroll -0.2 -0.05
		tcGen environment 
	}
}

models/players/assassin/lower_ghost
{
	{
		map models/players/assassin/lower_ghost.png
		blendfunc blend
		rgbGen wave sin 0.8 0.2 0 0.5 
	}
	{
		map textures/effects/envmap2.png
		blendfunc add
		rgbGen wave sin 0.9 0.1 0 0.05 
		tcMod scroll -0.2 -0.05
		tcGen environment 
	}
}
