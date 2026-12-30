# Third-Person Shooter

A third-person shooter prototype in Unreal Engine 5.4 and C++, focused on combat AI and character locomotion. Enemies use cover, flank the player, throw grenades and share what they see. A manager decides which enemy does what.

[Watch the video](https://youtu.be/rWzMM3_8RBo) · [Read about it on my portfolio](https://kierancoppins.com/projects/third-person-shooter)

## Where to start reading

| System | What it does | Code |
| --- | --- | --- |
| NPC manager | Gives out combat roles and spreads enemies across zones | [`NpcManager.cpp`](Source/NPCModule/Private/NpcManager.cpp) |
| Player visibility | Marks what the player can see on the navmesh as they move | [`VisibilityNavModifierComponent.cpp`](Source/PlayerModule/Private/VisibilityNavModifierComponent.cpp) |
| Grenade throws | Works out an arc and checks it lands before throwing | [`BaseNpcController.cpp`](Source/NPCModule/Private/BaseNpcController.cpp) |
| Behaviour tree nodes | Custom tasks, services and decorators | [`BehaviorTree/`](Source/NPCModule/Private/BehaviorTree) |
| Accuracy | Blends weighted factors, such as distance and target speed | [`Accuracy/`](Source/NPCModule/Private/Accuracy) |

## How it works

### Combat roles

There are five roles: Shooter, Aimer, Pusher, Flanker and Grenadier. Each has a limit, so the whole squad can't do the same thing at once.

Enemies get a role in one of two ways:

- **They ask for it.** A behaviour tree service requests the role when its branch starts and releases it when the branch ends, so nobody holds on to a role they aren't using.
- **The manager picks someone.** The manager runs its own behaviour tree and chooses the best enemy for the job:
  - **Flanker:** every enemy runs an environment query, and the highest score wins.
  - **Pusher:** the closest enemy to the player who isn't already flanking.
  - **Grenadier:** the enemy whose grenade would reach the target soonest.

### Avoiding the player's view

To flank well, enemies need to know where the player is looking. A component casts rays across the player's view and marks the visible ground on the navmesh, so path queries can treat it as exposed.

My first version built the visible area from navmesh edges, and took 14 ms on the game thread. Casting rays instead took 2.8 ms with 90 rays. The first version is still in the file, commented out, for comparison.

### Grenades

The controller solves for the two arcs that reach the target at a fixed throw force. It then simulates each one against the level and only throws if the grenade would land close enough. The manager uses the same calculation to choose the grenadier.

### Zones

Levels are split into zones, each with a minimum and maximum number of enemies. When a zone runs short, the manager moves enemies over from its neighbours.

## Modules

| Module | Contents |
| --- | --- |
| `NPCModule` | Enemy AI: manager, controllers, behaviour tree nodes and environment queries |
| `PlayerModule` | Characters, player controller, animation and damage |
| `WeaponsModule` | Weapons and grenades |
| `TeamsModule` | Teams |
| `UtilitiesModule` | Shared types, game state and physical animation |
