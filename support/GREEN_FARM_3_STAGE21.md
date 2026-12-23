# Green Farm 3 — Switch Stage 21 (Extended Touch Farm)

Stage 21 is a more complete touchscreen-first native Switch vertical slice, built from the supplied Green Farm 3 v4.4.4 resource packs.

## What is included

- 1280x720 rendering using decoded assets from the original resource packs.
- Asset selection based on verified pack/part/frame indexes rather than guessed indexes, preventing the overlapping atlas panels and incorrect sprite substitutions from Stage 19.
- 12 separate farm plots with original crop art and three growth stages for 11 crop types.
- Touch input for game actions: drag a seed from the bottom picker into a plot, tap crops to water/speed up and harvest when ready.
- Market screens with crop, animal, building and decoration categories, basic purchases and sellable crop inventory.
- Chicken/cow/bison-related care state, feed interaction and timed animal product handling.
- Diary/task screen, a daily event reward and manor restoration stages.
- Mill/juice-press production building state.
- Point-to-move farmer interaction.
- Time-based crop growth, auto-save and versioned save format that reads Stage 19/20 v1/v2 files.
- Original procedural background melody and touch sound using libnx audio output.

## Important audio note

The supplied APK has a sound MIME map, but no separately extractable original music or sound files. The melody in this build is generated original placeholder music, not the copyrighted Gameloft soundtrack. Importing the original soundtrack requires the user to provide the audio files or another legally usable source.

## Build and verification

The Stage 21 GitHub Actions workflow:
1. Reconstructs the Stage 20 source from the staged patch.
2. Applies the deterministic Stage 21 gameplay/asset transformation.
3. Copies the original resource packs pinned to commit 0ba86c19dbcfb017b8b978a6b6f6caed2ced5e33.
4. Runs the host regression test with simulated touch sequences for planting, watering, buying an animal, and feeding it.
5. Builds the ARM64 NRO with the official devkitPro container.
6. Verifies the NRO and uploads NRO/ELF/NACP artifacts.

## Remaining limitations

This is an expanded playable vertical slice, not a complete faithful port of all Green Farm 3 systems. Social/friends, network services, all original quest chains, the full manor restoration progression, every animal/production chain, original tutorial scripting, all NPC schedules and every original menu/animation still need dedicated implementation and testing. A CI build does not prove hardware touch accuracy/audio latency; the final artifact still needs a real Switch Lite play test.

The source repository used for the original resources is pinned to a commit to keep the build deterministic.
