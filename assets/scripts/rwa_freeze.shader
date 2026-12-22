// ReQoning Wave Arena Freeze Tag ice shell shader (uses shipped OpenArena GPL textures)
powerups/frozen
{
	deformVertexes wave 100 sin 1.5 0 0 0
	{
		map textures/oafx/quadshell.tga
		blendfunc add
		rgbGen const ( 0.45 0.85 1.0 )
		tcMod scroll 0.15 0.15
		tcGen environment
	}
	{
		map textures/oafx/inviso.tga
		blendfunc add
		rgbGen const ( 0.25 0.55 0.75 )
		tcMod rotate 25
		tcGen environment
	}
}
