import pathlib,subprocess,sys,tempfile
resources,exe,out,corpus,rscript=sys.argv[1:]
out=pathlib.Path(out);corpus=pathlib.Path(corpus)
out.mkdir(parents=True,exist_ok=True)
# Each run has a fresh directory to preserve prior evidence.
run=pathlib.Path(tempfile.mkdtemp(prefix="run_",dir=out))
with (run/"indice.tsv").open("w",encoding="utf-8") as f:
    subprocess.run([exe,resources,str(corpus/"data/documentos.tsv"),
                    str(corpus/"data/casos.tsv"),str(run)],stdout=f,check=True)
import csv
with (run/"indice.tsv").open(encoding="utf-8") as f:
    rows=list(csv.DictReader(f,delimiter="\t"))
if len(rows)!=22 or any(r["estado"]=="ERROR" for r in rows):
    raise SystemExit("Casos incompletos o con error. Evidencia en "+str(run))
subprocess.run([rscript,str(corpus/"scripts/evaluar.R"),str(corpus/"data"),
                str(run),str(run/"indice.tsv")],check=True)
subprocess.run([sys.executable,str(corpus/"scripts/verificar_exportaciones.py"),
                str(corpus/"data"),str(run)],check=True)
print("Evidencia H27",run)
