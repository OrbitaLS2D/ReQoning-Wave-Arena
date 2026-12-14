# TODO

Open items. Short on purpose.

2. In-game test of 1.0.1 beta: needs id `pak0`–`pak8`; not run as a full game yet. Windows 64-bit exe cross-compiled but not run.
3. Controller analog look: untested on real hardware.
4. Vulkan start-failure fallback to OpenGL: untested in a real game.
5. cnq3 help system: merge into engine and cgame/game code, plus the help panel under the console. Add RWA's own client-side cvar and command help.
6. Weapon select bar: `cg_weaponBarPosition` (archived), 0 = off, 1 = bottom center, horizontal (default), 2 = left side, vertical. Shows only on weapon switch, then fades; ammo count on each icon. Menu: Off/Bottom/Left choice.
7. Better team overlay (all team modes): teammates only, up to 9; row = status icon, short name, health/armor, weapon icon, location.
   Flag carrier row highlighted, dead dimmed; team-color see-through bar. Health/armor like `Orb 200/200` (blue over 100, else white/yellow/red), hidden in instagib; stay off the scoreboard.
   `cg_drawTeamOverlay`: 0 off, 1 top right, 2 bottom right, 3 bottom left, 4 top left; same five menu choices.
8. Better bots: strafe jumping and skilled movement. Check reusable GPL/MIT bot work first.
9. Hold-to-jump: holding +moveup keeps bunny hopping (QL auto-hop).
10. Team locking: lock teams once a match starts (CPMA/OSP `lock`/`unlock`).
    Open: CPMA/OSP captains and who may lock.
11. Skill-based team balance: later, balance or auto-join teams by skill, not only counts.
12. End-of-match stats panel (CPMA style): slides in at bottom left in 0.15 s; hides on Tab or when the auto-hide timer runs out (default 15 s). `+wstats` mid-match shows live stats. Every mode.
    Open: duel layout, one wide two-player panel or each player's own panel.
13. Start Server menu items for the ready-up and min/max player settings.
14. Menu design (later): on/off settings use on/off buttons; string or number settings keep a field or slider.
15. Ambient map sounds: client `s_ambient` (default 1, archived). 0 mutes speaker loop ambients and auto-triggered speaker one-shots; jump pads stay. Takes effect immediately.
    cgame only (`cg_ents.c`). Reuse Aftershock, X-Mod, OmegA-mod, ioquakezero filters with credit; OSP2 behavior reference only. Setup menu on/off button.
16. Build some maps.
17. Copy some OpenArena assets: models and their sounds, plus textures and assets OA-built maps need.
    Models: Beret Liz Grism Major Assassin Smarine Penguin Sergei Skelebot Neko. Check each license and credit it. Never copy id assets.
19. Create replacement textures, sounds, and similar assets for Q3/TA map compatibility. Never copy id assets.
20. Awards from Ratmod (GPL, credit the Ratmod creator): add all 29 Ratmod awards on top of stock; use Ratmod medal icons and announcer sounds.
    Kamikaze counts the TA holdable; post-death kamikaze counts as Dead Hand. Freezes count as kills for sprees and Revenge. Immortality off in round modes; round/instagib modes only get awards that can happen there. Counts on end-of-match scoreboard.
    Open: medal row or one-at-a-time display.
21. Multitourney (MT) mode: port Ratmod Multitournament (several separate duels at once), always built in.
22. Announcer.
23. Team markers like QL: through walls only a locator triangle and short name; triangle white/yellow/red by health. No distance fade.
25. HUD cleanup: menu font with drop shadow; white normal, yellow low, red critical; team-tinted icons. Flat 2D status bar, no 3D models. Keeps 640x480 scaling, no extra scale cvar. Remove `cg_drawAttacker`.
    Open: bottom-right overlay pushing powerup timers and held item; score box restyle.
26. Tourney Arena: round-based 1v1, all weapons, CA health/armor; winner stays, loser specs, next in queue joins.
27. Clan Arena: start holding the rocket launcher.
28. Chat in the cgame HUD: `cg_chatHeight` (default 8), `cg_chatTime` (ms, default 3000); `cg_teamChatHeight` default 8 (stock 0), `cg_teamChatTime` default 3000.
    Position top left or bottom left; bottom-left chat stacks above a bottom-left team overlay. Kill and system prints stay on engine notify lines.
29. View effects: `cg_bob` on/off over the bob cvars. Fix `cg_kickScale` (default 0) to scale kick strength.
    `cg_screenDamageAlpha` and `cg_screenDamageAlphaTeam` (0-255, default 200, 0 off). Menu: damage flash on/off, kick slider.
30. Short names: at most 5 letters/digits; default first 5 of the name. Set in menu or `/shortname`; stored as `shortName` userinfo. Used by team overlay and team markers.
31. Stats tracking: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log.
32. Kill feedback: QL-style hit beeps and kill beep ("ding"), with our own sounds (no QL sounds shipped).
    Open: settings and defaults.
33. Unlagged improvements (credit Ratmod): gauntlet lag rewind; teleporter prediction (`cg_predictTeleport`); make client `cg_projectileNudge` work.
    Projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
34. Projectiles through teleporters (Ratmod `G_TeleportMissile`): keep speed, rotate with exit, at most 3 teleports, own sound at both ends. Server toggle.
    Grapple hook (rFT only) attaches at the teleporter and pulls only to it.
35. Build planned modes: CA, `rwa`, iTDM, FT, iFT (rail + gauntlet), rFT (insta rail + gauntlet, very fast hook).
    Mode table: rename `fa` row to `rft`: insta rail + gauntlet, rail jump, very fast hook; drop the hook note on `ift`.
36. 2v2 Duel (`2v2`): CPMA 2v2 rules. 2 per team, 100/0, 15 min, 300 s overtime, weapon respawn 10 s, powerups 120 s; no player drops.
37. Queue for every gametype: tags `[n]` in line, `[S]` watching, `[AFK]` skipped; winner stays in Duel, `rwa`, and Tourney Arena.
38. Death backpack (Quake 1 style) in Duel, 2v2, MT, FFA, TDM, CTF, 1FCTF, FT: drop one ammo pack holding all ammo plus the last weapon, not the weapon itself.
39. Mode defaults match the most popular settings for each mode (for xonstats/ReQWAstat).
40. Frame-rate independent physics: port Ratmod/OA `pmove_float` (default 1, credit Ratmod/OA); keep `pmove_fixed` 0.
41. Remove team damage completely; no mode uses it.

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.** Bar is empty because `CL_RequestMotd` is compiled out (`#if 0`).
- **XPCTF** (Excessive Plus CTF). Dropped from the current plan; mode table still has an unavailable `xpctf` row.
  Open: needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
