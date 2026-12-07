# TODO

Open items. Short on purpose.

1. **Global MOTD on the connecting bar.** The bar reads `motd` from `updateInfoString` (`cl_motdString`), but `CL_RequestMotd` is compiled out (`#if 0`), so the bar is empty. Come back to this.
2. In-game test of 1.0.0 beta (needs id `pak0`–`pak8`; not run yet as a full game). The 64-bit Windows exe was cross-compiled but not run as a game.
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
13. Ready-up: when the QL-style `/ready` command is added (QL's command is `readyup`), it needs a minimum and a maximum player/team size together, plus a ready percentage, all gated by a warmup on/off cvar. The familiar Quake Live names, checked against the QL console guide, the euere.eu/ql cvar list, and the ioquakelive `g_main.c` registrations (not guessed), are:
    - `g_doWarmup` (0/1, default 1): warmup on or off. When it is 0, QL skips the ready-up phase and the match starts.
    - `sv_warmupReadyPercentage` (default 0.51): the share of playing players that must be ready before the match starts (`1` means everyone). This is the QL name; it is not `g_warmupReadyPercentage`.
    - `g_teamSizeMin` (default 1): minimum players on each team before warmup can advance (QL uses this with `g_teamForcePresent`).
    - `g_teamSizeMaximum` (default 0 = no limit): maximum team size. Extra players wait as spectators. QL's name for this is `teamsize` (also a QL callvote); RWA uses the Q3-style name.
    There is no `g_warmupMinPlayers` in those QL sources. These settings should also be Start Server menu items (later; see the menu note below).
14. Allowed call votes list: add `server_availablevotes`, a space-separated string of allowed `/callvote` types (for example `map mode kick`), like `server_availmodes`, instead of the all-or-nothing `g_allowVote`. This is separate from the end-of-match vote (`g_mapVote`).

15. Menu design (later work; do not build these menus now): on/off settings use on/off buttons like QL, Quake III, and CPMA; string or numeric/slider settings keep their string field or slider.

## Ideas (not planned yet)

- **XPCTF** (Excessive Plus CTF). Dropped from the current plan. The mode table still has an unavailable `xpctf` row. Open note from the weapon-stats research: Excessive Plus `excessive5.cfg` tunes RL and PG but leaves both out of the start weapon set; decide later whether to keep that or add them.
