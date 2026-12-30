// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

models/players/neko/hair_bl
{
	cull disable
	{
		map models/players/neko/hair_bl.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/neko/hair_spec.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/hair_rd
{
	cull disable
	{
		map models/players/neko/hair_rd.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/neko/hair_spec.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/hair
{
	cull disable
	{
		map models/players/neko/hair.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/neko/hair_spec.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/botm_bl
{
	cull disable
	{
		map models/players/neko/botm_bl.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
}

models/players/neko/botm_rd
{
	cull disable
	{
		map models/players/neko/botm_rd.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
}

models/players/neko/neko_blue
{
	{
		map models/players/neko/neko_blue.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/neko/neko_blue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/neko
{
	{
		map models/players/neko/neko.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/neko/neko.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/neko_luna
{
	{
		map models/players/neko/neko_luna.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/neko/neko_luna.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/neko_red
{
	{
		map models/players/neko/neko_red.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/neko/neko_red.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

// RWA: ankha is the original yellow/blue Neko skin; same shaders as the old blue ones.

models/players/neko/hair_ankha
{
	cull disable
	{
		map models/players/neko/hair_ankha.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
	{
		map models/players/neko/hair_spec.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/neko/botm_ankha
{
	cull disable
	{
		map models/players/neko/botm_ankha.png
		rgbGen lightingDiffuse
		alphaFunc GE128
	}
}

models/players/neko/neko_ankha
{
	{
		map models/players/neko/neko_ankha.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/neko/neko_ankha.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}
