// RWA_MENUBACK.SHADER
//
// RWA: 16:9 main menu / error menu background (title painted in).
// Drawn full window by UI_Refresh for showlogo menus. The "menuback"
// shader in gfx.shader uses the same art as a fallback if this one fails
// to load.

// RWA: the art is 2048x1024 (power of two, so the renderer never resamples
// it); it is drawn stretched to the window, so the 16:9 look is kept.

rwa_menuback
{
	nopicmip
	nomipmaps
	{
		map ui/assets/rwa_menuback.jpg
		rgbGen identity
	}
}

// RWA: the same arena art with the title painted out, behind every other
// full-screen menu (Setup, System, Preferences, Credits ...).
rwa_menuback_wordless
{
	nopicmip
	nomipmaps
	{
		map ui/assets/rwa_menuback_wordless.jpg
		rgbGen identity
	}
}
