# GOL Enforce Framework Developer Guide

This document explains the current implementation, how systems interact, and where to continue development.

## 1. Project Goal

The Enforce framework mirrors key behavior from the SQF framework while staying scenario-friendly.

Current mandatory systems implemented:

- Automatic gear role assignment on entity creation.
- Gearbox role selection backend API for players.
- AI snapshot save/spawn handler.
- MHQ registration with activate, assemble, and teleport operations.

## 2. Source Layout

- scripts/Game/GOLFramework/Runtime
- scripts/Game/GOLFramework/Events
- scripts/Game/GOLFramework/Settings
- scripts/Game/GOLFramework/Networking
- scripts/Game/GOLFramework/Modules
- scripts/Game/GOLFramework/Systems/Gear
- scripts/Game/GOLFramework/Systems/AI
- scripts/Game/GOLFramework/Systems/MHQ

## 3. Startup Flow

Use one of the scenario-first startup methods:

- GOL_FrameworkEntrypoint.StartFrameworkForScenario("MyScenario")
- GOL_ScenarioRuntime.BootstrapForScenario("MyScenario")

Boot sequence inside GOL_FrameworkBootstrap:

1. Register modules in manifest.
2. Resolve dependency order.
3. Call each module OnRegister.
4. Call each module OnInitialize.
5. Emit lifecycle events:
- mapLoaded
- missionLoaded
- missionStarted
- serverReady
- playerReady
6. Call each module OnStart.

Important behavior: bootstrap runs once per runtime due to m_Bootstrapped guard.

## 4. Core Runtime Objects

- GOL_FrameworkContext
Purpose:
Holds shared services and acts as dependency container.
Contains:
- EventBus
- Settings
- ReplicatedState
- Gear
- AISpawns
- MHQ

- GOL_FrameworkAPI
Purpose:
Public static API surface for scenario/game scripts.
Use this class from mission scripts and UI callbacks instead of directly touching services.

## 5. Event System

Files:

- scripts/Game/GOLFramework/Events/GOL_FrameworkEvent.c
- scripts/Game/GOLFramework/Events/GOL_FrameworkEventBus.c

Design:

- Typed dispatch using GOL_FrameworkEventType.
- Optional string payload map in each event.
- Listener pattern via GOL_FrameworkEventListener.

How to extend:

1. Add new enum value in GOL_FrameworkEventType.
2. Subscribe listeners with EventBus.Subscribe.
3. Emit using EventBus.Emit.

## 6. Settings and Shared State

Files:

- scripts/Game/GOLFramework/Settings/GOL_SettingsRegistry.c
- scripts/Game/GOLFramework/Networking/GOL_ReplicatedStateStore.c

SettingsRegistry

- Typed key registration (bool/int/string).
- Type-safe setter/getter behavior.
- Primary use: module config defaults and tunables.

ReplicatedStateStore

- Current implementation is local in-memory storage.
- Use as shared runtime key/value state.
- Next step: replace/set through real replicated authority-backed components.

## 7. Module Layer

Files:

- scripts/Game/GOLFramework/Modules/GOL_FrameworkModule.c
- scripts/Game/GOLFramework/Modules/GOL_ModuleManifest.c
- scripts/Game/GOLFramework/Modules/Core/GOL_CoreModule.c
- scripts/Game/GOLFramework/Modules/Common/GOL_CommonModule.c
- scripts/Game/GOLFramework/Modules/Gear/GOL_GearModule.c
- scripts/Game/GOLFramework/Modules/MHQ/GOL_MHQModule.c

Purpose:

- Keep feature registration and dependency ordering explicit.
- Keep system initialization centralized and predictable.

Current dependencies:

- Common depends on Core.
- Gear depends on Core and Common.
- MHQ depends on Core and Common.

## 8. Gear System

Files:

- scripts/Game/GOLFramework/Systems/Gear/GOL_GearTypes.c
- scripts/Game/GOLFramework/Systems/Gear/GOL_GearService.c

Key concepts:

- GOL_GearRoleDefinition: role metadata.
- GOL_GearAssignment: current entity role mapping.
- GOL_GearService:
- Register role catalog.
- Auto-assign on entity creation.
- Apply player role from gearbox.

