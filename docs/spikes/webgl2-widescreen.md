# Spike: upstream's GPU renderer on WebGL2, Dynamic Widescreen in the browser

Since then: Enhanced is the default in the app (no `?gl=1`), laid out by
`engine/runtime/layout.c`; see ADR 0005 and the README.

Question: can we run dqix-enhanced's GL renderer (`gl_render.c`) and its
Dynamic Widescreen in the browser, on Chrome and Safari, fast enough, and
stay mergeable with upstream? (Plan: phases 0-2 of "one screen like a
desktop game".)

Answer: yes. It worked on the first build, in Chrome and WebKit, through
the real app (built in the tab from the toolchain bundle) and with Ghosts.
Branch `t3/webgl2-widescreen-spike`, 4 commits on top of main.

## What was done

1. **Upstream pull** (`git subtree pull --prefix engine ... main --squash`,
   21dd0a1 -> 2d42748, v34.1): no conflicts. Only 7 files changed upstream
   since our last pull (README, ROADMAP, release notes, version.h,
   build-game.sh, msys2-setup.ps1). Builds, `bun run check` passes. Phase 0's
   pull is minutes, not a day.
2. **gl_render.c on WebGL2**: +42/-5 lines, all under `#ifdef __EMSCRIPTEN__`
   or `#ifdef GL_ES` inside the shaders, so the desktop build is unchanged:
   - `<GLES3/gl3.h>` instead of SDL; the `p_gl*` table filled straight from
     Emscripten's GL functions; `emscripten_get_now` for timing.
   - Shaders: `compile()` swaps `#version 330 core` for `#version 300 es` plus
     `precision highp` for float, int and the three sampler kinds. The 11
     shader sources themselves are untouched except one thing:
   - GLSL ES has no `noperspective` (used for the edge-marking barycentrics):
     the vertex shader sends `bary * w` and `w`, the fragment shader divides.
     (Both browsers also have `NV_shader_noperspective_interpolation`; the
     division needs nothing.)
   - `glEnablei/glDisablei/glColorMaski` (GLES 3.2): three EM_JS shims in
     `web_export.c` over `OES_draw_buffers_indexed`.
   - `glBindFragDataLocation` dropped from the table (never called; the
     shaders use `layout(location)`).
   - Motion blur's RGBA16F targets: left as is; only the DS Lite ghosting
     option creates them, and both engines have `EXT_color_buffer_float` anyway.
   - Build: `WEB_GL=1` in `build.mk` adds `gl_render.c` + `web_gl.c`; link
     flags `-sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2`. Wasm +120 KB, glue +56 KB.
3. **Enhanced + Dynamic Widescreen**: `engine/runtime/web_gl.c` (327 lines).
   With `DQIX_GL=1` it makes a WebGL2 context on `#dqix-gl`, sets
   `g_renderer3d`/`g_comp_gl`, and each VBlank runs a cut-down copy of
   `frontend_sdl.c`'s `wide_side_target`, `canvas_layout_for` (dynamic branch
   only), `wide_update`, `hud_update`, `auto_scale`, `present_gl_state`,
   `present_gl`, the scene rules and the Alchemimicon swap. Side width from
   the canvas's aspect, at least 16:9. Wide culling off when
   `session_requested()` (Visits set `DQIX_SESSION`, so lockstep is safe).
   Without `DQIX_GL` (or without WebGL2) the software path runs as before:
   screenshots of the GL build with GL off are byte-identical to the
   software build's.
