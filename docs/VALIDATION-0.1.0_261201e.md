# Validation - 0.1.0_261201e

- Main T-Deck Plus and alternate GPS9600 builds: PASS.
- Application/source mirror check, release binary hashes, partition integrity/capacity and supplied map-pack bounds: four automated tests PASS.
- Main firmware flashed to the connected T-Deck at 0x10000; esptool reported Hash of data verified. No erase or merged image was used.
- On-device notification test: RAM=PASS, persistence=PASS, Back=PASS. Added 105 entries before saving; the newest 100 were reloaded from flash (sequence 105 through 6). Clear/reload-empty and checksum corruption checks passed. The test used a separate temporary file, not user history.
- User confirmed the Alerts button with coloured A opens correctly and Back works. The subsequent final build retains that layout and adds complete multiline-detail scrolling.
- Final radio register reads succeeded; device_errors=0, DIO2 switch enabled, 923.125 MHz / BW62.5 / SF8 / CR8, recovery_ms=0, resets=0. GPS reported a valid fix after the update.
- Diff against 0.1.0_261116c: MeshCore firmware/src and firmware/variants unchanged. Application changes are notification storage/screens and hooks at existing alert events; no packet-processing or radio/GPS driver changes.
- PDF: 45 pages, no extracted text outside page bounds; cover and Notifications chapter visually checked.

## Limits

The persistence test closes and reopens the flash file in a fresh store instance; it is not a battery-removal stress test. Recent pending writes can be lost on abrupt power loss. No test messages were transmitted over the network. Long-duration field operation and the alternate GPS hardware were not retested for this UI-only update. A newly received live chat/discovery appearing in Alerts is still a useful user acceptance check.

Manual diagnostics do not run automatically. Scratch test data was cleared and the device returned to Home. Private serial logs and device backups are excluded from this public package.
