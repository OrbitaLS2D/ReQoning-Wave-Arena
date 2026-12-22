// ReQoning Wave Arena grapple beam (off-hand hook): thin quad-style tube and flare
// Tube uses the shipped quad shell texture; the flare is an RWA-made starburst.
rwaGrappleTube
{
	nopicmip
	cull none
	{
		map textures/effects/quadmap2.tga
		blendfunc GL_ONE GL_ONE
		tcGen environment
		tcMod rotate 197
		tcMod scroll 1 .1
		rgbGen entity
	}
}

rwaGrappleFlare
{
	nopicmip
	cull none
	{
		clampmap gfx/misc/rwa_grappleflare.tga
		blendfunc GL_ONE GL_ONE
		tcMod rotate 673
	}
}
