"""Read git's NUL-delimited raw diff and inspect each distinct blob once."""

import re
import subprocess
import sys

blocked = re.compile(
    rb"^rom/|(?:^|/)(?:build|dist|local|extract|generated|roms|saves?|states?|screenshots?|dumps?)/"
    rb"|(?:^|/)(?:game\.json|(?:state|library|scenes)\.tsv|[0-9]{7}\.sha256)(?:\.bak)?$"
    rb"|\.(?:nds|srl|rom|sav|save|dsv|dsm|ram|duc|dst|dss|srm|scr|state\d*|savestate|bin|dump|raw|wasm|wat|o|a|elf|map"
    rb"|zip|gz|7z|rar|tar|zst|ppm|bmp|png|jpe?g|gif|webp|avif|heic|tiff?|wav|mp3|ogg|mp4|mov)(?:\.bak)?$",
    re.I,
)

records = iter(sys.stdin.buffer.read().split(b"\0"))
blobs = {}
for meta in records:
    if not meta:
        continue
    path = next(records)
    _, mode, _, oid, _ = meta.split()
    if not path or not mode.startswith(b"100") or blocked.search(path):
        sys.exit(f"Refusing a private or generated file: {path!r}")
    blobs[oid] = path

# One long-lived git process. Check the header before reading the contents,
# so a staged ROM never needs to fit in memory.
with subprocess.Popen(["git", "cat-file", "--batch"], stdin=subprocess.PIPE, stdout=subprocess.PIPE) as git:
    for oid, path in blobs.items():
        git.stdin.write(oid + b"\n")
        git.stdin.flush()
        actual, kind, size = git.stdout.readline().split()
        if actual != oid or kind != b"blob" or int(size) > 2_000_000:
            sys.exit(f"Refusing a large or invalid blob: {path!r}")
        data = git.stdout.read(int(size))
        if len(data) != int(size) or git.stdout.read(1) != b"\n":
            sys.exit(f"Could not read blob: {path!r}")
        # Saved scenes have arbitrary names. Some upstream C++ isn't UTF-8.
        if b"\0" in data or data.startswith((b"\x89PNG", b"\xff\xd8", b"GIF8", b"RIFF", b"\xff" * 32)):
            sys.exit(f"Refusing binary content: {path!r}")
    git.stdin.close()
    sys.exit(git.wait())
