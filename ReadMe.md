# AzureSky Firmware

Custom Flipper Zero firmware based on the latest official firmware, with enhancements focused on animation variety and larger animation playlists.

## What changed

### 1) Non-repeating idle animations
Idle animations now use a shuffle-bag style selector:
- Valid animations are played without repeats until all have been shown once.
- After a full cycle, a new cycle starts and avoids immediate back-to-back repeats.
- Selection still honors manifest `Weight` values within each cycle.

### 2) Themes: switchable animation sets
A **Themes** app in the main menu lets you switch between whole animation sets, one at a time.
- Location: **Main menu -> Themes**.
- **Dolphin** (the official animations from `/ext/dolphin`) is always listed first.
- Every folder in `/ext/themes` that has its own `manifest.txt` is listed after it. The folder name is the theme name.
- Pick a theme and press **Apply**. The Flipper reboots and plays only that theme's animations.
- The current theme is marked with `*`. If a theme folder is missing or broken, it falls back to Dolphin.

Each theme is self-contained, with its own manifest and animation folders:

```
SD card
└── themes
    ├── AzureSky
    │   ├── manifest.txt
    │   ├── Animation_One_128x64
    │   │   ├── meta.txt
    │   │   └── frame_0.bm ...
    │   └── ...
    └── Miscellaneous
        ├── manifest.txt
        └── ...
```

To add a theme, drop its folder into `/ext/themes`:
- `manifest.txt` must sit directly inside the theme folder.
- Every `Name:` entry in the manifest needs a matching animation folder with `meta.txt` and its `frame_N.bm` files.
- To make a longer playlist, put several packs' animation folders in one theme folder and merge their manifest entries into its `manifest.txt`.
- Don't create a `themes/Dolphin` folder. Dolphin is built in.
- `themes/.current` is created by the app to remember your choice.

Firmware updates only replace `/ext/dolphin`, so theme folders are never overwritten.

### 3) Morse Beacon app
Morse Beacon is its own app in the main menu, with a dedicated beacon icon. It is separate from the Infrared app; the Infrared app itself is unchanged from stock.
- Location: **Main menu -> Morse Beacon**.
- Supports custom text entry from the device UI.
- Includes adjustable WPM speed control.
- Supports TX routing for external IR modules: **Auto**, **Internal**, or **Ext PA7**.
- **Save Text to File** saves the current message as its own file in `/ext/subghz/morse_beacon/`, named after the message (for example `SOS_HELP.txt`). Each different message gets its own file; saving the same message again updates that file.
- **Load Text from File** opens a scrollable list of your saved messages in `/ext/subghz/morse_beacon/`. Pick one and it becomes the current message. You can also drop your own pre-typed `.txt` files into that folder.

### 4) Amiibo Browser app
Amiibo Browser (AzureSky's amiibo browser) ships inside the firmware as its own main-menu entry, so there is no need to go through **Apps -> NFC** to reach it. The app itself is the standalone v1.3 release, unchanged; only the firmware wiring is new.
- Location: **Main menu -> Amiibo Browser**, right after **NFC**, with the app's own icon. The app's name, version, author and About screen are exactly as in the standalone v1.3 release and must stay that way.
- The full amiibo library is bundled in the update package and installed to `/ext/nfc/Amiibo/By_Game/<Game>/...` (1,157 tags), the same folder layout the standalone app uses, so an existing collection there is simply refreshed and any files you added yourself are kept.
- The app binary is installed to `/ext/apps/NFC/amiibo_browser.fap`, so it also still appears under **Apps -> NFC**. If you had `nfc_figure_browser.fap` in that folder from an earlier build you can delete it.
- Baseline snapshots used by its reset feature stay in `/ext/apps_data/amiibo_browser/baseline`.

### 5) HAM Text app
HAM Text (Human Activity Mimic, AzureSky's revision of `flipper-ham` with the `.txt` file selector) ships inside the firmware as its own main-menu entry. Stock firmware does not include HAM at all. The app itself is unchanged from `AzzureSkyy/flipper-ham` v0.7; only the firmware wiring is new.
- Location: **Main menu -> HAM Text**, right after **Bad USB**, with the app's own icon.
- The app binary is installed to `/ext/apps/USB/ham_text.fap`, so it also still appears under **Apps -> USB**. If you had an older standalone `ham_text.fap` in that folder it is simply replaced.
- The text library from `flipper-ham_revision/apps_data/ham` (7 books, ~3.2 MB) is bundled in the update package and installed to `/ext/apps_data/ham_text/`, the folder the app reads from. Files you add there yourself are kept; the app's `profile.txt` (settings + last-picked book) is **not** shipped, so an update never resets it. The app creates `profile.txt` on first launch.
- Build note: the app's two icons (`I_ham`, `I_text_10px`) are compiled into the firmware icon library from `assets/icons/HamText/` instead of a per-app icon bundle, because main-menu (`MENUEXTERNAL`) apps cannot carry `fap_icon_assets`. The app's `#include <ham_icons.h>` is satisfied by a one-line forwarding header in `applications/main/ham_text/`; no app source was edited.

### 6) Battery-saving power optimizations
The firmware includes adaptive power polling to reduce idle battery drain without weakening safety checks:
- On battery while idle, only the USB-presence register is checked each second.
- Full fuel-gauge and charger readings run every 10 seconds during normal idle operation.
- Polling automatically returns to once per second when USB is connected, OTG is active, the battery is at 10% or below, or low-battery shutdown is pending.
- Explicit battery-information requests always force a fresh reading.
- An unused desktop scene tick wakeup was removed.
- Release builds default to `DEBUG = 0` in `fbt_options.py`.

For additional on-device savings, lower **LCD Backlight** and **Backlight Time** under Settings -> LCD and Notifications, and disable Bluetooth when it is not needed.

### 7) Built-in Marauder GUI and Live GPS
The firmware registers Marauder GUI as a main-menu application with a dedicated sideways open-jaw skull icon and three mouth trails derived from the official ESP32 Marauder patch artwork. It installs its bundled FAP to `/ext/apps/GPIO/marauder_gui.fap`. Its GPS menu includes a **Live GPS** screen that parses `RMC`, `GGA`, and `GLL` NMEA sentences over the existing Marauder UART connection. It displays fix status, coordinates, speed, course, altitude, and satellite count without opening a second serial port.

### 8) Version
The firmware reports itself as **6.0-AzureSky** in qFlipper, the mobile apps and the About screen. The RPC protocol version is read from `assets/protobuf/Changelog`, so qFlipper and the mobile apps connect normally regardless of repo tags.

## Building

From repository root:
- `./fbt` (Linux/macOS)
- `./fbt.cmd` (Windows)

To build an update package for qFlipper:
- `./fbt updater_package`

## Flashing

- qFlipper: **Install from file** and choose the generated `.tgz` package.
- On-device update: copy update folder to SD card and run `update.fuf`.

## License

This repository is licensed under **GNU GPL v3.0**. See `LICENSE`.
