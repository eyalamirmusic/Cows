#!/usr/bin/env bash
# Usage: tools/web.sh          build the web target and open its page
#        tools/web.sh serve    build it and serve it on http://127.0.0.1:$PORT
#        tools/web.sh build    build it only
#
# Configures the web preset into build-web if it has no cache (Emscripten from
# $EMSDK, $EMSCRIPTEN_ROOT or the emcc on PATH; see CMake/WebToolchain.cmake),
# then builds Cows: build-web/Apps/CowsInLove/index.html is the game's page,
# Cows.js the program with its wasm inside, so the page opens from file:// as
# well as over http. It needs a browser with WebGPU (Chrome, Edge, Safari 26).
# EACP=<path> builds against that eacp checkout, else CPM fetches the tag in
# CMake/Findeacp.cmake. PORT (default 8000) is the port serve listens on.
# Query parameters named COWS_* are the program's settings:
# index.html?COWS_SEED=3&COWS_STAGE=1.
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
cd "$root"

mode="${1:-open}"

case "$mode" in
    open | serve | build) ;;
    *) sed -n '2,14p' "$0"; exit 1 ;;
esac

if [[ ! -f build-web/CMakeCache.txt ]]; then
    cmake --preset web ${EACP:+-DCPM_eacp_SOURCE="$EACP"}
fi

cmake --build --preset web

page="build-web/Apps/CowsInLove/index.html"

case "$mode" in
    open) open "$page" ;;
    serve)
        port="${PORT:-8000}"
        echo "Cows In Love on http://127.0.0.1:$port/index.html"
        exec python3 -m http.server "$port" --bind 127.0.0.1 \
            --directory "$(dirname "$page")"
        ;;
esac
