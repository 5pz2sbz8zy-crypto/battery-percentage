# Battery Percentage

By Soupla · Version 1.0.0 · [Français](README.fr.md)

Displays an estimated battery percentage beside the stock battery icon in native menus and Now Playing. Readings are averaged over up to 60 seconds. Supports light and dark themes, charging, and automatic shortening of long titles. Toggle it under Settings > Appearance > Battery % (Settings directly if Appearance is unavailable).

Tested on iPod Classic 6th generation with RepriseOS 0.5.3 and Appearance 0.1.7. Other models and third-party screens are not verified; Cover Grid does not display the percentage. The value is an estimate, not a calibrated measurement.

## Build

Use the RepriseOS 0.5.3 RVX SDK and ARM GNU toolchain. In MSYS2 MSYS, with the toolchain installed in UCRT64:

```sh
export PATH="/ucrt64/bin:$PATH"
make SDK=/c/RepriseOS/repriseos-0.5.3/rvx-sdk CROSS_COMPILE=arm-none-eabi-
```

## Install

Copy `build/battery.rvx` to `/Reprise/Extensions/` on the iPod, replacing any previous version, and restart. To uninstall, remove the file and restart.

License: GPL-3.0-only.
