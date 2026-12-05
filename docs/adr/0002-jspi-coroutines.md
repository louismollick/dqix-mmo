# Game threads in the browser run on JSPI

The runtime keeps each DS thread (and the whole ARM7) on its own native stack
and switches between them about 18k times a second. In WebAssembly we give
each one its own JSPI-suspendable stack (engine/runtime/coro.h).

Measured (spike, 3600 title-screen frames): JSPI 1.36x native time and
pixel-identical; Asyncify fibers 1.9x and hung intermittently (a resumed fiber spinning in
backup_flush's fwrite with a corrupt iov, set off by an unrelated env var;
not the Asyncify buffer size or the -O level); one pthread per
coroutine 2.6x and 1.45 GB. JSPI needs Chrome/Edge 137+, Firefox 153+ or
Safari 27, which is acceptable for a desktop-first game.
