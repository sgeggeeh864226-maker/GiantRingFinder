# GiantRingFinder

A planned GameAPI logic mod for the Sonic Mania decompilation on Android.

## Goal

Display small yellow directional arrows that guide the player toward every uncollected Giant Ring (Special Ring) in the current stage.

Intended behavior:
- Find all Giant Ring entities in the current stage.
- Point an on-screen arrow toward each uncollected ring.
- Keep an arrow near the screen edge while its target is off-screen.
- Place the arrow near the target when it is visible.
- Remove an arrow when its ring has been collected.
- Re-scan after a stage transition or restart.

## Technical direction

The Sonic Mania decompilation source identifies the Giant Ring object as `SpecialRing` / `EntitySpecialRing` (not the ordinary `Ring` object). Its entity structure includes an `enabled` field and an `id` field. The implementation will need to track the active SpecialRing entities and draw the directional indicators through GameAPI.

This must be a GameAPI logic mod. A Windows DLL or a metadata-only `mod.ini` is not sufficient for the Android decompilation.

## Current target information

- Platform: Android
- Game reported by the user: Sonic Mania Plus Android, package/version previously reported as 1.1.2
- Runtime family: Retro Engine / RSDKv5 decompilation
- Existing enabled mods reported in the user's configuration: New Mania Touch Controls and Shaders
- Exact engine revision and mod-loader version: **not yet verified**

## Build and testing status

No functional mod binary or APK has been built or tested yet.

Before producing a compatible Android build, the target engine revision, mod-loader version, and matching GameAPI configuration must be confirmed. Android logic mods must be compiled into the decompilation APK; placing source code or a Windows DLL in the mods folder alone will not make the logic run.

## References

- [Sonic Mania decompilation](https://github.com/RSDKModding/Sonic-Mania-Decompilation)
- [RSDKv5 GameAPI](https://github.com/RSDKModding/RSDKv5-GameAPI)
- [RSDK Modding Wiki: Building](https://rsdkmodding.com/Guides/RSDKv5/Decompilation/Building/)
- [RSDK Modding Wiki: Mod Setup](https://rsdkmodding.com/Guides/RSDKv5/Decompilation/ModSetup/)


## Confirmed SpecialRing behavior from decompilation

The current decompilation source confirms:

- `SpecialRing_StageLoad()` iterates all `SpecialRing` entities.
- A ring with a positive `id` is enabled only when it has not already been collected in the save data (except Time Attack and Competition modes).
- On collection, the entity changes from `SpecialRing_State_Idle` to `SpecialRing_State_Flash`; the game records the collected ID, then transitions to warp and destroys the entity.
- Therefore, the mod should track entities whose `enabled` flag is true and stop displaying a target when the entity is no longer active or becomes disabled. It should not use the ordinary `Ring` object.

Source inspected: `SonicMania/Objects/Global/SpecialRing.c` and `SpecialRing.h` in the official decompilation repository.

## Implementation status (updated)

The object identity and collection lifecycle are now verified against source. The runtime overlay and Android build integration are still pending. No source binary or APK is claimed to be functional until it compiles against the user's exact engine revision and is tested in-game.


## Experimental source added (0.1.0)

The repository now contains:

- `GiantRingFinder/mod.ini`
- `GiantRingFinder/dllmain.c`
- Root `CMakeLists.txt`

The first C implementation registers an ONDRAW callback, enumerates `SpecialRing` entities, filters to enabled rings in the idle state, and attempts to draw yellow directional pointers. The source is intentionally marked experimental.

### Not yet verified

- This code has **not** been compiled.
- The assumed screen-coordinate conversion using `ScreenInfo->position` needs confirmation on the target build.
- The CMake file's `RETRO_REVISION=3`, loader version, and game version are provisional, not verified against the user's installed APK.
- The Android decompilation build integration (including the correct source include paths and logic-link step) is not configured here.
- No APK or installable mod binary has been produced.

Do not install or treat this source as a working mod until it has been built and tested against the exact Android decompilation source and engine revision.


## Build validation added (not an Android APK)

The root CMake configuration has been aligned with the layout used by the official RSDKv5 Example Mods. The overlay source now includes a local minimal SpecialRing entity definition and resolves the game's idle-state function through the GameAPI public-function lookup rather than directly linking an undeclared game symbol.

A GitHub Actions workflow was added at `.github/workflows/compile-check.yml`. It checks out the GameAPI source and attempts a Linux shared-library compile on pushes to `main` or when manually started.

This workflow is only a **source/build compatibility check**. A successful Linux compile would not prove Android compatibility and would not produce an installable Android APK. The configured revision/version values remain provisional until matched to the user's exact engine build.


## Android packaging requirements

The official RSDK Android build guide says a logic mod must be added to the Android build's `app/jni` directory as a symbolic link to the mod project root (the directory containing this repository's root `CMakeLists.txt`). The link name must match the `LogicFile` value in `mod.ini`; for this project that name is `GiantRingFinder`. The mod's `mod.ini` must also be copied into the runtime mods directory.

For this repository, the intended Android integration is therefore:
- Android build source: link named `GiantRingFinder` -> this repository's root.
- Runtime mod metadata: `GiantRingFinder/mod.ini` -> the installed decompilation's mods folder.

This still requires rebuilding the Android decompilation APK with the Android NDK/SDK. The official guide currently marks the Android instructions as incomplete/TODO, so the Linux compile workflow above is not a substitute for an Android build. No installable APK has been generated.
