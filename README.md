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
