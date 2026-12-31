#!/bin/sh
# Copies Substance's own guide, the skill that its help chat is loaded with, into resources/help.
# Run it when that guide changes: tools/guide.sh PATH_TO_SUBSTANCE
set -eu
from="${1:?Give the folder of the substance repository}/help"
to="$(cd "$(dirname "$0")/.." && pwd)/resources/help"
[ -f "$from/SKILL.md" ] || { echo "No SKILL.md in $from" >&2; exit 1; }
find "$to" -name '*.md' ! -name 'blocks.md' -delete
cp "$from"/*.md "$to/"
echo "$(ls "$to" | wc -l | tr -d ' ') pages in $to"
