"""Build an allowlisted archive; verify a fresh copy without opening a window."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zipfile

root = Path(__file__).resolve().parents[1]
stem = "191242-20241003223-孙泽龙"
out = root/"submission"
pdf = Path("docs/report/report.pdf")
archive = out/(stem+".zip")
manifest = [
    pdf, *map(Path, ["README.md",".gitignore","Makefile","docs/acceptance.md",
    "docs/frames.py","docs/package.py","docs/report/report.tex",
    "docs/assignment/实验3 三维变换与观察.docx","docs/assignment/CG03_1.cpp",
    "docs/assignment/CG03_2.cpp","docs/report/assets/t7-7.png",
    "docs/report/assets/views.png","docs/report/assets/cug-emblem.png",
    "src/tetra.cpp","src/cube.cpp","src/check.cpp","src/example.hpp",
    "src/window.hpp","src/geometry.hpp","results/coordinates.txt","results/windows.txt"])
]
if sys.argv[1:] == ["--verify"]:
    with tempfile.TemporaryDirectory(dir=root/"build") as tmp, zipfile.ZipFile(archive) as z:
        if sorted(z.namelist()) != sorted(map(str,manifest)) or z.testzip():
            raise ValueError("invalid archive manifest or CRC")
        for path in manifest:
            if z.read(str(path)) != (root/path).read_bytes():
                raise ValueError(f"archived file differs: {path}")
        if z.read(str(pdf)) != (out/(stem+".pdf")).read_bytes():
            raise ValueError("submission PDF differs")
        z.extractall(tmp)
        (Path(tmp)/pdf).unlink()
        subprocess.run(["make","all","check","report"],cwd=tmp,check=True)
        coords = subprocess.check_output(["build/tetra","--trace"],cwd=tmp)
        if coords != (Path(tmp)/"results/coordinates.txt").read_bytes():
            raise ValueError("trace differs")
        print("PASS: manifest, CRC, bytes, rebuild, numeric tests, trace, PDF")
else:
    out.mkdir(exist_ok=True)
    shutil.copyfile(root/pdf,out/(stem+".pdf"))
    with zipfile.ZipFile(archive,"w",zipfile.ZIP_DEFLATED) as z:
        for path in manifest:
            z.write(root/path,str(path))
