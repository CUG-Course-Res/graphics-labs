"""Compare RGB bytes in pairs of lossless default-camera framebuffer captures."""
from pathlib import Path
import subprocess


def image(name, t, enabled):
    path = Path("build") / (name + ".ppm")
    args = ["./build/harbor", "--time", str(t), "--no-shaft", "--capture", str(path)]
    subprocess.run(args + ([] if enabled else ["--no-light"]), check=True)
    hdr, size, limit, pixels = path.read_bytes().split(b"\n", 3)
    assert (hdr, size, limit) == (b"P6", b"1000 620", b"255")
    return pixels


for t, sites in [(3.2, [("tip", 500, 323)]),
                 (4.8, [("cabin", 627, 317), ("hull", 624, 335)])]:
    on = image("on", t, True)
    off = image("off", t, False)
    for name, x, y in sites:
        k = 3 * (1000 * y + x)
        a, b = tuple(on[k:k+3]), tuple(off[k:k+3])
        print(f"t={t} {name} ({x},{y}) off={b} on={a}", flush=True)
        assert sum(a) - sum(b) > 45
