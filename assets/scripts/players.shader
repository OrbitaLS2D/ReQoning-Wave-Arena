// RWA: CPMA-style brightskin (pm) shaders for the RWA player models.
// Alpha >= 128: tinted bright color (rgbGen entity); alpha < 128: natural texture color (rgbGen identity).

models/players/beret/pm
{
	nopicmip
	{
		map models/players/beret/pm_skin1.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/beret/pm_skin1.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/beret/pm2
{
	nopicmip
	{
		map models/players/beret/pm_skin2.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/beret/pm_skin2.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/liz/pmh
{
	nopicmip
	{
		map models/players/liz/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/liz/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/liz/pmu
{
	nopicmip
	{
		map models/players/liz/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/liz/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/liz/pml
{
	nopicmip
	{
		map models/players/liz/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/liz/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/grism/pm
{
	nopicmip
	{
		map models/players/grism/pm_enkiskin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/grism/pm_enkiskin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/oamajor/pmh
{
	nopicmip
	{
		map models/players/oamajor/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/oamajor/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/oamajor/pm
{
	nopicmip
	{
		map models/players/oamajor/pm_torso.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/oamajor/pm_torso.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/oamajor/pml
{
	nopicmip
	{
		map models/players/oamajor/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/oamajor/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/assassin/pm
{
	nopicmip
	{
		map models/players/assassin/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/assassin/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/assassin/pml
{
	nopicmip
	{
		map models/players/assassin/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/assassin/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/praetor/pmh
{
	nopicmip
	{
		map models/players/praetor/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/praetor/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/praetor/pm
{
	nopicmip
	{
		map models/players/praetor/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/praetor/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/praetor/pml
{
	nopicmip
	{
		map models/players/praetor/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/praetor/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/penguin/pm
{
	nopicmip
	{
		map models/players/penguin/pm_skin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/penguin/pm_skin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/sergei/pm
{
	nopicmip
	{
		map models/players/sergei/pm_skin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/sergei/pm_skin.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/sergei/pm_hair
{
	nopicmip
	cull disable
	{
		map models/players/sergei/pm_hair.png
		alphaFunc GE128
		rgbGen entity
	}
}

models/players/sergei/pmh
{
	nopicmip
	{
		map models/players/sergei/pm_face.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/sergei/pm_face.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/skelebot/pm
{
	nopicmip
	{
		map models/players/skelebot/pm_skin1.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/skelebot/pm_skin1.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/skelebot/pm2
{
	nopicmip
	{
		map models/players/skelebot/pm_skin2.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/skelebot/pm_skin2.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/neko/pm
{
	nopicmip
	{
		map models/players/neko/pm_neko.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/neko/pm_neko.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

// RWA: skirt texture uses alpha-cutout transparency, so one tinted pass that keeps the cutout.
models/players/neko/pml
{
	nopicmip
	cull disable
	{
		map models/players/neko/pm_botm.png
		alphaFunc GE128
		rgbGen entity
	}
}

// RWA: Neko hair brightskin; keeps the hair's alpha-cutout transparency.
models/players/neko/pm_hair
{
	nopicmip
	cull disable
	{
		map models/players/neko/pm_hair.png
		alphaFunc GE128
		rgbGen entity
	}
}
