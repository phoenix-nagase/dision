# Finding the game code

The source names describe behavior. They are reconstruction choices. The two
Japanese builds share an implementation and the International builds use the
shared sources where their code agrees. Look up a symbol in the selected
release's map to get its address, including the overlay name in the lookup.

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

## Checking a boundary

Follow each release's YAML for link order. A source's code, read-only tables,
initialized data and zeroed storage can start at different places in that
order. In particular, keep the HUD's saved pose flag and slot pointer together
and keep the title capture constants aligned with the account captions.
Moving the padding between objects can change data reporting even when the
final image is identical. Check addresses and matched byte totals alongside
the whole-image comparison.
