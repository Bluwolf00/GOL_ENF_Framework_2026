# GOL Enforce Framework 2026 (Phase 1)

Initial implementation scaffold for porting the Arma 3 SQF framework to Arma Reforger Enforce Script.

## Implemented Foundation

- Module bootstrap and dependency-resolved startup order.
- Typed framework event bus with lifecycle event names aligned to SQF flow:
  - `mapLoaded`
  - `missionLoaded`
  - `missionStarted`
  - `serverReady`
  - `playerReady`
- Settings registry for mission-scoped defaults.
- Replicated state store abstraction for shared state.
- Module stubs for:
  - `Core`
  - `Common`
  - `Gear`
  - `MHQ`

## Folder Layout

- `scripts/Game/GOLFramework/Runtime`
- `scripts/Game/GOLFramework/Events`
- `scripts/Game/GOLFramework/Settings`
- `scripts/Game/GOLFramework/Networking`
- `scripts/Game/GOLFramework/Modules`

## Scenario-First Loading

This package is designed to be loaded from a scenario script context.

Use either:

- `GOL_FrameworkEntrypoint.StartFrameworkForScenario("YourScenarioId")`
- `GOL_ScenarioRuntime.BootstrapForScenario("YourScenarioId")`

Both methods initialize the framework and store the scenario id in replicated state.

## Current Entry Point

Call `GOL_FrameworkEntrypoint.StartFramework()` from your GameMode or mission startup script if you do not need scenario id tagging.

Example:

```c
GOL_FrameworkEntrypoint.StartFramework();
```

## Feature APIs (Phase 1)

### 1) Automatic Gear + Gearbox Roles

When an entity is created:

```c
GOL_FrameworkAPI.OnEntityCreated(entity, isPlayer, "BLUFOR");
```

When a player selects a role from gearbox UI:

```c
GOL_FrameworkAPI.SelectRoleFromGearbox(playerEntity, "sl", "BLUFOR");
```

### 2) AI Snapshot Spawn Handler

Save from a placed editor entity:

```c
GOL_FrameworkAPI.SaveAISnapshotFromEntity("opfor_patrol_01", placedEnemy, "{A1B2C3D4E5F6}Prefabs/AI/USSR_Soldier.et");
```

Spawn later from saved snapshot:

```c
IEntity spawned = GOL_FrameworkAPI.SpawnAISnapshot("opfor_patrol_01");
```

### 3) MHQ Register/Activate/Assemble/Teleport

Register any vehicle as MHQ:

```c
GOL_FrameworkAPI.RegisterMHQ(vehicle, spawnFlagpole, mhqFlagpole, "{A1B2C3D4E5F6}Prefabs/Compositions/MHQ_Assembly.et");
```

Toggle activation and assembly:

```c
GOL_FrameworkAPI.SetMHQActive(vehicle, true);
GOL_FrameworkAPI.SetMHQAssembled(vehicle, true);
```

Teleport player:

```c
GOL_FrameworkAPI.TeleportViaMHQ(vehicle, playerEntity, true);  // to MHQ
GOL_FrameworkAPI.TeleportViaMHQ(vehicle, playerEntity, false); // to spawn
```

## Next Implementation Steps

1. Wire `StartFramework()` into the actual Reforger lifecycle callback in your mission package.
2. Replace placeholder store/registry internals with real replication and authority checks.
3. Implement actual native inventory/loadout application in `GOL_GearService`.
4. Implement entity attribute extraction/application in `GOL_AISpawnService`.
5. Replace hardcoded MHQ teleport checks with server-authoritative safe-zone/enemy-near validation.
6. Wire a real gearbox UI widget that calls `GOL_FrameworkAPI.SelectRoleFromGearbox`.
