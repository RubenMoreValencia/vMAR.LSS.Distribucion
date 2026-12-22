#!/usr/bin/env bash
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
lss="${LSS_ROOT:-$(dirname "$root")}"
id="${RUN_ID:-$(date -u +%Y%m%dT%H%M%SZ)-$$}"
case "$id" in *[!a-zA-Z0-9_-]*|'') echo "RUN_ID inválido" >&2; exit 1;; esac
run="$root/build-h12/$id"
[ ! -e "$run" ] || { echo "Ejecución existente: $run" >&2; exit 1; }
mkdir -p "$run"
exec > >(tee "$run/validacion.log") 2>&1
echo "H12: $run"
python3 "$root/scripts/inventario.py" "$lss" "$run/fuentes.json"
bash "$root/scripts/preparar_adtr.sh"
adtr="$root/.providers/vMAR.ADTR"
prefix="$run/sdk"
compiler="${CC:-clang}"
extra=(-DCMAKE_C_FLAGS=)
if "$compiler" --version | head -1 | grep -qiE 'gcc|Free Software Foundation'; then
 extra=(-DCMAKE_C_FLAGS=-Wno-error=misleading-indentation)
fi
cmake -S "$adtr" -B "$run/adtr" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="${CC:-clang}" \
 -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_INSTALL_LIBDIR=lib -DVMAR_ADTR_BUILD_TESTS=OFF -DVMAR_ADTR_BUILD_SHARED=ON "${extra[@]}"
cmake --build "$run/adtr" --parallel
cmake --install "$run/adtr"
for component in es en; do
 cmake -S "$root/sdk" -B "$run/$component" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="${CC:-clang}" \
  -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_INSTALL_LIBDIR=lib -DLSS_ROOT="$lss" \
  -DLSS_COMPONENT="$component" -DVMAR_ADTR_SOURCE_DIR="$adtr"
 cmake --build "$run/$component" --parallel
 cmake --install "$run/$component"
done
python3 "$root/scripts/sellar.py" snapshot "$run"
cmake -S "$root/consumer" -B "$run/consumer" -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER="${CC:-clang}" \
 -DCMAKE_PREFIX_PATH="$prefix"
cmake --build "$run/consumer" --parallel
ctest --test-dir "$run/consumer" --output-on-failure
{
 uname -a
 "${CC:-clang}" --version
 cmake --version
 python3 --version
} > "$run/plataforma.txt" 2>&1
printf 'SDK_INSTALL_CONSUMER_PASS\n' > "$run/C_PASS.txt"
printf '%s\n' "$run" > "$root/build-h12/latest.txt"
echo "C/SDK PASS. Ejecutar scripts/validar_H12.R desde RStudio."