4. **App route**: `/?gl=1` (any build, not just dev). The engine draws into
   `<canvas id="dqix-gl">`; the 2D canvas sits on top with nameplates;
   touch maps through `dqix_gl_layout()` (each screen's rect on the canvas).
5. **Ghosts**: drawn by `ghost.c` through the game's own draw, so they go
   into the wide 3D for free, including the new side areas, with wide
   culling on or off. Nameplates needed one change: `project()` accepted only
   x 0..256; now -side..256+side. The page maps DS x to the canvas with
   `r.x + (x + side - off) * r.w / cols`.

## Screenshots

Built from the ROM, so not committed. In the spike's scratchpad
(`/private/tmp/claude-501/-Users-louismollick--t3-worktrees-dqix-mmo-t3-b4b79db6-8625b6c2f8b6ee47/b2ffeb24-5d2f-4ae2-a9ac-35c6adef84bf/scratchpad/shots/`),
1280x720 headless:

| State                                 | Chrome                          | WebKit              | Software (stacked, for reference) |
| ------------------------------------- | ------------------------------- | ------------------- | --------------------------------- |
| Field, Quester's Rest                 | `gl-boot-2500.png`              |                     |                                   |
| X menu                                | `gl-xmenu-2700.png`             | `wk-xmenu-2700.png` | `sw-xmenu-2700.png`               |
| Dialogue (Erinn)                      | `gl-talk-2800.png`              | `wk-talk-2800.png`  | `sw-talk-2800.png`                |
| Battle, commands                      | `gl-fight-3500.png`             | `wk-fight-3500.png` | `sw-fight-3500.png`               |
| Battle, attack message                | `gl-fight-3800.png`             | `wk-fight-3800.png` |                                   |
| Ghosts in the side areas, with plates | `gl-ghosts-side-2700.png`       |                     | `sw-ghosts-2700.png`              |
| Real app, `?gl=1`                     | `app-gl-2600.png`               | `app-glwk-2600.png` |                                   |
| Ghosts e2e, `?gl=1`                   | `e2e-gl-ghosts-a.png`, `-b.png` |                     |                                   |

Compared with upstream's `enhanced-4.jpg` (field + X menu) and
`enhanced-3.jpg` (battle): same layout. Map and party cards top left at 1/3,
X menu and gold moved right, dialogue centred with its name tag, battle
panels bottom left (cut to name/HP/MP during attacks) with messages to their
right. Differences:

- The corner map is 50% see-through (frontend_sdl's default; solid on mouse
  hover there, which we don't have). Upstream's shot looks solid.
- No HD text: `gl_hd_fonts()` needs upstream's `fonts/` shipped to the tab.
- Everything else upstream lists as experimental is the same here, since
  it is the same code.

## Browser support

|                                              | Chrome 158 (headless, Mac)  | WebKit 27.2 (Playwright, Safari 27) | iPhone Safari                                                                      |
| -------------------------------------------- | --------------------------- | ----------------------------------- | ---------------------------------------------------------------------------------- |
| WebGL2                                       | yes (ANGLE Metal, real GPU) | yes                                 | yes (iOS 15+)                                                                      |
| `OES_draw_buffers_indexed` (required)        | yes                         | yes                                 | yes from iOS 16 ([caniuse](https://caniuse.com/wf-webgl-oes-draw-buffers-indexed)) |
| `EXT_color_buffer_float` (DS Lite blur only) | yes                         | yes                                 | not checked                                                                        |
| JSPI                                         | yes                         | yes                                 | not checked on a device                                                            |

Nothing else outside core WebGL2 is used (integer textures, depth-stencil
textures sampled, MRT, sampler objects, `textureGrad` are all core). WebKit
logs "non-portable extension enabled: WEBGL_polygon_mode": Emscripten
enables every extension by default; `-sGL_SUPPORT_AUTOMATIC_ENABLE_EXTENSIONS=0`
plus enabling the one we need would quiet it.

## Speed (M4 Pro, harness page, field walk then battle)

CPU time per game frame, ms (the engine's share between two yields; GPU work
is queued, not included):

|                         | Chrome  | WebKit  |
| ----------------------- | ------- | ------- |
| Software renderer       | 4.4-4.8 | 5.0-6.1 |
| GPU, 1x                 | 2.5-2.9 | 3.1-3.6 |
| GPU, Auto at 720p (6x)  | 2.6-2.9 |         |
| GPU, Auto at 1080p (9x) | 2.7-3.1 | 3.2-3.7 |

Paced to the display (rAF): 60 fps in every case, both engines, at most 4 of
400 frames more than 20 ms apart. So on a laptop the GPU path is about 35%
cheaper on the CPU and the GPU has room even at 9x.

Phones are the open question, and it is the GPU and its memory, not the CPU.
Auto picks 1.5x the shown size: an iPhone in landscape (1179 px tall) gets
10x. GPU memory for the 3D targets at 16:9 (two 3D framebuffers of 4 targets
each, plus the composed picture, about 40 bytes per pixel):

| Scale | 3D picture | Memory |
| ----- | ---------- | ------ |
| 2x    | 684x384    | 10 MB  |
| 4x    | 1368x768   | 40 MB  |
| 6x    | 2052x1152  | 90 MB  |
| 10x   | 3420x1920  | 250 MB |
| 12x   | 4104x2304  | 361 MB |

Cap Auto on phones (4x is already sharper than the screen's DS pixels at
1:1 on most phones) until we measure on a device.

## Try it on the iPhone

1. `scripts/build-toolchain-bundle.sh` (the bundle now includes the GPU renderer), then `bun run dev`.
2. The iPhone needs HTTPS (OPFS, cross-origin isolation): open the site through
   whatever HTTPS tunnel or deploy you already use, with `?gl=1`, e.g.
   `https://<host>/?gl=1`. Without `?gl=1` it plays exactly as before.
3. Things to look at: does it start (else it falls back to the software
   renderer and logs "WebGL2: ..."), fps, heat, and whether the tab survives
   (Auto will choose about 10x; see above).

The spike harness (no app, no server) is in the scratchpad: `h/server.ts`,
`h/index.html` (`?build=web-gl&gl=1&scale=n&input=...&pause=frames`), and
`drv/*.ts|sh` (Playwright: screenshots, timings, extensions).

## Not done / found

- **Touch on moved windows**: a window the engine moved right is touched where
  it shows, but the game expects where it was. `frontend_sdl.c to_touch_in`
  undoes it with `gpu3d_ui_unshift`/`gl_ui_unshift`, and maps clicks on the
  battle HUD pieces; neither is exported yet.
- **Auto scale flips** 6x -> 3x -> 6x around the title and loading screens,
  rebuilding the framebuffers each time (upstream does the same).
- **Visits**: each console runs in a Worker with no canvas, so Visits stay on
  the software renderer. Rendering the player's own console with WebGL2 on an
  OffscreenCanvas is untested.
- No context-loss handling (phones drop WebGL contexts in the background).
- Portrait phones: the layout is 16:9 minimum, so portrait is heavily letterboxed.
- HD text needs upstream's fonts in the tab.

## What phases 1-2 still need, and revised estimates

The plan had phase 1 at 4-7 days and phase 2 at 4-6 days. The port was ~50
lines and worked first time, and the copied layout already gives field,
battle, dialogue and menus. What is left:

| Work                                                                                                                                                                                                                                                                                                                                            | Estimate                                                               |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------- |
| Phase 0: upstream pull                                                                                                                                                                                                                                                                                                                          | done (no conflicts); the screens.ts quick win is no longer worth doing |
| Phase 1: settings (Classic/Enhanced, resolution), phone Auto cap, context loss, no-WebGL2 fallback path tested, extension auto-enable off, Classic CRC check vs software, HD text fonts in the bundle                                                                                                                                           | 2-3 days                                                               |
| Phase 2: move the layout into a shared `runtime/layout.c` (both front ends call it; offer upstream). It is ~450 lines in frontend_sdl.c tied to SDL window size, settings globals (`g_opt`, `g_small_*`, `g_peek`, pop-out, two windows) and its own touch mapping; the extraction is mostly passing a settings struct and the drawable size in | 2 days                                                                 |
| Phase 2: touch (moved windows, battle HUD pieces) and the page's mouse/touch mapping                                                                                                                                                                                                                                                            | 1 day                                                                  |
| Phase 2: e2e screenshots per state, Visit check (cull off), phone testing                                                                                                                                                                                                                                                                       | 1-2 days                                                               |
| Visits with WebGL2 in the Worker (OffscreenCanvas), if wanted                                                                                                                                                                                                                                                                                   | 1-2 days, separate                                                     |

Phases 1-2: about 6-8 days instead of 8-13. The risk moved from "does the
port work" to "how does it run on a phone GPU".
