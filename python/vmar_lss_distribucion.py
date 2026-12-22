"""Python entry point for the H12 distribution workflow."""
from pathlib import Path
import argparse
import subprocess
ROOT = Path(__file__).resolve().parent.parent

def validate(lss_root=None):
    import os
    env = os.environ.copy()
    if lss_root:
        env["LSS_ROOT"] = str(Path(lss_root).resolve())
    subprocess.run(["bash", str(ROOT / "scripts/validar_h12.sh")], env=env, check=True)

def seal(lss_root=None):
    import os
    env = os.environ.copy()
    if lss_root:
        env["LSS_ROOT"] = str(Path(lss_root).resolve())
    subprocess.run(["bash", str(ROOT / "scripts/sellar_h12.sh")], env=env, check=True)

if __name__ == "__main__":
    p = argparse.ArgumentParser()
    p.add_argument("action", choices=["validate", "seal"])
    p.add_argument("--lss-root")
    a = p.parse_args()
    (validate if a.action == "validate" else seal)(a.lss_root)

def build_sdk_consumer(sdk):
    """Build external C executables against an already installed H12 SDK."""
    sdk = Path(sdk).resolve()
    build = ROOT / ".build-python"
    subprocess.run(["cmake", "-S", str(Path(__file__).parent / "sdk"),
                    "-B", str(build), f"-DCMAKE_PREFIX_PATH={sdk}"], check=True)
    subprocess.run(["cmake", "--build", str(build), "--parallel"], check=True)

def query(text, question, *, sdk, language="es"):
    """Query an SDK built with build_sdk_consumer."""
    import json
    if language not in ("es", "en"):
        raise ValueError("language must be es or en")
    exe = ROOT / ".build-python" / ("lss_sdk_" + language)
    args = [str(exe)]
    if language == "es":
        args.append(str(Path(sdk).resolve() / "share/vmar_lss/resources/es"))
    args.extend([text, question])
    return json.loads(subprocess.check_output(args, text=True, encoding="utf-8"))
