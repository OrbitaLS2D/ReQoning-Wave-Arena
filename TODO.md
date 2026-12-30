# TODO

Open items. Short on purpose.

1. Controller analog look: untested on real hardware.
2. Vulkan start-failure fallback to OpenGL: untested in a real game.
3. Skill-based team balance: later, balance or auto-join teams by skill, not only counts.
4. Menu design (later): on/off settings use on/off buttons; string or number settings keep a field or slider.
5. Build some maps; official maps go in `rwapak4-maps` (now holds the OpenArena maps).
6. Q3/Q3TA compat audio: 91 missing map/ambient sounds (list: `q3compat-reference/missing-audio.txt`). Never copy id assets.
7. Stats tracking: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log.
8. Unlagged (credit Ratmod): projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
9. rFT grapple: the hook attaches at the teleporter and pulls only to it.
10. Later: death backpack (Quake 1 style): one ammo pack holding all ammo plus the last weapon.
11. Mode defaults match the most popular settings for each mode (for xonstats/ReQWAstat).
12. Replace remaining sounds: TA weapon sounds (nailgun, chaingun) and other OpenArena sounds still in `assets/sound/`; repoint `james`/`janet` fallback voices to OA models.
13. Headshots.
14. Kill confirmed gametype collect skulls to confirm. Replaces harvester. See Call of Duty.
15. Compare movement code to get the Quake Live feel (compare to FnQL-game, later).
16. Intro audio: fix clicks and pops in `rwa_intro.RoQ` audio.
17. New player models (later): female Krokodylus **Caiman** (default) with **Sable** alt adapted from `liz` (use Xonotic `fricka` player sounds with `taunt1` as `taunt.wav`), and male Felari **Kael** (default) with **Onyx** alt adapted from `neko` (retro pilot-armor styling), each with standardized `red`, `blue`, `pm`, and `fb` skins and matching bots.
18. Praetor swim animation check and fix.
19. Clan Arena scoreboard widths for large scores.
20. OpenAL / HRTF audio scoping (statically linked, with UI controls).

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.**
- **XPCTF** (Excessive Plus CTF): needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
