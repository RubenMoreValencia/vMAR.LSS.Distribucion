import csv,json,pathlib,sys
datos,salida=map(pathlib.Path,sys.argv[1:3])
with (datos/"documentos.tsv").open(encoding="utf-8") as f:
    docs={r["id"]:r["texto"].encode() for r in csv.DictReader(f,delimiter="\t")}
with (salida/"indice.tsv").open(encoding="utf-8") as f:
    casos=list(csv.DictReader(f,delimiter="\t"))
n=0
for c in casos:
    if c["estado"]=="ERROR": continue
    stem=salida/c["caso"]
    with stem.with_suffix(".csv").open(encoding="utf-8",newline="") as f:
        rows=list(csv.DictReader(f))
    obj=json.loads(stem.with_suffix(".json").read_text(encoding="utf-8"))
    assert len(rows)==len(obj["evidencias"])==int(c["evidencias"]),c["caso"]
    for r in rows:
        b=docs[r["documento"]]; a=int(r["inicio"]); z=int(r["fin"])
        assert 0<=a<z<=len(b) and b[a:z].decode()==r["evidencia"],c["caso"]
    assert "<html" in stem.with_suffix(".html").read_text(encoding="utf-8").lower()
    n+=1
print("Exportaciones y posiciones verificadas",n,"/",len(casos))
