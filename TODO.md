# TODO

Open items from the 0.3.3 work. Short on purpose.

1. **Global MOTD on the connecting bar.** The bar reads `motd` from `updateInfoString` (`cl_motdString`), but `CL_RequestMotd` is compiled out (`#if 0`), so the bar is empty. Come back to this.
2. In-game test of 0.3.4a (needs id `pak0`–`pak8`; not run yet). The 64-bit Windows exe was cross-compiled but not run as a game.
3. Controller analog look is untested on real hardware.
4. Vulkan start-failure fallback to OpenGL is untested in a real game.
5. Download progress still draws over the connecting picture.
6. Loading screen GAME DETAILS still shows Pure / Unlagged / cheats; the map name on the levelshot still ellipsizes.
7. An existing `rwaconfig.cfg` begins with `unbindall`, so the new `default.cfg` binds only apply after Defaults or with a new config.
8. Merge in cnq3 help system into the engine and cgame/game code. Also, the help panel under the console.
9. set sv_leveltimereset to 1 default and make perm and bg_evaluatetragectory fix in game code.
10. this is for movers bug if server on a long time.
