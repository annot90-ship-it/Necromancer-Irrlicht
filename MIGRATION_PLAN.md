# Godot 4 -> Irrlicht full migration

## Repositories
- Source of truth (read-only): `annot90-ship-it/necromancer-godot4`, branch `main`.
- Destination: `annot90-ship-it/Necromancer-Irrlicht`, working branch `migration/godot4-full-port`.
- Never modify the source repository as part of this migration.
- Do not replace the destination's default branch until the port is built and verified.

## Verified source inventory
The source is a native Godot 4.7 project (`project.godot`, main scene `scenes/Main.tscn`) with 132 Git tree entries. Core gameplay scripts include:
- `scripts/Main.gd` — world orchestration, spawning, progression and game loop.
- `scripts/Player.gd` — necromancer movement, combat, stats and abilities.
- `scripts/Enemy.gd` — enemy and boss behavior.
- `scripts/Minion.gd` — summoned undead units.
- `scripts/WorldData.gd` — world/terrain data, zones and spatial registries.
- `scripts/HUD.gd` — full HUD, inventory, talents, merchant and settings UI.
- `scripts/MinimapControl.gd` — minimap/world map.
- `scripts/LootSystem.gd`, `scripts/LootPickup.gd`, `scripts/ItemIcons.gd`, `scripts/ProceduralAudio.gd`.

Scenes: Main, Player, Enemy, Minion, HUD.
Assets include the Necromancer glTF, four skeleton GLB models, 15 monster FBX models, environment/nature FBX models, talent icons and other UI imagery. The repository also contains `_legacy_web`; it is supplemental/reference code and must not be mistaken for the authoritative Godot project.

## Verified destination state
The current Irrlicht project is a small C++17 prototype with `src/main.cpp` and CMake. It creates an Irrlicht Direct3D 9 device, a test ground, placeholder objects and an FPS camera. It does not yet contain the migrated game systems, original characters, production world, audio, or game UI.

## Porting rules
1. Preserve the original game design, numerical balance, content, names, progression, map dimensions/zones, UI intent, and input behavior. Any unavoidable engine-specific adaptation must be documented.
2. Keep the Godot repository unchanged.
3. Port behavior into native C++/Irrlicht systems; do not embed or ship the Godot runtime as a substitute.
4. Preserve original source assets. Convert only into formats supported by the chosen Irrlicht asset pipeline; retain source files and document conversion settings.
5. Do not claim a feature is complete until it is implemented and verified in the destination.
6. Do not call the game complete or publish a release ZIP until a clean Windows x86 build and runtime smoke test have succeeded.

## Migration workstreams
- Asset pipeline: models, skeletal animation, textures/materials, environment assets, UI icons and audio.
- Runtime foundation: device/window/input, camera, scene/resource management, save/config paths, frame timing.
- World: terrain generation and height sampling, island/arena, safe zone, biomes, vegetation, collision and minimap data.
- Actors: player, enemies, bosses/minibosses, minions and their animations/AI.
- Combat: abilities, targeting, damage, cooldowns, effects, buffs/debuffs, death and respawn.
- Progression: XP/levels, talent trees, attributes, army limits and respec.
- Items: loot tables, drops, rarity, inventory, equipment, merchants and upgrades.
- UI: HUD, action bar, inventory, talent tree, map, menus, settings and Russian text.
- Audio: procedural effects, music/SFX routing and volume/mute settings.
- Verification: feature parity checklist, clean Windows x86 build, runtime tests and packaged ZIP.

## Current status
This file records the inspected scope only. It is not evidence that any game feature or asset has already been ported.
