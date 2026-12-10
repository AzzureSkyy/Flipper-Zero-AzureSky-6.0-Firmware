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

My Amiibo Browser (NFC Figure Browser v1.4) is now built into the firmware as its own main-menu item, right after NFC, with its own icon and shown under its own name "NFC Figure Browser". No more Apps -> NFC -> scroll.

- The update installs the full amiibo library to `/ext/nfc/Amiibo/By_Game/<Game>/...` (1,157 tags), the same folder layout the standalone app uses, so an existing collection is refreshed in place and anything you added yourself is kept.
- The app lives at `/ext/apps/NFC/nfc_figure_browser.fap`, so it still shows under Apps -> NFC too. The old `amiibo_browser.fap` can be deleted.
- The app itself is unchanged from https://github.com/AzzureSkyy/flipper-amiibo-browser.

Install: qFlipper -> Install from file -> `install-ready/AzureSky-build.tgz`, or copy the `install-ready` files to the SD update folder and run `update.fuf`.
