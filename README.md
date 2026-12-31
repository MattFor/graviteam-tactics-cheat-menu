# Graviteam Tactics Cheat Menu

[![CI](https://github.com/MattFor/graviteam-tactics-cheat-menu/actions/workflows/ci.yml/badge.svg)](https://github.com/MattFor/graviteam-tactics-cheat-menu/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/MattFor/graviteam-tactics-cheat-menu)](https://github.com/MattFor/graviteam-tactics-cheat-menu/releases/latest)
[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
![|](https://img.shields.io/badge/-6e7681?style=flat)
[![Discord](https://img.shields.io/badge/Discord-5865F2?logo=discord&logoColor=white)](https://discord.gg/T2yNra8A9x)
[![Ko-fi](https://img.shields.io/badge/Ko--fi-FF5E5B?logo=kofi&logoColor=white)](https://ko-fi.com/mattfor)

Mod for Graviteam Tactics and Steel Armor: Blaze of War that adds endless ammunition, no damage and repairs.

![Four views of the cheats: a Sherman fires without a loading time, the page of the cheats over a battle, and a Churchill tank before and after a repair](docs/images/showcase.png)

## Features

- Endless ammunition and fuel, or fill both up once.
- No damage: hits, blasts and fire do nothing to the vehicle and the men in it.
- Weapons load at once.
- Repair a vehicle, put out its fire and heal its crew, or heal a soldier.
- Each cheat works for the unit in use or for the whole side.
- It works with [Direct Control](https://github.com/MattFor/graviteam-tactics-direct-control): the driven unit is the unit in use.

## Requirements

- Tunisia 1943, Mius-Front or Steel Armor from Steam, on Windows 11 or on Linux with Proton.
- [Graviteam Tactics Modkit](https://github.com/MattFor/graviteam-tactics-modkit) 1.4.0 or later, which loads the mod.

## Install

Run this in the game folder (Steam: Manage, Browse local files). The first zip is the modkit:

```sh
curl -LO https://github.com/MattFor/graviteam-tactics-modkit/releases/latest/download/graviteam-tactics-modkit.zip
curl -LO https://github.com/MattFor/graviteam-tactics-cheat-menu/releases/latest/download/graviteam-tactics-cheat-menu.zip
unzip graviteam-tactics-modkit.zip
unzip graviteam-tactics-cheat-menu.zip
```

On Windows, extract both zips into the game folder and start the game as usual.

Steel Armor needs the two zips with `-steel-armor` in the name.

On Linux, set the Steam launch options to `WINEDLLOVERRIDES="dinput8,dbghelp,x3daudio1_7=n,b" %command%`
for the first start. The modkit saves this setting. Then clear them.

## Usage

In a battle, select a unit and press `Delete`. Choose a line with the arrow keys or the mouse, and press `Enter`.

| Line                            | Effect                                                                   |
|---------------------------------|--------------------------------------------------------------------------|
| Cheats work for                 | The unit in use (the driven one, or the selected one), or the whole side |
| No damage                       | Hits do nothing. A destroyed vehicle stays destroyed                     |
| Endless ammunition and fuel     | Both are always full                                                     |
| Load at once                    | The weapons of vehicles and guns are ready as soon as they have fired    |
| Repair and heal now             | Mends every part, puts out the fire, heals the men who are alive         |
| Fill up ammunition and fuel now | The full stock of each type. A mission can start a unit with less        |
| Open this page                  | The key for the page                                                     |

All cheats are off when the game starts. A turret drive that was hit stays slower after a repair.

The mod adds the console command `cheat` to the modkit: `gtctl cmd cheat repair`.

## Building

With CMake and MinGW-w64. For Steel Armor: preset `mingw32`, folder `build32`.

```sh
cmake --preset mingw && cmake --build --preset mingw
cmake --install build --prefix "GAME FOLDER"
tests/battle    # plays the saved battle without a window; needs the modkit's gtctl on PATH
```

## Removal

Delete `cheat-menu.dll` and `cheat-menu.ini` from `modkit/mods` in the game folder.

## License

MIT, see [LICENSE](LICENSE). By [MattFor](https://github.com/MattFor).

This project is not affiliated with [Graviteam](https://graviteam.com/). It holds no game files.
