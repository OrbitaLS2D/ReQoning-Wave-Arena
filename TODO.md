# TODO

Open items. Short on purpose.

1. **Global MOTD on the connecting bar.** The bar reads `motd` from `updateInfoString` (`cl_motdString`), but `CL_RequestMotd` is compiled out (`#if 0`), so the bar is empty. Come back to this.
2. In-game test of 1.0.1 beta (needs id `pak0`–`pak8`; not run yet as a full game). Dedicated-server function checks were run for 1.0.0 beta 1; that is not a full in-game test. The 64-bit Windows exe was cross-compiled but not run as a game.
3. Controller analog look is untested on real hardware.
4. Vulkan start-failure fallback to OpenGL is untested in a real game.
5. Merge in cnq3 help system into the engine and cgame/game code. Also, the help panel under the console.
6. Weapon-switch popup (weapon select bar): show each weapon's ammo count in small 9-point text at the bottom right of each weapon icon. Waiting on an example from the user.
7. Better team overlay (teammate health, armor, weapon, location): find the improved one the user remembers from Code3Arena or a similar Q3 modding tutorial site, then base ours on it if the license allows. Health and armor stay off the scoreboard.
8. Better bots: bots that can strafe jump (and generally move like skilled players). Check GPL/MIT bot work in other mods/engines for something reusable first.
9. Hold-to-jump: holding +moveup (jump) keeps bunny hopping automatically, like Quake Live (auto-hop), instead of needing to re-press jump on each landing.
10. Team locking: let teams be locked once a match starts (like CPMA/OSP `lock`/`unlock`), so players can't switch mid-match. Check how CPMA/OSP handle captains and who may lock first.
11. Skill-based team balance: later, balance or auto-join teams using player skill rather than only player counts.
12. End-of-match stats panel like CPMA: after the match, a per-player stats panel (score, kills, deaths, caps, assists, defends, returns, flag time; per weapon accuracy, hits/shots, kills, deaths; damage given/received; health and armor picked up) slides in from the right over the scoreboard, stays about 30 seconds, then slides back out to show the full scoreboard. The game already tracks per-weapon shots/hits/kills (`rwwstats`, duel weapon grid); extend that for all modes. Reference screenshots are kept outside the repo (user's CPMA 1.53 shots).
13. Start Server menu items for the ready-up and min/max player settings (see the menu note below).
14. Menu design (later work; do not build these menus now): on/off settings use on/off buttons like QL, Quake III, and CPMA; string or numeric/slider settings keep their string field or slider.
15. Ambient map sounds: add a client on/off cvar `s_ambient` (default 1, `CVAR_ARCHIVE`, not a cheat, not latched). Model it on CPMA/OSP, not Quake Live. When it is 0, mute `ET_SPEAKER` looping ambients (gongs, wind, and random map noises such as void/water and Threewave gongs on q3wcp2) and auto-triggered speaker one-shots (`CG_Speaker`). Jump pad sounds stay audible. Do not mute item hover, weapon ready/hum, missile loops, flight, music, announcer, jump pads, or use-triggered `EV_GENERAL_SOUND`/`EV_GLOBAL_SOUND`. Client-only; the server does not need to control it. The change should take effect immediately (loop sounds are re-added each frame); do not copy OSP's automatic `vid_restart` or QL's `snd_restart`/latch. Implement in cgame `cg_ents.c` (`CG_EntityEffects` and `CG_Speaker`), not the engine, so speaker entities can be distinguished from other loop sounds. Quake3e and RWA have no such cvar now. Reuse the GPLv2 filter from Aftershock (`code/cgame/cg_ents.c`, `cg_ambient` tested only against `ET_SPEAKER`) and X-Mod (`navgg/Quake-3-1.16n-extensions`, `s_ambient` name, same `ET_SPEAKER` test), and also skip `CG_Speaker` as OmegA-mod and ioquakezero do. Credit those projects. OSP2 has the same complete filter under `s_ambient`, but it is a reconstruction from OSP file analysis, so treat it as a behavior reference, not a source to copy. Also a Setup menu on/off button (see item 14). Sources: the [CPMA client settings guide](https://playmorepromode.com/guides/cpma-client-settings), the official OSP 1.03 [ClientReadme](https://games.square-r00t.net/downloads/quake/quakeIII/osp/Docs/osp-q3-ClientReadme.txt) and [history](https://games.square-r00t.net/downloads/quake/quakeIII/osp/Docs/osp-q3-History.txt) (0.99w, 21 Oct 2001: "CPMA's ambient stuff: s_ambient enable/disable of speaker entities"). QL is only a contrast: its [console guide](https://quakefour.net/ql/console_guide.htm) and the ESR client-options list mention flares/jumppads and require `s_restart` or a map load.
16. Build some maps.
17. Copy some OpenArena assets, not all: models and their sounds, and the textures and other assets that OA-built maps need, so maps built for OA stay compatible
Models: Beret Liz Grisim Major Assassin Smarine Penguin Sergei Skelebot Neko, Check each asset's license before copying, and credit it. Never copy id assets.
19. Create replacement textures, sounds, and similar assets for Quake 3 / Team Arena map compatibility. That compatibility is the only reason to use Q3/TA assets. Never copy id assets.
20. Use Ratmod assets such as medals, plus some of Ratmod's Unlagged updates ([ratoa_gamecode](https://github.com/rdntcntrl/ratoa_gamecode)). Check each asset's license before copying, and credit it. Never copy id assets.
21. Multitourney.
22. Announcer.
23. Team markers and teammate health/armor shown through walls, like Quake Live.
24. Crosshair health: color the crosshair by the player's health, like CPMA/OSP. OSP2 and OSP2-BE are id Limited Use; use them as a behavior reference only, not a source to copy.
25. HUD cleanup: restyle the HUD to match the current look and feel of the menus (font style, etc.).
26. Tourney Arena mode: round based 1v1 with all weapons; the loser specs and the winner stays; health and armor like Clan Arena (CA).
27. Clan Arena: the weapon you start holding is the rocket launcher (not the best, not the worst).

## Ideas (not planned yet)

- **XPCTF** (Excessive Plus CTF). Dropped from the current plan. The mode table still has an unavailable `xpctf` row. Open note from the weapon-stats research: Excessive Plus `excessive5.cfg` tunes RL and PG but leaves both out of the start weapon set; decide later whether to keep that or add them.


xonstats compatibility. stats website.
