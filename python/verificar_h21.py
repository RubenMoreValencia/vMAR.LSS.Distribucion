"""Check the installed SDK through its external C bridge using Python ctypes."""
import ctypes
import pathlib
import sys

run = pathlib.Path(sys.argv[1]).resolve()
ext = ".dylib" if sys.platform == "darwin" else ".so"
lib = ctypes.CDLL(str(run / "consumer-h21" / ("liblss_h21_r_bridge" + ext)))
probe = lib.lss_h21_probe
probe.argtypes = [ctypes.POINTER(ctypes.c_char_p)] + [ctypes.POINTER(ctypes.c_int)] * 3
probe.restype = None
path = ctypes.c_char_p(str(run / "sdk/share/vmar_lss/resources/es").encode())
status, es, en = (ctypes.c_int() for _ in range(3))
probe(ctypes.byref(path), ctypes.byref(status), ctypes.byref(es), ctypes.byref(en))
if status.value or min(es.value, en.value) <= 0:
    raise SystemExit("H21 Python SDK FAIL")
(run / "H21_PYTHON_PASS.txt").write_text("H21_PYTHON_SDK_PASS\n", encoding="utf-8")
print("H21 Python SDK PASS")
