#!/usr/bin/env bash
set -euo pipefail
bundle="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
base="${LSS_ROOT:-/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto}"
base="$(cd "$base" && pwd)"
for tool in cmake ctest shasum git python3; do
  command -v "$tool" >/dev/null || { echo "Falta $tool" >&2; exit 1; }
done
for dep in vMAR.LSS vMAR.LSS.ES vMAR.LSS.Lexico; do
  test -f "$base/$dep/CMakeLists.txt" || { echo "Falta $base/$dep" >&2; exit 1; }
done
for repo in vMAR.LSS.PLN vMAR.LSS.ADTR.Textual vMAR.LSS.UDTMT vMAR.LSS.Expansion vMAR.LSS.Validacion vMAR.LSS.Multilingue vMAR.LSS.EN vMAR.LSS.ObservatorioSemantico; do
  (cd "$bundle/$repo" && shasum -a 256 -c SHA256SUMS)
done
mkdir -p "$base/.h20-validation"
run="$(mktemp -d "$base/.h20-validation/run.XXXXXXXX")"
echo "Ejecución H20: $run"
exec > >(tee "$run/C.log") 2>&1
for dep in vMAR.LSS vMAR.LSS.ES vMAR.LSS.Lexico; do
  ln -s "$base/$dep" "$run/$dep"
done
cp -R "$bundle/vMAR.LSS.PLN" "$run/vMAR.LSS.PLN"
cp -R "$bundle/vMAR.LSS.ADTR.Textual" "$run/vMAR.LSS.ADTR.Textual"
cp -R "$bundle/vMAR.LSS.UDTMT" "$run/vMAR.LSS.UDTMT"
cp -R "$bundle/vMAR.LSS.Expansion" "$run/vMAR.LSS.Expansion"
cp -R "$bundle/vMAR.LSS.Validacion" "$run/vMAR.LSS.Validacion"
cp -R "$bundle/vMAR.LSS.Multilingue" "$run/vMAR.LSS.Multilingue"
cp -R "$bundle/vMAR.LSS.EN" "$run/vMAR.LSS.EN"
cp -R "$bundle/vMAR.LSS.ObservatorioSemantico" "$run/vMAR.LSS.ObservatorioSemantico"
bash "$bundle/preparar_proveedores_h17.sh" "$run" "$base"
pin=de009e82e6e8f947df1d2f54fe590f587e407a2e
# Use an isolated clone of the pinned official revision.
if git -C "$base/vMAR.ADTR" cat-file -e "$pin^{commit}" 2>/dev/null; then
  git clone --no-checkout "$base/vMAR.ADTR" "$run/vMAR.ADTR"
else
  git clone --no-checkout https://github.com/RubenMoreValencia/vMAR.ADTR.git "$run/vMAR.ADTR"
fi
git -C "$run/vMAR.ADTR" checkout --detach "$pin"
test "$(git -C "$run/vMAR.ADTR" rev-parse HEAD)" = "$pin"
if command -v clang >/dev/null; then compiler="$(command -v clang)"
else compiler="$(command -v cc)"; fi
"$compiler" --version
cmake --version
cmake -S "$run/vMAR.LSS.PLN" -B "$run/build-pln" -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER="$compiler" -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
  -DBUILD_TESTING=ON -DLSS_H13_R_BRIDGE=ON -DLSS_H14_R_BRIDGE=ON
cmake --build "$run/build-pln" --parallel
ctest --test-dir "$run/build-pln" --output-on-failure
case "$(uname -s)" in Darwin) ext=dylib;; *) ext=so;; esac
test -f "$run/build-pln/liblss_h13_bridge.$ext"
test -f "$run/build-pln/liblss_h14_bridge.$ext"
ln -s build-pln "$run/build-h13"
ln -s build-pln "$run/build-h14"
ln -s ../build-pln "$run/vMAR.LSS.PLN/build-h05"
cmake -S "$run/vMAR.LSS.UDTMT" -B "$run/build-udtmt" -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER="$compiler" -DBUILD_TESTING=ON \
  -DVMAR_LSS_PLN_SOURCE_DIR="$run/vMAR.LSS.PLN" -DVMAR_LSS_ES_SOURCE_DIR="$run/vMAR.LSS.ES" \
  -DLSS_H13_R_BRIDGE=OFF -DLSS_H14_R_BRIDGE=OFF
cmake --build "$run/build-udtmt" --parallel
ctest --test-dir "$run/build-udtmt" --output-on-failure
ln -s ../build-udtmt "$run/vMAR.LSS.UDTMT/build-h06"
cmake -S "$bundle" -B "$run/build-h17" -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_C_COMPILER="$compiler" -DLSS_H15_ROOT="$run" -DLSS_H17_PREFIX="$run/providers/install" -DBUILD_TESTING=ON \
  -DCMAKE_C_FLAGS=-Wno-error=misleading-indentation
cmake --build "$run/build-h17" --parallel
ctest --test-dir "$run/build-h17" --output-on-failure
# Regressions for the previously accepted multilingual and English libraries.
cmake -S "$run/vMAR.LSS.Multilingue" -B "$run/build-mlng-reg"   -DCMAKE_C_COMPILER="$compiler" -DVMAR_LSS_SOURCE_DIR="$run/vMAR.LSS"   -DLSS_H19_NATIVE=OFF -DBUILD_TESTING=ON
cmake --build "$run/build-mlng-reg" --parallel
ctest --test-dir "$run/build-mlng-reg" --output-on-failure
cmake -S "$run/vMAR.LSS.EN" -B "$run/build-en-reg"   -DCMAKE_C_COMPILER="$compiler" -DVMAR_LSS_SOURCE_DIR="$run/vMAR.LSS"   -DVMAR_LSS_MLNG_SOURCE_DIR="$run/vMAR.LSS.Multilingue" -DBUILD_TESTING=ON
cmake --build "$run/build-en-reg" --parallel
ctest --test-dir "$run/build-en-reg" -N | grep -q en_contraste
ctest --test-dir "$run/build-en-reg" --output-on-failure
test -f "$run/build-h17/liblss_h15_bridge.$ext"
test -x "$run/build-h17/lss_h17_eval"
test -x "$run/build-h17/lss_h18_eval"
test -x "$run/build-h17/lss_h19_eval"
test -x "$run/build-h17/lss_h20_eval"
test -f "$run/build-h17/liblss_h16_bridge.$ext"
ln -s build-h17 "$run/build-h15"
ln -s build-h17 "$run/build-h16"
git -C "$run/vMAR.ADTR" rev-parse HEAD > "$run/ADTR_COMMIT.txt"
printf 'H20_C_CTEST_PASS\n' > "$run/C_PASS.txt"
printf '%s\n' "$run" > "$base/.h20-validation/latest.txt"
echo "H20 C/CTest PASS. Siguiente paso R."
