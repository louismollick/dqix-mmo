#!/bin/bash
# Real Vite builds and a throwaway Git repository. No game files needed.
set -euo pipefail
root=$(cd "$(dirname "$0")/.." && pwd)
temp=$(mktemp -d)
trap 'rm -rf "$temp"' EXIT

reject() {
  local reason=$1
  shift
  if "$@" >"$temp/log" 2>&1 || ! grep -Fq "$reason" "$temp/log"; then
    cat "$temp/log" >&2
    echo "Expected $reason from $*" >&2
    exit 1
  fi
}

mkdir -p "$temp"/{client/{public,src,node_modules/@dqix},game,server,packages/rom/src}
cd "$temp/client"
cp "$root/client/vite.config.ts" .
ln -s "$root/client/node_modules/vite" node_modules/vite
ln -s "$root/client/node_modules/@tailwindcss" node_modules/@tailwindcss
ln -s ../../../packages/rom node_modules/@dqix/rom
cp "$root/packages/rom/package.json" ../packages/rom/
echo '<script type="module" src="./src/main.ts"></script>' >index.html
echo 'console.log(42)' | tee ../game/source.cpp ../server/secret.ts >../packages/rom/src/program.ts
ln -s ../../server/secret.ts src/alias.ts
echo 'import "./style.css"; new Worker(new URL("./worker.ts", import.meta.url), {type:"module"})' >src/main.ts
echo 'import url from "./worklet.ts?worker&url"; console.log(url)' >>src/main.ts
echo 'body { background: url(./landing.webp) }' >src/style.css
printf 'RIFF\004\000\000\000WEBP' >src/landing.webp
echo '<svg/>' >public/icon.svg
touch src/worker.ts src/worklet.ts
vite="$root/client/node_modules/.bin/vite"
build() { "$vite" build --logLevel error "$@"; }
deny() { reject "Private or unexpected" build "$@"; }

build
test -f dist/icon.svg
test -f dist/assets/landing-*.webp
deny --sourcemap inline
deny --sourcemap hidden
ln -s ../../server/secret.ts public/alias.svg
deny
rm public/alias.svg
echo 'html { color: red }' >../server/private.css
echo '@import "../../server/private.css";' >src/style.css
deny
echo 'body { background: url(./landing.webp) }' >src/style.css
echo 'console.log(new URL("../../game/source.cpp?inline", import.meta.url))' >src/worker.ts
deny
: >src/worker.ts
echo 'body { background: url(../../server/secret.ts?inline) }' >src/style.css
deny
echo 'body { background: url(./landing.webp) }' >src/style.css
for entry in src/main.ts src/worker.ts src/worklet.ts; do
  cp "$entry" "$temp/entry"
  for file in '../../game/source.cpp?raw' '../../server/secret.ts' '@dqix/rom/program' '@dqix/rom/program?raw' './alias.ts'; do
    echo "import '$file'" >>"$entry"
    deny
    cp "$temp/entry" "$entry"
  done
done
for file in payload.wasm code.h bundle.js.map; do
  touch "public/$file"
  deny
  mv "public/$file" src/
  echo "import './$file?raw'" >src/worker.ts
  deny
  : >src/worker.ts
done
printf '\000asm' >public/renamed.png
deny
mv public/renamed.png src/
echo 'import "./renamed.png?raw"' >src/worker.ts
deny
: >src/worker.ts
echo 'console.log("data:application/wasm;base64,AGFzbQEAAAA=")' >src/worklet.ts
deny
: >src/worklet.ts
build
touch dist/unexpected.map
deny --no-emptyOutDir

mkdir "$temp/repo"
cd "$temp/repo"
git init -q
git config core.hooksPath /dev/null
git config user.name test
git config user.email test@example.invalid
git config commit.gpgsign false
check="$root/scripts/check-no-game-files.sh"
echo '<svg/>' >icon.svg
git add icon.svg
"$check"
git commit -qm clean
for file in 'shot.JPEG' 'test.sav' 'test.dsm' 'state.tsv' 'library.tsv' 'scenes.tsv' '0000001.sha256' 'test.ram' 'capture.ram.gz' 'capture.dst' 'test.nds' 'test.state' 'game.json' 'build/generated.c'; do
  mkdir -p "$(dirname "$file")"
  cp icon.svg "$file"
  git add -f "$file"
  reject Refusing "$check"
  git reset -q
done
printf 'binary\000data' >'scene without extension'
git add 'scene without extension'
echo clean >'scene without extension'
reject Refusing "$check"
git reset -q
printf '\211PNG' >renamed.txt
git add renamed.txt
reject Refusing "$check"
git reset -q
head -c 2000001 /dev/zero >large
git add large
reject 'Refusing a large' "$check"
git reset -q
git mv icon.svg bad.state
git commit -qm rename
git mv bad.state icon.svg
git commit -qm restore
reject Refusing "$check" HEAD~2
reject Refusing "$check" 0000000000000000000000000000000000000000
"$check" HEAD~1
