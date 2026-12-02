# Validation - MeshQuokka 0.1.0_261203a

## Software and packaging

- Main build: PASS (45.81 s final build). GPS9600 build: PASS (110.55 s). Both report 0.1.0_261203a.
- Settings binary compatibility is enforced during compilation: 28-byte record, font setting at the former reserved byte (offset 27). Existing settings default to Normal.
- The Home app table is enforced as twelve entries during compilation. Grid order and bounds were reviewed against the requested layout.
- All 95 printable ASCII glyph records in the enlarged font were checked and a Normal/Large sample rendered for visual review.
- Chat measurement and drawing share the same wrapping routine and font-height flag. Contacts, Heard, Terminal and repeater-console spacing accommodate Large text.
- Build sources are compared byte-for-byte with the editable application tree by the release tests.
- All four release tests PASS. They verify partition checksums/capacity, every image hash and offset in both merged binaries, source synchronization, and supplied map-pack bounds.
- The 45-page PDF manual was regenerated; changed navigation/Contacts/Channels pages were visually reviewed and page text bounds checked.
- The final GitHub archive is checked for ZIP integrity and SHA256 content hashes.

## Device checks still required

This version has not been flashed or hardware-tested in this task. Earlier device results apply to earlier firmware only.

On the T-Deck, check Normal/Large switching and persistence after restart; scrolling and long messages in both sizes; unchanged Home/button label sizes; all twelve Home tiles; Contacts Discover/Heard and touch Trace route selection; Chat actions > Manage channels; and return navigation. Verify radio reception, GPS and Bluetooth still behave normally with the saved settings.

The optional GPS9600 build is compiled and packaged, not hardware-qualified. No radio test packets were sent, no device storage was erased, and nothing was published to GitHub during this task.
