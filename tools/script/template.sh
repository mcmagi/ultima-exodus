#!/bin/sh

if [ "$1" = "-v" ]; then
  set -x
fi

TOOL=__TOOL__
BINDIR=UPGRADE/BIN
GAME_DIR="$(cd "$(dirname "$0")" && pwd)"

OS="$(uname -s)"
ARCH="$(uname -m)"

case "$OS" in
    CYGWIN*|MINGW*|MSYS*)
        BIN="${TOOL}.exe"
        ;;
    Linux*)
        case "$ARCH" in
            x86_64|amd64|i386|i486|i586|i686)
                BIN="${BINDIR}/${TOOL}-linux"
                ;;
            aarch64|arm64)
                BIN="${BINDIR}/${TOOL}-linux-arm64"
                ;;
            armv7*|armv6*)
                BIN="${BINDIR}/${TOOL}-linux-arm"
                ;;
            *)
                echo "Error: Unsupported Linux architecture '$ARCH'." >&2
                exit 1
                ;;
        esac
        ;;
    Darwin*)
        case "$ARCH" in
            arm64)
                BIN="${BINDIR}/${TOOL}-macos-arm64"
                ;;
            x86_64)
                BIN="${BINDIR}/${TOOL}-macos"
                ;;
            *)
                echo "Unsupported macOS architecture: $ARCH" >&2
                exit 1
                ;;
        esac
        ;;
    *)
        echo "Unsupported OS: $OS" >&2; exit 1
        ;;
esac

"${GAME_DIR}/${BIN}" "$@"