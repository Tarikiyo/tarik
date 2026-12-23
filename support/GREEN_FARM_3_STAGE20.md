# Green Farm 3 — Stage 20 Touchscreen correction

This is a corrected native Switch prototype built from the Stage 19 source shell.

## Corrections in this stage

- Removed the repeated, randomly shifted opaque atlas panels which caused image overlap and seams.
- Replaced guessed sprite indices with verified pack 9.1 resource indices for the panorama, farm props and crop sprites.
- Replaced the old wrong bison/play-icon mapping and wrong kangaroo-as-dog mapping.
- Uses the original 9.1 crop resources (entries 0010–0020), each with the three decoded visual growth frames.
- Touchscreen-only gameplay: tap a seed in the bottom crop selector, drag it to an empty bed (or select then tap), tap a planted bed to water it, and tap a ripe crop to harvest it.
- Growth is time-based in seconds rather than being advanced once per render frame.
- Save version 2 stores crop type and growth; the loader still accepts the Stage 19 v1 save layout.
- Adds an original procedural farm melody and a simple tap sound using libnx audio output. This is a new placeholder composition, NOT the original Gameloft soundtrack.

## Build/test

GitHub Actions assembles the original asset packs, applies the Stage 20 patch, runs the host regression test with simulated touchscreen interactions, then builds the ARM64 NRO with the official devkitPro container.

## Known limitations

Stage 20 is a repaired touchscreen farming prototype, not yet a complete decompilation/port of Green Farm 3. The original game includes marketplace purchases, sales, missions/diary, manor restoration, animals and animal care, feed-making, cooking/production buildings, and more. Those systems still need to be ported and connected to the original state/save formats.

The APK supplied for this work contains sound MIME declarations but no separate OGG/M4A/MP3/WAV soundtrack files. The Stage 20 procedural melody is therefore a substitute, not a reconstruction of Gameloft's original music.

A successful CI build proves the NRO was compiled and packaged; it does not replace a real Switch Lite test. In particular, touch coordinates, audio playback and the rendered scene should still be checked on hardware.
