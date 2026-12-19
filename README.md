![IoT Mug Logo](https://www.iotmug.com/images/thumbs/0000644_iot-logo-2-removebg-preview%20(1).png)

Added Ir Morse Beacon into main menu, also added a themes selector that defaults to dolphin. 

Using the Double Barrel for Ir beacon and other function from IOTMUG

https://www.iotmug.com/flipper-zero-double-barreled-ir-led-blaster-dazzler-850nm

Can read themes not embedded placed in Sd/themes.

Can put many theme folders of your choosing in the folder and combine the manifests together and it will rotate themes.

Included my custom Altimit theme and manifest in repo to use.

## HAM Text in the main menu (build 2026-12-09 b)

My revision of HAM (Human Activity Mimic v0.7, with the `.txt` file selector) is now built into the firmware as its own main-menu item, right after Bad USB, with its own icon. Stock firmware does not ship HAM at all.

- The app lives at `/ext/apps/USB/ham_text.fap`, so it still shows under Apps -> USB too.
- The text library (7 books) is bundled and installed to `/ext/apps_data/ham_text/`, the folder the app reads from. Files you add there yourself are kept, and the app's `profile.txt` (settings + last-picked book) is never shipped or overwritten.
- The app itself is unchanged from https://github.com/AzzureSkyy/flipper-ham.

## Amiibo Browser in the main menu (build 2026-12-09)

My Amiibo Browser (v1.3) is now built into the firmware as its own main-menu item, right after NFC, with its own icon. No more Apps -> NFC -> scroll.

- The update installs the full amiibo library to `/ext/nfc/Amiibo/By_Game/<Game>/...` (1,157 tags), the same folder layout the standalone app uses, so an existing collection is refreshed in place and anything you added yourself is kept.
- The app lives at `/ext/apps/NFC/amiibo_browser.fap`, so it still shows under Apps -> NFC too. If an earlier build left `nfc_figure_browser.fap` there, it can be deleted.
- The app itself is unchanged from https://github.com/AzzureSkyy/flipper-amiibo-browser.

## Battery-saving power optimizations

The firmware includes adaptive power polling to reduce idle battery drain while preserving safety checks:

- On battery while idle, only the USB-presence register is checked each second.
- Full fuel-gauge and charger readings run every 10 seconds during normal idle operation.
- Polling returns to once per second when USB is connected, OTG is active, the battery is at 10% or below, or low-battery shutdown is pending.
- Explicit battery-information requests always force a fresh reading.
- An unused desktop scene tick wakeup was removed.
- Release builds default to `DEBUG = 0` in `fbt_options.py`.

For additional savings, lower **LCD Backlight** and **Backlight Time** under Settings -> LCD and Notifications, and disable Bluetooth when it is not needed.

## Built-in Marauder GUI and Live GPS

The firmware registers Marauder GUI as a main-menu application with a dedicated 14x14 sideways open-jaw skull and three mouth trails derived from the official MIT-licensed ESP32 Marauder patch artwork. The update installs its bundled FAP to `/ext/apps/GPIO/marauder_gui.fap`. The main-menu entry launches that packaged FAP, so both the firmware and resource portions of the update must be installed.

Its GPS menu includes **Live GPS**, which parses `RMC`, `GGA`, and `GLL` NMEA sentences over the existing Marauder UART connection and displays fix status, coordinates, speed, course, altitude, and satellite count. It sends `nmea` when opened and `stopscan` when exited, without opening a second serial port.

Install: qFlipper -> Install from file -> `install-ready/AzureSky-build.tgz`, or copy the `install-ready` files to the SD update folder and run `update.fuf`.
