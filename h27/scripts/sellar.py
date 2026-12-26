"""Seal a successful H27 validation into the separate staged distribution."""
import hashlib,json,pathlib,shutil,sys,tempfile
P=pathlib.Path
if len(sys.argv)!=3:sys.exit("uso: sellar.py raiz_distribucion carpeta_validacion")
root=P(sys.argv[1]).resolve();run=P(sys.argv[2]).resolve()
result=json.loads((run/"resultado_H27.json").read_text())
if result.get("estado")!="PASS":sys.exit("Solo se sellan resultados PASS")
global_manifest=root/"MANIFIESTO_H27.sha256"
dist=root/"vMAR.LSS.Distribucion"
if not global_manifest.is_file() or not (dist/"h27").is_dir():sys.exit("Distribucion no reconocida")
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
before=sha(global_manifest)
for line in global_manifest.read_text().splitlines():
 digest,name=line.split(maxsplit=1);p=(root/name).resolve()
 if not p.is_relative_to(root) or not p.is_file() or sha(p)!=digest:
  sys.exit("Integridad modificada: "+name)
folder=P(tempfile.mkdtemp(prefix="H27_validacion_",dir=dist/"docs"))
def scrub(s):
 return s.replace(str(root),"<DISTRIBUCION>").replace(str(run),"<VALIDACION>").replace(str(P.home()),"~")
for f in run.glob("*.log"):
 (folder/f.name).write_text(scrub(f.read_text(errors="replace")),encoding="utf-8")
for f in run.glob("consumer_*.json"):shutil.copy2(f,folder/f.name)
for p in (run/"build_Release/evidencia").glob("run_*"):
 dest=folder/"corpus";dest.mkdir(exist_ok=True)
 for name in ("indice.tsv","resumen_casos.csv","firmas.csv"):
  if (p/name).exists():shutil.copy2(p/name,dest/name)
result["manifiesto_previo_sha256"]=before
result["pasos"]=[{k:scrub(v) if isinstance(v,str) else v for k,v in x.items()} for x in result["pasos"]]
(folder/"resultado_H27.json").write_text(json.dumps(result,indent=2,ensure_ascii=False)+"\n")
release=dist/"RELEASE_ID.json";meta=json.loads(release.read_text())
meta["state"]="validated-local";meta["formal_acceptance"]="pending-owner"
meta["validation_evidence"]=str(folder.relative_to(dist))
release.write_text(json.dumps(meta,indent=2,ensure_ascii=False)+"\n")
def manifest(d,target):
 files=sorted(p for p in d.rglob("*") if p.is_file() and p!=target)
 target.write_text("".join(sha(p)+"  ./"+str(p.relative_to(d))+"\n" for p in files),encoding="utf-8")
manifest(dist,dist/"SHA256SUMS")
manifest(root,global_manifest)
print("Evidencia sellada en",folder)
