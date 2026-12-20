# TODO

Open items. Short on purpose.

1. In-game test of 1.02 beta: needs id `pak0`–`pak8`; not run as a full game by a person yet. Windows 64-bit exe cross-compiled but not run.
2. Controller analog look: untested on real hardware.
3. Vulkan start-failure fallback to OpenGL: untested in a real game.
4. cnq3 help system: merge into engine and cgame/game code, plus the help panel under the console. Add RWA's own client-side cvar and command help.
5. Better bots: strafe jumping and skilled movement. Check reusable GPL/MIT bot work first.
6. Skill-based team balance: later, balance or auto-join teams by skill, not only counts.
7. Menu design (later): on/off settings use on/off buttons; string or number settings keep a field or slider.
8. Build some maps; official maps go in a new `rwapak4-maps` pak.
9. Create replacement textures, sounds, and similar assets for Q3/TA map compatibility. Never copy id assets.
   Our own Team Arena-style content goes in a new `rwapak5-ta` pak.
10. Multitourney (`mt`): port Ratmod Multitournament (several separate duels at once), always built in.
11. Tourney Arena (`ta`): round-based 1v1, all weapons, CA health/armor; winner stays, loser specs, next in queue joins.
12. Stats tracking: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log.
13. Unlagged (credit Ratmod): projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
14. rFT grapple: the hook attaches at the teleporter and pulls only to it.
15. Build planned modes: CA, `rwa`, FT, `ift`, `rft`.
    `rwa`: RA3-style, starts 1v1, max 3v3, die = spec. Freeze modes start at 2v2. `rft`: insta rail + gauntlet, rail jump, very fast hook.
    Insta modes (`iffa`, `itdm`, `ift`, `rft`, `ictf`) spawn no items except CTF flags.
16. Queue extras: maybe `/queue`, `/join`, "You're next" cp.
    Winner stays in `rwa` and Tourney Arena (with those modes; hook noted at G_CheckQueue).
17. Later: death backpack (Quake 1 style): one ammo pack holding all ammo plus the last weapon.
18. Mode defaults match the most popular settings for each mode (for xonstats/ReQWAstat).
19. Replace remaining id sounds: announcer (`first_excellent`, `first_impressive`, `first_gauntlet`, `prepare_team`, `flagret_red`/`blu`), TA weapon sounds (nailgun, chaingun), and repoint `james`/`janet` fallback voices to OA models.

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.**
- **XPCTF** (Excessive Plus CTF): needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
