# TODO

Open items. Short on purpose.

2. In-game test of 1.01: needs id `pak0`–`pak8`; not run as a full game by a person yet. Windows 64-bit exe cross-compiled but not run.
3. Controller analog look: untested on real hardware.
4. Vulkan start-failure fallback to OpenGL: untested in a real game.
5. cnq3 help system: merge into engine and cgame/game code, plus the help panel under the console. Add RWA's own client-side cvar and command help.
8. Better bots: strafe jumping and skilled movement. Check reusable GPL/MIT bot work first.
11. Skill-based team balance: later, balance or auto-join teams by skill, not only counts.
13. Start Server menu items for the ready-up and min/max player settings.
14. Menu design (later): on/off settings use on/off buttons; string or number settings keep a field or slider.
15. Ambient map sounds (`s_ambient`, done in code): Setup menu on/off button.
16. Build some maps; official maps go in a new `rwapak4-maps` pak.
17. Copy some OpenArena assets: models and their sounds, plus textures and assets OA-built maps need.
    Models: Beret Liz Grism Major Assassin Smarine Penguin Sergei Skelebot Neko. Check each license and credit it. Never copy id assets.
19. Create replacement textures, sounds, and similar assets for Q3/TA map compatibility. Never copy id assets.
    Our own Team Arena-style content goes in a new `rwapak5-ta` pak.
21. Multitourney (`mt`): port Ratmod Multitournament (several separate duels at once), always built in.
26. Tourney Arena (`ta`): round-based 1v1, all weapons, CA health/armor; winner stays, loser specs, next in queue joins.
29. View effects (done in code): menu damage flash on/off and kick slider.
31. Stats tracking: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log.
33. Unlagged (credit Ratmod): projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
34. rFT grapple: the hook attaches at the teleporter and pulls only to it.
35. Build planned modes: CA, `rwa`, FT, `ift`, `rft`.
    `rwa`: RA3-style, starts 1v1, max 3v3, die = spec. Freeze modes start at 2v2. `rft`: insta rail + gauntlet, rail jump, very fast hook.
    Insta modes (`iffa`, `itdm`, `ift`, `rft`, `ictf`) spawn no items except CTF flags.
37. Queue: slash commands `/afk` `/phone` `/food` `/here` (spec, leave queue, one console line to all; no auto AFK). Tags: `[AFK]`/`[FOOD]`/`[PHONE]` when away, `[S]` spectate only, `[n]` place in line. Maybe `/queue`, `/join`, "You're next" cp.
    Winner stays in `rwa` and Tourney Arena (with those modes; hook noted at G_CheckQueue).
38. Later: death backpack (Quake 1 style): one ammo pack holding all ammo plus the last weapon.
39. Mode defaults match the most popular settings for each mode (for xonstats/ReQWAstat).
43. Join cp lines: add "X joined the queue" and "X spectates"; use `g_redteam`/`g_blueteam` names when set. Add `cg_drawCenterPrint` (on/off, default 1, Preferences button) to hide all center prints.
44. Server auto-hop override: QL server cvar `pmove_AutoHop` (0 forces hold-to-hop off for everyone).

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.**
- **XPCTF** (Excessive Plus CTF): needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
