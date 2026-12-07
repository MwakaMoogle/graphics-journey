from PIL import Image

img = Image.open("assets/textures/neptune_rings_texture_8k.png").convert("RGBA")
w, h = img.size

# Crop from ~65% out to the right edge so the rings fill the mesh
strip = img.crop((int(w * 0.65), h // 2, w, h // 2 + 1))

# Boost alpha so the faint bands are visible in OpenGL
r, g, b, a = strip.split()
a = a.point([min(255, int(p * 6.0)) for p in range(256)])
strip = Image.merge("RGBA", (r, g, b, a))

strip = strip.resize((1024, 32), Image.Resampling.LANCZOS)
strip.save("assets/textures/neptune_ring_1d.png")
