// OpenArena 0.8.8 shaders (GNU GPL v2), imported for RWA.
// May replace id Quake 3 shaders of the same name; RWA and Ratmod shaders are kept.

models/weapons2/shotgun/skinoa
{
	{
		map models/weapons2/shotgun/shotgun.png
		rgbGen lightingDiffuse
	}
	{
		map gfx/fx/spec/gunmetal.png
		blendfunc gl_dst_color gl_dst_alpha
		rgbGen lightingDiffuse
		tcGen environment 
		alphaGen lightingSpecular
		detail
	}
	{
		map gfx/fx/detail/d_met.png
		blendfunc gl_dst_color gl_src_color
		tcMod scale 8 8
		detail
	}
	{
		map models/weapons2/shotgun/shotgun.png
		blendfunc gl_dst_color gl_dst_alpha
		rgbGen const ( 0.329412 0.490196 0.505882 )
		alphaGen lightingSpecular
		detail
	}
}

models/weapons2/shotgun/shotgun_laser
{
	{
		map models/weapons2/shotgun/shotgun_laser.tga
		blendfunc add
	}
}
