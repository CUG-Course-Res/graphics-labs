"""Inspect actual GLUT back buffers, preserving the formal result as PNG."""
from pathlib import Path
from PIL import Image, ImageChops

build = Path("build")
log = []
for name in ("views", "tall", "cube0", "cube1", "view0", "view2", "model0", "model2"):
    image = Image.open(build / (name + ".ppm")).convert("RGB")
    bounds = ImageChops.difference(image, Image.new("RGB", image.size, "white")).getbbox()
    if not bounds or (name in ("views","tall") and
        (min(bounds[:2]) <= 0 or any(a >= b for a,b in zip(bounds[2:],image.size)))):
        raise ValueError((name, bounds))
    log.append(f"{name}: {image.size}, nonwhite bounds {bounds}")
    if name == "views":
        image.save("docs/report/assets/views.png")
for a,b in (("cube0","cube1"),("view0","view2"),("model0","model2")):
    first, second = (Image.open(build/(n+".ppm")) for n in (a,b))
    if first.size != second.size:
        raise ValueError(f"{a}, {b}: viewport changed")
    diff = ImageChops.difference(first,second)
    if not diff.getbbox():
        raise ValueError(f"{a}, {b}: identical frames")
    log.append(f"{a} != {b}: changed pixels detected")
Path("results/windows.txt").write_text("\n".join(log)+"\n", encoding="utf-8")
print("\n".join(log))
