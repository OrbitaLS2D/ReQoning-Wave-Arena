// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

models\weapons2\grapple\hookgun
{
	{
		map models/weapons2/grapple/hookgun.tga
		rgbGen lightingDiffuse
	}
}

models\weapons2\grapple\hook
{
	{
		map models/weapons2/grapple/hook.tga
		rgbGen lightingDiffuse
	}
	{
		map models/weapons2/grapple/hookspec.tga
		blendfunc gl_src_alpha gl_one
		rgbGen lightingDiffuse
		alphaGen lightingSpecular
		detail
	}
}
