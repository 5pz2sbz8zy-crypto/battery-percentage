# Battery Percentage

By Soupla · Version 1.0.1 · [Français](README.fr.md)

Displays an estimated battery percentage beside the stock battery icon in native menus and Now Playing.

## Features

- Battery percentage in the status bar.
- Light and dark mode support.
- Battery level smoothing over up to 60 seconds.
- Charging and playback compatibility.
- Automatic shortening of long menu titles.
- On/Off toggle in Settings > Appearance > Battery %.
- Persistent settings without restarting.
- Native settings icon with reflection.

## Screenshots

| Light mode | Dark mode |
| :---: | :---: |
| ![Light mode](screenshots/menu-light.png) | ![Dark mode](screenshots/menu-dark.png) |
| **Appearance - Light mode** | **Appearance - Dark mode** |
| ![Settings](screenshots/settings.png) | ![Dark settings](screenshots/settings-dark.png) |
| **Now Playing** | |
| ![Now Playing](screenshots/now-playing.png) | |

## Compatibility

Tested on iPod Classic 6th generation with RepriseOS 0.5.3 and Appearance 0.1.7.

Other iPod models and third-party screens have not yet been tested.

The displayed battery percentage is an estimate, not a calibrated measurement.

## Download

[Download Battery Percentage v1.0.0](https://github.com/5pz2sbz8zy-crypto/battery-percentage/releases/latest)

## Installation

1. Download `battery.rvx`.
2. Copy it to `/Reprise/Extensions/` on your iPod.
3. Restart your iPod.

To uninstall, remove the file and restart.

## Build

Use the RepriseOS 0.5.3 RVX SDK and ARM GNU toolchain. In MSYS2 MSYS, with the toolchain installed in UCRT64:

```sh
export PATH="/ucrt64/bin:$PATH"
make SDK=/c/RepriseOS/repriseos-0.5.3/rvx-sdk CROSS_COMPILE=arm-none-eabi-
```
## Development & AI Assistance

This extension was developed by Soupla with the assistance of OpenAI's ChatGPT for code generation, debugging, technical research, and documentation.

All features were tested and validated by Soupla on a physical iPod Classic 6th generation.

## License

GPL-3.0-only.

Developed by Soupla.
