#!/bin/sh

if [ "$1" = "-v" ]; then
  set -x
fi

TOOL=__TOOL__
BINDIR=UPGRADE/BIN
GAME_DIR="$(cd "$(dirname "$0")" && pwd)"
case "$(uname -s)" in
    CYGWIN*) BIN="${TOOL}.exe" ;;
    Linux*)  BIN="${BINDIR}/${TOOL}-linux" ;;
    #Darwin*) BIN="${BINDIR}/${TOOL}-macos" ;;
    *)       echo "Unsupported OS"; exit 1 ;;
esac

"${GAME_DIR}/${BIN}" "$@"