Public API methods:

- GOL_FrameworkAPI.OnEntityCreated(...)
- GOL_FrameworkAPI.SelectRoleFromGearbox(...)
- GOL_FrameworkAPI.GetGearboxRoleKeys()

Current limitation:

- ApplyRoleToEntity currently stores assignment only.
- Real native inventory/loadout application is still TODO.

## 9. AI Snapshot System

File:

- scripts/Game/GOLFramework/Systems/AI/GOL_AISpawnService.c

Key concepts:

- GOL_AISpawnSnapshot stores prefab, transform, and attributes.
- Save from placed entity or from explicit data.
- Spawn single or batch by snapshot id.

Public API methods:

- GOL_FrameworkAPI.SaveAISnapshotFromEntity(...)
- GOL_FrameworkAPI.SpawnAISnapshot(...)

Current limitation:

- Attribute extraction and application are placeholders.
- Prefab loading currently expects valid Resource.Load path string.

## 10. MHQ System

File:

- scripts/Game/GOLFramework/Systems/MHQ/GOL_MHQService.c

Key concepts:

- GOL_MHQRegistration tracks one MHQ vehicle + flagpoles + prefab.
- State enum:
- INACTIVE
- ACTIVE
- ASSEMBLED

Operations:

- RegisterMHQ
- ActivateMHQ
- AssembleMHQ
- TeleportPlayerViaMHQ

Public API methods:

- GOL_FrameworkAPI.RegisterMHQ(...)
- GOL_FrameworkAPI.SetMHQActive(...)
- GOL_FrameworkAPI.SetMHQAssembled(...)
- GOL_FrameworkAPI.TeleportViaMHQ(...)

Current limitation:

- Teleport safety checks (enemy proximity, cooldown, authority gating) are not implemented yet.

## 11. Typical Scenario Script Usage

Example startup:

```c
GOL_ScenarioRuntime.BootstrapForScenario("OP_DESERT_CHAIN");
```

Example role assignment on spawn callback:

```c
GOL_FrameworkAPI.OnEntityCreated(entity, isPlayer, "BLUFOR");
```

Example player role selection callback:

```c
bool ok = GOL_FrameworkAPI.SelectRoleFromGearbox(playerEntity, "sl", "BLUFOR");
```

Example AI snapshot save and spawn:

```c
GOL_FrameworkAPI.SaveAISnapshotFromEntity("patrol_alpha", sourceEnemy, "{GUID}Prefabs/AI/SomeUnit.et");
IEntity spawned = GOL_FrameworkAPI.SpawnAISnapshot("patrol_alpha");
```

Example MHQ registration and actions:

```c
GOL_FrameworkAPI.RegisterMHQ(vehicle, spawnFlag, mhqFlag, "{GUID}Prefabs/Compositions/MHQ.et");
GOL_FrameworkAPI.SetMHQActive(vehicle, true);
GOL_FrameworkAPI.SetMHQAssembled(vehicle, true);
GOL_FrameworkAPI.TeleportViaMHQ(vehicle, playerEntity, true);
```

## 12. Recommended Next Development Order

1. Replace gear assignment placeholder with real inventory/loadout API calls.
2. Implement AI snapshot attribute extraction/application from actual components.
3. Add server authority checks in API/service entry points.
4. Add MHQ safety checks and cooldown gates.
5. Add persistent save/load layer for AI snapshots and MHQ registrations.
6. Build gearbox UI that consumes GetGearboxRoleKeys and SelectRoleFromGearbox.

## 13. Troubleshooting Notes

- If VS Code reports C/C++ parser errors like "identifier class is undefined", that is editor language mismatch, not authoritative Enforce compile status.
- Validate in Reforger Workbench script compile/runtime.
- If prefabs fail to spawn, verify Resource.Load path values are valid for your project package.

## 14. Conventions Used in This Code

- Public scenario access should go through GOL_FrameworkAPI.
- Service instances are held in GOL_FrameworkContext.
- New feature modules should follow GOL_FrameworkModule lifecycle methods.
- New public methods should include Doxygen comments.
