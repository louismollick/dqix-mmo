#!/bin/sh
# Does this checkout play the same game as main? Same main RAM and picture,
# frame by frame, natively and headless, in Classic, Enhanced's 2D and HD
# text: for engine changes that should change nothing (speed-ups). See
# scripts/same-test.ts for what it covers, its limits and the options.
#   engine/tests/same/run.sh <rom.nds> <field.sav> [--ref origin/main] [--frames 7200]
exec bun "$(dirname "$0")/../../../scripts/same-test.ts" "$@"
