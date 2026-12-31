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
12. Replace remaining sounds: TA weapon sounds (nailgun, chaingun) and other OpenArena sounds still in `assets/sound/`; repoint `james`/`janet` fallback voices to OA models; redo RWA's flesh footsteps using `https://freesound.org/people/tothrec2/sounds/596538/` (check its license and credit requirements when we do it).
13. Headshots.
14. ReQoning Kill Confirmed (`rkc`), plus an instagib version (`irkc`): reworks the hidden Harvester gametype, based on Call of Duty: Black Ops II Kill Confirmed (planned Dec 30, 2026).
    - Base rules: TDM (respawns, gauntlet + MG, QL spawn picking and respawn timing). No skull generator and no carrying skulls to a base.
    - Tag: each death by an enemy drops the victim's Harvester skull in their team color. One tag per player; dying again replaces the old tag. A tag vanishes after about 30 s if nobody picks it up.
    - Confirm: an enemy picks up the tag, and their team gets +1. Deny: a teammate picks it up, and nobody scores.
    - Suicides and falling deaths drop no tag and give -1, like TDM.
    - Personal points (BO2 divided by 25): +2 kill, +4 confirm, +1 when a teammate confirms your kill, +1 deny.
    - Win: team score limit 100 or a 10-minute timelimit (most confirms wins).
15. ~~Compare movement code to get the Quake Live feel (compare to FnQL-game, later).~~ Done in 1.16 beta (Dec 30, 2026): QL standard VQ3 physics (ReQVM) and zombie PQL physics (ReQPM), with 1v1/mt duel settings and dev-only pmove locks.
16. Intro audio: fix clicks and pops in `rwa_intro.RoQ` audio, and add the "pew" sound from `https://youtu.be/FDEg_yOIqAY` to the intro video (later).
17. New player models (later): female Krokodylus **Caiman** (default) with **Sable** alt adapted from `liz` (use Xonotic `fricka` player sounds with `taunt1` as `taunt.wav`), and male Felari **Kael** (default) with **Onyx** alt adapted from `neko` (retro pilot-armor styling), each with standardized `red`, `blue`, `pm`, and `fb` skins and matching bots.
18. Praetor swim animation check and fix.
19. ~~Clan Arena scoreboard widths for large scores.~~ Fixed Dec 30, 2026 (all scoreboards: columns fit their widest values).

22. ~~Record the Infected announcer lines `sound/feedback/bite.ogg` ("BITE!") and `sound/feedback/infected.ogg` ("Infected").~~ Done in 1.16 beta (Dec 30, 2026, recorded by Pew Pew Productions).
23. ~~Make the `rott` zombie model for Infected (retail QL forces bones; zombies stay skelebot until then).~~ Done in 1.16 beta (Dec 30, 2026): `rott` is a zombie reskin of OrbitaL (textures and skins only, no menu icon), and Infected zombies are forced to `orbital/rott`.
24. Movement names (decided Dec 30, 2026): ReQVM (ReQoning Vanilla Movement) is the QL-standard VQ3-style movement used in every mode except Infected zombies; ReQPM (ReQoning Pro Movement) is the PQL-style movement Infected zombies use. Still to do: use these names in the docs and anywhere movement is named in game.

~~21. Record new round announcer lines.~~ Done Dec 30, 2026: all six recorded, processed and added to `assets/sound/feedback/`.

Where we left off (Dec 30, 2026): **v1.16-beta released and pushed** (scoreboard and EOG map vote rework, Vulkan/Wayland swapchain fix, QL round rules and countdowns, all 8 round and Infected announcer voice lines, Infected BITE icon and `rott` zombie skin, 1FCTF `dropflag` and flag physics, team balance, ammo respawn times, warmup weapons, Battle Suit, fire locks, TDM powerup drops, team marker sizing, QL standard movement / ReQVM and zombie PQL / ReQPM, dev-only cvar locks, and ruleset removal with TA flags only for `rctf` and `1fctf`). Next on the list: Praetor swim animation (18), intro audio clicks and adding the "pew" sound from `https://youtu.be/FDEg_yOIqAY` (16, later), Practice tourney Fight button, OpenAL/HRTF scoping (20), `islandctf` `.aas` bot file, using the ReQVM/ReQPM names in docs and game (24), `rkc`/`irkc` Kill Confirmed (14), PNG/OGG asset conversion (including deferred standalone JPGs), the Caiman/Sable and Kael/Onyx models (17), and redoing RWA's flesh footsteps using `https://freesound.org/people/tothrec2/sounds/596538/` (check license and credit requirements when done).
20. OpenAL / HRTF audio scoping (statically linked, with UI controls).

## Ideas (not planned yet)

- **Global MOTD on the connecting bar.**
- **XPCTF** (Excessive Plus CTF): needs more research.
- **Stats log and live feed (far future).** OSP-style `games.log` stats lines plus QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat. Needs a stable player ID and an RWA mode to qlstats gametype mapping.
  Open: `zmq_rcon` not decided.
