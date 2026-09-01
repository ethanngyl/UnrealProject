# SpaceStationCoop (working title: Space)

A 4-player co-op game about keeping a debt-ridden space station barely alive.
See `DEVELOPMENT.md` for the design pillars, milestone roadmap, and technical
standards; new feature ideas go in `IDEAS.md`, not the sprint.

Unreal Engine **5.5**, C++ project, module `Space`.

## Current state — M0 → M1 foundation

C++ (simulation & state, server-authoritative, in `Source/Space/`):

| Folder | Class | Job |
|---|---|---|
| `Core/` | `ASSGameMode` | Installs the SS game state; inherits template pawn wiring |
| `Core/` | `ASSGameState` | The one shared station: replicated power + oxygen pools, loss condition |
| `Core/` | `ASSGreyBoxRoom` | Self-building grey-box room (floor/walls/ceiling/lights) for empty levels |
| `Player/` | `ASSCharacter` | Crew member: interaction trace, validated Server RPCs, input |
| `Interaction/` | `ISSInteractable` | Interface for anything you can press E on |
| `Interaction/` | `ASSItem` | Physics prop that can be picked up / carried / dropped |
| `Interaction/` | `USSInventoryComponent` | 3-slot replicated inventory |
| `Systems/` | `USSStationSystemComponent` | Generic degrading-machine component (health, break, repair) |
| `Systems/` | `ASSGenerator` | Feeds the shared power pool; wears out; E repairs it |
| `Hazards/` | `USSEventManagerComponent` | Fires weighted-random events at random intervals (lives on the GameState) |
| `Hazards/` | `USSStationEvent` | Base class for one unit of chaos — subclass in C++ or BP, add to the manager's list |
| `Hazards/` | `SSBuiltinStationEvents` | Power surge, timed oxygen leak, generator malfunction |

### Controls

- **WASD / mouse** — move & look (template Enhanced Input assets)
- **Space** — jump
- **E** — interact / pick up (max 3 items)
- **Q** — drop the item in the active slot
- **1 / 2 / 3 or mouse wheel** — select active inventory slot

Interaction inputs are constructed in C++ (`ASSCharacter` constructor) — no
input assets needed for them.

### The resource loop (M1)

The station constantly drains the shared power pool. The generator refills it
while operational but degrades ~2 health/s and breaks at zero; each E press
repairs 20 health, and a broken generator only restarts above 30 health.
While powered, life support regenerates oxygen faster than a 4-person crew
breathes; unpowered, oxygen only drains. Oxygen at zero = station lost
(`OnStationLost`). All rates are `UPROPERTY(EditAnywhere)` — tune in editor.

### Random events (early M4)

After a 60s grace period, the event manager on the GameState fires one random
event every 45–120s (uniform random, both bounds tunable), picked by per-class
`Weight`. Built-ins: **Power surge** (-30 power), **Oxygen leak** (+2/s drain
for 20s), **Generator malfunction** (-40 health on a random generator). All
announced crew-wide via the replicated `OnEventAnnounced` delegate — bind the
HUD to it. New events: subclass `SSStationEvent` (BP or C++), implement
`OnStarted`/`OnEnded`, add it to `EventClasses`. For quick testing, drop
`MinEventInterval`/`MaxEventInterval` and `InitialGracePeriod`, or call
`TriggerEventNow` from a debug key.

## Building the grey-box map (scripted)

`Scripts/build_greybox_map.py` creates and saves `GreyBoxMap` (room, four
PlayerStarts, generator, five items) in one go: in the editor, **Tools →
Execute Python Script…** and pick the file. Items and the generator have
grey-box default meshes in C++, so no Blueprints are required to play.
The script refuses to overwrite an existing GreyBoxMap.

## One-time editor setup (required)

The C++ classes are wired to the template's Blueprints. In the editor:

1. **Reparent `BP_FirstPersonCharacter`** (Content/FirstPerson/Blueprints) to
   `SSCharacter`: open it → File → Reparent Blueprint → `SSCharacter`.
2. **Reparent `BP_FirstPersonGameMode`** to `SSGameMode` the same way.
3. **Grey-box content** (per the scope philosophy, capsules and cubes only):
   - Create a Blueprint subclass of `SSGenerator`, assign any mesh, place one
     in `FirstPersonMap`.
   - Create Blueprint subclasses of `SSItem` (assign mesh + DisplayName),
     scatter a few around.
4. **(Optional) HUD**: a UMG widget bound to `ASSGameState.OnPowerChanged` /
   `OnOxygenChanged` / `OnStationLost` and
   `USSInventoryComponent.OnInventoryChanged` / `OnActiveSlotChanged`.
   Events only — no Tick polling.

## Testing (non-negotiable)

Every feature is tested networked from its first commit:
Editor Preferences → Level Editor → Play → **Play As Listen Server**,
**Number of Players = 4**. A feature that only works single-player does not
exist.

## Repository conventions

- `main` is always playable; feature work on short-lived `feature/*` branches.
- Git LFS tracks all binary assets (see `.gitattributes`).
- Only one person edits a given `.umap`/`.uasset` at a time.
- Commit messages say what changed for the player.
