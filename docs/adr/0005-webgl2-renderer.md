# Enhanced mode is upstream's renderer on WebGL2, not WebGPU

In the browser the game draws with dqix-enhanced's own GPU renderer
(engine/runtime/gl_render.c) on WebGL2, laid out by upstream's Dynamic
Widescreen (engine/runtime/layout.c: upstream's layout code from its
frontend_sdl.c, which the desktop app keeps and we don't build). The
software renderer stays as Classic and as the fallback.

Upstream's renderer is written for OpenGL 3.3 core, and WebGL2 has nearly
all of it: integer textures, texelFetch, depth-stencil textures, MRT and
sampler objects. The port was about 50 lines under `#ifdef __EMSCRIPTEN__`:
the shaders as GLSL ES 3.00, `noperspective` done by hand, and per-attachment
blending through OES_draw_buffers_indexed. So every upstream fix and feature
(widescreen, HD text, texture packs) comes with an upstream pull.

WebGPU would mean rewriting that renderer in WGSL against a different API,
and redoing every upstream change by hand from then on. It wouldn't buy
anything here: a DS frame is about 2,000 polygons, and on a laptop the GPU
path already takes less CPU per frame than the software renderer, at 60 fps
in Chrome and Safari.

## Consequences

- Enhanced needs WebGL2 with OES_draw_buffers_indexed (Safari from iOS 16).
  Without them, or when the context is lost, the game goes on in Classic.
- In a Visit, the player's own console draws from its Worker on an
  OffscreenCanvas (Safari from iOS 17); the hidden consoles draw no 3D.
- Revisit only if WebGL2 hits a limit we can measure.
