
import shutil
import subprocess
from pathlib import Path

PROJECT = Path(__file__).resolve().parents[2]
ORT = PROJECT / "third_party" / "onnxruntime"

checks = {
    "GCC": ["g++", "--version"],
    "CMake": ["cmake", "--version"],
    "OpenCV C++": ["pkg-config", "--modversion", "opencv4"],
}

failed = []

print("EDGE PILOT ENVIRONMENT CHECK\n")

for name, command in checks.items():
    result = subprocess.run(command, capture_output=True, text=True)
    ok = result.returncode == 0
    print(f"{name}: {result.stdout.splitlines()[0] if ok else 'MISSING'}")
    if not ok:
        failed.append(name)

ort_header = ORT / "include/onnxruntime_cxx_api.h"
ort_library = ORT / "lib/libonnxruntime.so"

for name, path in [
    ("ONNX Runtime C++ header", ort_header),
    ("ONNX Runtime C++ library", ort_library),
]:
    ok = path.exists()
    print(f"{name}: {'FOUND' if ok else 'MISSING'}")
    if not ok:
        failed.append(name)

print("\nRESULT:", "ALL CHECKS PASSED" if not failed else "CHECKS FAILED")
if failed:
    print("Missing:", ", ".join(failed))
    raise SystemExit(1)
