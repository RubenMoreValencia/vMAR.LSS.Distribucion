import hashlib, json, os, platform, re, shutil, sys, tarfile
from pathlib import Path
root = Path(__file__).resolve().parents[1]
run = Path((root/"build-h12/latest.txt").read_text().strip()).resolve() if sys.argv[1] == "release" else Path(sys.argv[2]).resolve()
sdk = run/"sdk"
def digest(p):
    h=hashlib.sha256()
    with p.open("rb") as f:
        for b in iter(lambda:f.read(1024*1024), b""): h.update(b)
    return h.hexdigest()
def tree(p):
    out={}
    for f in sorted(p.rglob("*")):
        key=str(f.relative_to(p))
        if f.is_symlink(): out[key]={"symlink":os.readlink(f)}
        elif f.is_file(): out[key]={"sha256":digest(f)}
    return out
if sys.argv[1]=="snapshot":
    (run/"sdk_integridad.json").write_text(json.dumps(tree(sdk),indent=2)+"\n")
    raise SystemExit(0)
if sys.argv[1]!="release": raise SystemExit("Uso: sellar.py snapshot RUN | release")
if (run/"C_PASS.txt").read_text().strip()!="SDK_INSTALL_CONSUMER_PASS":
    raise SystemExit("Falta C PASS")
if (run/"R_PASS.txt").read_text().splitlines()[0]!="R_SDK_INTEROP_PASS":
    raise SystemExit("Falta R PASS")
if tree(sdk)!=json.loads((run/"sdk_integridad.json").read_text()):
    raise SystemExit("El SDK cambió después de validar")
import subprocess, tempfile
lss=os.environ.get("LSS_ROOT",str(root.parent))
with tempfile.TemporaryDirectory() as tmp:
    check=Path(tmp)/"fuentes.json"
    subprocess.run([sys.executable,str(root/"scripts/inventario.py"),lss,str(check)],check=True)
    if json.loads(check.read_text())!=json.loads((run/"fuentes.json").read_text()):
        raise SystemExit("Las fuentes cambiaron después de construir")
out=root/"release-h12"/run.name
if out.exists(): raise SystemExit("Expediente ya existente: "+str(out))
out.mkdir(parents=True)
headers={}
for p in sorted((sdk/"include").rglob("*.h")):
    names=sorted(set(re.findall(r"\b((?:vmar_lss_|lss_)[A-Za-z0-9_]+)\s*\(",p.read_text(errors="replace"))))
    headers[str(p.relative_to(sdk))]={"sha256":digest(p),"declarations":names}
(out/"api_headers.json").write_text(json.dumps(headers,indent=2)+"\n")
for name in ("fuentes.json","sdk_integridad.json","C_PASS.txt","R_PASS.txt","plataforma.txt","validacion.log"):
    shutil.copy2(run/name,out/name)
shutil.copy2(root/"docs/proveedores.lock",out/"proveedores.lock")
shutil.copy2(root/"docs/ALCANCE_H12.md",out/"ALCANCE_H12.md")
tag="vMAR.LSS.SDK_0.1.0-h12_"+platform.system().lower()+"_"+platform.machine()
with tarfile.open(out/(tag+".tar.gz"),"w:gz",dereference=False) as tar:
    tar.add(sdk,arcname="sdk")
receipt={"milestone":"LSS-H12","sdk_version":"0.1.0","state":"technical-validation-complete",
         "formal_approval":"pending-researcher","publication":"owner-managed",
         "platform":platform.platform(),"architecture":platform.machine(),"run":run.name,
         "gates":["sdk-install","external-consumer","R-C-bridge","source-and-sdk-integrity"],
         "scope":"local SDK; LSS source commits recorded when available"}
(out/"ACEPTACION.json").write_text(json.dumps(receipt,indent=2,ensure_ascii=False)+"\n")
files=sorted(p for p in out.iterdir() if p.is_file())
(out/"SHA256SUMS").write_text("".join(digest(p)+"  "+p.name+"\n" for p in files))
for p in files:
    expected=next(line.split("  ",1)[0] for line in (out/"SHA256SUMS").read_text().splitlines() if line.endswith("  "+p.name))
    if digest(p)!=expected: raise SystemExit("Error SHA-256 "+p.name)
print("Expediente generado:",out)
