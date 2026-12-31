<div align="center">

![ReQoning Wave Arena](docs/images/banner.jpg)

# ReQoning Wave Arena

**Enter the arena. Take the fight.**

A standalone arena shooter and an homage to Quake III Arena, Team Arena, Rocket Arena, OSP, and Threewave.

[**Download 1.16 beta**](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/releases/tag/v1.16-beta) · [**Player wiki**](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki) · [**Changelog**](CHANGELOG.md)

Windows 64-bit · Linux 64-bit · Open source

</div>

---

Duel one opponent, fight everyone in Free For All, capture the flag, or freeze the other team. ReQoning Wave Arena brings **18 game modes** together in one game. Play offline against bots, join a server, or host your own. The download includes everything you need to start playing.

<table>
  <tr>
    <td width="50%"><img src="docs/images/ctf-lava.jpg" alt="Capture the Flag on am_lavactf"></td>
    <td width="50%"><img src="docs/images/ctf-combat.jpg" alt="Combat during Capture the Flag on am_lavactf"></td>
  </tr>
</table>

## Choose your fight

| | |
|---|---|
| **Duels and deathmatch** | Duel, 2v2, ReQ1v1, Tourney Arena, Free For All, and Team Deathmatch |
| **Capture the Flag** | Classic CTF, One Flag CTF, and ReQoning CTF with Team Arena weapons and runes |
| **Rounds and freeze** | Clan Arena, ReQoning Arena, Freeze Tag, ReQoning Freeze, and Freeze Arena |
| **Instagib** | One-hit railgun action in FFA, TDM, CTF, and Freeze Tag |

Each mode has its own fixed rules for weapons, health, and armor, so the way a mode plays stays consistent from server to server. [Explore the game modes →](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Game-Modes)

## Get into the game

1. Download the Linux or Windows archive from the [1.16 beta release](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/releases/tag/v1.16-beta) and unpack the whole archive.
2. On Linux, run `play.sh` from the game folder. On Windows, run `reqwa.x64.exe`. To host a dedicated server on Linux, you can run `runserver.sh`; see [INSTALL.txt](INSTALL.txt) (included in the Linux release archive).
3. Choose **Practice** to fight bots, or **Multiplayer** to play with others.

[Read the getting started guide →](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Getting-Started)

<p align="center">
  <img src="docs/images/main-menu.jpg" alt="ReQoning Wave Arena main menu" width="80%">
</p>

## Player models and images

RWA's game images are primarily PNG. TGA and JPG images from third-party maps still load as fallbacks; see [game folders](docs/folders.md). `/screenshot levelshot` saves `levelshots/<map>.png`.

The former `smarine` player model is now **Praetor** (`praetor`). The original clean-room model **OrbitaL** (`orbital`) adds the `eyedol` alternate skin, and there are 21 bots. Old saved configs that select `smarine` fall back to the default model. See [player models, skins, and bots](docs/players.md).

## Player wiki

- [Getting Started](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Getting-Started): install and launch on Linux or Windows
- [Practice](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Practice) and [Multiplayer](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Multiplayer): your first matches, teams, and voting
- [Adding Maps](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Adding-Maps): add custom maps
- [Controls and Settings](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Controls-and-Settings) and [Console Commands](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Console-Commands)
- [Hosting a Server](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Hosting-a-Server)

## Reference and development

ReQoning Wave Arena is currently in **1.16 beta**. See the [changelog](CHANGELOG.md) and [TODO](TODO.md).

- [Quick install reference](INSTALL.txt) and [documentation index](docs/README.md)
- [Building from source](docs/BUILD.md)
- [Player models, skins, and bots](docs/players.md)

## License and credits

Built on [Quake3e](https://github.com/ec-/Quake3e) and [missionpackplus](https://github.com/Kr3m/missionpackplus). The engine and gamecode are licensed under the [GNU GPL v2](COPYING.txt). Original RWA menu art is by OrbitaLS2D, copyright Pew Pew Productions. See the [full credits and asset licenses](docs/CREDITS.txt). Community maps retain their authors' licenses.

<sub>This project is not affiliated with, endorsed by, or sponsored by id Software, ZeniMax, Bethesda, Microsoft, or Quake Live. Quake®, Quake III Arena, and Team Arena are trademarks of id Software LLC. Rocket Arena, OSP, and Threewave are the work of their original authors. RWA is an independent homage built from GPL source.</sub>
