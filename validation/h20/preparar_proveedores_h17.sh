#!/usr/bin/env bash
set -euo pipefail
run="$1"
base="$2"
mkdir -p "$run/providers"
prefix="$run/providers/install"
while read -r repo sha; do
  dir="$run/providers/$repo"
  if git -C "$base/$repo" cat-file -e "$sha^{commit}" 2>/dev/null; then
    git clone --no-checkout "$base/$repo" "$dir"
  else
    git init -q "$dir"
    git -C "$dir" remote add origin "https://github.com/RubenMoreValencia/$repo.git"
    git -C "$dir" fetch --depth 1 origin "$sha"
  fi
  git -C "$dir" checkout --detach "$sha"
  test "$(git -C "$dir" rev-parse HEAD)" = "$sha"
  cmake -S "$dir" -B "$run/providers/build-$repo" -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_INSTALL_PREFIX="$prefix" \
    -DCMAKE_PREFIX_PATH="$prefix" -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
    -DBUILD_TESTING=OFF -DVMAR_BUILD_TESTS=OFF \
    -DVMAR_BUILD_EXPERIMENTAL_CURVATURE=OFF -DVMAR_PROTO_BUILD_TESTS=OFF \
    -DVMAR_PROTO_BUILD_EXAMPLES=OFF
  cmake --build "$run/providers/build-$repo" --parallel
  cmake --install "$run/providers/build-$repo"
  printf '%s %s\n' "$repo" "$sha" >> "$run/PROVIDERS.lock"
done < "$(dirname "$0")/docs/proveedores.lock"
