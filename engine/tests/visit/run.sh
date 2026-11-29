#!/bin/sh
# The native Visit harness: N consoles headless in lockstep, the Visit bot in
# each, from test saves; see scripts/visit-test.ts for the options.
#   engine/tests/visit/run.sh <rom.nds> <n> [scenario] [--base save.sav] [--twice] ...
#   e.g. DQIX_TEST_SAVE=base.sav engine/tests/visit/run.sh rom.nds 2 battle,end
exec bun "$(dirname "$0")/../../../scripts/visit-test.ts" "$@"
