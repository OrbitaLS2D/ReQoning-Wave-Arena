// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

models/players/sergei/face
{
	cull disable
	{
		map models/players/sergei/face.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/face.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/skin
{
	cull disable
	{
		map models/players/sergei/skin.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/skin.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/hairs
{
	cull disable
	{
		map models/players/sergei/hairs.png
		rgbGen lightingDiffuse
		depthWrite
		alphaFunc GE128
	}
	{
		map models/players/sergei/hairs.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/facered
{
	cull disable
	{
		map models/players/sergei/facered.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/facered.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/skinred
{
	cull disable
	{
		map models/players/sergei/skinred.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/skinred.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/hairsred
{
	cull disable
	{
		map models/players/sergei/hairsred.png
		rgbGen lightingDiffuse
		depthWrite
		alphaFunc GE128
	}
	{
		map models/players/sergei/hairsred.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/faceblue
{
	cull disable
	{
		map models/players/sergei/faceblue.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/faceblue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/skinblue
{
	cull disable
	{
		map models/players/sergei/skinblue.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/skinblue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/hairsblue
{
	cull disable
	{
		map models/players/sergei/hairsblue.png
		rgbGen lightingDiffuse
		depthWrite
		alphaFunc GE128
	}
	{
		map models/players/sergei/hairsblue.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}

// RWA: herzog is the original blue Sergei skin, with its uniform recolored to the Grism indigo colors.

models/players/sergei/faceherzog
{
	cull disable
	{
		map models/players/sergei/faceherzog.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/faceherzog.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/skinherzog
{
	cull disable
	{
		map models/players/sergei/skinherzog.png
		rgbGen lightingDiffuse
	}
	{
		map models/players/sergei/skinherzog.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}

models/players/sergei/hairsherzog
{
	cull disable
	{
		map models/players/sergei/hairsherzog.png
		rgbGen lightingDiffuse
		depthWrite
		alphaFunc GE128
	}
	{
		map models/players/sergei/hairsherzog.png
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		tcGen environment 
		depthFunc equal
		alphaGen lightingSpecular
		detail
	}
}
