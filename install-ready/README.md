Install-ready package files for qFlipper and on-device update.

- qFlipper: use `AzureSky-build.tgz` via Install from file.
- On-device: copy these files to the SD update folder and run `update.fuf`.

Build 2026-12-18: Marauder GUI is registered as a main-menu app with a dedicated sideways open-jaw skull icon and three mouth trails, derived from the official ESP32 Marauder patch artwork. Its FAP is bundled at `/ext/apps/GPIO/marauder_gui.fap`. The update must install both the firmware and resources for the menu entry to work. The GPS menu includes Live GPS with on-device RMC/GGA/GLL NMEA parsing over the existing Marauder UART connection. Any older FAP at the same path is replaced by this package.

Build 2026-12-18: Battery-saving power optimizations reduce normal idle fuel-gauge and charger polling to every 10 seconds while retaining one-second safety polling for USB, OTG, low battery, and shutdown conditions. Explicit battery-information requests remain fresh, the unused desktop tick wakeup was removed, and release builds default to `DEBUG = 0`.

Build 2026-12-09 (b): HAM Text (Human Activity Mimic v0.7, AzureSky revision with the .txt file selector) is now a main-menu app right after Bad USB, with its own icon. The app installs to /ext/apps/USB/ham_text.fap and the text library (7 books) to /ext/apps_data/ham_text/; your profile.txt there is never overwritten.

Build 2026-12-09 (a): Amiibo Browser (v1.3) is now a main-menu app right after NFC, with its own icon. The update installs the full amiibo library to /ext/nfc/Amiibo/By_Game (1,157 tags) and the app to /ext/apps/NFC/amiibo_browser.fap.

Build 2026-11-12: Region is unrestricted for all hardware (full frequency range, SD region data ignored). Sub-GHz region check no longer blocks the app.

Build 2026-11-06: Morse Beacon moved out of Infrared into its own main-menu app (Morse Beacon, beacon icon).

