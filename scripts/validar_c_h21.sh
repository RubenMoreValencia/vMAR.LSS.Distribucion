#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
base="${LSS_ROOT:-$(dirname "$root")}"
base="$(cd "$base" && pwd)"
(cd "$root" && shasum -a 256 -c SHA256SUMS >/dev/null)
mkdir -p "$base/.h21-validation"
stage="$(mktemp -d "$base/.h21-validation/bundle.XXXXXXXX")"
cp -R "$root/validation/h20/." "$stage/"
python3 "$root/scripts/preparar_bundle_h21.py" "$base" "$stage"
python3 "$root/scripts/sellar_h21.py" snapshot "$base" "$stage/fuentes_h21.json"
bash "$stage/validar_c_h20.sh"
run="$(cat "$base/.h20-validation/latest.txt")"
test -f "$run/C_PASS.txt"
if [ -n "${CC:-}" ]; then compiler="$CC"; elif command -v clang >/dev/null; then compiler=clang; else compiler=cc; fi
compiler="$(command -v "$compiler")"
cmake -S "$root/sdk" -B "$run/sdk-build" -DCMAKE_BUILD_TYPE=Release \
 -DCMAKE_C_COMPILER="$compiler" -DCMAKE_INSTALL_LIBDIR=lib \
 -DCMAKE_INSTALL_PREFIX="$run/sdk" -DLSS_H15_ROOT="$run" \
 -DLSS_H17_PREFIX="$run/providers/install"
cmake --build "$run/sdk-build" --parallel
cmake --install "$run/sdk-build"
cmake -S "$root/consumer" -B "$run/consumer-h21" -DCMAKE_C_COMPILER="$compiler" \
 -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$run/sdk"
cmake --build "$run/consumer-h21" --parallel
ctest --test-dir "$run/consumer-h21" --output-on-failure
python3 "$root/python/verificar_h21.py" "$run"
cp "$root/scripts/validar_H21_completo.R" "$run/validar_H21_completo.R"
cp "$stage/fuentes_h21.json" "$run/fuentes_h21.json"
cp "$root/scripts/sellar_h21.py" "$run/sellar_h21.py"
printf '%s\n' H21_C_SDK_CONSUMER_PASS > "$run/H21_C_PASS.txt"
printf '%s\n' "$run" > "$base/.h21-validation/latest.txt"
echo "H21 C/SDK PASS. Siguiente paso R."
