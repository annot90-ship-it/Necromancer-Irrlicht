# Status

## Current branch
`prototype/character-minion-combat`

## Current prototype
- 18 allied skeleton units.
- 18 groups x 5 orcs = 90 enemies.
- Initial enemy ring radius: 30 world units.
- Basic nearest-target combat, movement, health and 20-second respawn.
- WASD movement and mouse-controlled third-person camera.
- FPS and live-unit counters in the window title.

## Known limitations
- Characters are currently low-poly primitive stand-ins, not the original GLTF/GLB/FBX game assets.
- No original skeletal animations, textures, sound, or collision physics.
- Build and target-laptop performance still require verification.

## Safety
The original Godot repository is separate and untouched. The main branch of this repository is unchanged by this prototype work.

## Full-game port audit

See `PORTING_PLAN.md` for the verified source inventory and staged parity
requirements. The Godot project is the source of truth; the legacy Three.js
implementation must not be mixed into the port. The existing build remains a
combat/performance harness only. Original world, models, UI, minimap, talents,
inventory, and controls are not yet ported. No full-game parity claim is made.
