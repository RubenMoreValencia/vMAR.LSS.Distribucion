"""Stage source trees without Git metadata or local build products."""
from pathlib import Path
import shutil
import sys

base, stage = map(Path, sys.argv[1:3])
repos = ("vMAR.LSS.PLN", "vMAR.LSS.UDTMT", "vMAR.LSS.ADTR.Textual",
         "vMAR.LSS.Expansion", "vMAR.LSS.Multilingue", "vMAR.LSS.EN",
         "vMAR.LSS.ObservatorioSemantico", "vMAR.LSS.Validacion")
ignore = shutil.ignore_patterns(".git", "build", "build-*", ".build-*",
                                ".providers", "__pycache__", "*.pyc", "*.so",
                                "*.dylib", "*.o", "CMakeCache.txt", "CMakeFiles")
for repo in repos:
    source = base / repo
    if not (source / "CMakeLists.txt").is_file():
        raise SystemExit(f"Falta {source}")
    shutil.copytree(source, stage / repo, ignore=ignore)
