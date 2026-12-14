#!/usr/bin/env bash
# UV patch for the face of the islander. The full reference never ships.
set -eu
repo="$(cd "$(dirname "$0")"/.. && pwd)"
magick "$1" -crop 512x512+554+0 +repage -strip -alpha off -quality 96 "$repo/assets/surf/60.webp"
