from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import zipfile

root = Path(__file__).resolve().parents[1]
stem = "191242-20241003223-孙泽龙"
dest = root / "submission"
archive = dest / (stem + ".zip")
patterns = ["README.md", ".gitignore", "Makefile", "src/*.cpp", "src/*.hpp",
            "docs/*.md", "docs/*.py", "docs/assignment/*.docx", "docs/report/report.tex",
            "docs/report/report.pdf", "docs/report/assets/*.png", "results/*.txt"]
files = sorted({p.relative_to(root) for pattern in patterns for p in root.glob(pattern)})
if sys.argv[1:] == ["--verify"]:
    with tempfile.TemporaryDirectory() as tmp, zipfile.ZipFile(archive) as z:
        assert z.testzip() is None and sorted(z.namelist()) == sorted(map(str, files))
        for name in files:
            assert z.read(str(name)) == (root/name).read_bytes()
        z.extractall(tmp)
        Path(tmp, "docs/report/report.pdf").unlink()
        subprocess.run(["make", "all", "check", "report"], cwd=tmp, check=True)
        assert (dest/(stem+".pdf")).read_bytes() == (root/"docs/report/report.pdf").read_bytes()
        print(f"PASS: {len(files)} entries; clean extracted build, numeric tests and report")
else:
    dest.mkdir(exist_ok=True)
    shutil.copyfile(root/"docs/report/report.pdf", dest/(stem+".pdf"))
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as z:
        for name in files:
            z.write(root/name, str(name))
