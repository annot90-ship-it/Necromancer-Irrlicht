# Godot-to-Irrlicht Port Inventory

Source of truth: `annot90-ship-it/necromancer-godot4`, branch `main`.
Target: this repository, branch `prototype/character-minion-combat`.
The source repository and this repository's `main` branch must remain unchanged.

## Porting rule

This is a port of the Godot game, not a redesign and not a blend with the older
`_legacy_web` Three.js implementation. Preserve source coordinates, world
generation, spawn records, model assignments, colors, UI data, and input
semantics. Do not replace source assets with primitive stand-ins in a release
candidate. If a subsystem is not ported, mark it as incomplete.

## Confirmed source inventory

- Main gameplay/world source: `scripts/Main.gd`, `scripts/WorldData.gd`.
- Player: `scripts/Player.gd`, model `assets/models/Necromancer.gltf`.
- Minions: `scripts/Minion.gd`; four source rigs:
  - `Skeleton_Minion_GameReady.glb`
  - `Skeleton_Warrior_GameReady.glb`
  - `Skeleton_Mage_GameReady.glb`
  - `Skeleton_Rogue_GameReady.glb`
- Enemies: `scripts/Enemy.gd`; 15 source FBX models in
  `assets/models/monsters/`: Alien, Birb, BlueDemon, Bunny, Cactoro, Demon,
  Dino, Fish, Frog, MushroomKing, Ninja, Orc, Orc_Skull, Tribal, Yeti.
- Environment props: 16 FBX assets in `assets/models/nature/` (trees, bushes,
  grass, fern, flowers, mushroom, rocks).
- World data defines seven radial regions (six regular biomes plus the outer
  boss/beach region), a 2,916-unit island shore radius, a 2,896-unit arena
  radius, a 112-segment terrain mesh, and six named lakes with fixed centers,
  radii, rotation, water level and depth.
- The starting sanctuary radius is 22 world units. The sanctuary altar/dais,
  eight perimeter pillars, lights and merchant are created in
  `Main.gd::_create_sanctuary()`.
- Encounter placement is deterministic and defined in
  `Main.gd::_spawn_all_zone_encounters()`; source zones include pack,
  patrol, miniboss, guard and outer boss/elite spawn records.
- HUD, minimap and talents are implemented in `scripts/HUD.gd`,
  `scripts/MinimapControl.gd`, `scripts/WorldData.gd`, and scene data.
  The UI art includes `assets/ui/talents/*.png`.

## Port stages

1. **Source parity extraction** — port world constants, terrain height and
   color functions, lake evaluation, biome boundaries, sanctuary dimensions,
   nature placement rules, encounter spawn records, and camera/input values.
2. **Asset pipeline** — bring the exact source assets into the Windows build
   and convert/import FBX, GLTF and GLB into formats supported by Irrlicht.
   Preserve skeleton rigs and animation clips; static OBJ conversion is not
   sufficient for animated characters. Verify material/texture paths and
   model orientation/scale on actual imported assets.
3. **World rendering** — reproduce island terrain, biome colors, roads/trails,
   lakes/water, shoreline/ocean, props, altar and surrounding structures using
   source coordinates and parameters.
4. **Characters and combat** — import the Necromancer, all four skeleton
   classes and all 15 monster variants; port movement, animation state,
   targeting, combat, health, death/respawn, abilities, loot and progression.
5. **Interface and controls** — port HUD, action bar, inventory, talents,
   minimap/world map, menus, graphics/audio settings and original controls.
   Add an explicit Exit Game command that closes the application.
6. **Parity verification** — compare source constants, entity placement,
   screenshots/reference captures and input behavior; run Windows x86 CI and
   obtain a user-side laptop test before calling the port playable.

## Current implementation state

Only the earlier combat/performance harness exists in this branch. It uses
primitive placeholder characters and a simplified arena. None of the source
world, original character rigs, original enemy models, minimap, talents,
inventory, or full HUD has been ported yet. The successful CI build and user's
FPS observations apply only to that harness, not to the full game.

## Known engine constraint

Irrlicht 1.8.5 does not natively load the source GLTF/GLB/FBX assets. The asset
conversion/import pipeline is a blocking prerequisite for visual/animation
parity. A conversion that discards skeletons or animation clips must not be
described as a full character port.
