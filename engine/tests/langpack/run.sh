#!/bin/sh
# langpack.c's matching, without the game: sh tests/langpack/run.sh (from engine/)
set -e
cc -O1 -g -fsigned-char -Iruntime -w tests/langpack/test.c -o /tmp/dqix-langpack-test -lm
/tmp/dqix-langpack-test
