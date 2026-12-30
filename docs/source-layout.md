# Finding the game code

The source names describe behavior. They are reconstruction choices. The two
Japanese builds share an implementation and the International builds use the
shared sources where their code agrees. Look up a symbol in the selected
release's map to get its address, including the overlay name in the lookup.

## Follow a frame

1. [The resident loop](../src/ace3/resident_startup.c) prepares the drawing
   buffers, samples input, calls `dispatchSceneStep` and presents the result.
2. [The scene table](../src/ace3/game_scenes.c) selects a program and a step
   table. [Stage handlers](../src/ace3/stage_scene.c) include normal flight,
   guidance, radio and picture playback.
3. [The stage renderer](../src/ace3/scene_dispatch.c) calls the active update
   before loading the camera matrices. Follow [the targeting exchange](runtime.md#targeting-inputs-on-flight-guidance-and-radio-frames)
   to see how callbacks with the same interface supply different inputs.
4. For a menu, find its overlay below. Check `stagecoach.toml` for the source
   list of the selected release. A file under `src/ovl2` can also be compiled
   for International.

The [display state](../include/structs.h) points into the active frame.
The GPU starts at ordering table slot 2, follows the scene or menu at
slot 1 and finishes at slot 0. `framePacketCursor` advances as commands
are written. The [overlay reader](../src/ace3/overlay_read.c) queues VRAM
copies at the head of that traversal and fades at the end.

## Shared types

| Type | What to look for |
|---|---|
| [SceneObject](../include/ace3/structs.h) | The slot index determines how much storage is present. Only slots 32–63 have the full tail. |
| [StageCamera](../include/stage_camera.h) | The active camera, its saved poses and the target slot used by [flight views](../src/ace3/flight_camera.c). |
| [TargetingFrame](../src/ace3/target_selection.c) | Four input words followed by the camera and lock outputs. |
| [MissionHudFrame](../src/ace3/mission_hud.c) | The values used by the HUD, including angles and clearance. |
| [TargetSite](../src/ace3/target_views.c) | View bounds, position and rotation for the selected site. |

### Reading record layouts

A `View` can describe only the fields one routine reads. A `Work` record
holds intermediate results. Several drawing routines use the same PSX
scratchpad address for different records. Check the type at the call site
before interpreting that memory. For example, [particle drawing](../src/ace3/particle_render.c)
uses `ParticleDrawContext` and `ParticleDrawWork`, while
[stage flares](../src/ace3/stage_flare.c) use `FlareDrawContext` and
`FlareLayerWork`.

[Primary object setup](../src/ace3/mission_links.c) reads the target group,
type and model from the first three bytes of `PrimaryObjectDef`. The fourth
byte selects the flight profile. Both setup and
[guidance](../src/ace3/scripted_actions.c) clear the words at controller
offsets 0x0C and 0x10 along with forward acceleration. Those two words
keep offset names until their individual roles are known.

The `Unk…` typedefs in the resident and title headers are aliases for
older header users. Use the named record in new code.

### Following a field across views

* [Replay input](../src/ace3/replay_events.c) supplies separate player and
  target poses. [The camera](../src/ace3/replay_camera.c) copies each as a
  position, three angles and a position delta. Clearing the target mode
  leaves the previous target coordinates in place.
* [Secondary objects](../src/ace3/secondary_objects.c) use separate clocks
  for movement, animation and attacks. The gun predicts a target position
  before computing the aim pose. Only slots 32 through 63 have room for
  the full record.
* [Menu loading](../src/ovl2/menu_loading.c) measures progress in bytes.
  The read cursor is an address. Each poll adds the change since the last
  cursor to the completed byte count.
* [Title accounts](../src/ovl1/title_accounts.c) store four best-time arrays
  and four packed rank arrays. Each rank uses a nibble. The packer copies
  each pair of ranks into a byte, with the even mission in the low half.

## Resident program

Start in [resident startup](../src/ace3/resident_startup.c) for device setup
and the main loop. [Scene dispatch](../src/ace3/scene_dispatch.c) handles
scene changes and stage state.
The table lists entry points into [src/ace3](../src/ace3).

| Area | Sources |
| --- | --- |
| Input and storage | `pad_and_format.c`, `pad_and_cd.c`, `cd_requests.c`, `stream_playback.c`, `overlay_read.c` |
| Sound, video and subtitles | `game_sound.c`, `movie_decode.c`, `movie_commands.c`, `stream_pictures.c`, `mission_hud.c` |
| Mission flow | `mission_phase.c`, `pause_menu.c`, `stage_loading.c`, `mission_scenes.c`, `mission_runtime.c` |
| Objects | `object_steps_runtime.c`, `object_turns.c`, `object_tasks.c`, `object_steering.c`, `mission_links.c`, `scripted_actions.c`, `secondary_objects.c` |
| Flight, weapons and replay | `player_flight.c`, `flight_sites.c`, `projectiles.c`, `gun_shots.c`, `flight_camera.c`, `replay_camera.c`, `channel_trails.c`, `replay_events.c` |
| HUD | `target_selection.c`, `radar.c`, `target_hud.c`, `message_panel.c`, `chase_guidance.c`, `avionics_hud.c` |
| Geometry, terrain and models | `fixed_geometry.c`, `terrain_grid.c`, `terrain_quads.c`, `terrain_cast.c`, `model_render.c`, `scene_models.c` |
| Sky | `sky_gradient.c`, `sky_cells.c`, `sky_rings.c` |
| Effect dispatch and simulation | `stage_effects.c`, `effect_impacts.c`, `effect_trails.c`, `effect_lines.c`, `explosion_effects.c` |
| Effect rendering | `effect_projection.c`, `point_effects.c`, `particle_render.c`, `burst_render.c`, `stage_flare.c`, `aircraft_effects.c`, `stage_streaks.c`, `frame_effects.c`, `gun_render.c`, `line_render.c`, `movie_effects.c` |

The flight update and weapons logic share the private axis pointers allocated
in [player_flight.c](../src/ace3/player_flight.c). Keep that storage together.
Some resident files need tentative definitions for the PSX compiler to
generate GP-relative accesses. Moving one to an external declaration can
change instruction selection even when the linked address stays the same.

## Boot and overlays

- [Boot menu](../src/boot_menu.c) shares its implementation with the
  [International entry point](../src/international/boot.c).
- [Title and account menus](../src/ovl1) separate scene setup, account prompts,
  card access, page handling, text and transitions.
- [Overlay 2](../src/ovl2) includes [panel and save logic](account-menu.md#finding-the-japanese-panel-code),
  picture commands and requests, debriefing, the statistics panel and the
  menu effects shared with International. Ground maps and model previews
  remain in the Japanese build.
- [Credits](../src/ovl3) separate image loading, scene setup and playback.
  [Console](../src/ovl4) separates sound and script handling.
- [International sources](../src/international) contain the regional scene,
  menu and auxiliary routines. See [regional differences](international.md).

### Compare regional paths

| Program | Japan | International |
|---|---|---|
| Boot | [Stripe and disc menu](../src/boot_menu.c) | [Entry point](../src/international/boot.c) and [PS-Y unpacking](../src/international/psy.inc) |
| Overlay 1 | [Accounts](../src/ovl1/title_accounts.c) | [Title](../src/international/ovl1/title_main.c) and [difficulty](../src/international/ovl1/title_difficulty.c) |
| Overlay 2 | [Panel flow](../src/ovl2/panel_flow.c) and [results](../src/ovl2/mission_results.c) | [Menu frame](../src/international/ovl2/menu_frame.c) and [mission list](../src/international/ovl2/menu_mission_list.c) |
| Overlay 3 | [Credits playback](../src/ovl3/credits_playback.c) | [Credits layout](../src/international/ovl3/credits_layout.c) and [scroll](../src/international/ovl3/credits_scroll.inc) |
| Overlay 4 | [Console script](../src/ovl4/console_script.c) | [Console scene](../src/international/ovl4/console_scene.c) |
| Overlay 5 | — | [Music player](../src/international/ovl5/music_player.c) |
| Auxiliary program | — | [Display](../src/international/aux/display.c) |

## Checking a boundary

Follow each release's YAML for link order. A source's code, read-only tables,
initialized data and zeroed storage can start at different places in that
order. In particular, keep the HUD's saved pose flag and slot pointer together
and keep the title capture constants aligned with the account captions.
Moving the padding between objects can change data reporting even when the
final image is identical. Check addresses and matched byte totals alongside
the whole-image comparison.
