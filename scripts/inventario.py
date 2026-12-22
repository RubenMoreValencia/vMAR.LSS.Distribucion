import hashlib, json, subprocess, sys
from pathlib import Path
root, out = map(Path, sys.argv[1:])
names = ["vMAR.LSS", "vMAR.LSS.ES", "vMAR.LSS.Lexico", "vMAR.LSS.PLN",
         "vMAR.LSS.UDTMT", "vMAR.LSS.ADTR.Textual", "vMAR.LSS.Expansion",
         "vMAR.LSS.ObservatorioSemantico", "vMAR.LSS.Multilingue",
         "vMAR.LSS.EN", "vMAR.LSS.Validacion"]
skip = {".git", ".providers", ".build-python", "__pycache__", ".DS_Store"}
def git(p, *args):
    r = subprocess.run(["git", "-C", str(p), *args], capture_output=True, text=True)
    return r.stdout.strip() if r.returncode == 0 else None
result = {}
for name in names:
    p = root / name
    if not (p/"CMakeLists.txt").is_file():
        raise SystemExit("Falta proyecto " + str(p))
    files = {}
    for f in sorted(p.rglob("*")):
        rel = f.relative_to(p)
        if any(x in skip or x.startswith("build") for x in rel.parts): continue
        if f.is_symlink(): raise SystemExit("Enlace simbólico no inventariado: " + str(f))
        if f.is_file():
            files[str(rel)] = hashlib.sha256(f.read_bytes()).hexdigest()
    top = git(p, "rev-parse", "--show-toplevel")
    is_repo = bool(top and Path(top).resolve() == p.resolve())
    result[name] = {"commit": git(p, "rev-parse", "HEAD") if is_repo else None,
                    "status": git(p, "status", "--porcelain") if is_repo else None,
                    "files_sha256": files}
out.write_text(json.dumps(result, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
