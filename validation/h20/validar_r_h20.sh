#!/usr/bin/env bash
set -euo pipefail
base="${LSS_ROOT:-/Users/rubenmorevalencia/Desktop/vMAR_LSS_Proyecto}"
run="$(cat "$base/.h20-validation/latest.txt")"
test -f "$run/C_PASS.txt"
command -v Rscript >/dev/null || { echo "Falta Rscript en PATH" >&2; exit 1; }
Rscript --vanilla "$run/vMAR.LSS.Validacion/scripts/validar_H20_completo.R" "$run" 2>&1 | tee "$run/R.log"
test "$(cat "$run/H20_ULTIMO_ESTADO.txt")" = PASS
