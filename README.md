# Call of Duty 2: Big Red One - XBE Recomp

## Decompilation progress

I'm also working on my own decompilation of the game's code. As of 24 December 2026, **19,795 functions** are
decompiled into C++, each checked to behave exactly like the original:

- **Engine:** 11,759 functions. Every small engine function is done; what remains is mostly large functions.
- **Mission scripts:** 8,036 of 8,056. All 14 missions are done; the 20 left over are not real functions.

The work is on the `testing` branch, in `src/decomp`.

[![Listed on PlayPorted](https://playported.com/badge.svg)](https://playported.com/ports/2062-call-of-duty-2-big-red-one/)

An unofficial native PC port of the original Xbox version of Call of Duty 2: Big Red One, built with
[Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp). Runs on Windows with DirectX 12.

> [!NOTE]
> No game files are included. You need your own legally acquired copy of the game.

## Original and new shaders

| Original | New water, sky and shadows |
|---|---|
| ![Original](docs/shaders-original.jpg) | ![New shaders](docs/shaders-new.jpg) |

Sun shadows:

![Sun shadows](docs/shadows.jpg)

## Features

**Controls**
- Keyboard and mouse, with rebindable keys and the mouse in every menu.
- Modern controller layout, beside the game's four.
- Xbox and PlayStation button prompts that switch with your device.
- Sprint in the campaign.

**Display**
- Any resolution, up to 240 fps or uncapped, with VSync.
- Ultrawide, from 16:10 to 32:9.
- Adjustable FOV, with world FOV up to 120 and view model up to 90.
- HDR.

**Graphics**
- Sun shadows, new water and sky shaders, cloud shadows.
- Ambient occlusion (SSAO, GTAO), MSAA and SMAA.
- Depth of field and blurred sights when aiming (the sight picture may be buggy on some guns despite my best efforts).
- Original and Remastered presets.

**Extras**
- New PC options menu, with settings saved per profile.
- Sharp text and widescreen menus.
- Developer console with commands, on the tilde key (~).
- F12 screenshots.

## Mods

Each mod is a folder of its own in `mods`, beside the exe:

- `mods\<mod>\weapons\<weapon>.txt` changes a weapon. Write only the settings you change, one a line, such as
  `fireTime 0.1`. They are read each time a mission loads.
- `mods\<mod>\textures\` holds textures, named as Texture Dumping names them.
- `mods\<mod>\missions\<mission>.txt` brings weapons of other missions into a mission. `swap thompson mg30cal` gives the
  player the M1919 wherever the mission gives a Thompson. `weapon mg30cal` only makes it available. The missions are
  named as their folders in `sp`: `prologue`, `oran`, `gela` and so on. This is read when the game starts.

Load a mission once and `originals\weapons` gets a file for each of its weapons with every setting, to copy from. Mods
load in the order of their names, and the last one wins. The log in `logs` says which files were read and which lines
were left out. A model, sound or animation named in a weapon's settings must be one the mission already has.

## Known issues

- Shaders are loaded in the background. This should eliminate stutters, but may cause a grey flicker or two on some objects.
- Blurred sights when aiming: the sight picture may be buggy on some guns.
- PlayStation prompts are visible, but the touchpad is not yet supported and I have no DualShock controller to test it with.
- Prologue mission might quickly flash a still image for a frame just before the intro text.
- Sky and Water are bugged when to set to original, use new as a workaround for now.

More in [ISSUES.md](ISSUES.md).

## Building

Made from the "World" disc (title ID 41560051, version 1). Other builds are not supported.

1. Clone with `git clone --recursive`.
2. Put `default.xbe` and the game's folders (`media`, `sp`, ...) in `assets`.
3. Install Visual Studio 2022 or newer with **Desktop development with C++**, **C++ Clang tools for Windows** and
   **C++ CMake tools for Windows**.
4. Run `build.bat`. The first build takes a while.

## Credits

- [Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp) by TGP482: the recompiler and runtime.
- [CoD2 BRO custom engine](https://github.com/SmokeDoggy044/CoD2-BRO-Native-Loader) and
  [decompilation](https://github.com/SmokeDoggy044/cod2-bro-decomp) by SmokeDoggy044: the guide for this port's
  features, the source of its sharp text, and the reference for its decompiled code. See
  [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
- jojo8479: the Modern layout's controller picture.
- Nicolae Xelu Berbece (@xelubest): the controller button prompts (CC0).
- Made with the help of [Claude](https://claude.ai).

<details>
<summary>Secrets (spoilers)</summary>

- **Cheats:** press F10, open the Cheats tab and type `brooklyn`. They can break missions.
- **Console:** the `~` key. Type `help`. Cheat commands need `sv_cheats 1` first.
- **Every mission unlocked:** name a profile `thereisacow1337`.

</details>

## Support

Tipping is completely optional. I'd much prefer you support the original creator of the toolkit,
[TGP482 on Ko-fi](https://ko-fi.com/tgp482): he's doing amazing work, and I'm just building a project off the back of it.

If you like what I've done, feel free to [buy me a sausage roll](https://ko-fi.com/jaybee2003) to help my Greggs addiction.
