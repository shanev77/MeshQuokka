# MeshQuokka 0.1.0_261203a - Readable text and a simpler Home menu

For LilyGO T-Deck Plus with 915 MHz radio hardware.

- Settings > Font size: Normal or Large, saved across restarts. Large makes screen content two pixels taller; Home and button labels keep their familiar size.
- A roomier 3-column, 4-row Home menu, with About as a full tile.
- Discover and Heard are now inside Contacts. Select a contact for Trace route.
- Manage channels from Chat actions; left/right conversation switching remains available.
- Long Terminal log entries wrap, and contact actions can be selected by touch.
- Updated PDF user and technical manual.

## Home layout

| Left | Centre | Right |
|---|---|---|
| Chat | Contacts | Repeaters |
| Map | Alerts | GPS |
| Radio | WiFi | Bluetooth |
| Settings | Terminal | About |

## Downloads

Use **MeshQuokka-0.1.0_261203a-TDeck-Plus-update.bin** for an existing compatible installation, at **0x10000** without erasing flash.
Use **MeshQuokka-0.1.0_261203a-TDeck-Plus-full.bin** for first installation or recovery, at **0x0**. Back up first: the full image can overwrite configuration storage. Do not use it for application-only OTA.

The PDF manual and SHA256SUMS.txt accompany the firmware. optional-gps9600 contains the alternate GPS startup build.

This is a development release. See the package VALIDATION.md for completed checks and hardware checks still needed.
