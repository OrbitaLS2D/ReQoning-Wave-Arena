# Changelog

## Unreleased

- Admin system: added server owner (`reqserverowner` in server cfg/console, hidden from rcon, `cvarlist`, `serverinfo`, and all output; local in-process host is owner automatically), permission levels 0–5, and server-home files (`permcheck.txt`, `banlist.txt`, `aliases.txt`) with atomic writes and live re-reads. Bots never appear in admin files.
- Admin commands: added hidden chat/console `!` commands with issuer-only replies, level/owner protection, and `bg_help.h` entries: L0 (`!help`, `!myperm`, `!players`, `!checkban`, `!mappool`), L1 (protected), L2 (`!lock`/`!unlock`, `!mute`/`!unmute`, `!red`/`!blue`/`!spectate`/`!free`, `!switch`, `!shuffle`), L3 (`!kick` up to 1h or map end, `!yes`/`!no`, `!allready`, `!abort`, `!map` with close-match suggestions, `!teamsize`, `!slap`, `!slay`), L4 (`!ban` ID+optional IP, `!unban`, `!banlist`, `!alias`, `!setperm`, `!getperm`), L5 (`!rcon`, `!addbot`, `!removebot`), and owner-only `!moveid` (transfers level, aliases, and active bans keeping both old and new IDs banned in the same entry and removing the player). Added server `cp`, `ban`, `unban`, and `banlist` commands, and bare `/help` boxed console guide.
- Bans & vote-kick: unified bans into `banlist.txt` with one-time import and retirement of `filter.txt`/`sv_filter`/`filter`/`filtercmd` and `g_banIPs`/`g_filterBan`/`addip`/`removeip`/`listip`. Enforced vote-kick rules (L0–L3 cannot vote-kick L1+; L4 can vote-kick L1–L3 with "You were kicked by admin"; L5 can vote-kick everyone including other L5s except owner; owner is immune) and updated the disconnect UI to show a framed multi-line kick/ban reason and remaining time in words.
- Engine: added Ed25519 signed player IDs (using Monocypher 4.0.2, CC0-1.0/BSD-2-Clause) derived from `rwakey` in the home folder root, with automatic `rwakey.bak` backup/restore, a console warning before generating a new key, and the offline `/myid` command. Servers verify clients with a single-use random nonce on connect and on every map change (bots skip the check), lock `cl_guid` server-side to the verified ID, and retired `cl_guidServerUniq`.
- Protocol: bumped network protocol from 75 to 76 for the signed player ID handshake (older clients and servers cannot connect) and removed legacy Quake 3 protocol 66–71 compatibility (legacy server connections, compat netchan, and Q3 demo playback). New demos save as `.dm_76`, and demo playback and the Demos menu accept only RWA `.dm_75` and `.dm_76` demos.
- Engine: removed id's unused global MOTD code and its display on the connect screen, along with `cl_motd` and `cl_motdString`. The server MOTD (`g_motd`) is unchanged.
- Bot orders: the team task commands now match Quake Live. `taskOffense`, `taskDefense`, `taskPatrol`, `taskCamp`, `taskFollow`, `taskRetrieve` and `taskEscort` also tell your team in team chat, and the new `taskOwnFlag` says "I've got the flag!". The new `nextOrder` cycles a pending order and gives it after 3 seconds, `confirmOrder` gives it right away and `denyOrder` cancels it; the team leader gives the order to the whole team, otherwise it sets your own task. Your bot teammates react to your task (for example, more bots defend when you go on offense) and reply in team chat. Bots also answer "who is the leader", "I am the leader", "I quit being the leader" and "what is my job", and escort a teammate who says they have the flag.
- Bot team chat: in Capture the Flag and One Flag CTF, bots call out flag events in team chat, such as "I've got the enemy flag!", "Enemy has our flag! <player> is carrying our flag.", "Getting our flag back.", "Escorting <player>." and "Base under attack!". Each bot and each team has a short cooldown so the chat does not get spammy.
- Menus: the Team Orders entry is removed from the in-game menu, the Practice Esc menu and the Controls binds, as in Quake Live. The task and order commands can still be bound from the console. The unused single-player `spWin` and `spLose` commands are removed.
- Warmup: reaching the capture limit during warmup, for example with 8 captures in CTF, Instagib CTF, One Flag CTF or ReQoning CTF, no longer ends the match and starts the end-of-match map vote before anyone has readied up. The timelimit, fraglimit, roundlimit and capturelimit now only apply to the real match after ready-up, in every mode. Scores from warmup still reset when the match starts.
- End of match: Esc now opens the in-game menu during the end-of-match map vote, the Practice menu in Practice and the normal in-game menu on a server. Esc again closes it and returns to the vote. The scoreboard and the vote stay as they were.
- Bright skins (pm): Assassin, Beret, Grism, Neko, Major, OrbitaL, Penguin, Sergei and Skelebot now have white eyes, lenses or glowing eye sockets and shaded team-colored clothing, armor, hair and fur. Bare skin keeps its natural color, Neko keeps her untinted leopard spots, and OrbitaL keeps his animated shutter.
- Bright skins (pm): Praetor now has white goggle lenses and more consistent shaded armor; Liz now has white eyes and shaded team-colored scales, keeping her existing yellow chest and belly markings.
- Beret: added specular masks for the default, red, blue and headcrash skins, fixing the console warnings about missing specular textures and giving his gear a subtle shine.
- islandctf: added the missing bot navigation file so bots can play Capture the Flag on this map.
- OrbitaL: fixed the standing idle animation so both feet stay planted on the floor while the body sways.

## 1.17 beta — 2026-12-31

- Menus: regular sliders now reach both ends of their tracks, line up with each other on each settings page, and follow the mouse while holding and dragging. Damage Flash shows its actual value from 0 to 255, and all settings sliders show the same value they save.
- End-of-match screen: the map vote menu cannot be closed while the vote is running, and the scoreboard always stays visible during intermission. Each press of +wstats shows or hides only the stats panel, including while the vote menu has focus. A click or Esc can still dismiss the stats panel, and cg_wstatsTime still hides it automatically. To leave during the vote, click Leave Server twice on the right side of the vote panel, or use /disconnect or /quit in the console.
- Movement: jump pads no longer turn into a normal jump when holding jump. On straight-up pads with a rim or wall close by, such as mlca1's round pads, a player holding jump could brush the rim while rising; that counted as a step, and the step jump replaced the pad's launch with a normal jump. Steps now count only when the direct path is blocked, as in Quake Live.
- Demos: removed `g_synchronousClients` and the Create Server "Sync clients" option. Players always use normal asynchronous movement with client prediction, and demos, including single-player auto-recording, record without the old warning.
- Bots: Luna and Ankha load their own chat files (`bots/luna_t.c`, `bots/ankha_t.c`) instead of looking for their lines in `bots/Neko_t.c`, which caused "couldn't find chat" errors in the server console. Neko's chat file reference is now lowercase.
- Movement: in ReQVM, a player rising in the air (for example from a jump pad) must hold jump to step up onto a ledge or platform. Holding only forward no longer steps up while rising. This differs from Quake Live's default air steps; ReQPM (Infected zombies), falling, and walking up stairs are unchanged.

- Menus: the blinking arrow on a focused option in the Preferences, System and Controls rows now sits just left of that option's value. All menu TrueType text has the same drop shadow as the main menu.
- System > Network Rate is a pick list in KB/s: 10, 25 (default), 50, 90 and 100, which set rate to 10000, 25000, 50000, 90000 and 100000. If the current rate is not one of those, the row shows that value until a choice is picked.
- Freeze Tag: a frozen player can be pushed by weapon knockback again. Death had marked the body as not knockable, so later shots did not move it.
- Rebuilt the bot navigation files for ctf_compromise, oa_bases3plus3 and oa_bases3p3ta.
- Removed oa_bases3cl (map, bot navigation, levelshot, arenas.txt and map pools).
- Map pools: Some Bases (Improved) (oa_bases3plus3) is only in the ctf and ictf pools, and Some Bases (Improved TA) (oa_bases3p3ta) is only in the 1fctf and rctf pools.

- Redid the four flesh footstep sounds as heel-toe steps made from bare-foot recordings, keeping the tone and length of the previous flesh footsteps, and converted them to Ogg (sound/player/footsteps/flesh1-4.ogg).

- Fixed Practice Tourney Arena: clicking Fight did nothing because the match start commands exceeded the old 16 KB limit. Practice and Start Server now use the engine's 64 KB command buffer limit.

- Weapons now use more Quake Live standard values:
  - Machinegun damage is 5 in every mode (was 7 outside the team-deathmatch gametype), and its spread is 150 (was 200). Lightning gun damage is 6 (was 8); railgun damage is 80 (was 100).
  - Rocket speed is 1000 (was 900). BFG fires every 300 ms (was 200), with splash radius 80 (was 120) and speed 1800 (was 2000).
  - Shotgun uses Quake Live's fixed 20-pellet pattern: no center pellet, rings of 6, 6 and 8, outer spread 750 (was 800). The server and client use the same pattern.
  - Gauntlet reach is 48 units standing and 46 ducked (was 46).
  - Nailgun fires 10 nails of 12 damage (was 15 of 20), with spread 400 (was 500), speed 1000–2800 (was 555–2355) and a 4.5 s lifetime (was 10 s). Nails still do not bounce.
  - Chaingun damage is 8 (was 7). In ca, rwa, ta and rfa it fires like Quake Live's Heavy Machinegun: every 75 ms with spread 350 and no spin-up. In other modes it is Quake Live's chaingun: every 100 ms for the first 10 shots, then every 50 ms, with spread widening from 700 to 1400 (was a fixed 30 ms and spread 600).
  - Ammo, Scout, Doubler, and the grapple are unchanged.

- Weapons now do their base damage and knockback for every player, as in Quake Live by default: no 2x damage in ca, rwa, ta and rfa (a railgun hit does 80) and no 1.5x damage for Infected survivors. Hit sounds use the actual damage. The Guard rune no longer halves outgoing damage; as in Quake Live, it halves damage received by its holder.
- Handicap is fixed at 100 for all players and bots, and bots no longer get reduced health at lower skill levels. The server ignores the client's handicap value; an old saved handicap cvar is harmless.

- Hit feedback and view effects now follow Quake Live's damage kick timing and view bob, while keeping RWA's red damage flash and zoom. New options add floating damage numbers for your own hits, crosshair reactions to hits, a switch for underwater view warp, an optional vignette, and a see-through or repositioned first-person weapon. See the client cvar docs for values.

- Menus: Preferences, System and Controls use compact, consistent setting rows, smaller on/off switches and alternating row shading. Chat times are shown in seconds in Preferences; the cvars still use milliseconds. Screen effects are grouped together, and Crosshair has a Health Color switch. Hovering over a menu option with help shows a tooltip. Menu text is rendered at the screen's resolution, and menu backgrounds and controls use higher-resolution RWA artwork.

- The in-game ESC menu has Team / Enemy Models under Player. Player heads always match the body model and skin, for humans and bots, including forced team and enemy models; the separate head choice was removed from the menus.

## 1.16 beta — 2026-12-30

- Locked server settings for consistent games across servers: `g_warmup` 10, `server_teleportMissiles` 1, `bot_rocketjump` 1, `g_forcerespawn` 20, `pmove_fixed` 0, `pmove_msec` 8 and `pmove_float` 1. They can only change on a devmap or with `developer 1`; otherwise the game restores the locked value at map load and during play, and prints one console note. `pmove_AutoHop` is still admin-settable. Single player keeps its own countdown. Start Server and Skirmish no longer show or write the warmup, respawn and pmove controls, and menu-started games use `g_forcerespawn` 20. Saved old menu cvars have no effect.

- Removed the selectable item ruleset: the `g_ruleset` cvar, the `ruleset` vote, the `applyruleset` command, and the Ruleset choices in Create Server, Practice and the Call Vote menu. Map entity spawn flags are now hardcoded per mode, like in id's game: `rctf` and `1fctf` use Team Arena flags, and every other mode (including `ctf`, `ictf` and the other instagib modes) uses Quake 3 Arena flags. An old saved `ui_rulesetChoice` is harmless and can be deleted.

- Infected zombies (TODO 15): zombie movement now matches Quake Live's PQL profile. Ground acceleration is 15 (was 10), also in noclip, as in QL. Zombies use QL chain jump mode 3: for a jump less than 300 ms after the previous one, velocity is 385, or 323 for a step jump; from 300 ms to under 500 ms it falls from 385 toward about 312. The double jump now also waits the minimum time between jumps, and a jump pad uses it up, as in QL. The other PQL values were already in place. Survivors and all other modes keep standard VQ3 movement.

- Movement (TODO 15): movement now follows Quake Live's standard (VQ3-style) physics.
  - Jump pads: holding jump while riding a jump pad now lets you hop up onto the platform at the top instead of riding the full arc, as in QL. This comes from QL step jumps: steps are 22 units high (was 18), a rising player can step up onto a ledge, and holding jump then jumps off that step. Crouched players rising onto a step also jump again (crouch step jump). Stepping up in the air costs 3% of horizontal speed, as in QL.
  - Jumps: jump velocity 275 (was 270). A jump within 500 ms of the previous jump is boosted by up to 40%, more the sooner it follows (QL chained jumps). Jumps are at least 100 ms apart. The last-jump time reaches the client in a spare stat slot, so network protocol 75 and old .dm_75 demos are unchanged.
  - Bunny hop: running straight forward at or above run speed gains a little speed each move, tapering off at twice run speed (QL pmove_BunnyHop).
  - Slopes: speed lost to sliding along a slope is no longer restored, as in QL.
  - Knockback: QL per-weapon scales (LG 1.75, GL 1.10, PG 1.10, RL 0.90, RG 0.85; own rocket 1.10, own plasma 1.30) and a cap of 120 (was 200).
  - Rocket splash damage is 84 (was 100), as in QL, for both damage and knockback.
  - Weapon raise time 200 ms (was 250 ms), as in QL.
  - Water: swim speed 0.6 and wading speed 0.8 of run speed (were 0.5).
  - Falling damage: crouching no longer doubles it, and the thresholds are 42 and 62 (were 40 and 60), as in QL.
  - Crouching on slick ground accelerates at 1.4, as in QL.
  - Jump pads launch frozen players, as in QL, on the server and in client prediction.
  - Infected zombies: the PQL air strafe cap is 35 (was 30), as in QL.
  - 1v1 Duel and mt (ReQ1v1) use the QL duel factory settings: no bunny-hop boost, no crouch step jump, jumps 50 ms apart, swim 0.5 and wade 0.75. 2v2 uses standard QL movement and keeps its CPMA spawn and item rules.
  - Skirmish: the menu default for pmove_fixed is 0 (was 1), matching QL and the dedicated server. uie_pmove_fixed is marked read-only, but the engine drops that flag because the cvar is also archived, so a saved config that has uie_pmove_fixed 1 keeps 1 for skirmish games started from the menu.

