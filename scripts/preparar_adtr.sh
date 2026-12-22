#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
dir="$root/.providers/vMAR.ADTR"
sha=de009e82e6e8f947df1d2f54fe590f587e407a2e
mkdir -p "$root/.providers"
if [ ! -e "$dir" ]; then
 git init -q "$dir"
 git -C "$dir" remote add origin https://github.com/RubenMoreValencia/vMAR.ADTR.git
 git -C "$dir" fetch --depth 1 origin "$sha"
 git -C "$dir" checkout --detach FETCH_HEAD
fi
[ "$(git -C "$dir" rev-parse HEAD)" = "$sha" ] || { echo "ADTR: revisión distinta" >&2; exit 1; }
[ -z "$(git -C "$dir" status --porcelain)" ] || { echo "ADTR: cambios locales" >&2; exit 1; }
