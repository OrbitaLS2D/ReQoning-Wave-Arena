// ReQoning Wave Arena: clean-room OrbitaL player model shaders (Pew Pew Productions).
// Red, blue, and bright (pm) heads add a rotating, pulsing iris shutter overlay.
models/players/orbital/head_red
{
	nopicmip
	{
		map models/players/orbital/head_red.png
		rgbGen lightingDiffuse
	}
	{
		clampmap models/players/orbital/iris_shutter.png
		blendFunc blend
		depthFunc lequal
		rgbGen lightingDiffuse
		tcMod rotate 65
		tcMod stretch sin 1 0.16 0 0.8
	}
}

models/players/orbital/head_blue
{
	nopicmip
	{
		map models/players/orbital/head_blue.png
		rgbGen lightingDiffuse
	}
	{
		clampmap models/players/orbital/iris_shutter.png
		blendFunc blend
		depthFunc lequal
		rgbGen lightingDiffuse
		tcMod rotate 65
		tcMod stretch sin 1 0.16 0 0.8
	}
}

models/players/orbital/pm_head
{
	nopicmip
	{
		map models/players/orbital/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/orbital/pm_head.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
	{
		clampmap models/players/orbital/iris_shutter.png
		blendFunc blend
		depthFunc lequal
		rgbGen identity
		tcMod rotate 65
		tcMod stretch sin 1 0.16 0 0.8
	}
}

models/players/orbital/pmu
{
	nopicmip
	{
		map models/players/orbital/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/orbital/pm_upper.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}

models/players/orbital/pml
{
	nopicmip
	{
		map models/players/orbital/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc GE128
		rgbGen entity
	}
	{
		map models/players/orbital/pm_lower.png
		blendFunc GL_ONE GL_ZERO
		alphaFunc LT128
		rgbGen identity
	}
}
