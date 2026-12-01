# MeshQuokka 0.1.0_261201e - Notifications

For LilyGO T-Deck Plus (915 MHz hardware).

- Replaces the Home NewMaps tile with Alerts.
- Keeps the latest 100 timestamped alert entries across restarts.
- Scroll with touch or trackball; select an entry for its full text; clear history with confirmation.
- Records incoming chats, new node/repeater/room discoveries and other meaningful alert events, including while the display is asleep or sounds are muted.
- Clearing notifications does not delete chats or contacts or mark chats read.
- Regular street maps, radio settings, GPS, Bluetooth and existing alert behaviour are unchanged.

Recent entries are saved after a short delay; allow a few seconds before powering off. Very large bursts take longer. No SD card is needed for notification history.

## Release files

- **MeshQuokka-0.1.0_261201e-TDeck-Plus-update.bin**: application-only update for an existing compatible MeshQuokka installation. USB flash offset **0x10000**. Preserves existing partitions and stored identity/settings/history; do not erase flash.
- **MeshQuokka-0.1.0_261201e-TDeck-Plus-full.bin**: merged bootloader, partition table and application image for a first installation or recovery. USB flash offset **0x0**. Back up the device first: this image overwrites intervening configuration storage and can require setup again. Do not use this file for an application-only OTA upload.
- **MeshQuokka-User-Manual.pdf**: updated operating, flashing and technical manual, including Notifications.
- **SHA256SUMS.txt**: checksums for the supplied release files.
- **optional-gps9600/**: alternate build for hardware requiring that GPS startup configuration. The main build is the one installed on Shane's device; most users should use the main files.

Use a release tag **v0.1.0_261201e** on the commit containing these sources. This remains a development release; mark it as a pre-release.

## Validation

Primary and alternate build results and hardware checks are recorded in VALIDATION.md in the package. No test radio packets are sent automatically. The manual diagnostic command notifytest uses a separate temporary file, never the real history.
