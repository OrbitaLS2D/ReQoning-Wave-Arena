# Player models, skins, and bots

Choose a model and skin in the player model menu, or use the console, for example `/model neko/luna`. Model and skin filenames are lowercase.

| Model | Console name | Alternate skins and bots |
|---|---|---|
| Assassin | `assassin` | `ghost` (Ghost) |
| Beret | `beret` | `headcrash` (Headcrash), `macho` (Macho) |
| Grism | `grism` | `deimos` (Deimos) |
| Liz | `liz` | None |
| Major | `oamajor` | None |
| Neko | `neko` | `ankha` (Ankha), `luna` (Luna) |
| Penguin | `penguin` | None |
| Praetor | `praetor` | `ember` (Ember) |
| Sergei | `sergei` | `herzog` (Herzog) |
| Skelebot | `skelebot` | `skulldroid` (Skulldroid) |
| OrbitaL | `orbital` | `eyedol` (Eyedol) |

Every model has the skins `default`, `red`, `blue`, `pm` (bright), and `fb` (fullbright), plus the alternate skins above. OrbitaL is an original clean-room model by Pew Pew Productions. Its red, blue, and bright heads have an animated mechanical iris. OrbitaL uses Xonotic's `reptilian` player sounds. Praetor uses Xonotic `soldier`, Grism uses Xonotic `marine`, and Neko uses Xonotic `pyria-skadi`. The skin menus list default first, then alternate skins alphabetically, then red, blue, bright, and fullbright. Red and blue team skins use standardized colors on every model: the Quake III Arena CTF red and a blue with hue 220.

The player model formerly called `smarine` is now **Praetor** (`praetor`). Old saved configs that select `smarine` fall back to the default model (`grism`); choose Praetor again in the player model menu. Removed skins: Major's `leth`, Grism's `classic`, `classic_blue`, and `classic_red`, and Beret's `cooldude`.

There are 21 bots: one for each of the eleven player models (Assassin, Beret, Grism, Liz, Major, Neko, Penguin, Praetor, Sergei, Skelebot, and OrbitaL) and one for each of the ten alternate skins (Ghost, Headcrash, Macho, Deimos, Ankha, Luna, Herzog, Skulldroid, Ember, and Eyedol). The bright and fullbright skins have no separate bots. Add a bot with, for example, `/addbot Luna 3`. In team games, bots wear their team's red or blue skin.

