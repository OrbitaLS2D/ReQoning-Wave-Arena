# TODO

Open items. Short on purpose.

1. Timeout/timein like QL: players or teams can pause the match for a limited time, and `!timeout`/`!timein` for admins.
    Calling one is a vote. Time in by vote (passes at 51%) or when 90% of players press ready, then a 3-2-1 countdown.
    HUD overlay (cgame) with the countdown and a ready board; spectators keep free movement.
    Server setting `g_allowTimeout 0/1` turns timeouts and time-ins on or off; add it to the server cfg example.
2. In-game (Esc) menu revamp in Quake Live style, after 1: one join/Current Match page with server info, MOTD and player lists; no loadouts.
    Admin tab by permission level using `!` commands. No Quake logo; use the RWA skull emblem.
    Tabs: Current Match, Call Vote, Admin, Add Bot (host/L5), Settings, Leave Server. `/quit` asks to confirm; add `/ragequit`.
3. Menu design (do with 2): Rename "Team/Enemy Models" to "Team Models". Merge model selection into the main-menu Player page (live model preview, model icons, skins). Switch menus to code-drawn buttons (no button art); delete each button image once unused. Revamp cleanup: remove the 59 unused UI images from the Jan 1 audit, and any image replaced by code drawing, with their load calls and shader entries. One slider style everywhere, matching the in-game sliders, including the color sliders (fx_ art; their knob is a hollow outline so the picked color shows through). Add Infected to the Practice menu.
4. oa_dm4 (A Bad Place): rockets can explode on the thin floor teleporter pads instead of teleporting. Fix the map's teleporters later (rebuild the AAS if the BSP is edited).
5. Bots: avoid lava/hazards, especially when thawing teammates in FT (they try to thaw teammates in lava).
6. End-of-game map vote: a map wins once more than half of human players vote for it. The map changes early once more than half of humans are ready, after a 5 s minimum; otherwise it times out at 25 s total, including the result display, and loads the leader, with ties picked at random. Bots don't count.
7. Intro audio: fix clicks and pops in `rwa_intro.RoQ` audio, and add the "pew" sound from `https://youtu.be/FDEg_yOIqAY` to the intro video (later).
8. Q3/Q3TA compat audio: 91 missing map/ambient sounds (list: `q3compat-reference/missing-audio.txt`). Never copy id assets.
9. ReQoning Kill Confirmed (`rkc`), plus an instagib version (`irkc`): reworks the hidden Harvester gametype, based on Call of Duty: Black Ops II Kill Confirmed (planned Dec 30, 2026).
    - Base rules: TDM (respawns, gauntlet + MG, QL spawn picking and respawn timing). No skull generator and no carrying skulls to a base.
    - Tag: each death by an enemy drops the victim's Harvester skull in their team color. One tag per player; dying again replaces the old tag. A tag vanishes after about 30 s if nobody picks it up.
    - Confirm: an enemy picks up the tag, and their team gets +1. Deny: a teammate picks it up, and nobody scores.
    - Suicides and falling deaths drop no tag and give -1, like TDM.
    - Personal points (BO2 divided by 25): +2 kill, +4 confirm, +1 when a teammate confirms your kill, +1 deny.
    - Win: team score limit 100 or a 10-minute timelimit (most confirms wins).
    - Domination becomes Kill Confirmed: revamp map dom tags (domination_point entities, 'dom' gametype keys) across maps as part of this work. Check the Threewave level requirements doc (docs/Threewave-Level-Requirements.pdf) for this work.
    - KC replaces the Harvester gametype code; remove all leftover Harvester-only code. Map pool = TDM-tagged maps (like CA).
    - After KC: retag shipped maps for the gametypes RWA actually ships (arenas.txt; if any .bsp entity edit, rebuild its .aas) and clean up the mappool files.
    - Skulls drop straight down (no inherited momentum, even from jump pads/mid-air); lost in void/lava/death zones; never teleport (incl. void teleports).
10. Unlagged (credit Ratmod): projectile lag compensation on server and client, capped at default 100 ms, server setting. Keep safe-once-teleported behavior and `MISSIONPACK` ifdefs.
11. Bot skill by level: 3 starts light strafe-jumping, 4 more, 5 strafes nearly everywhere; 3–5 mix weapons more and go for combo kills. Extra behavior, not harder. Bots should also pick team tasks smarter on their own in team games (who attacks/defends/escorts).
12. Wiki page for team tasks/orders (commands, what bots do, callouts). "harvest" becomes the KC collect-tags order.
13. Code cleanup: remove the `MISSIONPACK` ifdefs (always on in qagame/cgame, off in the engine) after inspecting each block so nothing breaks; delete the dead non-TA `#else` code. Check the engine copy of `bg_public.h`, which builds without it.
14. Controller analog look: untested on real hardware.
15. Vulkan start-failure fallback to OpenGL: untested in a real game.
16. Headshots.
17. Kill messages: several lines per kill type, picked at random (same line for every client and in demos). Include the Quake 1–3 originals and the ZDoom (Doom) lines for each matching weapon, plus new ones.
18. New player models (later): female Krokodylus **Caiman** (default) with **Sable** alt, built on `liz`'s md3 with `neko`'s breast jiggle added (use Xonotic `fricka` player sounds with `taunt1` as `taunt.wav`); male Felari **Kael** (default) with **Onyx** alt, built on `neko`'s md3, reshaped into a male body (flat, masculine chest and male proportions, no breasts or jiggle) (retro pilot-armor styling). Scale all of them correctly to the player bounding box (as done for OrbitaL). Each gets standardized `red`, `blue`, `pm`, and `fb` skins and matching bots. Also check and fix the Praetor swim animation.
19. Build some maps; official maps go in `rwapak4-maps` (now holds the OpenArena maps).
20. VoIP (research first): our Quake3e-based engine has no VoIP, so this means porting ioquake3's Opus VoIP if it's easy.
    Settings: push-to-talk in Controls, VoIP on/volume in Sound.
21. ReQPM (PQL-style movement) for the rest of the game, not just Infected (later). Movement names (decided Dec 30, 2026): ReQVM (ReQoning Vanilla Movement) is the QL-standard VQ3-style movement used in every mode except Infected zombies; ReQPM (ReQoning Pro Movement) is the PQL-style movement Infected zombies use. Still to do: use these names in the docs and anywhere movement is named in game.
22. Stats tracking and logging: everything QL, CPMA, and OSP track (pickups, per-weapon deaths/pickups/drops, returns, flag time, suicides, team kills, rounds, time frozen, OSP duel Wins/Losses). Stats panel uses server-sent stats, not a log. Later: OSP-style `games.log` stats lines plus a QL-style `zmq_stats` feed (Linux dedicated server only) for ReQWAstat; needs a stable player ID and an RWA mode to qlstats gametype mapping. Open: `zmq_rcon` not decided.
23. Skill-based team balance: later, balance or auto-join teams by skill, not only counts. Needs stats (22) and the ReQWaveStats site.
