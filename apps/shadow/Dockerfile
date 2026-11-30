# The shadow host (apps/shadow, docs/adr/0006-server-shadow.md): Bun, the
# engine's source and what compiles it. Nothing from the game is in the
# image: at its first start it builds the game from the operator's ROM,
# mounted at /data/rom.nds, into /data/build (README "Hosting the shadow").
#
#   docker build -f apps/shadow/Dockerfile -t dqix-mmo-shadow .
FROM oven/bun:1.3.14-debian

RUN apt-get update \
  && apt-get install -y --no-install-recommends gcc libc6-dev make python3 \
  && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY package.json bun.lock ./
COPY packages/protocol/package.json packages/protocol/
COPY apps/shadow/package.json apps/shadow/
COPY apps/server/package.json apps/server/
COPY apps/web/package.json apps/web/
RUN bun install --frozen-lockfile --production --filter @dqix-mmo/shadow

COPY packages/protocol packages/protocol
COPY apps/shadow/src apps/shadow/src
# The engine's source only (named one by one: nothing built from a ROM can come along).
COPY engine/build.mk engine/hle.txt engine/hle7.txt engine/interpret.txt engine/patches.txt engine/tags.txt engine/wrap.txt engine/
COPY engine/runtime engine/runtime
COPY engine/recomp engine/recomp
COPY engine/tools engine/tools
COPY engine/config engine/config
COPY engine/third_party/libslirp engine/third_party/libslirp

ARG ENGINE_VERSION=dev
ENV ENGINE_VERSION=$ENGINE_VERSION DQIX_DATA=/data DQIX_ENGINE=/app/engine
VOLUME /data
EXPOSE 8790
CMD ["bun", "apps/shadow/src/main.ts"]
