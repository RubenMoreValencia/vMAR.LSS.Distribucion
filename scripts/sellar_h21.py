"""Inventory source files and seal local evidence after the SDK checks."""
from pathlib import Path
import hashlib
import json
import sys

REPOS = ("vMAR.LSS.PLN", "vMAR.LSS.UDTMT", "vMAR.LSS.ADTR.Textual",
         "vMAR.LSS.Expansion", "vMAR.LSS.Multilingue", "vMAR.LSS.EN",
         "vMAR.LSS.ObservatorioSemantico", "vMAR.LSS.Validacion",
         "vMAR.LSS.Distribucion")


def inventory(base):
    result = {}
    for repo in REPOS:
        root = base / repo
        if not (root / "CMakeLists.txt").is_file() and repo != "vMAR.LSS.Distribucion":
            raise ValueError(f"Repositorio ausente: {repo}")
        files = {}
        for p in sorted(root.rglob("*")):
            rel = p.relative_to(root)
            if any(part == ".git" or part == ".providers" or part == "__pycache__"
                   or part.startswith(("build-", ".build-")) for part in rel.parts):
                continue
            if p.is_symlink():
                raise ValueError(f"Enlace inesperado en fuente: {p}")
            if p.is_file():
                files[rel.as_posix()] = hashlib.sha256(p.read_bytes()).hexdigest()
        result[repo] = files
    return result


def main():
    action, base, target = sys.argv[1:]
    base, target = Path(base), Path(target)
    if action == "snapshot":
        target.write_text(json.dumps(inventory(base), indent=2, ensure_ascii=False) + "\n",
                          encoding="utf-8")
    elif action == "seal":
        for name in ("H21_C_PASS.txt", "H21_PYTHON_PASS.txt", "H21_R_PASS.txt",
                     "H20_COMPLETO_PASS.txt"):
            if not (target / name).is_file():
                raise SystemExit(f"Falta evidencia {name}")
        recorded = json.loads((target / "fuentes_h21.json").read_text(encoding="utf-8"))
        if recorded != inventory(base):
            raise SystemExit("Las fuentes cambiaron durante la validación. Repetir H21.")
        evidence = {}
        for name in ("H21_C_PASS.txt", "H21_PYTHON_PASS.txt", "H21_R_PASS.txt",
                     "H20_COMPLETO_PASS.txt", "fuentes_h21.json", "PROVIDERS.lock"):
            evidence[name] = hashlib.sha256((target / name).read_bytes()).hexdigest()
        report = {"milestone": "LSS-H21", "state": "local-technical-pass",
                  "formal_acceptance": "pending-owner", "publication": "owner-managed",
                  "scientific_external_corpus": "pending", "evidence_sha256": evidence}
        (target / "H21_EXPEDIENTE.json").write_text(
            json.dumps(report, indent=2) + "\n", encoding="utf-8")
        print("H21 expediente local sellado")
    else:
        raise SystemExit("Uso: sellar_h21.py snapshot base archivo | seal base run")


if __name__ == "__main__":
    main()
