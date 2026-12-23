# TODO

Open items. Short on purpose.

1. In-game test of 1.11 beta: needs id `pak0`–`pak8`; not run as a full game by a person yet. Windows 64-bit exe cross-compiled but not run.
2. Controller analog look: untested on real hardware.
3. Vulkan start-failure fallback to OpenGL: untested in a real game.
4. cnq3 help system: merge into engine and cgame/game code, plus the help panel under the console. Add RWA's own client-side cvar and command help.
5. Skill-based team balance: later, balance or auto-join teams by skill, not only counts.
6. Menu design (later): on/off settings use on/off buttons; string or number settings keep a field or slider.
7. Build some maps; official maps go in `rwapak4-maps` (now holds the OpenArena maps).
8. Q3/Q3TA compat audio: 93 missing map/ambient sounds (list: `q3compat-reference/missing-audio.txt`). Never copy id assets.
9. Tourney Arena (`ta`): round-based 1v1, all weapons, CA health/armor; winner stays, loser specs, next in queue joins.
10. Stats tracking: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log.
11. Unlagged (credit Ratmod): projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
12. rFT grapple: the hook attaches at the teleporter and pulls only to it.
13. Queue extras: maybe `/queue`, `/join`, "You're next" cp.
    Winner stays in `rwa` and Tourney Arena (with those modes; hook noted at G_CheckQueue).
14. Later: death backpack (Quake 1 style): one ammo pack holding all ammo plus the last weapon.
15. Mode defaults match the most popular settings for each mode (for xonstats/ReQWAstat).
16. Replace remaining sounds: TA weapon sounds (nailgun, chaingun) and other OpenArena sounds still in `assets/sound/`; repoint `james`/`janet` fallback voices to OA models.
17. Headshots.
18. Kill confirmed gametype collect skulls to confirm. Replaces harvester. See Call of Duty.
19. Compare movement code to get the Quake Live feel (compare to FnQL-game, later).
20. `ctf_compromise`: removed from the pools and arenas list for now; fix it so it is playable in both VQ3 and TA rules, then add it back.
21. Intro audio: fix clicks and pops in `rwa_intro.RoQ` audio.

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.**
- **XPCTF** (Excessive Plus CTF): needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
