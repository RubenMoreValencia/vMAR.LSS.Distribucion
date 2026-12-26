import hashlib,json,pathlib,subprocess,sys,tempfile
P=pathlib.Path
if len(sys.argv)!=2:sys.exit("Indique una carpeta externa para resultados")
here=P(__file__).resolve().parents[1]
root=here.parents[1]
base=P(sys.argv[1]).expanduser().resolve()
if base==root or root in base.parents:sys.exit("Use una ruta externa a la distribucion")
base.mkdir(parents=True,exist_ok=True)
run=P(tempfile.mkdtemp(prefix="H27_validacion_",dir=base))
log=[]
def execute(cmd,name):
 path=run/(name+".log")
 print("Ejecutando",name,"·",path,flush=True)
 with path.open("w",encoding="utf-8") as f:
  f.write(" ".join(map(str,cmd))+"\n");f.flush()
  p=subprocess.run(list(map(str,cmd)),stdout=f,stderr=subprocess.STDOUT)
 log.append({"paso":name,"codigo":p.returncode,"log":str(path)})
 if p.returncode:raise RuntimeError("Fallo "+name+"; consulte "+str(path))
def integrity():
 count=0
 for line in (root/"MANIFIESTO_H27.sha256").read_text(encoding="utf-8").splitlines():
  digest,name=line.split(maxsplit=1);p=(root/name).resolve()
  if not p.is_relative_to(root) or not p.is_file() or hashlib.sha256(p.read_bytes()).hexdigest()!=digest:
   raise RuntimeError("Huella distinta "+name)
  count+=1
 return count
state="FAIL";count=0
try:
 count=integrity()
 for mode,flags in [("Release",""),("Debug","-fsanitize=address,undefined -fno-omit-frame-pointer")]:
  build=run/("build_"+mode)
  cmd=["cmake","-S",str(here),"-B",str(build),"-DLSS_ROOT="+str(root),
       "-DH26_DIR="+str(root/"vMAR.LSS.ObservatorioSemantico/h26"),
       "-DCMAKE_C_COMPILER=clang","-DCMAKE_BUILD_TYPE="+mode,
       "-DCMAKE_INSTALL_PREFIX="+str(run/"install")]
  if flags:cmd.append("-DCMAKE_C_FLAGS="+flags)
  execute(cmd,"config_"+mode)
  execute(["cmake","--build",build,"--parallel"],"build_"+mode)
  execute(["ctest","--test-dir",build,"--output-on-failure","--no-tests=error"],"ctest_"+mode)
  if mode=="Release":
   execute(["cmake","--install",build],"install")
   consumer=run/"install/bin/lss_h27_consumer"
   resources=run/"install/share/vmar-lss/es"
   for lang,source,q in [("es","La evidencia confirma la mejora.","Que evidencia confirma la mejora?"),
                         ("en","Evidence confirms improvement.","What evidence confirms improvement?")]:
    result=subprocess.check_output([str(consumer),str(resources),lang,source,q],text=True)
    obj=json.loads(result)
    if obj.get("schema")!="lss.h26.v1" or not obj.get("evidencias"):
     raise RuntimeError("Consumidor instalado sin evidencia "+lang)
    (run/("consumer_"+lang+".json")).write_text(result,encoding="utf-8")
 # Run the native standalone regression suites using their default contracts.
 libraries=["vMAR.LSS","vMAR.LSS.ES","vMAR.LSS.Lexico","vMAR.LSS.PLN",
            "vMAR.LSS.UDTMT","vMAR.LSS.ADTR.Textual","vMAR.LSS.Expansion",
            "vMAR.LSS.Multilingue","vMAR.LSS.EN","vMAR.LSS.ObservatorioSemantico"]
 for lib in libraries:
  build=run/("reg_"+lib)
  execute(["cmake","-S",root/lib,"-B",build,"-DCMAKE_C_COMPILER=clang",
           "-DCMAKE_BUILD_TYPE=Debug","-DBUILD_TESTING=ON"],"config_"+lib)
  execute(["cmake","--build",build,"--parallel"],"build_"+lib)
  execute(["ctest","--test-dir",build,"--output-on-failure","--no-tests=error"],"ctest_"+lib)
 state="PASS"
except (OSError,ValueError,RuntimeError,subprocess.CalledProcessError) as e:
 print(e,file=sys.stderr)
finally:
 (run/"resultado_H27.json").write_text(json.dumps({"estado":state,"archivos_verificados":count,"pasos":log},
                                                   indent=2,ensure_ascii=False)+"\n")
 print("H27",state,"Evidencia",run)
if state!="PASS":sys.exit(1)
subprocess.run([sys.executable,str(here/"scripts/sellar.py"),str(root),str(run)],check=True)
