#!/usr/bin/env bash
set -Eeuo pipefail

# Run arduino-cli on this checkout's Arduino.ino, whatever the checkout is named.
#
# arduino-cli requires the main sketch file to match its folder name, but forks
# are usually cloned as Studuino/, which makes it look for Studuino.ino. When the
# names differ, this stages a real Arduino/ folder of symlinks to the sketch files
# and compiles that instead. (arduino-cli resolves a symlinked folder back to the
# checkout, so the folder itself has to be real.)
#
# Usage:
#   ./arduino-cli.sh compile [arduino-cli options]
#   ./arduino-cli.sh upload [arduino-cli options]
#   ./arduino-cli.sh --stage    Print the sketch folder to pass to arduino-cli.

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

die() {
    printf '[studuino] ERROR: %s\n' "$*" >&2
    exit 1
}

sketch_dir() {
    if [[ -f "$SCRIPT_DIR/${SCRIPT_DIR##*/}.ino" ]]; then
        printf '%s\n' "$SCRIPT_DIR"
        return
    fi

    [[ -f "$SCRIPT_DIR/Arduino.ino" ]] || die "Sketch not found: $SCRIPT_DIR/Arduino.ino"

    local key staged entry
    key="$(printf '%s' "$SCRIPT_DIR" | sha1sum | cut -c1-12)"
    staged="${XDG_CACHE_HOME:-$HOME/.cache}/arduino/studuino-sketch/$key/Arduino"

    rm -rf -- "$staged"
    mkdir -p -- "$staged"
    for entry in "$SCRIPT_DIR"/*.{ino,h,hpp,c,cpp,S} "$SCRIPT_DIR/sketch.yaml" "$SCRIPT_DIR/src"; do
        [[ -e "$entry" ]] || continue
        ln -s -- "$entry" "$staged/${entry##*/}"
    done
    printf '%s\n' "$staged"
}

if (($# == 0)) || [[ "$1" == -h || "$1" == --help ]]; then
    sed -n '4,15s/^# \{0,1\}//p' "${BASH_SOURCE[0]}"
    exit 0
fi

if [[ "$1" == --stage ]]; then
    sketch_dir
    exit 0
fi

cli=(arduino-cli)
if [[ -n "${ARDUINO_CONFIG_FILE:-}" ]]; then
    cli+=(--config-file "$ARDUINO_CONFIG_FILE")
fi

dir="$(sketch_dir)"
exec "${cli[@]}" "$@" "$dir"
