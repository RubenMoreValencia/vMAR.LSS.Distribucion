"""Run the local H21 validation and installed SDK probe."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent


def validate(lss_root=None):
    env = os.environ.copy()
    if lss_root:
        env["LSS_ROOT"] = str(Path(lss_root).resolve())
    subprocess.run(["bash", str(ROOT / "scripts/validar_c_h21.sh")], env=env, check=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("action", choices=["validate", "probe"])
    parser.add_argument("--lss-root")
    parser.add_argument("--run")
    args = parser.parse_args()
    if args.action == "validate":
        validate(args.lss_root)
    elif args.run:
        subprocess.run([sys.executable, str(ROOT / "python/verificar_h21.py"), args.run], check=True)
    else:
        parser.error("probe requiere --run")
