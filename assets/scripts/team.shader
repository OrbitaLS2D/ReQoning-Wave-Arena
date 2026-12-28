"team_icon/the fallen_red"
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/thefallen_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

"team_icon/the fallen_blue"
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/thefallen_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/thefallen_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/thefallen_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2

	}
}

team_icon/thefallen_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/thefallen_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2

	}
}

team_icon/intruders_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/intruders_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/intruders_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/intruders_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/crusaders_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/crusaders_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/crusaders_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/crusaders_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/pagans_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/pagans_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/pagans_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/pagans_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/stroggs_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/stroggs_red.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

team_icon/stroggs_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map team_icon/stroggs_blue.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

//RED AND BLUE by Kr3m

team_icon/^1RED_red
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map textures/ctf2/redteam01.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2

	}
}

team_icon/^4BLUE_blue
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map textures/ctf2/blueteam01.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2

	}
}

//redteam03 and blueteam03

textures/ctf2/redteam03
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map textures/ctf2/redteam03.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

textures/ctf2/blueteam03
{
	cull none
        surfaceparm nolightmap
        surfaceparm trans
        surfaceparm nomarks
	{
		map textures/ctf2/blueteam03.tga
		blendFunc Add
		rgbgen wave triangle 0.2 0.5 0 0.2
                  
	}
}

// RWA: additive floor/wall team logos used by included maps (e.g. oa_bases3plus3)

textures/ctf2/redteam01
{
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	polygonoffset
	{
		map textures/ctf2/redteam01.tga
		blendFunc Add
		rgbGen wave sin 1 .5 0 .2
	}
}

textures/ctf2/blueteam01
{
	cull none
	surfaceparm nolightmap
	surfaceparm trans
	surfaceparm nomarks
	polygonoffset
	{
		map textures/ctf2/blueteam01.tga
		blendFunc Add
		rgbGen wave sin 1 .8 0 .2
	}
}

// RWA: circular team decal logos used by included maps (e.g. oa_spirit3)

// RWA: match id shader functions.
textures/ctf2/redteam02
{      
        qer_editorimage textures/ctf2/redteam01.tga 	
	cull none
        surfaceparm alphashadow
        surfaceparm nomarks
	{
		map textures/ctf2/redteam01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
                  
	}
        {
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}

}

// RWA: match id shader functions.
textures/ctf2/blueteam02
{      
        qer_editorimage textures/ctf2/blueteam01.tga 	
	cull none
        surfaceparm alphashadow
        surfaceparm nomarks
	{
		map textures/ctf2/blueteam01.tga
		alphaFunc GE128
		depthWrite
		rgbGen identity
                  
	}
        {
		map $lightmap
		rgbGen identity
		blendFunc GL_DST_COLOR GL_ZERO
		depthFunc equal
	}

}
