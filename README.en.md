# vMAR.LSS.Distribucion

H21 distribution for vMAR.LSS, following DSNeuralRNAS. The C23 SDK is installed
with its runtime libraries and resources. External C, Python and R consumers
check interoperability.

Run `bash scripts/validar_c_h21.sh` from this repository with the LSS
repositories as siblings. Set `LSS_ROOT` if the parent directory differs.
Then source the generated `validar_H21_completo.R` from the run directory
recorded in `.h21-validation/latest.txt`.

The included H20 corpus is synthetic. External scientific evaluation and formal
H21 acceptance remain pending. Repository commits and publication are
owner-managed. See README.md for the full local procedure.