- Infected rott zombie skin (TODO 23): Infected zombies (red team) now use OrbitaL with a new zombie-only `rott` skin instead of skelebot, forced client-side in `cg_players.c` the way retail QL forced its bones zombie skin. Survivors keep their own models with the default skin. `rott` is a reskin of OrbitaL: same meshes, new original textures `head_rott.png`, `upper_rott.png`, and `lower_rott.png` (512x512 RGB, like OrbitaL's default textures) with `head_rott.skin`, `upper_rott.skin`, and `lower_rott.skin`. It has rotted grey-green and purple-bruised flesh, torn flesh, exposed ribs, sternum, collarbones, spine, arm, leg, knuckle, and claw bones, and one milky eye plus one decayed eye. Infected uses the default-skin lookup for everyone, so no red or blue rott variants are needed, and the default head has no iris-shutter shader. There is no `icon_rott` image, and the player model and Team Enemy Models menus only list skins that have an `icon_` image, so rott cannot be picked in the menus. Art by Pew Pew Productions.

- Team markers: teammate triangles (including over flag carriers and frozen teammates) and dead-teammate skulls now use Quake Live's size and placement, the same as the Infected marker. Each icon sits with its bottom 48 units above the player or death point, is 24 world units wide, shrinks with distance, and is never smaller than 4 units on a 640x480 HUD. Previously the triangle was a fixed 12 units and the skull a fixed 20 units, centered 32 units above the death point. Names and health and armor numbers stay above the triangle at their previous text size. Artwork and colors are unchanged.

- Infected: a dead player now respawns instead of sitting out the round, and a dead survivor comes back as a zombie, as in QL (respawn after 2.1 s on attack, or forced 2.4 s later). Zombies see a new original brain icon marked "BITE!" (gfx/2d/infected/bite.png) over survivors only, as in QL. The icon follows the survivor through walls, shrinks with distance, and fades as the survivor moves faster, disappearing at 500 units/s. Scores never go below 0. The 15 minute timelimit is removed; the match ends on roundlimit (10 rounds), as in the QL factory. The QL announcer lines "BITE!" (to the zombies at round start) and "Infected" (when a survivor is infected) are wired to `sound/feedback/bite.ogg` and `sound/feedback/infected.ogg`; both are new Pew Pew Productions recordings, processed like the other announcer lines. Zombies use the new rott skin (see above).

- 1-Flag CTF: new `dropflag` command (QL) throws the carried flag 64 units ahead; it returns after 10 s if nobody picks it up. Dropped flags ride jump pads and teleporters, and a thrown flag can score in a `trigger_capturezone`. A suicide drops the flag instead of returning it.

- Team switching: with `g_teamForceBalance 1`, a player on a team can no longer switch to the other team while the teams are even, and once the countdown or match is running a joining spectator is put on the smaller team, as in QL.

- Ammo respawn: 40 s in FFA, Duel, ReQ1v1, 2v2 and TDM (QL default); 5 s in CTF, ReQoning CTF and 1-Flag CTF. Other modes unchanged.

- Warmup weapons: during warmup in FFA, Duel and TDM, players get every weapon the map places, with max ammo, as in QL.

- Battle Suit: QL rules. All damage except falling is cut to 25% (33% in CTF, ReQoning CTF, 1-Flag CTF and Instagib CTF); splash and falling damage are no longer fully blocked.

- Ready countdown: in all non-round modes, weapon fire is locked during the pre-match "3, 2, 1, Fight" countdown, on the server and in client prediction. Warmup itself stays free-fire.

- TDM: a dead player drops powerups such as Quad, as in QL. TDM loadouts are not added; TDM still starts with gauntlet + MG.

- Round modes, bug fixes: weapon fire is now locked after a round ends as well as during the countdown, on the server and in client prediction, so nobody (including a spectator following a teammate) sees shots or the LG beam between rounds. Followers now use the spectator movement type, as in QL.

- Round modes, spectating: an eliminated player can only follow living teammates and cannot free-float while any teammate is alive (`follow` with no argument, `team s`, `follow <name>` and free flight are all covered). Free-float is allowed only once the whole team is out. Real spectators still free-float normally.

- Round modes, announcer: the game now loads six new Pew Pew Productions announcer recordings from `sound/feedback/`: `red_wins_round.ogg`, `blue_wins_round.ogg`, `round_draw.ogg`, `round_over.ogg`, `round_begins_in.ogg` and `last_standing.ogg`. All six are now included and were processed with the same voice chain as the existing announcer (see `docs/voice-script.txt`). If a file is missing, the game falls back to its previous sound for that cue. Tourney Arena keeps "You win" / "You lose". "Round begins in" plays with 5 seconds left in a countdown, before three, two, one. "Round over" is used in Infected, as in QL. The last player on a side still sees "You are the last standing", and that side hears the last-standing line.

- Freeze modes: the timelimit is checked only when a round ends, so it no longer cuts a round short. A time-out tie is broken on health only, not armor.

- Round modes, countdowns: Round 1 now starts with QL's 10 second countdown after ready-up (players move but cannot fire, ending with Fight). Later rounds count down 10 seconds in Clan Arena, ReQoning Arena, Tourney Arena and Infected, and 4 seconds in Freeze Tag, Insta Freeze Tag, Freeze Arena and ReQoning Freeze.

- Clan Arena style modes: max health is the mode's starting health, so the 200 starting health no longer counts down, and armor no longer counts down (ReQoning Arena and Freeze Arena keep their 200 armor). Health above max only counts down while a round is in play.

- Freeze Tag (`ft`): players start with gauntlet and machine gun, as in QL; the shotgun is no longer a starting weapon. Insta Freeze Tag keeps rail and gauntlet.

- Freeze modes, all of them: a frozen body that falls, is crushed or telefragged is shattered at once, and one in lava, slime or the void is shattered after 5 seconds frozen. The body is removed instead of being moved to a spawn, and the player respawns alive after 2.1 seconds (on attack, or forced 2.4 seconds later) if a teammate is still alive, as in QL.

- Scoring: Clan Arena and ReQoning Arena give +1 per 100 damage to enemies. Freeze modes already scored +1 per freeze and -1 for a suicide or team freeze. In Infected, the victim of an enemy kill loses 1.

- Spawns, non-round modes (FFA, duel, TDM, CTF and others): spawn spots are ranked by the distance to the nearest live player, enemies count 1.5 times as far in team modes, and the spawn is picked at random from the best half (at least 3), as in QL. Respawning waits at least 2.1 seconds and is forced 2.4 seconds later.

- Vulkan on Wayland: with `r_fbo 1` and `r_ext_supersample 1`, the frame no longer draws into the top-left quarter of the window. When Wayland leaves the swapchain size undefined, the swapchain now uses the window size instead of the supersampled render size.

- End-of-match map vote: the mode of a vote card is drawn on its own line under the vote count, in cyan, instead of being added after the map name where long names clipped it. The vote panel is smaller, with 64x48 levelshots, smaller text, tighter spacing, and a shorter countdown line. It occupies y 384 to 480 (96 units), and the scoreboard and stats panel stop above it, leaving room for 16 players per side at full row height, spectators, and awards.

- Scoreboard, every mode: player rows are now at most 16 units tall (previously up to 24), shrinking to 14, 12 or 11 when needed. Text is 9.6 units, matching the 0.16 text scale of the QL reference's detailed end-of-match tables; the 16-unit row height matches its crowded fallback scoreboard. Duel card names, stats and weapon rows use the same smaller text. Each number column is at least as wide as its widest value (Score and Dmg 5 digits, the other counts 3 digits, Ping "CNCT"). The "Rdy" text is replaced by a translucent green check (`icons/ready_check.png`, 65% opacity) drawn over whatever is in the badge slot left of the name, so flags, bot skill icons and handicaps remain visible. On duel cards the check overlays the lower right of the player's head.

- Modes: renamed the display title of `ift` from "Instagib Freeze Tag" to "Insta Freeze Tag". The internal name `ift` is unchanged.

- Health icons `icons/iconh_yellow.png`, `iconh_green.png`, `iconh_red.png`, and `iconh_mega.png`: rebuilt the top point of the hexagon from the original images by copying intact pixels along the existing edges, keeping a crisp point and the original anti-aliasing, colors, PNG modes and 128x128 size. Everything outside the top point is unchanged.

- Scoreboard K/D: every mode now combines kills and deaths into one K/D column such as 11/12, wide enough for three-digit counts on each side. Freeze Tag modes show freezes/deaths in that column. Duel cards use the same combined line.
- End-of-match awards: each award count is drawn in white on a small translucent dark grey badge with a light edge over the lower-right corner of its medal, and the medals are packed closely together. The first medal starts after the measured width of the awards label.

- End-of-match stats: pressing +wstats toggles the stats panel off or on, including bringing it back after it was dismissed. The key also works while the map vote menu is open. The panel still appears automatically at the start of intermission, and Escape keeps its existing behavior.

## 1.15 beta — 2026-12-30

- Audio: OrbitaL uses Xonotic `reptilian` (`taunt1`), Praetor uses Xonotic `soldier` (`taunt3`), Grism uses Xonotic `marine` (`taunt3`), and Neko uses Xonotic `pyria-skadi` (`taunt3`). Remixed all 36 footsteps while keeping their original volume: `boot` is blended with Xonotic normal footsteps, `clank` and `mech` with Xonotic metal footsteps, and the other sets have minor edits. Removed the unused Neko `.ogg` files replaced by `.wav` files.

- Player fixes: scaled OrbitaL about 11.8% smaller so it fits inside the player bounding box, fixed OrbitaL's `head.md3` to stay within the vertex limit, and fixed Sergei's blue icon (`models/players/sergei/icon_blue.png`).

- Freeze modes: added MOD_THAW obituaries. Thawing a teammate prints "<player> was thawed by <helper>" and shows the helper "You thawed <player>"; an automatic thaw prints "<player> was auto-thawed". These replace the previous separate thaw messages. Thaws don't play the kill beep, add a dead-teammate marker, or record the helper as a killer. Freezing an enemy still shows "You froze <player>"; freezing a teammate now shows "You froze <player>, your teammate", followed by "Watch your fire!" unless it was a telefrag. Freezes still use the original weapon and environmental obituaries.

- Added OrbitaL, an original clean-room player model (`models/players/orbital/`, console name `orbital`) by Pew Pew Productions, with six skins: `default` (double iris fused into a dividing-cell shape), `eyedol` (deep mottled slate-grey skin with a clouded blind eye), `red`, `blue`, `pm` (bright), and `fb` (fullbright), each with its own 128x128 `icon_<skin>.png`. All images are PNG. The red, blue, and bright heads have an animated mechanical iris: `scripts/orbital_players.shader` adds a rotating, pulsing shutter overlay (`iris_shutter.png`) over the lens. The weapon tag sits in the right claw so all weapons are held properly, and `LEGS_SWIM` matches Klesk's upright swim angle, hip height, and synchronized kicks. OrbitaL uses Xonotic's `reptilian` player sounds. `CG_IsKnownModel` in `gamecode/code/cgame/cg_players.c` lists `orbital`, so its bright and fullbright skins are not replaced by the default model. The skin menu lists the skins as default, eyedol, red, blue, bright, fullbright.

- Added the bots OrbitaL (`model orbital`) and Eyedol (`model orbital/eyedol`), bringing the roster from 19 to 21 bots. Each has its own `assets/botfiles/bots/<name>_c.c`, `_i.c`, `_t.c`, and `_w.c`; the character, item, and weapon files follow Praetor's, and the chat files are new original lines. There are no bots for the red, blue, bright, or fullbright skins.

- Added snow and wood footstep surfaces matching Quake Live / FnQL: the snowsteps and woodsteps surface flags play four original footstep variations each (sound/player/footsteps/snow1-4.wav, sound/player/footsteps/wood1-4.wav), and bots can hear these footsteps.

- Replaced the grenade projectile (`models/ammo/grenade1.md3`) with an original CPMA-style rounded gunmetal capsule with a rich green band matching the grenade weapon icon (`models/ammo/grenade1.png`, `scripts/rwa_grenade.shader`).

- Recolored the plasma impact explosion (`models/weaphits/plasmaboom.png`, replacing the red-orange JPG) to blue matching the plasma projectile, and reduced the plasma wall mark radius from 16 to 10 so it matches the projectile size.

- Shortened medal reward display time from 3 seconds to 2 seconds and raised the medal queue from 10 to 16 (matching FnQL), so bursts of medals and their announcer calls play through faster without dropping extras.

- Renamed the Praetor model's bot from Smarine to Praetor, including its chat, arena, and Start Server entries.

- Linux release archives now include the `runserver.sh` dedicated server launcher.


- Player skin cleanup, alternate skin bots: added a bot for each of the 9 alternate skins: Ghost (`assassin/ghost`), Headcrash (`beret/headcrash`), Macho (`beret/macho`), Deimos (`grism/deimos`), Ankha (`neko/ankha`), Luna (`neko/luna`), Herzog (`sergei/herzog`), Skulldroid (`skelebot/skulldroid`), and Ember (`praetor/ember`). Each has an entry in `assets/scripts/bots.txt` with `model "<model>/<skin>"` and the skin name with a capital first letter as its display name, and its own `assets/botfiles/bots/<skin>_c.c`, `_i.c`, `_t.c`, and `_w.c`, copied from that model's bot files with the character name, chat name, and file references changed. Personality, item weights, weapon weights, and chat lines are the same as the model's bot. There are no bots for the red, blue, bright, or fullbright skins. The bot selection grid shows 16 bots per page, so the 19 bots use two pages, and each new bot's icon is its skin's `icon_<skin>` image. `docs/CREDITS.txt` notes the added bots.

- Player skin cleanup, space marine model renamed to praetor: renamed the `smarine` player model to `praetor`. `assets/models/players/smarine/` was renamed with git mv to `assets/models/players/praetor/`, and every `models/players/smarine/` path inside its `.skin` files, in `assets/scripts/oa_player_smarine.shader` (renamed to `oa_player_praetor.shader`), in the bright skin shaders in `assets/scripts/players.shader`, and inside `head.md3`, `upper.md3`, and `lower.md3` now says `models/players/praetor/`. The model loads its sounds from `sound/player/<model>`, so `assets/sound/player/smarine/` was renamed to `assets/sound/player/praetor/` to keep its own sounds. `scripts/bots.txt` now has `model praetor` for the existing bot, and that bot's files `smarine_c.c`, `smarine_i.c`, `smarine_t.c`, and `smarine_w.c` were renamed to `praetor_c.c`, `praetor_i.c`, `praetor_t.c`, and `praetor_w.c`, with the file references inside updated. The bot's display name stays `Smarine`, as do the `Smarine` entries in `scripts/arenas.txt` and the Start Server default bot name, because those name the bot, not the model. `CG_IsKnownModel` in `gamecode/code/cgame/cg_players.c` now lists `praetor`. `docs/CREDITS.txt` lists the new paths. Old saved configs that still have `model smarine` or `headmodel smarine` fall back to the default model; they are not rewritten, so choose praetor again in the player menu or set the model yourself.

- Player skin cleanup, space marine ember: renamed the space marine `orange` alternate skin to `ember`. `head_orange.skin`, `upper_orange.skin`, `lower_orange.skin`, and `icon_orange.png` were renamed with git mv to `head_ember.skin`, `upper_ember.skin`, `lower_ember.skin`, and `icon_ember.png`. The textures named for the skin, `h_heado.png`, `l_legso.png`, and `u_torsoo.png`, were renamed to `h_heade.png`, `l_legse.png`, and `u_torsoe.png`, and the ember `.skin` files and the matching shader entries in `assets/scripts/oa_player_smarine.shader` now name the new files. The images themselves are unchanged.

- Player skin cleanup, Beret cooldude: removed the hidden Beret `cooldude` chrome skin. Deleted `head_cooldude.skin`, `upper_cooldude.skin`, `lower_cooldude.skin`, `iconh_cooldude.png`, and `cooldude.png`, and removed the `models/players/beret/cooldude` shader entry, which only that skin used, from `assets/scripts/oa_player_beret.shader`. Nothing else referenced them.

- Player skin cleanup, Grism deimos: renamed the Grism `indigo` alternate skin to `deimos` as an homage to Doom. `head_indigo.skin`, `upper_indigo.skin`, `lower_indigo.skin`, `icon_indigo.png`, and the texture `indigo.png` were renamed with git mv to `head_deimos.skin`, `upper_deimos.skin`, `lower_deimos.skin`, `icon_deimos.png`, and `deimos.png`, and the three deimos `.skin` files now name `deimos.png`. No shader named the indigo texture. The image itself is unchanged.

- Player skin cleanup, Neko luna: the hidden Neko `old` skin is kept and renamed `luna`. `head_old.skin`, `upper_old.skin`, `lower_old.skin`, `neko_old.png`, and `iconh_old.png` were renamed with git mv to `head_luna.skin`, `upper_luna.skin`, `lower_luna.skin`, `neko_luna.png`, and `iconh_luna.png`; the luna `.skin` files and the `neko_old` shader in `assets/scripts/oa_player_neko.shader` now name `neko_luna`. The skin had only a head icon (`iconh_`), and the player menu lists a skin only when it has an `icon_` image, so a new `icon_luna.png` was made by cropping and scaling the head from `iconh_luna.png`. Also removed `assets/models/players/neko/NekoHairspec.png`, which no skin or shader used (the hair shaders use `hair_spec.png`).

- Player skin cleanup, Sergei blue and herzog: the original Sergei blue textures (`skinblue.png`, `faceblue.png`, `hairsblue.png`) were renamed with git mv to `skinherzog.png`, `faceherzog.png`, and `hairsherzog.png`, and new `head_herzog.skin`, `upper_herzog.skin`, and `lower_herzog.skin` point at them. Herzog is the original blue Sergei (same pale face, blue hair, and body), with only the blue uniform on `skinherzog.png` recolored to the colors of the Grism indigo uniform (hue about 208, saturation raised to match, shading kept, alpha unchanged); its face and hair are unchanged. `icon_herzog.png` is the old blue icon with only its clothing recolored the same way. The three blue shaders in `assets/scripts/oa_player_sergei.shader` were copied as `faceherzog`, `skinherzog`, and `hairsherzog`. The new Sergei blue team skin uses the red skin's textures: `faceblue.png` and `hairsblue.png` are copies of the red `facered.png` and `hairsred.png`, and `skinblue.png` is `skinred.png` with only the red uniform recolored to the true blue (hue 220), keeping the red skin's face, skin tones, and hair. `icon_blue.png` is the red icon with only its collar recolored to that blue. The new blue skin texture is RGB like `skinred.png`, so it has no separate alpha mask.

- Player skin cleanup, team colors: applied the approved proposed team recolors to the red and blue team skin textures of every player model, replacing each file in place under the same name (39 files). Red areas were shifted to the Q3 CTF red (hue 4) and blue areas to a true blue (hue 220); only the hue changed, and saturation, lightness, alpha, size, and image mode are unchanged. Neko's blue (`neko_blue.png`, `botm_bl.png`) is included, because the proposed Neko blue was the hue-220 shift of the blue already committed from the red skin, so it matches the other models' blue. Sergei's red textures are included; Sergei's blue is handled with the herzog stage. Team icons were not part of the proposed set and are unchanged.

- Player skin cleanup, team/enemy skin order: the Team Enemy Models menu now lists skins in the same order as the player model menu: default first, then alternate skins alphabetically, then red, then blue, then the bright (`pm`) skin, then the fullbright (`fb`) skin. `gamecode/code/q3_ui/ui_teamenemymodels.c` uses the same rank rules as the player menu instead of the old order (`pm`, `fb`, default, blue, red). Checked in game on Setup > Team Enemy Models for every model, both sides: Beret lists default, headcrash, macho, red, blue, bright, fullbright; Neko lists default, ankha, red, blue, bright, fullbright; Grism lists default, indigo, red, blue, bright, fullbright; Skelebot lists default, skulldroid, red, blue, bright, fullbright; Smarine lists default, orange, red, blue, bright, fullbright; Assassin lists default, ghost, red, blue, bright, fullbright.

- Player skin cleanup, Neko blue and ankha: the Neko blue team skin is now made from the red skin, with only the red clothing recolored to a true blue (hue 220) and the grey body kept. The original yellow-body/blue skin is kept as an alternate skin named `ankha`. The original `neko_blue.png`, `botm_bl.png`, `hair_bl.png`, and `icon_blue.png` were renamed with git mv to `neko_ankha.png`, `botm_ankha.png`, `hair_ankha.png`, and `icon_ankha.png`, and new `head_ankha.skin`, `upper_ankha.skin`, and `lower_ankha.skin` point at them. New `neko_blue.png`, `botm_bl.png`, and `hair_bl.png` were written under the blue names from `neko_red.png`, `botm_rd.png`, and `hair_rd.png`, and a new `icon_blue.png` was recolored from `icon_red.png` the same way, keeping the lips. `hair_rd.png` is greyscale, so the new `hair_bl.png` has the same pixels. Alpha channels are unchanged. `lower_default.skin` used `botm_bl.png` for the skirt, so it now names `botm_ankha.png` and the default skin looks the same. Copies of the three old blue shaders, named `hair_ankha`, `botm_ankha`, and `neko_ankha`, were added to `assets/scripts/oa_player_neko.shader` so the ankha textures keep the same alpha test and specular. Neko has no `iconh_` images for its listed skins, so no `iconh_ankha` was added.

- Player skin cleanup, skin order: the player model menu now lists skins as default first, then alternate skins alphabetically, then red, then blue, then the bright (`pm`) skin, then the fullbright (`fb`) skin. This is sort logic in `gamecode/code/q3_ui/ui_playermodel.c`, not renamed files. Grism lists default, indigo, red, blue, bright, fullbright. Skelebot lists default, skulldroid, red, blue, bright, fullbright. The team/enemy model menu was later changed to the same order; see the team/enemy skin order entry.

- Player skin cleanup, Neko: the 6 `upper_*.skin` files were left empty after the dead Hunter lines were removed, and the renderer rejects a `.skin` file that has no surfaces, so Neko failed to load ("Failed to load skin file: neko : default"). Each of those 6 files now has one line, `u_unused,models/players/neko/neko.png`, naming a surface that `upper.md3` does not have, so the skin loads and Neko's appearance is unchanged. The Hunter paths are not restored.

- Player skin cleanup, Skelebot: renamed the `metal` skin to `skulldroid`. Renamed `head_metal.skin`, `upper_metal.skin`, `lower_metal.skin`, and `icon_metal.png` to `head_skulldroid.skin`, `upper_skulldroid.skin`, `lower_skulldroid.skin`, and `icon_skulldroid.png`. The skin textures `skin1metal.png` and `skin2metal.png` carry the skin name, so they were renamed to `skin1skulldroid.png` and `skin2skulldroid.png`, and the three `.skin` files and the two shaders `models/players/skelebot/skin1metal` and `skin2metal` in `assets/scripts/oa_player_skelebot.shader` now name the new files. The image pixels are unchanged. No bot file or doc named the metal skin.

- Player skin cleanup, Grism: removed the `classic`, `classic_blue`, and `classic_red` skins and kept `indigo`. Deleted their 9 `.skin` files (`head_`, `upper_`, and `lower_` for `classic`, `classicblue`, and `classicred`), their icons `icon_classic.png`, `icon_classicblue.png`, and `icon_classicred.png`, and the textures only they used, `morphedg.png`, `morphed2.png`, and `morphedr.png` (15 files). No other skin, shader, bot file, or script references them.

- Player skin cleanup, Major: removed oamajor's broken `leth` skin, as decided: `upper_leth.skin`, `lower_leth.skin`, `head_leth.skin`, and `iconh_leth.png` (4 files). The leth skin had no `icon_leth` image, and its upper and lower skins named `models/players/oamajor/buh.tga`, which does not exist. No other file references the leth skin or `iconh_leth`. The shader `models/players/oamajor/buh` in `assets/scripts/oa_player_major.shader` was only used by leth and is left in place for now.

- Player skin cleanup, Neko: removed the dead Hunter part lines from Neko's `.skin` files, which named surfaces that Neko's models do not have. `upper.md3` has no surfaces, so the `u_arm` and `u_blade` lines (pointing at the missing `models/players/hnt/skin.tga` and `hnt/blade.tga`) were removed from the 6 `upper_*.skin` files, which are kept in place and are now empty. `lower.md3` has only the Skirt, Hair, Hands, and Body surfaces, so the `claws` line (pointing at the missing `models/players/neko/claw.tga`) was removed from the 6 `lower_*.skin` files. The remaining lines are unchanged.

- Cleaned up leftover uncommitted OpenArena asset work: kept the id-matching lowercase gauntlet skins (`models/weapons2/gauntlet/gauntlet1.tga`, `gauntlet2.tga`) and id's capitalized team icons (`team_icon/TheFallen_red.tga`, `TheFallen_blue.tga`, with `assets/scripts/team.shader` updated to match), and kept the alpha edits on `textures/base_floor/clang_floor3blava.tga`, `textures/base_floor/floor3_3dark_ow.tga`, and `textures/base_trim/dark_tin2.tga` that the compatibility shaders blend with. The other leftover edits (extra JPG/TGA sibling copies, rewritten OpenArena shader scripts, and other texture edits) were discarded, so OpenArena's scripts and textures stay as shipped.

- PNG preparation: the player model menu and the team/enemy model menu now find `icon_*` images as PNG, TGA, or JPG, listing each base name once, so player models still appear after their icons become PNG. Third-party TGA and JPG icons still work. In-game player icons are looked up as PNG before TGA. `screenshot levelshot` now saves `levelshots/<map>.png` instead of a TGA, in both the OpenGL and Vulkan renderers. The bitmap font config (`gfx/2d/bigchars.cfg`) was updated to name the `.png` font images in PNG stage 30.

- PNG stage 1: converted the 114 compatibility textures in `textures/base_door`, `base_floor`, `base_floor2`, `base_light`, `base_object`, `base_support`, and `base_trim` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 114 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 230 image references in `assets/scripts/oa_base_light.shader` and 9 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images.

- PNG stage 2: converted the 170 compatibility textures in `textures/base_wall`, `base_wall2`, `common`, `ctf`, `ctf2`, and `effects2` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 170 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 216 image references in 9 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPG `textures/common/pwclip.jpg` is left for the later JPG decision.

- PNG stage 3: converted the 155 compatibility textures in `textures/gothic_block`, `gothic_cath`, `gothic_ceiling`, `gothic_door`, `gothic_floor`, and `gothic_light` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 155 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 111 image references in 6 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images.

- PNG stage 4: converted the 166 compatibility textures in `textures/gothic_trim`, `gothic_trim2`, `gothic_wall`, `liquids`, `liquids2`, and `organics` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 166 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 50 image references in 6 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPGs in `liquids`, `liquids2`, and `organics` are left for the later JPG decision.

- PNG stage 5: converted the 126 compatibility textures in `textures/proto2` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 126 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 141 image references in 2 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images.

- PNG stage 6: converted the 164 compatibility textures in `textures/sfx`, `sfx2`, `skies`, `skies2`, `skin`, `stone`, and `tim` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 164 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 377 image references in `assets/scripts/ctf_unified.shader` and 18 compatibility shaders to `.png`, including the two `qer_lightimage` lines in `q3compat_sfx2.shader`; only the extensions changed. No MD3 model names these images. The standalone JPGs in `sfx`, `skies`, `skin`, and `stone` are left for the later JPG decision.

- PNG stage 8: converted the 80 compatibility map-object textures in `models/mapobjects` from `Skull` through `podium/podiumfx1b` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 80 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 75 image references in `q3compat/scripts/q3compat_mapobjects.shader` to `.png`; only the extensions changed. Changed the internal image names to `.png` in 4 MD3 models: `models/mapobjects/jets/jets01.md3`, `pipe/pipe02.md3`, `pipe/pipe02b.md3`, and `podium/podium4.md3` (surface and shader counts unchanged).

- PNG stage 9: converted the 62 compatibility map-object textures in `models/mapobjects` from `podium/podiumglo` through `xlamp/xlamp_red` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 62 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 47 image references in `q3compat/scripts/q3compat_mapobjects.shader` to `.png`; only the extensions changed. Changed the internal image names to `.png` in 3 MD3 models: `models/mapobjects/podium/podium4.md3`, `skel/xray.md3`, and `skel/xraybig.md3` (surface and shader counts unchanged).

- PNG stage 10: deleted the capital `models/mapobjects/Bitch/` folder and its 5 TGA files, which nothing references, and kept lowercase `models/mapobjects/bitch/`. Converted the 7 lowercase `bitch/` textures (`bitch`, `forearm`, `forearm01`, `forearm02`, `hologirl`, `hologirl2`, `orb`) from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 7 PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 7 image references in `q3compat/scripts/q3compat_mapobjects.shader` to `.png`; only the extensions changed. Changed the internal image name `models/mapobjects/bitch/hologirl.tga` to `.png` in `models/mapobjects/bitch/fembotbig.md3` (surface and shader counts unchanged). The `Bitch`/`bitch` case question is resolved.

- PNG stage 11: converted the 2 compatibility TGA images `gfx/misc/console01.tga` and `gfx/misc/sun.tga` to PNG in place, with the same base names and capitalization, and removed the TGA files. Both PNGs match the pixels the engine reads from the original TGAs, including alpha. Updated 3 image references in `assets/scripts/gfx.shader` and `assets/scripts/oa_iconsprites.shader` to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPGs `env/xnight2_*.jpg`, `gfx/misc/console02.jpg`, `gfx/misc/railcorethin_mono.jpg`, and `gfx/misc/raildisc_mono2.jpg` are left for the later JPG decision. With this stage, every TGA in the compatibility pak is converted.

- PNG stage 12: converted the 119 OpenArena textures in `assets/textures/acc_dm3`, `acc_dm5`, `amph-dm01`, `base_door`, `base_floor`, `base_light`, `base_support`, `base_trim`, `base_wall`, `base_wall2`, and `bubctf1` to PNG in place, with the same base names and capitalization. This covers 97 standalone TGAs and 22 JPG+TGA duplicate pairs, and both old files of each pair were removed. All 119 PNGs match the pixels the engine reads from the chosen source, including alpha. All 22 pairs took the TGA: `floor3_3dark_ow` and `dark_tin2` because the TGA has real alpha, and the other 20 because neither file has alpha. `dark_tin2` uses the alpha TGA, as decided. The alpha edits on `clang_floor3blava`, `floor3_3dark_ow`, and `dark_tin2` are kept. Updated 838 image references in 12 OpenArena shaders and 7 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPGs in these folders are left for the later JPG decision.

- PNG stage 13: converted the 173 OpenArena textures in `assets/textures/clown`, `common`, `cosmo_block`, `cosmo_floor`, `cosmo_light`, `cosmo_sfx`, `cosmo_trim`, `cosmo_wall`, `ctf`, `ctf2`, `czest2ctf`, `czest3ctf`, `desertfactory_metal`, `desertfactory_misc`, `desertfactory_signs`, and `detail` to PNG in place, with the same base names and capitalization. This covers 166 standalone TGAs and 7 JPG+TGA duplicate pairs, and both old files of each pair were removed. All 173 PNGs match the pixels the engine reads from the chosen source, including alpha. All 7 pairs took the TGA: `cosmo_sfx/decal2` because the TGA has real alpha, and `ctf/blue_telep2`, `ctf/red_telep2`, `ctf/test2`, `ctf/test2_r`, `ctf2/blue_banner02`, and `ctf2/red_banner02` because neither file has alpha. Updated 292 image references in 13 OpenArena shaders and `q3compat/scripts/q3compat_ctf2.shader` to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPGs in these folders are left for the later JPG decision.

- PNG stage 14: converted the 145 OpenArena textures in `assets/textures/dsi`, `effects`, `evil3_floors`, `evil8_base`, `evil8_fx`, `flares`, `gothic_block`, `gothic_button`, `gothic_ceiling`, `gothic_floor`, `gothic_light`, `gothic_trim`, `gothic_wall`, `khaooohs`, `liquids`, `mapobjects`, `mc-oa-dm02`, `mc-oa-dm04`, `nki`, `oa`, `oafx`, `oquartz`, and `organics` to PNG in place, with the same base names and capitalization. This covers 120 standalone TGAs and 25 JPG+TGA duplicate pairs, and both old files of each pair were removed. All 145 PNGs match the pixels the engine reads from the chosen source, including alpha. All 25 pairs took the TGA: `gothic_button/timbutton` because the TGA has real alpha, and the other 24 because neither file has alpha. `oafx/burnme` and `oafx/orangechrm_2` differ between the JPG and the TGA, and their references named the JPG; they now show the TGA pixels. Updated 491 image references in 39 OpenArena shaders and 11 compatibility shaders to `.png`, including the `q3map_surfacelight` line in `oa_clown2.shader` that names `timbutton`; only the extensions changed. No MD3 model names these images with an extension (`palmier/palm_leafs1.md3` names `leafs2` and `leafs3` without one). The standalone JPGs in these folders are left for the later JPG decision.

- PNG stage 15: converted the 90 OpenArena textures in `assets/textures/proto2`, `pulchr`, and `pxl_fx` to PNG in place, with the same base names and capitalization. This covers 22 standalone TGAs and 68 JPG+TGA duplicate pairs, and both old files of each pair were removed. All 90 PNGs match the pixels the engine reads from the chosen source, including alpha. All 68 pairs are in `proto2`, and each pair's JPG and TGA are pixel-identical, so each took the TGA. Updated 99 image references in 6 OpenArena shaders and 4 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images. The standalone JPGs in these folders are left for the later JPG decision.

- PNG stage 16: converted the 125 OpenArena textures in `assets/textures/sfx`, `sfx2`, `skies`, `skin`, `suction`, `symbols`, and `tim` to PNG in place, with the same base names and capitalization. This covers 101 standalone TGAs and 24 JPG+TGA duplicate pairs, and both old files of each pair were removed. All 125 PNGs match the pixels the engine reads from the chosen source, including alpha. All 24 pairs took the TGA: `sfx2/b_blur` because the TGA has real alpha, and the other 23 because neither file has alpha. Updated 623 image references in 13 OpenArena shaders and 3 compatibility shaders to `.png`; only the extensions changed. No MD3 model names these images with an extension (`czest2ctf/lamphang.md3` names `textures/sfx/flame2` without one). The standalone JPGs in these folders are left for the later JPG decision. With this stage, every TGA in `assets/textures` is converted.

- PNG stage 25: converted the 87 OpenArena player skins and icons in `assets/models/players/assassin`, `beret`, `grism`, `liz`, and `neko` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 87 PNGs match the pixels the engine reads from the original TGAs, including alpha. There were no JPG+TGA duplicate pairs. Updated 153 image references in 5 OpenArena shaders (`oa_player_assassin.shader`, `oa_player_beret.shader`, `oa_player_liz.shader`, `oa_player_neko.shader`, and `players.shader`) and 65 player `.skin` files to `.png`; only the extensions changed. No MD3 model names these images with an extension. The standalone JPG `models/players/beret/headcrash1.jpg` is left for the later JPG decision, and the `head_headcrash.skin` and `upper_headcrash.skin` references to it are unchanged. Skin references to images that do not exist (`neko/claw.tga`, `hnt/skin.tga`, `hnt/blade.tga`) are unchanged.

- PNG stage 26: converted the 78 OpenArena player skins and icons in `assets/models/players/oamajor`, `penguin`, `sergei`, `skelebot`, and `smarine` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 78 PNGs match the pixels the engine reads from the original TGAs, including alpha. There were no JPG+TGA duplicate pairs. Updated 126 image references in 5 OpenArena shaders (`oa_player_penguin.shader`, `oa_player_sergei.shader`, `oa_player_skelebot.shader`, `oa_player_smarine.shader`, and `players.shader`) and 53 player `.skin` files to `.png`; only the extensions changed. This includes `penguin/head_default.skin`, which named `models/players/penguin/skin.jpg` although only `skin.tga` existed, so it now names `skin.png`. No MD3 model names these images with an extension. Skin references to images that do not exist (`oamajor/buh.tga`) are unchanged. With this stage, every TGA in `assets/models/players` is converted.

- PNG stage 27: converted the 75 OpenArena model textures in `assets/models/ammo`, `flags`, `gibs`, `mapobjects`, and `powerups` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 75 PNGs match the pixels the engine reads from the original TGAs, including alpha. There were no JPG+TGA duplicate pairs. Updated 75 image references in 11 OpenArena shaders and `models/flags/flag.skin` to `.png`; only the extensions changed. Changed the internal image names to `.png` in 14 MD3 models: `models/ammo/rocket/rocket.md3`, `models/ammo/rocket/rocket_1.md3`, `models/ammo/rocket/rocket_2.md3`, `models/flags/b_flag.md3`, `models/flags/n_flag.md3`, `models/flags/r_flag.md3`, `models/gibs/abdomen.md3`, `models/gibs/arm.md3`, `models/gibs/chest.md3`, `models/gibs/fist.md3`, `models/gibs/foot.md3`, `models/gibs/leg.md3`, `models/gibs/skull.md3`, `models/mapobjects/fan/fan.md3` (same-length patches; each model still parses with the same surface and shader counts). The standalone JPGs `models/map/forklift.jpg`, `mapobjects/cosmoflash/fountain1.jpg`, `tele4_frame_glow.jpg`, `mapobjects/gargoyle/stoned.jpg`, `mapobjects/torch/torch.jpg`, `powerups/armor/shard.jpg`, and `shard_env.jpg` are left for the later JPG decision, so `forklift.md3` (which names `forklift.tga`), `torch.md3`, and `shard.md3` are unchanged.

- PNG stage 28: converted the 51 OpenArena model textures in `assets/models/weaphits` and `assets/models/weapons` to PNG in place, with the same base names and capitalization. This covers 43 standalone TGAs and 8 JPG+TGA duplicate pairs (`weaphits/rlboom/rlboom_1` through `rlboom_8`), and both old files of each pair were removed. All 51 PNGs match the pixels the engine reads from the chosen source, including alpha. None of the 8 `rlboom` pairs has real alpha, so each took the TGA; the JPG and TGA of each pair differ (JPG compression), and the shaders that animate them (`gfx.shader` and `oanew.shader`) named the `.tga` files, so they show the same pixels as before. Updated 37 image reference lines (83 references) in 7 OpenArena shaders (`gfx.shader`, `oa_weapon_bfg.shader`, `oa_weapon_chaingun.shader`, `oa_weapon_nailgun.shader`, `oa_weapon_proxbomb.shader`, `oa_weaponhits.shader`, and `oanew.shader`) to `.png`; only the extensions changed. No `.skin` file names these images. No MD3 model names these images with a converted extension (`weaphits/oldbullet.md3` names `models/weaphits/bullet1.tga`, and `gfx.shader` animates `bullet1.tga` through `bullet3.tga`, but those are standalone JPGs left for the later JPG decision). The 15 standalone JPGs in `weaphits` (`bfg01` through `bfg03`, `bfgboom`, `bullet1` through `bullet3`, `electric`, `glboom`, `newexplo1`, and `plasmaboom`) stay JPG.

- PNG stage 29: converted the 54 OpenArena weapon textures in `assets/models/weapons2` from TGA to PNG in place, with the same base names and capitalization, and removed the TGA files. All 54 PNGs match the pixels the engine reads from the original TGAs, including alpha. There were no JPG+TGA duplicate pairs. Updated 55 image references in 13 OpenArena shaders to `.png`; only the extensions changed. No `.skin` file names these images. Changed the internal image names to `.png` in 6 MD3 models: `models/weapons2/grenadel/fgrenadel.md3`, `models/weapons2/grenadel/grenadel.md3`, `models/weapons2/grenadel/grenadel_1.md3`, `models/weapons2/grenadel/grenadel_2.md3`, `models/weapons2/shells/m_shell_2.md3`, `models/weapons2/shells/s_shell_2.md3` (same-length patches; each model still parses with the same surface and shader counts). The 11 standalone JPGs in `weapons2` (`f_grenadel`, `grenadel/f_plasma`, `f_lightning`, `f_machinegun`, `f_machinegun3`, `plasma/f_plasma`, `f_railgun2`, `f_railgun3`, `f_rocketl`, `shotgun_laser`, and `shotgun_spec`) are left for the later JPG decision. With this stage, every TGA under `assets/models` is converted.

- PNG stage 30: converted the 119 OpenArena TGA images in `assets/gfx` (including the bitmap font images `bigchars`, `bigchars_16`, `bigchars_32`, and `bigchars_64`) and `assets/sprites` to PNG in place, with the same base names and capitalization, and removed the TGA files. 118 PNGs match the pixels the engine reads from the original TGAs, including alpha; 39 of these TGAs carry TGA 2.0 metadata that makes Pillow drop their alpha, and the engine-read alpha is kept. The splash sprites `sprites/splash2` through `splash6` follow the top-down flag in their TGA headers, as decided, so they are flipped vertically compared with how the engine showed them before (the engine ignores that flag). Updated 212 image references in 23 OpenArena shaders and `q3compat/scripts/q3compat_mapobjects.shader` to `.png`; only the extensions changed. Updated `assets/gfx/2d/bigchars.cfg` to name the three `.png` font images, because `CG_LoadFont` checks that the exact file exists. Changed the cgame references `gfx/2d/net.tga`, `gfx/2d/defer.tga`, `gfx/2d/colorbar.tga`, and `gfx/2d/rwa_marker_tri.tga` to `.png` (`net` and `colorbar` are standalone JPGs for now and still load through the renderer's fallback). No MD3 model names these images. The 9 standalone JPGs in `gfx` (`backtile`, `colorbar`, `net`, `black`, `bullet_mrk`, `flare`, `lightning3`, `teleportEffect2`, and `tracer2`) are left for the later JPG decision.

- PNG stage 31: converted the OpenArena icons in `assets/icons` and the team icons in `assets/team_icon` to PNG in place, with the same base names and capitalization. 80 standalone TGAs became PNG, and all 80 PNGs match the pixels the engine reads from the original TGAs, including alpha. The 7 icons that already had a PNG beside a TGA (`icona_blue`, `icona_red`, `icona_white`, `iconb_blu`, `iconb_blue`, `iconb_red`, and `iconb_white`) keep their existing PNG unchanged, because each PNG is pixel-identical to its TGA as the engine reads it, alpha included; the TGA copies were removed. Updated 107 image references in 5 OpenArena shaders (`gfx.shader`, `uie_icons.shader`, `team.shader`, `oa_iconsprites.shader`, and `oa_pxlfan.shader`) to `.png`; only the extensions changed. Changed the cgame reference `icons/rwa_skull_dead.tga` to `.png`. No MD3 model names these images.

- PNG stage 32: converted the 38 OpenArena TGA images in `assets/menu/art` (`fx_base`) and `assets/menu/medals` (the 37 medals, converted only, not redrawn) to PNG in place, with the same base names and capitalization, and removed the TGA files. All 38 PNGs match the pixels the engine reads from the original TGAs, including alpha. There were no duplicate pairs. Updated 43 image references in `assets/scripts/gfx.shader` and `assets/scripts/rwa_menu.shader` to `.png`; only the extensions changed. No MD3 model names these images. The two standalone JPGs `ui/assets/rwa_menuback.jpg` and `ui/assets/rwa_menuback_wordless.jpg` are left for the later JPG decision. The cgame references to `ui/assets/statusbar/*`, `ui/assets/sizecursor.tga`, and `ui/assets/selectcursor.tga`, and the `oa_newmenu2.shader` references to `ui/assets/loading.tga` and `ui/assets/ingame.tga`, name images that are not shipped; they are left unchanged.

- PNG stage 33: converted the OpenArena levelshots in `assets/levelshots` to PNG in place, with the same base names and capitalization. 39 standalone TGA levelshots became PNG, and those 39 PNGs match the pixels the engine reads from the original TGAs. The 10 JPG+TGA pairs whose JPG and TGA show different pictures (`czest3ctf`, `delta`, `oa_bases3`, `oa_ctf2`, `oa_ctf4ish`, `oa_shouse`, `oa_spirit3`, `oasago2`, `ps37ctf2`, `pul1ctf`) use the JPG picture, as decided; both old files of each pair were removed, and each PNG matches its JPG pixels. Nine of those JPGs are larger than the 128x128 TGA; `ps37ctf2` is 128x128 in both files, and its JPG is the brighter picture. The levelshot names built with `.tga` in `ui_servers2.c` (server browser), `ui_startserver_mapsel.c` (map select), and `ui_startserver_custommaps.c` (custom maps, two places) now use `.png`. The other levelshot paths (`ui_startserver.c`, `ui_eom_mapvote.c`, and cgame `cg_info.c`) already use names without an extension. The renderer tries PNG, then TGA, then JPG when the named file is missing, so third-party maps that ship TGA or JPG levelshots still show them. No shader or MD3 model names levelshots with an extension. The 21 standalone JPG levelshots are left for the later JPG decision.

- PNG stage 34: converted the 6 OpenArena skybox TGA images `assets/env/plasky/plasky_{bk,dn,ft,lf,rt,up}.tga` to PNG in place, with the same base names and capitalization, and removed the TGA files. All 6 PNGs match the pixels the engine reads from the original TGAs. There were no TGA pairs. The sky shader names `env/plasky/plasky` without an extension, and the renderer builds each face name with `.tga` and then falls back to PNG, so no shader or code change was needed. The 48 standalone skybox JPGs in `assets/env` are left for the later JPG decision. With this stage, no TGA game images remain in `assets/` or `q3compat/`.

- Where we left off (Dec 30, 2026): the 1.15 beta release was reposted with the medal timing, plasma impact, grenade projectile, snow and wood footstep, OrbitaL v3 with the Eyedol skin, OrbitaL and Eyedol bots, and MOD_THAW changes folded into 1.15 beta. The last pushed work before the repost was the MOD_THAW obituaries and the Freeze Tag teammate freeze center-print. The 1.15 beta release now includes the OrbitaL bounding-box scaling, OrbitaL head vertex fix, Sergei blue icon fix, Xonotic player voices (OrbitaL `reptilian`, Praetor `soldier`, Grism `marine`, Neko `pyria-skadi`), and remixed footsteps. The last cleanup removed Neko's unused duplicate `.ogg` files. Next queued items: Praetor swim animation, Clan Arena scoreboard widths, OpenAL/HRTF scoping, and deferred standalone JPG conversion.

- Setup > System is still one page, now in three columns: VIDEO (Graphics Settings, Renderer, Video Mode, Fullscreen, VSync, Max FPS, Brightness, Map Overbright, Screen Size, Color Depth, GL Extensions), QUALITY (Lighting, Geometric Detail, Texture Detail, Texture Quality, Texture Filter, Anisotropy, Framebuffer, Anti-Aliasing, Supersampling, Bloom, HDR, Render Scale, Dynamic Lights, High Quality Sky), and SOUND (Effects Volume, Music Volume, Sound Quality, Doppler, Mute Unfocused, Mute Minimized) with NETWORK under it (Rate, Snaps, Max Packets, Allow Download). Max FPS moved from Network. Every option on the page waits for Accept. Back, Escape, and leaving the page discard changes that were not accepted. Accept writes them and runs at most one restart. The sliders keep their original appearance and can now be dragged by holding the left mouse button, as with the Player Setup color slider. Framebuffer (`r_fbo`) is an On/Off row above Anti-Aliasing and is not turned on automatically. Anti-Aliasing, Supersampling, Bloom, HDR, and Render Scale stay greyed out unless the pending Framebuffer value is On; turning Framebuffer off greys them again and keeps their values.

- Setup > System > Sound now has **Mute Unfocused** and **Mute Minimized** On/Off rows. Accept applies them without a restart; Back discards pending changes.

- The connecting screen now overlays its centered text on the full-screen wordless menu background, without the framed picture or the bottom bar whose line crossed the connection message. The divider under the server address and the map loading screen are unchanged.

- Added a commented, editable Linux dedicated server launcher, `runserver.sh`, with options for the port, first map and mode, and extra launch arguments. `make ded`, `make install` and plain `make` install it as an executable in the game folder only if it is missing, keeping an edited copy. The Linux release archives include it starting with 1.15 beta.

- Colored Unix/Linux terminal output now shows all in-game colors, including extended colors (`^8`, `^9`, uppercase and lowercase letter codes, and console help colors), and plain terminal output strips all of them. Player info lines reset the terminal color at each `\` separator.

- Dedicated server chat output now uses the in-game chat colors: green for normal chat, cyan for team chat, and magenta for private messages, regardless of the player's name color.

- `ttycon_ansicolor` now applies live when changed at the terminal and defaults to `1`, showing colors. With `0`, Unix/Linux terminal output is plain text without color codes. Redirected terminal output is also plain text. The in-game console and `qconsole.log` are unchanged. An existing saved config with `ttycon_ansicolor 0` keeps that setting until changed.

- Documented how to build the QVMs and six paks on a Windows computer using WSL, alongside the engine built with MSYS2, and how to copy the files into the Windows game folder.

- Added `make ded`, which builds only the dedicated server (`reqwa.ded.x64`), the QVMs, and the six paks, then installs `reqwa.ded.x64`, the paks, and `rwaserver.cfg` (if missing) to `~/RWA`. It does not build the client or renderers, so a dedicated-server build does not need the libcurl, SDL2, X11, or Mesa development headers.

## 1.14 beta — 2026-12-28

- Replaced `g_spSkill` with `bot_skill` (registered in both the server engine and game/UI modules, archived, not latched, default `3`). Values `1`–`5` select a fixed skill level, and `0` picks a random skill from `1`–`4` per bot (never Nightmare, matching Practice Random). Added `set bot_skill "3"` next to `bot_minplayers` in `assets/rwaserver.cfg`, `docs/rwaserver.cfg.example.txt`, and the embedded default server config.

- Restored the three obelisks on `ctf_compromise`, sitting on the floor at the flag bases, so they show in both CTF and ReQoning CTF. Hid the doubled floor-logo surfaces on `oa_bases3plus3` and `oa_bases3p3ta` by changing one red and one blue `team01` surface on each map to `textures/common/nodraw`. Added the included-map team logo shaders to `assets/scripts/team.shader`, and gave `textures/ctf2/blueteam02.tga` and `redteam02.tga` an alpha channel so the square corners can be cut away.

- Removed our `textures/base/comp_panel.tga` and `textures/base/comp_panel.blend.tga`, which were made from a Xonotic texture and were not shipped by id. Id's `textures/base/comp_panel` shader is kept.

- Finished the compatibility pack tech base pass, including `base_support`, `base_object`, `base`, `base_door`, `base_floor2`, `base_button`, and `base_stone`. Corrected the inverted alpha on `textures/base_door/shinymetaldoor_outside3a.tga` and `textures/base_door/shinymetaldoor_outside3b.tga`, and restored the id alpha cutout on `textures/base_support/z_support.tga`.

- Converted the completed compatibility themes — tech base, gothic, CTF, and map objects — to TGA, and updated the compatibility shaders so those themes read the TGA files. Extra JPG siblings that id did not ship were not kept beside those replacements.

- Updated compatibility shaders to match the id shader functions, and restored missing id shader definitions. Quake III logo stages stay omitted so the logo is not recreated.

- Updated map-object skins. `models/mapobjects/wallhead/lion.tga` is the rusty wire-and-bead mane lion with red eyes and a skull nose, and `models/mapobjects/wallhead/lion_m.tga` is the matching redder mouth. Lamp skins were refit to the models, including the streak fix on `models/mapobjects/slamp/slamp.tga` and the skull torch skins `models/mapobjects/storch/storch.tga` and `storch_tall.tga`.

- Added side-by-side comparison sheets for the later tech base folders and for the current map-object skins, including the lion, in `q3compat-reference/comparison-sheets/`.

- Removed three unused compatibility shader definitions whose internal text overlapped OpenArena (`textures/liquids/clear_ripple1_q3dm1`, `textures/common/nolightmap`, and `models/mapobjects/flagbase/base_s`), while keeping OpenArena's scripts untouched and retaining `textures/base_light/ceil1_34_10ktrans` and `textures/liquids2/clear_ripple1v` under their compat names for Team Arena `mpteam8`. Updated `textures/sfx/compscreen/letters2..5` references in `q3compat/scripts/q3compat_sfx.shader` to `.tga`.

- Pruned 949 unused files from `q3compat/` after checking all 36 Quake III, 21 Team Arena, 43 Threewave, and 65 RWA maps, their MD3 models, skins, OpenArena shaders, and game code: 210 extra JPG siblings beside kept TGA files, 592 unshipped images only referenced by unused shaders, 13 unused `banner`/`flagbase` images, 114 completely unreferenced images (dummy/editor-only images, `sprites/explode1/*`, unused `gfx/misc/*`), and 20 completely unused `.shader` files. 1,143 files remain.

- Updated `q3ctf1` courtyard column front (`q3compat/textures/gothic_trim/skullsvertgrayslot02a.tga`) to match OpenArena's bronze stacked-skull column sides (`assets/textures/gothic_trim/skullsvertgray02a`), updated `q3compat/textures/ctf2/grenammobutton.tga`, and kept the darker blue hallway `assets/textures/ctf/test2.tga` and `test2.jpg`. Dropped the latest upper-arch reshape for `q3compat/textures/ctf/ctf_arch_r.tga` and `ctf_arch_b.tga` because it looked squished; both arches were left as the pre-squish files.

- Where we left off (Dec 28, 2026): shader overlap cleanup, 949-file unused compat asset removal, `q3ctf1` courtyard column front (`skullsvertgrayslot02a.tga`), grenade button (`grenammobutton.tga`), and darker blue hallway (`assets/textures/ctf/test2.tga` and `test2.jpg`) are committed and pushed, with `rwapak5-q3compat.pk3` rebuilt via `make compat`. The latest upper-arch reshape for `ctf_arch_r.tga` and `ctf_arch_b.tga` was dropped because it looked squished, leaving both arches as the pre-squish files. Remaining follow-ups: convert the remaining 55 JPG images in later themes if desired, and handle missing map audio/videos later.


- Made the compatibility pack's red CTF courtyard arch from the new blue arch, keeping its skull motif, and matched the red and blue shading of both arches to the CTF base walls. Corrected the wall colors and upper stone toward the original darker crimson, dusty indigo, and warmer stone tones.

- Redrew the thirteen red and blue CTF base wall textures in the compatibility pack as clean-room, double-resolution replacements that follow the original wall layouts.

- Added `make compat`, which builds `build/rwapak5-q3compat.pk3` and copies it to `~/RWA/baserwa/` without rebuilding the engine or the other paks.
- The compatibility pack now includes clean-room `textures/base_light/xceil1_39.tga` and `xceil1_39.blend.tga`, so the OpenArena ceiling shader finds those names.
- Added a clean-room `textures/sfx/portal_sfx_ring.jpg` for the portal shader stage that had no image.
- The Quake III doors `textures/gothic_door/xiandm3talldoorleft.jpg` and `xiandm3talldoorright.jpg` and the Team Arena doors `textures/proto2/xiandm3talldoorleft.jpg` and `xiandm3talldoorright.jpg` are different pictures again. The compatibility pack had used the same picture for both pairs.
- `textures/sfx2/jumportal01.tga` and `textures/sfx2/jumportal02.tga` are different pictures again.
- `env/xnight2_dn.jpg` is no longer solid black. It has a star field like the other compatibility night-sky sides.
- The computer-screen letters `textures/sfx/compscreen/letters1.jpg` through `letters4.jpg` stay blank, because those frames are id branding.

- Rewrote the README as a shorter front page with images, shortened the repository docs into references with links to the player wiki, and removed outdated notes about original Quake III and Team Arena data.

## 1.13 beta — 2026-12-25

- Round modes: during the countdown before each round, holding fire no longer shows the lightning gun beam, spins the gauntlet blades, or plays the lightning gun and gauntlet firing sounds. The firing flag used for those was set from the attack button before the lockout cleared it, so it stayed on even though no shot was fired. The machinegun, BFG and chaingun barrels, and the grapple, use the same flag and are covered too. Warmup, including the ready countdown, still allows firing.
- Setting `s_ambient` to 0 after it had been 1 now stops looping map speakers. Those loops kept playing because a speaker loop stays on until it is stopped.
- Added `sound/world/fireloud.wav`, made from our `sound/world/firesoft.wav` at about 5.24 times the volume, the same loudness step id used. `oa_shouse` asks for it on the lava fireballs, and a missing looping sound played the hit tone instead.
- Added an original `sound/world/lava1.wav`: four short sizzle bursts with silence between them. `pxlfan` asks for it.
- Added `sound/player/sarge/falling1.wav`, a copy of Grism's `falling1.wav`. `oa_thor` still names the old `sound/player/sarge/` path.
- Added `sound/ambient/sparks.ogg`, Xonotic's sparks sound with the loop seam fixed and the volume about 3 dB lower. The looping speaker on `am_underworks2` asks for it.
- A `target_speaker` whose noise already ends in `.ogg` now keeps that name. The speaker code added `.wav` to it, so the game looked for `sparks.ogg.wav` and then `sparks.ogg.ogg`, and never loaded `sound/ambient/sparks.ogg`.
- Added `misc/medplat2.wav`, Xonotic's `sound/plats/medplat2.ogg` saved as a wav. `ce1m7` names `misc/medplat2.wav` on its doors and a button. `rwapak2-media.pk3` now packs `assets/misc/`. Doors still do not play that sound key.

- The clan icons (`team_icon/crusaders`, `intruders`, `pagans`, `stroggs`, and `thefallen`, red and blue) no longer have the clan letters. The two-line wave mark replaces them. The red or blue glow, the circle, and the ripple stay.
- The one-sided RWA circles (`textures/symbols/redteam` and `blueteam`, both `.tga` and `.jpg`, `textures/mc-oa-dm04/anodm2_oalogo`, `textures/cosmo_light/oa_logo01`, `textures/suction/logo`, and `textures/sfx/logo512`) no longer have the "RWA" letters. The two-line wave mark replaces them. `textures/mc-oa-dm02/logo2` is unchanged.
- The red and blue team banners with the RWA circle (`textures/clown/red_banner`, `textures/clown/blue_banner`, `textures/ctf2/red_banner02`, `textures/ctf2/blue_banner02`) no longer have the "RWA" letters. Those letters read backwards on the back of the cloth, because the banner shaders draw both sides. In their place is a two-line wave mark, which looks the same when mirrored. The circle and the ripple under it stay.
- The two "legs" of the OpenArena symbol under the circle on the tall red and blue banners (`textures/ctf2/red_banner02` and `textures/ctf2/blue_banner02`) have been removed.
- The carried flags (`models/flags/r_flag`, `b_flag`, `n_flag`) and the hanging flags (`textures/cosmo_sfx/flag_oa_red1`, `flag_oa_blue1`, `flag_oa_brown1`) now use the same two-line wave mark. The carried flags had "RWA" letters, and the hanging flags had the OpenArena mark. Both are drawn on both sides.
- The CTF team banners (`textures/ctf2/redteam01`, `redteam02`, `redteam03`, `blueteam01`, `blueteam02`, `blueteam03`) no longer have the "RWA", "RED", or "BLUE" letters. Those banners are drawn on both sides, so the letters read backwards from the back. The two-line wave mark replaces them.
- `ctf_compromise` (Foul Compromise) is back in the map pools (`mappool.txt`, `mappool_ctf.txt`, `mappool_rctf.txt`, `mappool_ictf.txt`, `mappool_1f.txt`) and in `scripts/arenas.txt`. Its three obelisks were removed from the map, including the neutral one, because they sat partway up the flag poles instead of at the base. The flags stay.
- Team modes now spawn a red or blue player at that team's own spawn spots first: Team Deathmatch, Instagib TDM, 2v2, Clan Arena, ReQoning Arena, Infected, Freeze Tag, Instagib Freeze Tag, ReQoning Freeze and Freeze Arena. If the map has no spots for that team, or every one of them is taken or within 64 units of a live player, the player uses the deathmatch spots instead. In the round modes, a delayed spawn also tries a free spot of that team before a free deathmatch spot, and only waits when both are unavailable. Capture the Flag modes keep their existing team spawns. Free For All, duel and Tourney Arena are unchanged.
- In Clan Arena and the other round modes, a player who has to wait for a free spawn spot at the start of a round no longer flies around like a spectator while waiting. A spawn that was delayed from the start of round 1 is no longer treated as a mid-round join, so that player is no longer eliminated when the delayed spawn finally happens.
- At the end of a match, the stats panel shows your own stats even if you are a free spectator, including when you were dead and spectating in Clan Arena.
- At the end of a match, the stats panel is drawn on top of the end-of-match map vote, so the vote no longer covers the bottom of the panel. While the panel is up, a click (any mouse button) or Esc dismisses the panel and does nothing to the vote: the click does not pick a map, and Esc does not close the vote menu. After that, clicks and Esc work on the vote as before. The scoreboard key and cg_wstatsTime still dismiss the panel as before.
- Spectator follow cycle (`follownext`, `followprev`, and fire while spectating) no longer freezes the server when the spectator is free and nobody can be followed. In Clan Arena this happened after a player died and no living teammate was left, including right after the round ended.
- The console help panel describes the command about to run. `/rcon` shows rcon help, and `/rcon map`, `/rcon kick`, and `/rcon timelimit` show help for that command or cvar. The same applies after `set`, `sets`, `seta`, `setu`, `toggle`, `reset`, `unset`, `help`, `man`, and `cmd`. Other arguments are values, so `/map oa_dm1`, `/kick Bob`, and `/cv timelimit` keep the first command's help. `rcon` now has its own help text. The map and devmap help show the usage `map <mapname> [mode|gametype]` and `devmap <mapname> [mode|gametype]`, and the devmap help says it loads any installed map even if that map is not marked for the mode or gametype.
- cgame registers the game command and cvar help, so a client connected to a dedicated server sees help for game commands and cvars such as `cv` and `timelimit`. UI help stays separate.
- `devmap` loads any installed map, even when that map is not marked for the current mode or gametype, or for the mode or gametype named on the command. The named mode or gametype is still applied. `map` still refuses a map that is not marked for the mode or gametype. `spdevmap` does the same as `devmap`.
- `/players` and `status` print the client number in white. Names keep the colors the player chose. On `/players`, the team letter is red for `r`, blue for `b`, green for `f`, and yellow for `s`. The `status` address is white.
- `/players` lists each connected player's client number, team (`f`, `r`, `b`, or `s`) and name. Everyone can use it. It does not show addresses.
- `/callvote spectate <player>` (`/cv spec <player>` also works) moves that player to spectator if the vote passes.
- Bare `/callvote` or `/cv` now prints the vote types this server allows. It used to print nothing.
- Bare `/callvote` or `/cv` prints those vote types in four cyan columns, alphabetical, under `Available callvote commands are:` and a yellow dashed line, like CPMA. An invalid, disallowed, or wrong-mode vote prints its error and then the same list.
- A passed `timelimit`, `fraglimit`, `capturelimit`, or `roundlimit` vote changes that limit for the current map only. `map_restart` keeps it. The next map restores the mode default, unless the server admin set that limit in the config or with rcon.
- The `/callvote` list shows `fraglimit`, `roundlimit`, or `capturelimit` only when the current mode scores with that limit. Frag-scored modes such as FFA, TDM and duel show `fraglimit`, round modes such as CA and Freeze show `roundlimit`, and CTF modes show `capturelimit`. Voting a limit the current mode does not use is rejected.
- Round modes: during the countdown before each round, pressing fire no longer plays the weapon fire animation. The server already blocked the shot, but the lockout flag is bit 16 and `pm_flags` is sent as 16 bits, so the client never received it and still predicted the animation. Client prediction now applies the same rule from the round state. Warmup, including the ready countdown, still allows firing.
- The QVM build no longer uses q3asm's `-vq3` flag, so `qagame.qvm`, `cgame.qvm` and `ui.qvm` are QVM version 2, with the switch jump targets stored inside each `.qvm`. `rwapak6-vm.pk3` ships those three files and no separate `.jts` jump tables.
- Clan tags (`/clan`, Setup > Player "Clan") keep letters, digits and symbols such as `!`, `-`, `_`, `.`, `[` and `]`, so a tag like `^1WARP!` is no longer cut to `^1WARP`. `\`, `"`, `;` and control characters are still dropped. Color codes are kept and do not count toward the 5 characters, and a tag made only of symbols is kept. On the scoreboard rows and duel cards, including compact rows, the clan tag is drawn at size 8 when the player name is 14. The spectator strip keeps the clan at the strip's own text size.

## 1.12 beta — 2026-12-24

- Console cvar replies keep the quotes around the cvar name. The name, the quotes, "is:", "default:", and the default value are white. The stored value is cyan, and a pending latched value is yellow. The same colors are used by `cvarlist`, `cvar_modified`, `g_gametype`, the cgame `gt` command, `bind`, `bindlist`, and tab-completion cvar matches. `bind` has no default.
- cnq3-style help. `/help` and `/man` show help for a cvar or command. `/searchhelp <text>` finds cvars and commands whose name, short description, or help text contains that text. It is a literal substring search, not a wildcard search. While the console is open, a help panel under the console shows help for the cvar or command being typed (`con_drawHelp`, default 1). The help text is compiled into the engine from editable headers for the engine, cgame, game, and ui. `cvarlist` and `cmdlist` mark an entry that has full help with `h`.
- New `con_col*` cvars, at the cnq3 defaults, as hex colors: `con_colBG` `101013F6`, `con_colBorder` `4778B2FF`, `con_colArrow` `4778B2FF`, `con_colShadow` `000000FF`, `con_colText` `E2E2E2`, `con_colCVar` `4778B2`, `con_colCmd` `4FA7BD`, `con_colValue` `E5BC39`, and `con_colHelp` `ABC1C6`.
- The console background textures (`q3compat/gfx/misc/console01.tga` and `console02.jpg`) and the line under the console are blue. The console version string draws "RWA" and "beta" in white and the version number in red.
- The main menu player name now shows its color codes (`^0` through `^7`), the same as names elsewhere in the game.
- The cha-ching, gong, and rimshot kill beeps were raised in the recordings to match the ding's momentary loudness. The ding is unchanged. The rimshot was quiet because its hits are short, even though its peaks were already near full scale.

## 1.11 beta — 2026-12-23

- Setup > System: changing Sound Quality no longer restarts the sound right away. The Accept button to the left of Reset appears for a Sound Quality change, the same as for a video change, and pressing it runs one restart. If video and Sound Quality both changed, that one restart applies both. Leaving the page with Accept showing applies the change then.
- Setup > Preferences: multi-choice settings and the crosshair picker no longer have arrows or boxes; they show the current value as plain text on the right, and clicking the value still changes it. Boxes stay only on the number fields you can type into. The server browser's Servers, Mode and Sort By filters are plain text the same way. Shadows, RL Smoke and GL Smoke now have space between them, and the Setup > Controls panel is a little taller so Stick Deadzone no longer touches the bottom line.
- Practice: bots now join at the bot skill you chose. Choosing skill 3 used to add every bot at skill 4, because Practice passed the skill one higher than Start Server expects.
- Menu restyle to the approved mockups. Setup > System, Preferences and Controls now put each label on the left, in line with its section header, and each option on the right side of its column. System and Preferences use one outer frame around their columns instead of a panel per column. On/off settings on these pages, and Hide Full / Hide Empty in the server browser, are ON/OFF pills. Preferences is always three columns on one page (the second page on narrow windows is gone), its rows follow the mockup order, its multi-choice settings and the crosshair picker are boxed left/right arrow cyclers (later changed to plain text, above), and its number fields are boxed. The server browser's Servers, Mode and Sort By filters are boxed arrow cyclers too (also later changed to plain text), and its PLAYERS column moved left so it no longer overlaps the PING heading. On Setup > Player, the Name, Short Name and Clan values sit in framed boxes.
- Color sliders: the Effects 1 and Effects 2 bars on Setup > Player and the Team Enemy Models color sliders now have 10 colors in hue order: red, orange, yellow, green, cyan, blue, indigo, violet, magenta, white (Team Enemy Models keeps Auto at the left end). The color bar art (`menu/art/fx_base.tga`) is redrawn to match. Clicking a color on an Effects bar jumps to it, and dragging with the mouse moves the knob and changes the color as the mouse moves, on both menus. The stored codes for the original colors are unchanged (1 red, 2 green, 3 yellow, 4 blue, 5 magenta, 6 cyan, 7 white); the new colors are 8 orange, 9 indigo and 0 violet, so `color1`, `color2` and the 4th and 5th characters of `cg_enemyColors` / `cg_teamColors` accept them.
- Missionpackplus asset cleanup: 42 unused missionpackplus files were removed: the unused numbers font (`gfx/2d/numbers.cfg`, `numbers_32/64/128.tga`), the unused `icont_*` icons, `iconw_grapple_hr`, `iconf_red4`, `iconf_blu4` and `iconr_green`, the unused `bfgboom_*_*.tga` frames, the old `grapple2` hook model with its textures, shader and sounds, the lightning `crackle1-8.jpg` textures, `scripts/crosshair.shader` (the same crosshair shaders are in `scripts/gfx.shader`), `sound/misc/loop_electricity_05.ogg` and `textures/sfx2/detail1024.tga`. The missionpackplus fallback font sheets (`gfx/2d/bigchars_16/32/64.tga`), crosshairs `crosshaira-crosshairj`, health icons, armor icons and `icons/noammo.tga` were replaced with new RWA art in a similar style: the health icons now have hexagon frames, the armor icons are shields or a hexagon, and the crosshairs use diamond outlines and X shapes.
- Fixed round modes starting the next round with everyone as a ghost, which ended that round in an instant draw. The countdown now starts before players respawn.
- Round modes allow weapon fire during warmup, both while waiting for players to ready up and during the ready countdown. Weapon fire is still blocked during the countdown before each round.
- A saved config from before the warmup default changed still held the old 20 second warmup. Once, that exact old value is changed to 10 and recorded in `rwa_warmup10`, so choosing 20 later sticks.
- Shots now knock frozen players around in Freeze Tag, and frozen bodies slide farther, matching Quake Live.
- Setup > Player: the Name, Short Name and Clan text uses normal field spacing, and an automatic Short Name follows the player name while it is typed. The Effects slider knobs use the normal slider knob, centered on the selected color.
- Removed Model from the Setup menu. The model is chosen from Setup > Player.
- Setup > System: the Video Mode text and highlight stay inside the Video column, and custom and desktop modes show their real size instead of 640x480. Sound sliders stay inside the Sound column.
- Removed the leftover Single Player menu source (`ui_sparena.c`, `ui_splevel.c`, `ui_sppostgame.c`, `ui_spskill.c`) and its hooks, commands (`levelselect`, `postgame`, `iamacheater`, `iamamonkey`, `uie_kickdupe`) and cvars (`g_spScores1`–`g_spScores5`, `g_spAwards`, `ui_spSelection`). Game-side single player (`spmap`, `g_gametype 2`) is unchanged.
- Recolored Smarine's red team skin (`h_headr.tga`, `u_torsor.tga`, `l_legsr.tga`) and `icon_red.tga` so the armor reads as red instead of brownish-orange (median hue of the warm pixels moved from about 17 to 4 degrees on the textures and from about 21 to 7 on the icon). Brightness, shading, metal, gold trim and the green visor are unchanged; the orange, blue, default, pm and fb skins and Neko are unchanged.
- Added rcon/console `abort` and `/callvote abort`, which abort the running match and send it back to warmup by restarting the map (scores, rounds and ready states reset as on any map restart). `/callvote abort` works only during a match and only when `server_availableVotes` lists `abort`, which the default list does not. The vote bar shows "abort". The in-game Call Vote menu lists "Abort" only when abort votes are allowed, greyed during warmup.
- Added the `ruleset` vote (`/callvote ruleset vq3` or `/callvote ruleset ta`), allowed only during warmup in the modes that follow `g_ruleset` (`1v1`, `2v2`, `mt`, `ffa`, `tdm`, `ft`). A passed vote sets `g_ruleset` and restarts the map. The vote bar shows "ruleset". The in-game Call Vote menu lists "Ruleset" in those modes, greyed outside warmup.
- Added the server cvar `g_ruleset` (`vq3` or `ta`, default `vq3`, latched), which picks the map item spawn flags for the pickup modes `1v1`, `2v2`, `mt`, `ffa`, `tdm` and `ft`. With `vq3` they use the Quake 3 Arena spawn flags (keep `notta` items, drop `notq3a` items); with `ta` they use the Team Arena spawn flags as before. `ctf` always uses the Quake 3 Arena spawn flags, and `rctf`, `1fctf`, the instagib modes and the arena/round modes always use the Team Arena spawn flags. Each mode's Team Arena weapon and rune rules are unchanged.
- Added a "Ruleset" choice ("VQ3" or "Team Arena") to Create Server, under Game Type, and to Practice, under Bot Skill. It shows only for the modes that follow `g_ruleset` (`1v1`, `2v2`, `mt`, `ffa`, `tdm`, `ft`) and is hidden for the other modes. It starts on VQ3, the choice is saved in `ui_rulesetChoice`, and starting the server or the Practice game sets `g_ruleset` from it.
- Freeze modes (ft, ift, rft, rfa): a thaw now plays only the flag-return sound effect, with the teams swapped to match Quake Live. The thawed player's teammates hear `flagreturn_opponent`, the other team hears `flagreturn_yourteam`, and spectators hear nothing.
- The round-end Perfect award now plays a new "Perfect" line recorded by Pew Pew Productions (`sound/feedback/perfect.ogg`), processed like the other announcer lines, instead of the old OpenArena `sound/feedback/perfect.wav`.
- Restored the original OpenArena sound effects that the 1.03 Xonotic and Warfork replacements had replaced: weapons, pickups, health, respawn, teleporter, jump pad, footsteps, gibs, landing, water, movers, and the flag taken, captured and returned sounds (87 sounds, back as `.wav`). The Pew Pew Productions announcer, team and powerup/rune voices, the hit and kill beeps, and the CC0 flight loop are unchanged.
- Practice now picks its maps only from the chosen mode's map pool (`mappool_<mode>.txt`, including `mappool_rfa.txt` for Freeze Arena), in random order, skipping pool maps that are not installed or have no bot support. Before, it used every installed map for the gametype. The Esc menu's Next Map follows the same pool list. The end-of-match vote and rotation already used the mode's pool.
- Freeze Arena (`rfa`) is back: Clan Arena with freezing, 200 health / 200 armor, Clan Arena weapons and ammo, rocket launcher in hand, no item or weapon pickups, and no fall or self damage. Teammates thaw frozen players in 2 seconds as in Freeze Tag, and everyone respawns at spawn points at the start of each round, like Clan Arena. First to 10 rounds, 180 second rounds. It can be picked from the Practice Freeze row, the Start Server and Create Server mode lists, and callvote mode (it is in the default `server_availableModes`), and its map pool copies Clan Arena's 35 maps (`mappool_rfa.txt` and an `rfa` section in `mappool.txt`). Infected is also skipped in the server browser's Mode filter.
- Infected is hidden for now (dropped, to be rethought): its Practice tile is commented out, it is skipped in the Start Server and Create Server mode lists, and it is removed from the default `server_availableModes` (so it cannot be voted or picked by rotation or map votes). Its code and mode table row stay, so a server can still run it by setting the mode directly.
- Freeze Tag (ft): players now start each round with the shotgun, machine gun and gauntlet, with 100 machine gun bullets and 10 shotgun shells, and spawn holding the shotgun. Health and armor are unchanged (125 health, 0 armor). Instagib Freeze Tag (ift) and ReQoning Freeze (rft) are unchanged.
- Freeze Tag (ft, ift, rft): at the start of each round, living players now stay where they are instead of respawning at a spawn point, like Quake Live. Their health, armor, weapons and ammo still reset to the round-start kit, and carried Quad, Battle Suit, Haste, Invisibility and Regeneration are cut to 3 seconds left instead of being removed. Frozen players are still thawed and respawned at spawn points.
- Round modes (Tourney Arena, Clan Arena, ReQoning Arena, Infected, Freeze Tag, Instagib Freeze Tag, ReQoning Freeze) now play like Quake Live between rounds: players can move freely during the countdown before each round instead of being locked at spawn, and weapon fire, holdable use and the off-hand grapple are blocked until the round starts. Weapon fire is also blocked during the ready countdown before the match. The separate 5 second Round 1 countdown is removed, so Round 1 starts as soon as the ready countdown ends.
- Practice and Start Server Duel and Tourney Arena: bots are now put in the queue instead of made spectators when the game starts, so they play against the human instead of waiting as spectators while the match says "Waiting for an opponent". Extra bots wait in the queue.
- Freeze Tag (ft, ift, rft): frozen players now stay in the legs and torso pose they had when they froze, like a statue, instead of continuing to walk or run. Animation resumes normally when they thaw or respawn.
- Removed the 7 old maps that newer maps replaced (`am_galmevish`, `am_underworks`, `fan`, `hydronex`, `kaos`, `oa_ctf2old` and `ps37ctf`), along with their levelshots. The fan model, shader, textures and sounds stay, because `pxlfan` and other maps use them.
- Added the 7 unscripted maps to `scripts/arenas.txt`: `oa_dm6` ("The Dark Zone"), `oa_bases5` ("Some Better Bases"), `dm4ish` ("DM4ish"), `q3dm6ish` ("Q3DM6ish"), `islanddm` ("IslandDM"), `islandctf` ("Island CTF") and `oa_bases3cl` ("Some Bases (Classic)"). Each is also in the map pools for the modes its arenas.txt type supports (`mappool.txt` and `mappool_<mode>.txt`).
- Team markers in team modes now follow Quake Live: the server sends teammates to each other regardless of PVS, so the markers stay visible through walls. A living teammate's marker shows the full player name, the health and armor as numbers under it, and a drawn triangle. A dead teammate leaves a red skull and crossbones (new icons/rwa_skull_dead.tga) where they died for 3 seconds, except in Freeze Tag. Spectators following a player see that team's markers.
- Removed `ctf_compromise` from the map pools (`mappool.txt`, `mappool_ctf.txt`, `mappool_rctf.txt`, `mappool_ictf.txt`, `mappool_1f.txt`) and from `scripts/arenas.txt` for now. In Capture the Flag its flag bases no longer spawn under the VQ3 spawn flags. The map files stay in place, and it comes back once it is fixed to play in both VQ3 and TA rules.
- Removed the startup intro (`video/rwa_intro.RoQ`) for now, because its audio clicks and pops. The game no longer plays it at startup, and the file is no longer in `assets/video/` or the media pak.
- Removed the remaining extra Team Arena gesture, the +button5 "yes" gesture (`TORSO_AFFIRMATIVE`). Only the regular taunt (+button3) is left. +button5 still fires the off-hand grapple.
- The default player model is now `grism` instead of `sarge`, which is not shipped: `DEFAULT_MODEL`, `DEFAULT_TEAM_MODEL` and `DEFAULT_TEAM_HEAD` (`cg_local.h`), `DEFAULT_MODEL` (`ui_players.c`), the fallbacks in `cg_players.c`, and the `model`, `headmodel`, `team_model` and `team_headmodel` defaults (`cl_main.c`). The brightskin/fullbright model check (`CG_IsKnownModel`) now lists the 10 shipped models instead of the id Quake 3 models.
- Setup > Controls is one page at every aspect ratio again, with MOVEMENT and LOOKING & INPUT in the left column, MISC in the middle and WEAPONS on the right. Row height is back to 14. On narrow screens the Mouse Speed and Stick Deadzone sliders shrink to stay inside their panel.
- Round modes (Tourney Arena, Clan Arena, ReQoning Arena, Infected, Freeze Tag, Instagib Freeze Tag, ReQoning Freeze) now give Quake Live style awards when a round ends: Accuracy to any player who fired and hit with more than half of the round's shots, and Perfect to players on the winning side who took no enemy damage during the round. A draw gives no Perfect. Accuracy uses the existing Accuracy medal and sound. Perfect uses a new medal icon (`menu/medals/medal_perfect.tga`) and `sound/feedback/perfect.ogg`.

## 1.10 beta — 2026-12-21

### Gameplay
- Playable modes now include `mt` (ReQ1v1 Multitourney), `ta`, `ca`, `rwa`, `infected`, `rctf`, `ft`, `ift` and `rft`, with round flow (`g_rwa_rounds.c`), Freeze Tag freezing, thawing and ice shells (`g_rwa_freeze.c`, `scripts/rwa_freeze.shader`), Multitourney arenas (`g_rwa_mt.c`), per-mode Practice map pools (`assets/mappool_<mode>.txt`), and Infected zombie movement.
- rFT off-hand grapple now looks like Ultra Freeze Tag: the hook model and rope are replaced by a thin stretched tube with a quad-style shader, a thin pale blue-gray rail core line, and a purple-white starburst at the hook end (RWA-made `models/weapons2/grapple/rwa_grapple_tube.md3`, `gfx/misc/rwa_grappleflare.tga` and `scripts/rwa_grapple.shader`). The hook leaves the lightning gun burn mark (`gfx/damage/hole_lg_mrk`) where it hits a wall.
- The grapple plays Ultra Freeze Tag's grapple sound (`sound/weapons/grapple/grapplefire.wav`) once when the hook is fired, instead of the looping `grappull` sound.
- Freeze modes (ft, ift, rft): the attacker's center message says "You froze X" instead of "You fragged X".
- Fixed the thaw messages: a teammate thaw now prints "<helper> thawed <victim>!" and an auto-thaw prints "<victim> auto-thawed!".
- Removed the five extra Team Arena gestures: +button6 (no), +button7 (get flag), +button8 (guard base), +button9 (patrol) and +button10 (follow me). The regular Gesture (+button3) is unchanged.

### Menus
- Setup > Controls, MISC: added Show Stats (`+wstats`), Offhand Grapple (`+button5`), Vote Yes (`vote yes`, F1) and Vote No (`vote no`, F2) next to Ready. Rows are slightly tighter so the extra rows fit inside the panel.

### Maps and paks
- Added a clean-room Q3/Q3TA compatibility pack, `rwapak5-q3compat.pk3`, built from `q3compat/`: 1,613 textures and skybox images, 938 texture shaders, `gfx/` and `sprites/` effects, 162 mapobject skins (209 files), 147 mapobject shaders, and 7 clean-room `.md3` mapobject models. The Quake "Q" and Quake III logos are not recreated; those areas are left emblemless.
- The repo keeps non-packaged reference material for the compat pack in `q3compat-reference/`: side-by-side comparison sheets, the GPL MD3 model sources, and `missing-audio.txt`.
- The VM pack is renamed from `rwapak5-vm.pk3` to `rwapak6-vm.pk3`, so the paks are now numbered 1 to 6.

### Menus
- Updated the victory medal (`assets/menu/medals/medal_victory.tga`).
- Credits: added the Q3/Q3TA compatibility pack and its texture sources (`ui_credits.c`, `docs/CREDITS.txt`).

### Bots
- Added the GPL v2 OpenArena 0.8.8 core `botfiles/` (`weapons.c`, `items.c`, chat tables and shared headers) and the character, item, weapon and chat files for the 10 shipped RWA player models, plus `scripts/bots.txt` listing those 10 bots.
- `scripts/arenas.txt` now lists only the 10 shipped bots on its `bots` lines.
- RWA bot chat (`ai_rwa_chat.c`) now loads and speaks from each bot's `botfiles/bots/<name>_t.c` chat file through BotLib, like stock Quake 3, and falls back to the built-in lines if a chat file cannot load. The per-bot chat files have new trash-talk lines.

### Models
- Added CPMA-style alpha-masked `pm` brightskins and `fb` fullbright skins (`*_pm.skin`, `*_fb.skin`, `icon_pm.tga`, `icon_fb.tga`, and `assets/scripts/players.shader`) for all 10 shipped player models, removed the 23 unused Q3/CPMA brightskin model folders, and fixed the `cg_teamModel` fullbright check in `cg_players.c`.

### Source
- Updated the docs (`README.md`, `INSTALL.txt`, `docs/BUILD.md`, `docs/folders.md`, `docs/CREDITS.txt`) for the six-pak layout, and `TODO.md` for the 93 remaining Q3/Q3TA compat sounds.

### Menus
- Start Server is back to the classic Quake 3 two-screen layout without the side brackets, wired to all 9 RWA modes, the One Flag CTF map list and capture limit, and the 10 shipped RWA bots.
- Practice: clicking a mode tile only selects it, and Fight is the only way to start the match. The Random-skill summary line is shortened so it no longer runs off the screen edge.

### Gameplay
- Fixed the right-hand HUD flickering a `0` timer icon while carrying a persistent Missionpack rune (Guard, Scout, Doubler, Ammo Regen) or Invulnerability.

### Sounds
- Added a CC0 electrical zap sound (`sound/player/gibspark.wav`, Freesound 512471 by `michael_grinnell`) that plays when `cg_gibs` is set to sparks (`2`).

## 1.03 beta — 2026-12-20

### Bots
- Removed the Team Arena voice chat system (vsay, vsay_team, vtell, vosay, vosay_team, votell, vtaunt, the .voice script, cg_noVoiceChats / cg_noVoiceText and their Preferences options). Chat is normal Quake 3 chat (say, say_team, tell). Team Orders "Escort the Carrier" is now team chat, which the bots follow.
- New clean-room RWA bot AI (`ai_rwa_*`, GPL v2) replaces the id `ai_*` bot code; botlib (AAS pathing) and `g_bot.c` are kept. Bots see within a field of view, hear steps, shots and pickups, and remember enemies for a few seconds instead of knowing where everyone is. Aim uses a damped spring with lead on projectiles. Bots strafe, dodge rockets, strafe-jump and retreat when weak, and stay off ledges, lava and slime. They time major items, pick weapons by range and ammo, and decide when to fight and when to collect items. In team modes they take attack, defense and support roles in CTF, One Flag CTF, TDM and 2v2.
- Skill 1 to 5 scales reaction time, aim, tracking, movement, item timing and teamwork, from forgiving (1) to sharp but human (5).
- Removed the old id bot AI files (`ai_chat`, `ai_cmd`, `ai_dmnet`, `ai_dmq3`, `ai_main`, `ai_team`, `ai_vcmd` and their headers, plus `be_ai_char.h`, `be_ai_chat.h`, `be_ai_gen.h`, `be_ai_weap.h`, `be_ea.h`, `inv.h`, `match.h`, `syn.h`). Bot chat now uses short built-in lines. Teammates can still give bots orders in team chat.
- Bots drown much less often: when their air runs low they swim to the nearest air they can find.
- Ready-up is unchanged: a server with only bots stays in warmup until a human readies up.
- Bots react and shoot sooner and keep moving: shorter reactions, no extra pause when an enemy peeks out again, a wider aim window before firing (aim stays human), faster goal re-checks (also right after taking damage or picking up a new enemy), fewer mid-fight weapon switches, more willingness to press a fight, shorter waits for timed items, and an anti-loiter check that sends a bot that stays in one small area for about 3.5 s off to a farther roam point.
- Raised the whole skill 1 to 5 curve: skill 1 is still approachable but no longer helpless, and each step up is clearly stronger. Reactions are now 0.35 / 0.26 / 0.18 / 0.13 / 0.08 s, aim, tracking and movement scale up faster, and skilled bots lose less aim to strafing targets. Skill 5 is pro level and still human (no snap aim, no perfect tracking), and beats skill 4 in duels.

### Models
- The OpenArena items, weapons and Team Arena items that had no distance LODs (ammo boxes, red and yellow armor, quad, invisibility, teleporter, weapons, Team Arena runes and items: 43 models) now ship their own `_1.md3` and `_2.md3` (58 files), made only from the OpenArena models. They are about 60% (`_1`) and 35% (`_2`) of the triangles; small, already low-poly models are reduced less or not at all.
- The OpenArena `models/weaphits/bullet.md3` wall hit sparks (machinegun, shotgun, chaingun) are scaled down to about Quake 3 size, 13 x 13 units across (was about 50 x 50).

### Gameplay
- Combo Kill is now Quake Live style: killing an enemy with a different weapon than the one you last damaged them with, within 2.5 s (direct and splash of the same gun count as one weapon). It replaces the Ratmod Rocket-Rail (airborne victim, 1.55 s) and LG-Rail (0.6 s) combos, which almost never triggered. Hits fully absorbed by armor now count as the previous damage.
- Projectiles fired through a teleporter now come out at the eye height of a player standing at the destination, so a level shot comes out level at the height it was fired from. Before, they came out at the destination point, 26 to 64 units lower on the id maps.
- They keep the up or down angle they were fired at, and only their heading turns with the exit. Shots that went into the top of a teleporter no longer always fly off the same way whatever the exit faces.
- Turning Blood off (`com_blood 0`) now only turns off blood effects (hit spurts, gib blood trails, blood splatter marks, the damage blood blend). Bodies and corpses can still be gibbed, Butcher is still awarded, and `cg_gibs` 1 (gibs) and 2 (sparks) still show.
- Instagib modes now give infinite railgun ammo (was 999), and the status bar shows an infinity sign in place of the ammo count, grey while reloading like the ammo digits.
- The Internet and LAN server browser lists no longer show servers from other games that use protocol 75. RWA servers now send `gamename` in their info reply, and the browser only lists servers with RWA's `gamename`. Favorites are unchanged.
- Added the admin server command `readyall`, which readies every playing human during a warmup so the match countdown starts.
- `cg_autoAction` demos now stop 3 seconds into the end-of-match intermission (it sent `stop` instead of `stoprecord`, so recording carried on into the next warmup), and a demo still recording when the game goes back to warmup is stopped there. Recording still starts only when the match goes live.

### Menus
- Credits: the panel is wider (600, was 560) with 24 units of clear space on each side, and the scroll bar sits 12 units clear of the text. Lines that were wider than the panel are split (OpenArena, the Ratmod medals line and the id copyright line; the two typefaces now get one entry each), and any line that is still too wide wraps at a space, so no text reaches the panel edge or the scroll bar at any aspect ratio. More space between lines and sections.
- Controls: the WEAPONS panel now lists Nailgun (`weapon 11`), Prox Launcher (`weapon 12`) and Chaingun (`weapon 13`). They are unbound by default, as in `default.cfg`.

### Maps and paks
- Imported the missing OpenArena 0.8.8 maps (`.bsp` and `.aas`), levelshots, `scripts/arenas.txt`, music, map model sources (`models/desertfactory/`, `.ase` files under `models/mapobjects/`) and `models/weaphits/rlboom/*.jpg`. No existing file was overwritten. The OpenArena shaders already ship as `scripts/oa_*.shader`, and `scripts/bots.txt` and the other intentionally skipped OpenArena files stay out.
- The paks are now numbered 1 to 5: `rwapak1-scripts`, `rwapak2-media` (now also `music/`), `rwapak3-models`, `rwapak4-maps` (maps and levelshots), and `rwapak5-vm` (QVMs, renamed from `rwapak6-vm`). `make install` removes a leftover `rwapak6-vm.pk3`.
- The 26 Ratmod award medal voices by treb moved from `sound/ratmod/medals/` into the standard `sound/feedback/` folder, and `sound/ratmod/` is gone. `cg_main.c` asks for them as `sound/feedback/*.wav`, and the engine finds the `.ogg`.

### Sounds
- The announcer, award, team, powerup and rune voices are now 81 lines recorded by Pew Pew Productions (`sound/feedback/`, `sound/teamplay/`, `sound/items/`, as .ogg). They replace the Ratmod (treb) announcer and award voices. The id lines `first_excellent`, `first_impressive`, `first_gauntlet` and `prepare_team` now have RWA recordings too.
- Flight has its own loop, `sound/items/flight_loop.ogg` (BennettFilmTeacher, Freesound, CC0). The pickup line stays `sound/items/flight.ogg`.
- Many OpenArena sound effects were replaced in place by Xonotic (GPL v2 or later) and Warfork free soundpack CC0 sounds: weapons, pickups, respawn, teleporter, jump pad, flag stingers, footsteps, gibs, water and movers. See `docs/CREDITS.txt`.
- Removed `docs/voice-script.txt`.

### Source
- The Ratmod announcer and award voices by treb moved from `sound/treb/` into the standard `sound/feedback/`, `sound/teamplay/` and `sound/ratmod/medals/` folders, and the unused OpenArena copies of those lines and other unused sound leftovers were removed from the pak.
- Removed the 1.02 renderer check that skipped `_1`/`_2` LODs from a lower priority game folder (`FS_FileLayer`). Renderer API version is 8 again. A missing LOD now shows up in testing instead of being hidden.

## 1.02 beta — 2026-12-20

### Movement and physics
- New `cg_autoHop` (default 1, archived, userinfo): 1 = holding jump keeps hopping on every landing, 0 = stock Quake 3, release jump and press it again for each jump. "Auto Hop" on/off in Setup > Preferences.
- New server cvar `pmove_AutoHop` (default 1, systeminfo, Quake Live name): 0 turns hold-to-hop off for everyone, whatever their `cg_autoHop`.

### Queue, teams and join lines
- New `/afk` and `/here`: `/afk` moves a player to the spectators (or out of the line to play), tags them `[AFK]` on the scoreboard and the line skips them; `/here` (or joining a team) brings them back. Both print one line to everyone.
- New join lines: "X joined the queue." and "X spectates."; team joins name the team ("X joined the <team> team.").
- `g_redteam` / `g_blueteam` now default to empty, shown as "Red" / "Blue". When set, the names show in team color in join lines, team change notices and on the scoreboard team bands. The CTF banner remap only happens when the team icon art exists.
- New `clan` userinfo cvar (`/clan <tag>`, Setup > Player "Clan"): up to 5 letters or digits, shown in front of the name on the scoreboard.
- The end-of-match map vote never offers `q3dm0`.
- Bots no longer hit "weapon number out of range" after a map change.

### HUD and effects
- Chat (normal and team) is plain Quake 3 text again: no background bar behind the lines.
- End-of-match map vote: levelshots are 4:3 with the map name and votes under each, and no longer overlap the "Voting ends in" line.
- New `cg_drawCenterPrint` (default 1): 0 hides every center print.
- New `cg_drawHudscore` (default 0): mini scoreboard (place, short name, score, up to 6 rows, your row always shown) above the score boxes.
- New `cg_muzzleFlash` (default 1): 0 hides the flash on your own gun. New `cg_lightningStyle` (0 Original, 1 Thin, 2 Really Thin). New `cg_bubbleTrail` and `cg_smoke_SG` (default 1). Rocket and grenade smoke sizes are now `cg_smokeRadius_RL` (32) and `cg_smokeRadius_GL` (64).
- `cg_gibs` 2 = sparks instead of gibs. `cg_drawGun` 2 = gun held still (no bob or drift). `cg_drawCrosshairNames` 2 = teammates only.
- New `cg_autoAction` (default 0, Quake Live numbering): 1 records a demo of each match, 2 screenshots the end-of-match scoreboard, 3 both.
- New `r_screenshotFormat` (default 0, archived): 0 TGA, 1 JPEG, 2 PNG for `screenshot` (F11, Shift+PrintScreen) and the `cg_autoAction` shot; "Screenshot Type" in Setup > Preferences. New `screenshotPNG` replaces `screenshotBMP`; PrintScreen still copies to the clipboard.
- `cg_forceModel` was removed.

### Menus
- Main menu: Single Player is hidden (code kept), Skirmish is now Practice, Cinematics is gone, Credits is new, every entry uses the same font size, and the model label is gone.
- Practice: one page with a grid of the offline modes (Duel, 2v2, FFA, Insta FFA, TDM, Insta TDM, CTF, 1FCTF, Insta CTF), bot skill 1 to 5 or Random, and Fight (random fitting maps, the mode's limits and bot count). Games started from it get a shorter Esc menu with Change Gametype.
- Credits: a scrolling page (by itself or by hand), from the main menu and on exit.
- Setup > Game Options is now Preferences, one full-width page (HUD, Game, View & Weapon, Chat & Sound, Effects, Crosshair) with every new setting plus hit and kill beeps, chat position and size, kick, bob, damage flash, ambient sounds, medals, grey dead bodies and team chats only. Preferences changed from the main menu now survive `/quit`.
- Setup > System is one page: video, sound (no more unused Sound Quality compression switch) and network (Rate, Snaps, Max Packets and Max FPS as fields), with a scrolling driver info box. `r_noborder` and `r_fbo` stay console only.
- Setup > Player: Short Name and Clan fields. The model menu lost the Animate controls.
- Start Server: the Items page is gone, the order is Maps > Bots > Server, the Server page lost the long UI Enhanced list and has a Match Start section (Min players, Max players, Ready needed, Warmup time).
- Server browser: a full-width page with Servers, Mode and Sort By choices, a name filter, Hide Full and Hide Empty, and a list with Server Name, Map, Mode, Players and Ping. Servers now send `g_mode` in their info reply so the browser shows and filters by RWA mode.
- Demos: `.dm_75` demos show without the extension; other playable formats keep theirs, and formats the engine cannot play (like `.dm_48`) are hidden.
- Sharper menus: 2048x1024 menu and connecting-screen art, a wordless background behind every sub-menu, a 1024x1024 console/menu font, and HiDPI windows render at the real pixel size.
- Bot skill icons recolored gold and gunmetal.
- Weapon bar icons (Gauntlet, Machinegun, Shotgun, Grenade Launcher, Rocket Launcher, Lightning Gun, Railgun, Plasma Gun, BFG, Grapple) are now OpenArena 0.8.8's, like the Team Arena weapons already were.
- Setup > Controls is one page in the Preferences style: Movement, Looking & Input with Misc under it, and Weapons, with no tab buttons and no player model (it no longer animates as you move through the binds). Narrower than 16:10 it is two panels and Weapons moves to a second page (PAGE 2 >), so nothing clips on 4:3. New Screenshot bind (F11) under Misc.
- Player Model: RWA panels like the other menus, a 5x4 grid of smaller 48x48 portraits with a page count, a matching Skins row, and the selection frame now sits on the whole chosen portrait (it was drawn squeezed into its top-left corner). Every installed model is listed: the OpenArena models (Assassin, Beret, Grism, Liz, Major, Neko, Penguin, Sergei, Skelebot, Smarine) were missing because our paks had no folder entries, which the engine needs to list a pk3's folders; `pack-pk3.py` now writes them.
- The Quake 3 bracket frames are gone from every menu that still had them (Setup, Display, Sound, Network, Graphics / driver info, Player, Player Model, Load / Save Config, Server Info, Specify Server, Cinematics, Start Server). The Save Config name box sits in an RWA panel.

### Fixes
- Items no longer switch to Quake III's own models as they get farther away (ammo boxes, red and yellow armor, weapons, quad and the other powerups, 58 models). Quake III's distance LODs (`_1.md3`, `_2.md3`) were loaded from `idassets/baseq3/pak0.pk3` under our own models. An MD3 now only takes its LODs from the same (or a higher priority) game folder as the model itself; everything else about LODs works as in Quake III. Health spheres were not affected: the OpenArena health models ship their own LODs.
- Regeneration counts health up like stock Quake III again and no longer plays your model's pain sound. The client guessed the +15 / +5 ticks on its own one second timer, then the server's health took it back down, which made the HUD jump and set off the pain sound. Health from regeneration now only comes from the server, with its regen sound.

### Startup
- The startup cinematic is the RWA intro (`video/rwa_intro.RoQ`) instead of the id logo; `com_skipIdLogo 1` skips it.

### Assets
- OpenArena 0.8.8 assets (GPL v2): textures, skyboxes, sprites, effects, map object, weapon and item models, sounds and their shaders, and ten player models with their voices: Assassin, Beret, Grism (`grism`), Liz, Major (`oamajor`), Neko, Penguin, Sergei, Skelebot and Smarine. OpenArena files and shaders replace id Quake 3 / Team Arena files of the same name (including the announcer, footstep, weapon, item and world sounds); no Ratmod or Pew Pew Productions asset is replaced. Grism and Major keep their own folders so id's Sarge and Major are not mixed with them. Credits are in `docs/CREDITS.txt`.
- Full asset audit: no file in `assets/` or the built paks is a copy of an id Quake III / Team Arena file (SHA-256 against baseq3 and missionpack), and every image was checked by eye and by perceptual match.
- id-derived missionpackplus art replaced with new RWA art: CTF team banners (`textures/ctf2/redteam01-03`, `blueteam01-03`) and `team_icon/*` are RWA crests (1024x1024); the flag, skull and harvester orb HUD icons are redrawn (256x256, in a Quake 3 style square); the rocket explosion is a new fireball over the OpenArena sparks. Flag status icons `iconf_*1-3` are OpenArena's. `textures/common/mirror1.tga` and the unused `gratelamp.tga` are gone.
- OpenArena logos and "OpenArena" / "Open Quartz" text in the imported textures (CTF flags, banners, wall signs, decals, team symbols) and the placeholder or joke textures are replaced with RWA art. Pure RWA art is drawn at higher power-of-two sizes; OpenArena art underneath keeps its own size (nothing is upscaled).

### Source
- Version is now RWA 1.02 beta (engine and gamecode).
- Renderer API version 9: the renderers get `FS_FileLayer` from the engine (which game folder a file loads from). Both renderer libraries are built with the engine, so mixing them with an older engine is refused instead of crashing.
- Every change RWA made to the upstream code (Quake3e, Missionpack+, UI Enhanced) since the first import is marked with an `RWA:` comment; deletions are not marked. The vendored libcurl headers carry one note at the top.

## 1.01 — 2026-12-15

Engine and gamecode both report **RWA 1.01**. Network protocol is still 75. This section lists everything since 1.0.1 beta.

### Modes
- New playable modes: **2v2 Duel** (`2v2`, CPMA 2v2 rules: 2 players per team, 100 health / no armor, gauntlet + machinegun with 50 bullets, 15 minutes, weapons respawn in 10 seconds, dead players drop nothing) and **Instagib TDM** (`itdm`: TDM teams, railgun + gauntlet, one hit kills, rail jump, no items, no fall or self damage, 15 minutes / 150 frags). Both are in the default `server_availableModes` ("1v1 2v2 ffa iffa tdm itdm ctf 1fctf ictf") and have example pools in `docs/mappools/`.
- 2v2 overtime: a score tied at the timelimit adds a 5 minute period ("Overtime: 5:00 added."); the match ends at the end of the first period that is not tied.
- Mode table: new fields teamSize, weaponRespawn, overtime and noDrops. The `ra3` row is gone (`rwa` is the RA3-style mode) and `fa` became `rft` (ReQoning Freeze); new rows `mt` (shown as ReQ1v1), `ta` (Tourney Arena) and `rfa` (Freeze Arena). These and `ca`, `rwa`, `xpctf`, `ft`, `ift` are still not available. The arena rows spawn holding the rocket launcher.
- Team damage is gone from every mode: teammates never hurt each other. `g_friendlyFire` was removed (an old config that sets it gets the "is ignored" note).

### Team lock
- New `/lock` and `/unlock` commands (team modes): a player on red or blue locks or unlocks their own team. A locked team takes no new players and no bots; an empty team unlocks itself; locks clear on map load and restart.

### Awards and announcer
- The Ratmod extra awards are in: Frags, Accuracy, Full SG, Immortality, Telefrag, Interdimensional, Dead Hand, Rocket Sniper, Air Rocket, Air Grenade, Rail Master, Rocket-Rail and LG-Rail combos, Aimbot, Show Stopper, Ambush, Kamikaze, Strongman, Hero (CTF), Butcher, Berserker, Revenge, Rat, Vaporized, and the killing sprees (5, 10, 15, 20, 25, then Grim Reaper every 5). The server tells the player and anyone following them, and logs an "Award:" line. Immortality is off in round modes.
- Medals are drawn one at a time near the top middle of the screen with the count under them (`cg_drawRewards` 1/0). Ratmod medal icons replace the old ones, except medal_victory.
- The announcer uses Ratmod's voices by treb, and every award has its own voice.

### Kill feedback and view
- `cg_hitBeep` (default 2) replaces `cg_hitSounds`: 0 off, 1 one tone, 2 tone by damage (four tiers). New `cg_killBeep` (default 0): 1 ding, 2 cha-ching, 3 gong, 4 rimshot. The missionpackplus hit sounds were removed.
- `cg_kickScale` (default 0.25) now scales how far a damage kick moves the view; 0 = no kick.
- New `cg_bob` (default 0.25) scales the view bob; 0 = off.
- New `cg_screenDamageAlpha` and `cg_screenDamageAlphaTeam` (0-255, default 200, 0 = off) for the red damage flash.
- Rocket smoke is thinner (radius 32) and grenade smoke wider (64).

### Movement and physics
- Holding jump keeps hopping on every landing.
- New `pmove_float` (default 1, systeminfo): velocity keeps its fractions, so movement is the same at every frame rate.

### Sound
- New client cvar `s_ambient` (default 1): 0 mutes map speakers (ambient loops and triggered speaker sounds).

### Unlagged and teleporters
- Gauntlet hits are lag compensated like the hitscan weapons.
- `cg_projectileNudge` now works: missiles are drawn one server frame ahead, plus the cvar's ms for other players' missiles (not grenades, not while following). `sv_fps` is now in serverinfo so the client knows the frame length.
- New `cg_predictTeleport` (default 1): the client predicts going through a teleporter that has one destination.
- New `server_teleportMissiles` (default 1): missiles go through teleporters, keeping their speed, at most 3 times; a teleport sound plays at both ends. A kill with such a missile is Interdimensional.

### HUD
- Flat 2D status bar: no 3D models or head; numbers in the menu font with a drop shadow (white, yellow when low, red when critical); icons tinted by team; a carried flag shows as a 2D icon. Score boxes and powerup timers use the menu font; your score box gets a thin frame.
- `cg_drawAttacker` and `cg_drawFriend` were removed.
- New team overlay (`cg_drawTeamOverlay`, now default 1): 0 off, 1 top right, 2 bottom right. Teammates only, up to 9 rows: status icon, short name, health/armor (hidden in instagib), weapon icon, location; flag carrier highlighted, dead dimmed. Spectators following a player now get that team's overlay data.
- Team markers (QL style): a triangle colored by health with the short name above each living teammate in view, through walls.
- Weapon bar (`cg_drawWeaponSelect` 2, 3): the ammo count is drawn small over the top right of each icon. `cg_drawSpeed`: 1 under the crosshair, 2 bottom left. Both are in Setup > Game Options.
- Chat in the HUD: everyone's chat gets its own box (`cg_chatHeight` 8, `cg_chatTime` 3000, `cg_chatPosition` 0 bottom left / 1 top left); the team chat box is on by default (`cg_teamChatHeight` 8). Chat shown in a box stays off the engine notify lines; kill and server messages stay there.
- Stats panel (CPMA style): `+wstats` shows live stats at the bottom left; at the end of the match it slides in by itself and goes away on the scoreboard key or after `cg_wstatsTime` seconds (15). In duel both players are shown side by side.
- End-of-match scoreboard shows your award counts (or the followed player's) as a medal row. New `cg_drawRewardsRowSize` (1-9, default 1) shows that many queued medals side by side. The medal is drawn lower while following so it no longer covers the "following" label.

### Short names
- New `shortName` userinfo cvar (`/shortname`): at most 5 letters/digits, color codes allowed; empty = the first 5 letters/digits of the name. Bots get theirs automatically. Used by the team overlay and team markers.

### Queue
- Every gametype has a line to play: a player who cannot join because the game or team is full (or locked) is put in line and joins by himself when there is room; humans go before bots, then by time waited. In Duel the winner stays and the loser goes to the back of the line.
- The scoreboard's spectator strip (every gametype) tags each spectator: `[n]` place in line, `[S]` only watching. A spectator in line sees "in line to play: n".

### Docs
- Cvar, command, install and credit docs updated for the changes above.

## 1.0.1 beta — 2026-12-06

Engine and gamecode both report **RWA 1.0.1 beta**. Network protocol is still 75, so 1.0.1 beta connects to 1.0.0 beta, 0.3.4a, 0.3.4, and 0.3.3b. This section lists everything since 1.0.0 beta.

### Shotgun
- The shotgun now fires one fixed pattern, the same every shot, like Quake Live: 20 pellets of 5 damage (100 total), spread 800. It was stock Q3: 11 pellets of 10 damage at random spots in a 700 square, different every shot. The pattern is 1 center pellet plus rings of 4, 6 and 9 at 0.33, 0.66 and 1.0 of the spread, with staggered start angles (5, 10 and 0 degrees) so the rings do not line up. At 300 units the outer ring is about 29 units from the center. The numbers are in `g_tuning.h`, and game and cgame share `BG_ShotgunPelletOffset`.
- New client cvar `cg_trueShotgun` (archived, default 0, visual only). 1 draws the impacts exactly where the fixed pattern hits. 0 draws 20 marks at random spots over the same round area, so each shot looks different; hits are the same either way. Game Options has a "True Shotgun" on/off button for it.

### Ready-up
- Ready-up is on in every mode except single player. The `g_doWarmup` cvar and the `dowarmup` callvote are gone (no alias). Stock `g_warmup` is still the countdown length after enough humans are ready (0 means the match starts immediately once they are). `/ready` or `/readyup` toggles your ready state and `/notready` clears it. The countdown only starts once `sv_warmupReadyPercentage` (default 0.51, rounded up) of the playing humans are ready; unreadying during the countdown stops it. Only playing humans count for the percentage and at least one human must be ready: bots never count, never block and never start a match, so a bots-only server stays in warmup. Single player has no ready-up: the match starts with a fixed 5 second countdown once every arena bot has joined, or 15 seconds after the map loaded if a bot never joins. That countdown is separate from `g_warmup`, and `g_minPlayers` does not gate it.
- The Start Server menu's "Allow warmup" on/off radio is replaced by a "Warmup time:" seconds field (default 20, the stock `g_warmup` value; 0 starts the match as soon as enough humans are ready). Starting a server writes `g_warmup` from that field.
- Bots: `bot_minplayers` is unchanged. A joining human goes to the team with fewer humans and always gets a slot: if `g_maxTeamPlayers` / `g_maxPlayers` would be exceeded and a bot is there, the bot is kicked instead of refusing the human. A human balances against humans only for `g_teamForceBalance`. A human leaving while other humans play is no forfeit. When no human is playing any more in the middle of a match (only bots), the match is forfeit: the same map restarts (no map change, no rotation advance, no end-of-match vote), bots fill spots per `bot_minplayers`, and the game waits in warmup for a human to `/ready`. A human who is only spectating does not keep the match going. Tournament uses the same ready and forfeit rules, and a waiting human is pulled into the duel ahead of a waiting bot. In single player a mid-match forfeit reloads the arena with `spmap` so it stays single player; ready-up and `g_minPlayers` / player limits do not apply there.
- The warmup banner shows "Waiting for players to ready up" and how many are ready, and the scoreboard shows Rdy next to ready players.
- Team-mode cvars `g_minTeamPlayers` (default 1, players each team needs before warmup can advance; it was a fixed 1) and `g_maxTeamPlayers` (default 0 = no limit; a player or bot who would join a full team stays a spectator, "Red team is full."). These were briefly named `g_teamSizeMinimum` / `g_teamSizeMaximum`; there is no alias for the old names.
- FFA-type cvars `g_minPlayers` (default 2, playing players needed before warmup can advance; this is the stock Quake III requirement) and `g_maxPlayers` (default 0 = no limit; a player or bot who would join a full game stays a spectator, "The game is full."). These apply to FFA-type modes only (including iffa), not to team modes, tournament / 1v1 (still exactly 2 playing, with the stock spectator queue), or single player. `sv_maxclients` is still the engine connection cap; stock `g_maxGameClients` is unchanged.

### Cvar rename
- `g_rotation` was renamed to `server_rotation` (still 0/1, archived). The game-side vmCvar is `g_serverRotation`. An old `set g_rotation` in a leftover config is no longer read.

### Voting
- `callvote nextmap` no longer takes a pool line argument. `/cv nextmap` always advances to the next pool map, and is still refused with "Next map is not available: no map pool on this server." when `server_rotation` is 0 or the pool has no usable lines. Extra arguments are ignored (stock `callvote nextmap` only read the type). Admin / rcon `rotate [line]` is unchanged.

### Config and binds
- The one-time `Key_ApplyUnboundDefaults` pass (and the `rwa_configVersion` cvar that gated it) was removed. Factory binds come from `default.cfg` only when `rwaconfig.cfg` does not exist (a fresh install, or the file was deleted). If the user has a `rwaconfig.cfg` (it starts with `unbindall` and then their binds), those choices are not overwritten on the next launch.
- The dedicated server now has a single config: `rwaserver.cfg` (source `assets/rwaserver.cfg`). It replaces both `server.cfg` and `rwaconfig_server.cfg`. Admins edit it as they like. If the file is missing, the server writes the shipped default once and runs it; it never overwrites an existing file and never dumps archived cvars into it. Anything not set in the file stays at its default. Leftover `server.cfg` / `rwaconfig_server.cfg` files are not exec'd. The client still uses `rwaconfig.cfg`. `writeconfig <file>` on a dedicated server still writes a generated archived-cvar dump to a name you choose, but it refuses to write `rwaserver.cfg`.

### Menu
- The `menuback` and `menubackRagePro` shaders pointed at `textures/sfx/logo2048.tga` and `logo1024.tga`, which are not in RWA or the id paks (the shader file came from a high-res gfx.shader; id only ships `logo512`). Both now use the shipped `ui/assets/rwa_menuback.jpg`, the same art as `rwa_menuback`.

### License
- Added a top-level `COPYING.txt`, identical to `engine/COPYING.txt` (GNU GPL v2), so the repository is detected as GPL-2.0.
- Added GPL v2 source headers to RWA-original files that had none, and to Quake3e / missionpackplus files that were already GPL-derived but shipped without a header. Existing notices were left as they were. UI Enhanced files keep Ian Jefferies / HypoThermia's own terms; those are not a GPL license, so no GPL header was added there.
- Added the official license texts for the bundled Windows libraries (SDL 2.0.10, zlib license; libcurl 8.23.0, curl license) under `docs/third-party/`, and pack them into `rwapak1-scripts.pk3` with the other third-party licenses.

## 1.0.0 beta — 2026-12-06

Engine and gamecode both report **RWA 1.0.0 beta**. Network protocol is still 75, so 1.0.0 beta connects to 0.3.4a, 0.3.4, and 0.3.3b. This section lists everything since 0.3.4a.

### Modes
- A mode is a named, hard-coded rule set on top of a gametype (`bg_modeTable[]` in `bg_misc.c`, shared by game, cgame, and the menus). Fifteen rows exist. `1v1`, `ffa`, `iffa`, `tdm`, `ctf`, `1fctf`, and `ictf` are playable. `2v2`, `ca`, `ra3`, `rwa`, `ft`, `fa`, and `ift` are in the table but cannot be picked until their mechanics exist. `xpctf` is not planned (see `TODO.md` Ideas).
- Each mode fixes falling damage, self and team damage, spawn health and armor, spawn weapons and ammo, the weapon in hand, item pickups, instagib, footsteps, rail jump, and grapple. These have no cvars any more and cannot be changed by config, rcon, or vote. `timelimit`, `fraglimit`, and `capturelimit` stay ordinary cvars; a mode sets them when it is applied. The full table is in `docs/cvars/server.txt`.
- New cvars and commands: `g_mode` (serverinfo, set by the game), `g_modePending`, `server_availableModes` (modes players may vote for, sent as `CS_AVAILMODES`), the `mode [name]` console / rcon command, and `applymode`. `map <mapname> [mode|gametype]` takes a mode or gametype as a second argument.
- `callvote mode <name> [map]` replaces the `g_gametype` vote and applies immediately. `callvote map <mapname> [mode]` can name a mode.
- The Start Server menu, Call Vote menu, and connecting screen show modes (the mode title is on the scoreboard and connecting screen too). Overload and Harvester are hidden from menus and votes; the code still exists and the server console can still set them.
- `g_friendlyFire` is read-only 0 and `g_noSelfDamage` is unchanged; team damage is a mode rule. `g_dmflags` is no longer archived or sent in serverinfo. `g_allowKill` (default 0, archived) controls `/kill` in every mode.
- Auto join is split in two: `g_autoJoin` (0 or 1, default 0) for FFA and duel, and `g_teamAutoJoin` (0 or 1, default 0) for team modes. `g_teamForceBalance` now defaults to 1. The Start Server menu has an Auto join switch for FFA and duel as well, and no Friendly Fire control.

### Rotation and map pool
- `g_rotation` is 0 or 1 (it used to name a rotation script file; that format is gone). 0 picks a random allowed mode and a fitting map (an admin-set `nextmap` / `vstr` chain still wins). 1 plays `server_mapPoolFile` (default `mappool.txt`) in order, one `map|mode` line per map. A callvote map or mode, or a console `map` command, is a one-map detour; afterwards the rotation resumes after the last pool map played. `rotate [line]` (console / rcon) and `mappool_reload` are new. An empty, missing, or unusable pool warns and acts as 0.
- The per-mode `<mode>pool.txt` files and `sv_mapPoolDir` are gone. A default `mappool.txt` (baseq3 FFA / TDM / CTF maps, no 1v1 lines) ships in `rwapak1-scripts.pk3`. Example pools for every available mode are in `docs/mappools/`. The 1fctf example lists the Team Arena maps tagged `oneflag` and notes that the Team Arena paks are required; stock `q3ctf*` maps do not fit 1fctf.
- A dedicated server started with no `+map` loads a short bootstrap map, then the game rotation picks the first real map. The internal flag for this is `sv_autoStart` (`CVAR_ROM`).
- Game-side map changes go through `G_QueueMapCommand` with a watchdog. If the engine refuses the change (arena not marked for the gametype, missing bsp), the game reports it and keeps running instead of freezing; after an end-of-match exit it reloads the current map once.
- Cvar names changed: `sv_mapPoolFile` to `server_mapPoolFile`, `server_availmodes` to `server_availableModes`, `rwa_autostart` to `sv_autoStart`.

### Voting
- `g_mapVote` (default 1) offers up to three maps at intermission, never the map just played: with a usable pool, the next pool map in its pool mode plus two random installed maps that are not in the pool and fit the current mode; with no pool, three random fitting maps. Duel votes use only the pool's 1v1 lines; with none, the stock loser kick and `map_restart` run. A winning pool card advances the rotation; a winning random card is a one-map detour. The vote is a q3_ui menu of clickable levelshots (`ui_eom_mapvote.c`).
- `callvote nextmap [line]` replaces the stock `vstr nextmap` vote. It is allowed only when `g_rotation` is 1 and the pool has usable lines; otherwise it is refused with "Next map is not available: no map pool on this server."
- `callvote dowarmup 0|1` sets the stock `g_doWarmup` cvar (`/cv dowarmup 0`). `g_doWarmup` is a changeable archived cvar again (default 1); it had been forced read-only to 1. The `g_warmup` and `warmup` vote types are gone; `g_warmup` remains the warmup length.
- `server_availableVotes` (default `map_restart map nextmap kick clientkick mode dowarmup timelimit fraglimit capturelimit`) is a space-separated list of allowed `/callvote` types (`*` is also accepted). It is sent as `CS_AVAILVOTES`, and the in-game Call Vote menu shows only the allowed types. `g_allowVote 0` still disables all call votes. The end-of-match ballot and team votes (`callteamvote`) are not filtered by this list.
- Vote types removed: `rotate`, `g_gametype` / `gt` / `gametype` (replaced by `mode`), `g_unlagged` (the cvar is gone), and `g_warmup` / `warmup` (replaced by `dowarmup`). `/cv` is an alias for `/callvote`. The Call Vote list no longer cuts mode titles short (menu string length 16 to 24).

### Dedicated server config
- `baserwa/server.cfg` holds the admin-changeable settings, in sections. The dedicated server runs it after `rwaconfig_server.cfg` and before `autoexec.cfg`, so its values win. If the file is missing, the server writes the default again (the same text is embedded from `assets/server.cfg` via `engine/code/qcommon/rwa_servercfg.h`, checked with `make servercfg-check`). It is never packed. A commented copy with every default is `docs/server.cfg.example.txt`. `make install` copies `assets/server.cfg` to `PREFIX/baserwa/` unless one is already there.

### Cvar lockdown
- Tuning cvars were removed (speed, gravity, knockback, quad, weapon damage and splash, spawn health / armor / ammo, item respawns, grapple numbers, obelisk and cube values, `removeammo` / `removeitem` / `removepowerup` / `removeweapon`, `g_wpflags`, `g_startingWeapon`, `g_instagib`, `g_1FRespawn`, `g_loadCustomEnts`, `g_enableDust`, `g_enableBreath`, and the rest listed in `docs/cvars/server.txt`). Their values are constants in `gamecode/code/game/g_tuning.h`, mode-table fields, or the map's worldspawn keys (`enableDust`, `enableBreath`, sent as `CS_GAMEFX`). An old config that still sets one gets an ignored-cvar note on map load.
- `g_unlagged` was removed; Unlagged is always on. The client cvars `cg_delag` (1) and `cg_trueLightning` (1.0) are read-only.
- `g_predictPVS` defaults to 1. It uses the Quake3e `SVF_SELF_PORTAL2` engine extension, which this engine has.
- `g_railJump` is a mode-table field: on for the instagib modes (`iffa`, `ictf`, `ift`) only. `g_grapple` is a mode-table field and is off in every mode for now.
- `g_smoothClients` stays a changeable cvar (default 1, archived).
- `sv_levelTimeReset` is read-only 1: level time resets when a new map loads. It had been an archived cvar defaulting to 0.
- cgame shotgun pellets now use the shared pellet constants. They used to read values the server never sent, so the client drew zero pellets.

### Map fit
- One fit rule is used everywhere (engine `map` command, pool, rotation, ballot, votes) from `bg_mapfit.h`: frag modes (ffa, iffa, tdm, 1v1) run on any installed map, including one with no arena file; flag modes (ctf, ictf, 1fctf) need the arena type tag (`ctf`, or `oneflag` / a Team Arena flag layout for 1fctf). The engine reads `.arena` / `arenas.txt` the same way the game does. Stock `q3ctf*` maps are two-flag only and do not fit 1fctf.

### Scoreboard and connecting screen
- The in-match scoreboard was rewritten (`cg_scoreboard.c`) to a per-mode column layout in the 640×480 virtual screen, with compact rows when needed. Notify lines are hidden while the board is up (`con_hideNotify`), and the warmup banner is not drawn over it.
- The server sends scores with a new chunked `rwscores` command: kills, deaths, damage given and taken, and state flags per player. Duel matches also send each player's per-weapon shots, hits, and kills (`rwwstats`). An old server that only sends `scores` still works; the new columns stay empty.
- The connecting-screen map title shrinks or wraps so a long worldspawn message fits on the levelshot, and the screen shows the running mode title. Download progress is drawn in the right column.
- Deaths are kept across a team change on the same map.

### Gameplay fixes
- Movers and projectiles keep their precision on long-running servers: `BG_EvaluateTrajectory` applies whole seconds and the millisecond remainder separately (a 32-bit QVM float is no longer exact after about 4.66 hours), and `func_rotating` re-bases its angle into 0–360 so it no longer stutters.
- The footsteps rule from the mode table is applied to client prediction as well as the server.

### Config and default binds
- After `rwaconfig.cfg` is exec'd (it starts with `unbindall`), new binds added to a later `default.cfg` are applied only on keys that are still unbound (`Key_ApplyUnboundDefaults`, gated by `rwa_configVersion`). Custom binds are left alone.

### Packs and install layout
- `make` builds six `rwapak*.pk3` files with `pack-pk3.py`: `rwapak1-scripts` (default.cfg, scripts, `mappool.txt`, readme, credit and license texts), `rwapak2-media`, `rwapak3-models`, `rwapak4-maps` (placeholder), `rwapak5-ta` (placeholder), and `rwapak6-vm` (QVMs; sorts last so they win over any id `vm/`). This replaces the single `rwapak0.pk3`.
- Install layout, search order, and why `maps/` is a separate folder are in `docs/folders.md`. `INSTALL.txt` and the README now cover the dedicated server, `server.cfg`, and the pak names.

### Menu fixes
- Spin controls and radio buttons in q3_ui now fire their change callback whenever the value changes, on every key path, even with menu sounds off.
- Start Server: the game type spin is a mode picker on every tab, the pick is saved (`uie_mode`), and a saved Overload or Harvester pick falls back to FFA.

### Build and Windows
- 32-bit Windows is rejected by the engine Makefile (`PLATFORM=mingw32 ARCH=x86` errors out). The 64-bit MinGW client now links vendored libcurl 8.23.0 (was 8.4.0) with schannel (`-lbcrypt -lsecur32 -ladvapi32`). The 32-bit MinGW and leftover Visual Studio libcurl binaries were removed. The version string is taken from the whole quoted text after `RWA `.
- Compiler warnings fixed: `u` suffixes on the `QMF_*` flags in `ui_local.h`, direct function-pointer casts in `cg_main.c`, a stray semicolon in `g_spawn.c`, and two libvorbis sources that zero a local buffer first so gcc 14 `-Wmaybe-uninitialized` stays quiet (values are unchanged).
- Unused missionpackplus grenade-explosion frames under `assets/models/weaphits/glboom/` were removed. The shader uses the stock id paths, which load from the player's own paks.

## 0.3.4a — 2026-11-29

Engine and gamecode both report **RWA 0.3.4a**. The 64-bit Windows client now has SDL and zlib built in, so it does not need `SDL264.dll` or `zlib1.dll`. Network protocol is still 75, so 0.3.4a connects to 0.3.4 and 0.3.3b. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot). The Windows exe was cross-compiled and not run as a game.

### Windows
- 64-bit MinGW client links a static SDL 2.0.10 (`engine/code/libsdl/windows/mingw/lib64/libSDL264.a`, built from the official SDL 2.0.10 source) and static zlib (`-l:libz.a`). `SDL264.dll` is no longer copied next to the exe. Controller, window, and sound still use SDL. The OpenGL and Vulkan renderers stay separate DLLs that the client loads at run time. The dedicated server does not use SDL, curl, or zlib.
- The old `SDL264.dll` and `libSDL264.dll.a` stay in the tree. The 32-bit MinGW path still links and copies `SDL2.dll`. Linux still uses the system `libSDL2`.
- A 64-bit MSYS2 or MinGW link needs the vendored `libSDL264.a` and a MinGW static zlib. `docs/BUILD.md` lists the packages.

## 0.3.4 — 2026-11-29

Engine and gamecode both report **RWA 0.3.4**. Unused engine and gamecode removed. The team orders menu is now defined by game type. The Urban Terror server-browser filter is gone. Network protocol is still 75, so 0.3.4 connects to 0.3.3b. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Unused code
Removed code that was not compiled, not reachable, or not used:

- Global rankings: engine `sv_rankings.c`, game `g_rankings.c` / `g_rankings.h`.
- Unread `com_protocolCompat` flag. A `-compat` suffix on `protocol` is still stripped and ignored, so `+set protocol 75-compat` still becomes 75.
- Unused `Com_MD5Buf`. `cl_guid` still hashes `rwakey` with `Com_MD5File`.
- Unused MASM files `engine/code/asm/common_x64.asm` and `snd_mix_x64.asm`. The `.s` mixer files and `qasm.h` stay.
- Never-compiled `engine/code/unix/linux_joystick.c`. SDL joystick support is unchanged.
- Windows MIDI input (`USE_MIDI` in `win_input.c`).
- Unused Mumble stub and the dead VoIP capture ifdefs (`USE_VOIP` was never defined). Sound playback is unchanged. `svc_voipSpeex` / `svc_voipOpus` still just return. Those enum values stay.
- Leading `q3a:/` strip on the connect address. Trailing-slash trim stays.
- Server `USE_BANS` (`banUser`, `banClient`, the ban file) and the leftover authorize-server `ipAuthorize` handler. `sv_filter` / `filtercmd` stay as the ban system.
- PunkBuster: browser filter, unused item/message strings, `serverInfo_t.punkbuster`, the info-key parse, and unused `SORT_PUNKBUSTER` (both `ui_public.h` copies). Sort keys 0–4 are unchanged. UI syscall `trap_SetPbClStatus` stays at `-88`; the engine still returns 0.
- Remaining CD key leftovers after 0.3.3b: `CL_CDDialog` / `cls.cddialog`, the gamecode `trap_GetCDKey` / `trap_SetCDKey` / `trap_VerifyCDKey` C wrappers, `CDKEY_LEN` / `CDCHKSUM_LEN`, and the UI `UI_HASUNIQUECDKEY` case (an unknown UI command still returns `-1`). Syscall numbers and the engine no-ops stay. `ERR_NEED_CD` is never raised; if it arrived it would be handled like `ERR_DROP`. `UIMENU_NEED_CD` / `UIMENU_BAD_CD_KEY` still open the main menu.
- Unreachable q3_ui files: old System Setup `ui_options.c` (Setup still opens Options through `ui_preferences.c`), `ui_spreset.c`, and `ui_teamorders.c`. The `ui_teamOrders` command, the Controls bind, ESC TEAM ORDERS, and DynamicMenu Team Orders open the team orders menu (still the UI Enhanced dynamic menu).
- Unused `modulus.c` (a standalone helper, never built into the game) and `cg_particles.c`. The `TMOD_*` defines stay. Live particle code stays in `cg_marks.c`.
- `cgame.def`, `game.def`, and `ui.def`.
- Stale `gamecode/build/win32-qvm/` (Windows copies of the QVM tools, `compile.bat`, and incomplete q3asm lists). QVMs still build with `make gamecode` via `gamecode/build/linux-qvm`. Windows still uses the pk3 from Linux `make pak`. MinGW / MSYS2 still builds the Windows engine and renderer DLLs, not QVMs. `docs/BUILD.md` no longer mentions `compile.bat`.
- Unused UI copy of the connect-screen hostname draw helper in `ui_atoms.c`. Cgame still draws the loading-screen hostname.

### Menus
- Team orders: the Controls bind label is now `team orders` (the command is still `ui_teamorders`). The team orders command list is defined by `g_gametype`. Team Deathmatch has the general orders only. CTF adds Capture Flag, Defend Base, Escort the Carrier, and Retrieve Our Flag. One Flag CTF adds Capture Flag, Defend Base, and Escort the Carrier. Overload adds Attack Enemy Base and Defend Base. Harvester adds Harvest and Defend Base. My task? shows in CTF, One Flag CTF, Overload, and Harvester. Retrieve Our Flag is team chat `%s return the flag`. Escort the Carrier is the Mission Pack voice order: `vsay_team followflagcarrier` for Everyone, `vtell <client> followflagcarrier` for a named bot. Other orders stay team chat (`%s get the flag`, `%s defend the base`, `%s attack the enemy base`, `%s harvest`, `What is my job`). The Team Arena scripted menu and HUD team-order picker stay removed.
- Server browser no longer drops servers whose `game` key is `q3ut4` (Urban Terror). Protocol 75 already lists only RWA servers.

### Comments
- The `TMOD_*` comment in `bg_public.h` no longer names the deleted `modulus.c`.
- The particle section in `cg_marks.c` no longer names the deleted `cg_particles.c`.

## 0.3.3b — 2026-11-29

Engine and gamecode both report **RWA 0.3.3b**. Own network protocol (75), random `rwakey` for `cl_guid`, `~/RWA` home folder on Linux, Visual Studio projects removed. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Protocol 75
- Network protocol is 75 (was 68, with 71 as the checksum protocol). Client and server speak only 75. Protocol 68 connects are rejected. The UDP spoofing checksum is always used on live connections. The client no longer falls back to 68, and the server browser lists only protocol 75 servers. Older RWA, Quake 3, and ioquake3 / Quake3e builds cannot connect to an RWA 0.3.3b server, and RWA 0.3.3b cannot connect to theirs.
- New recordings are `.dm_75`. Playback of `.dm_66`, `.dm_67`, `.dm_68`, and `.dm_71` is kept.
- Dedicated servers still heartbeat `QuakeArena-1`, so they keep listing on the existing Quake 3 masters, under the protocol 75 query (`getservers 75`). `sv_master1-3` hosts and the IPv6 `getserversExt` game name `ReQoningWaveArena` are unchanged.

### cl_guid / home folder
- Client writes a 2048-byte random `rwakey` in the home folder on first launch (`~/RWA/rwakey` on Linux, the install folder on Windows) and hashes it into `cl_guid`. Random bytes come from the OS (`/dev/urandom` / `CryptGenRandom`). `cl_guid` comes only from `rwakey`.
- The engine no longer reads or writes `q3key`, and the CD key code path is removed (no `cl_cdkey`, no CD key validation, no authorize-server request). The UI CD key syscalls stay at the same numbers: get returns an empty string, set is ignored, verify always passes.
- Makefile and CMake client builds define `USE_MD5` and `USE_Q3KEY` so that path is compiled in.
- Linux default home folder is `~/RWA` (was `~/.q3a`). Windows default remains the install folder. An existing `~/.q3a` config and the old `cl_guid` do not carry over; RWA starts with a fresh config and a new `rwakey` in `~/RWA`.

### Build
- Removed the Visual Studio project files (`engine/code/win32/msvc2005/`, `engine/code/win32/msvc2017/`, `gamecode/build/win32-msvc/`) and the MSVC section of `docs/BUILD.md`. Windows builds with the MinGW / MSYS2 engine Makefile. `gamecode/build/win32-qvm/` is kept.
- `./reqwa.x64 --version` / `-v` (and the dedicated binary) print `Linux RWA 0.3.3b Full Executable` / `Linux RWA 0.3.3b Dedicated Server` plus the build date. That text is not shown on a normal launch. Windows has no matching `--version` print.

### Menus
- Internet server browser no longer shows "Visit www.quake3world.com - News, Community, Events, Files" in the status bar. That bar is blank, same as the other server lists.

## 0.3.3a — 2026-11-29

Engine and gamecode both report **RWA 0.3.3a**. Docs and assets cleanup. Menu cursor is unchanged from 0.3.3. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Docs and assets
- One `assets/` folder. The missionpackplus files that lived in `gamecode/assets` moved into it. `make pak` copies only `assets/`.
- New root `docs/`: `CREDITS.txt`, `BUILD.md` (Linux, MinGW, MSYS2, MSVC; no macOS or OpenGL2), cvar notes (`docs/cvars/`), the `sv_filter` format (`filter.txt`), and the Threewave level-requirements PDF. The PDF, build guide, and cvar notes stay in the repo only.
- `make pak` also packs `docs/CREDITS.txt`, the GPL `COPYING.txt`, `id-readme.txt`, and the libogg, libvorbis, and libjpeg license texts under `docs/` / `docs/third-party/`. `make install` copies `CREDITS.txt` next to the game.
- Removed the upstream Quake3e and missionpackplus READMEs, the rest of `engine/docs`, the Quake3e GitHub workflow, `gamecode/MAPS.md`, the 195 `example-maps` `.ent` files, both old id SDK license copies, the Visual Studio `.user` files, and the unused edawn `gamecode/build/linux/Makefile`.
- GPL `COPYING.txt` and `id-readme.txt` stay in `engine/`. Library licenses stay in `engine/code/`. `docs/cvars/server.txt` notes that its gametype list is the old Missionpack+ 0–4 set. `docs/filter.txt` notes the server loads `filter.txt` from the game folder, not this repo copy.

### Menus
- Removed the unused UI Enhanced 1.2 `.tga` art (50 files) and the unused `ui/assets/3_cursor3.tga` plus its `rwa_menu.shader` stanza. The 36 themed controls in `assets/menu/uie_art/` stay. `uie_creditdisc` was removed from `uie_icons.shader` with `disc.tga`.
- Corner UIE logo removed from the main, map, map-select, and player-model menus. No replacement mark.
- UIE credit line removed from the main menu. Id Software line kept (and the DEMO line in the demo branch). Credits screen, README, `CREDITS.txt`, and INSTALL still credit UI Enhanced 1.0 by Ian Jefferies / HypoThermia.
- Menu cursor remains the 0.3.3 original arrow (`menu/art/3_cursor2`).

## 0.3.3 — 2026-11-29

Engine and gamecode both report **RWA 0.3.3**. Renderer purge, menu theme, connect/loading screens, controller, default binds, and id pak join check. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Renderer / platforms
- Removed the ioquake3 OpenGL2 renderer (`engine/code/renderer2`), its Makefile targets (`USE_OPENGL2`, `reqwa_opengl2_*`, GLSL stringify) and its MSVC projects.
- Removed the macOS build: Darwin section of the engine Makefile, `libsdl/macosx`, `make-macosx-*.sh`, the `.icns`, and Mac-only `MACOS_X` / `__APPLE__` branches in RWA engine code. Bundled third-party code (libsdl headers, libcurl, libjpeg, libogg, libvorbis, Vulkan headers) is unchanged.
- The client still DLOPENs `reqwa_opengl_*` and `reqwa_vulkan_*`. OpenGL is the default `cl_renderer`. Setup → Graphics offers OpenGL / Vulkan.
- If Vulkan fails to start, the client unloads it, restarts on the classic OpenGL 1.1 renderer, and saves `cl_renderer` `opengl`.
- Added `r_mode 25` 2560x1440. Existing mode numbers are unchanged.
- Video menu uses the real modes, including desktop and custom, instead of forcing 640x480.

### Fonts
- FreeType TrueType rasterizer removed from `tr_font.c`. The stub still loads pre-rendered `fonts/fontImage_<n>.dat` if present. `r_saveFontData` is removed. No runtime TTF.
- Console stays on `gfx/2d/bigchars`.

### Menu theme
- Original RWA steel/cyan/white art: buttons, frames, tabs, medals, cursor, `unknownmap`, `rwa_loadback`.
- User menuback `ui/assets/rwa_menuback.jpg` on the main and error menus only (not connect/load).
- Thin frame rails at any resolution. Menu text colors are white / cyan.
- Prop fonts are outlined Michroma in 2048 atlases; UV math is still `/ 256`.
- UIE 1.0 `q3_ui` is kept. UIE `.tga` art is still in the repo; the themed `.png` files are used through `rwa_menu.shader`. RWA is not shipped as UI Enhanced.
- Sliders are still sliders. Setup, Main, and in-game ESC layouts are not moved to a left column.

### Connecting / loading
- Connecting (UI): centered CONNECTING TO + IP. The 320x240 frame always shows `menu/art/rwa_connectshot`. This screen stays up through downloads; download progress draws inside the frame.
- Loading (cgame): two-column QL-style layout with levelshot, SERVER HOST = `sv_hostname` with `^` colors (shrinks from 1.0 to 0.75 to fit, then a white "..."), and GAME DETAILS.
- Background is `rwa_loadback`, not the menuback.
- The global MOTD bar still reads `motd` from `updateInfoString`; it is empty because `CL_RequestMotd` is `#if 0`.

### Controller
- Called Controller, not Joystick. SDL game controller is on by default and can be toggled live. Analog look. `in_joystickRaw` for wheels / flight sticks.
- Pad defaults are in `default.cfg`. In menus A = enter, B / Start = back, d-pad = arrows.
- Deadzone is still a slider, named Stick Deadzone.

### default.cfg
- WASD keyboard layout (stock id layout minus arrow keys) plus pad binds.
- An existing `rwaconfig.cfg` starts with `unbindall`, so this does not rewrite an existing user's binds.

### sv_pure / id paks
- If the server references Quake III or Team Arena paks the client does not have with the same checksum, the client refuses to join and says which paks are missing and which have a checksum mismatch.
- id / `idassets` paks are never autodownloaded or served.
- Extra Team Arena paks on the client do not block a join. Booting still does not require Team Arena.

## 0.3.2 — 2026-11-29

Engine and gamecode both report **RWA 0.3.2**. Menus, HUD, and CD key. Not yet tested in a running game (client still needs id `pak0.pk3` to boot).

### Menus
- Menus are id `q3_ui` plus **UI Enhanced 1.0** (Ian Jefferies / HypoThermia). Art is `assets/menu/uie_art/` and `assets/scripts/uie_icons.shader`, taken from the UIE 1.2 release. The 1.2 `ui.qvm`, `.arena` files, and levelshots are not used. RWA is not UI Enhanced.
- Main menu: Single Player, Skirmish, Multiplayer, Setup, Demos, Cinematics, Exit. No Mods button, no Team Arena button. Menus never set `fs_game` to missionpack.
- Credit is on the main menu, the credits screen, README, and INSTALL.
- Skirmish has seven modes: FFA, Tournament, TDM, CTF, One Flag CTF, Overload, Harvester.
- Default skirmish start still writes `sv_pure 1` and `pmove_fixed 1` (UIE defaults).
- Network menu only sets `rate`. It does not set `cl_maxpackets` or `cl_packetdup`. Highest preset is 25000.

### Team Arena UI removed
- Deleted `gamecode/code/ui/` (scripted TA UI) and every `assets/ui/*.menu`, including `hud.menu` / `min_hud.menu`. Also removed `gamecode/assets` `newhud.cfg`, `oghud.cfg`, `oghud2.cfg`, and `ui/mpp*`.
- `rwapak0.pk3` no longer contains `.menu` files. Menus live in `vm/ui.qvm`.
- Moved `ui_public.h` to `gamecode/code/q3_ui/` (menu VM interface).
- Moved `menudef.h` to `gamecode/code/game/` (voice-chat enums still used by game and cgame).
- Deleted unused q3_ui files that the UIE build does not compile: `ui_cdkey.c`, `ui_mods.c`, old `ui_startserver.c`, `ui_saveconfig.c`, `ui_login.c`, `ui_rankings.c`, `ui_rankstatus.c`, `ui_signup.c`, `ui_specifyleague.c`.
- qagame and cgame still build with `-DMISSIONPACK` (unlagged, TA weapons, GTs 5–7).

### HUD
- In-game HUD is the stock Quake 3 status bar and scoreboard. `cg_newdraw.c`, `cg_hudFiles`, and `loadhud` are gone.
- Still drawn: Harvester skulls, One Flag CTF flag status, prox mine countdown, Missionpack gametype names, vote sounds, voice chat, scoreboard team-task icons, and the persistent powerup (rune) icon.
- Removed with the TA HUD: talking-head voice popup, `nextTeamMember` / `prevTeamMember` / `nextOrder`, `scoresUp` / `scoresDown`, HUD chat ticker.
- Scoreboard team-task icons still load `ui/assets/statusbar/*.tga` from the Team Arena pak if you have it.

### CD key
- CD key check is removed. No CD key menu, no Setup entry, no main-menu verify. `UIMENU_NEED_CD` / `UIMENU_BAD_CD_KEY` open the main menu. `UI_HASUNIQUECDKEY` returns false.
- Engine `UI_VERIFY_CDKEY` always succeeds. Client does not send a key to id's authorize server.
- Did not enable engine `STANDALONE` (that also changes server pmove/sync cvars). Syscall numbers are unchanged. `q3key` is still read and written; `cl_guid` is unchanged. id pak loading is unchanged.

### Unlagged / net / memory (already in this tree)
- First-person lightning always aims at the current view. `cg_trueLightning` is removed.
- Client hitscan prediction always runs when the server has unlagged (`cgs.g_unlagged`). `cg_delag` is removed.
- Dedicated `com_hunkMegs` default is 256, same as the client. `rate`, `snaps`, `com_maxfps`, `cl_maxpackets`, and zone cvars are not locked.
- Gamecode `sv_fps` default is 40, matching 0.3.1 net defaults.

## 0.3.1
- Modern video/audio/net defaults (desktop res, trilinear, 44 kHz, 125 fps, fov 100).
- User settings saved as `rwaconfig.cfg` (not `q3config.cfg`) so Steam leftover configs cannot override RWA.
- `default.cfg` is still the factory file in `rwapak0.pk3`.
- Dedicated server uses `rwaconfig_server.cfg`.

0.3.1 — 2026-09-14

- Out-of-box defaults for 2026: desktop resolution, picmip 0, trilinear, anisotropy 16, VBO, 32-bit color/textures.
- Memory: com_hunkMegs 256 (client) / 128 (dedicated), com_soundMegs 32, com_zoneMegs 12.
- Net: rate 25000, snaps 40, cl_maxpackets 125, sv_fps 40.
- cg_fov 100, s_khz 44, vsync off, com_maxfps 125.
- `default.cfg` in rwapak0 overrides id/TA 1999 defaults.

## 0.3.0 — 2026-09-14

- Play stock Quake III 1.32 demos (`/demo four`). Accepts `baseq3-1` and `missionpack-1` game versions.
- Engine and gamecode both report **RWA 0.3.0**.

## 0.2.2 — 2026-09-14

- Game pak is `baserwa/rwapak0.pk3` only. `pak3a.pk3` and `rwapak1.pk3` are not built.

## 0.2.1 — 2026-09-14

- `/cv capturelimit` works (missing comma had glued it to warmup).
- `ovld`, `harv`, and `oneflag` are accepted gametype names.
- `1fctf` is not parsed as duel. 1FCTF needs a white flag (TA mpteam*/mpterra*/mpq3ctf*, or arena oneflag).
- Removed unused home-gametype helpers. Map-only votes keep the current mode.


## 0.2.0 — 2026-09-14

First tracked release. Engine and gamecode both report **RWA 0.2.0**.

### What it is
- Standalone arena shooter on Quake3e + Missionpack+ gamecode.
- Does not launch baseq3 or Team Arena as a mod.
- Needs your own `idassets/baseq3/pak0–8`. Team Arena pak is optional.
- Extra maps go in `~/RWA/maps/`.

### Build
- One `make` builds the engine, VMs, `rwapak0.pk3`, and installs to `~/RWA`.
- Binaries: `reqwa.x64` / `reqwa.ded.x64`.
- Folder layout: `baserwa/`, `idassets/baseq3/`, `idassets/missionpack/`, `maps/`.

### Net / hits
- Unlagged the original way (server rewind + client delag).
- Bounding-box draw is cheat-protected.

### Maps / gametypes
- FFA, duel, TDM, and single-player can run on any map (including CTF maps).
- CTF, 1FCTF, overload, and harvester need the map’s arena type.
- Names work as well as numbers: `ffa`, `duel`/`1v1`, `tdm`, `ctf`, `1fctf`, `ovld`, `harv`.

### Votes (`/cv` and `callvote`)
- `/cv` is the short form of `callvote`.
- Empty `/cv` lists commands.
- Empty `/cv map` lists maps in groups (FFA / CTF / 1FCTF / OVLD / HARV).
- Empty `/cv gametype` (also `gt`, `g_gametype`) lists modes.
- `warmup` and `g_warmup` both work.
- `/cv map q3dm6` or `/cv map q3ctf1 ctf` — refuses a bad combo in red.
- `texturegrab` and `test_bigbox` stay off the vote list. Admin `/map` can still load them.

### Console
- Colored cvar prints.
- `g_gametype` shows the number and the name.

### Menu
- Team Arena style UI, RWA main menu (no Mods button).
- Branding: OrbitaL Software, based on Quake III Arena / Team Arena.
