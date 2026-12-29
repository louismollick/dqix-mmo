#!/bin/sh
# Stage a private, versioned server directory. No credentials, database,
# ROM, shop schedule or player files go in the release.
set -eu
umask 077
cd "$(git rev-parse --show-toplevel)"
target=${1:?Supply a new absolute directory outside the repository}
case "$target" in /*) ;; *) echo "Use an absolute directory" >&2; exit 1 ;; esac
parent=$(cd "$(dirname "$target")" && pwd -P)
case "$parent/" in "$PWD/"*) echo "Keep releases outside the repository" >&2; exit 1 ;; esac
version=$(sh scripts/release-version.sh)
proof=game/build/checked-release
# The separate world rules aren't shipped yet. Compare the tree and both game files.
if [ ! -s "$proof" ] || [ "$version" != "$(head -n 3 "$proof")" ]; then
  echo "Run bun run check:deploy on this tree and game build before staging" >&2
  exit 1
fi
test -s client/dist/index.html
mkdir "$target"
mkdir -p "$target/server" "$target/game/build" "$target/client" "$target/node_modules/@dqix" "$target/packages"
cp -R server/src "$target/server/"
mkdir "$target/server/tools"
cp server/tools/backup.ts "$target/server/tools/"
cp -R client/dist "$target/client/"
cp game/build/game.json game/build/game.wasm "$target/game/build/"
for package in rom sound wire; do
  mkdir "$target/packages/$package"
  cp -R "packages/$package/src" "packages/$package/package.json" "$target/packages/$package/"
  ln -s "../../packages/$package" "$target/node_modules/@dqix/$package"
done
# The live replay version includes every server and wire source, even unused files.
# Keep the separate room protocol out of releases until the server switches.
rm -r "$target/server/src/next" "$target/packages/wire/src/room.ts"
cp -RL server/node_modules/openid-client server/node_modules/jose "$target/node_modules/"
cp -RL server/node_modules/openid-client/../oauth4webapi "$target/node_modules/"
cp scripts/rehearse.sh "$target/"
