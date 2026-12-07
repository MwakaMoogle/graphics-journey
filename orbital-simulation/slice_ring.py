import math
from PIL import Image

width, height = 1024, 32
img = Image.new("RGBA", (width, height), (0, 0, 0, 0))
pixels = img.load()

# (center_u, half_width, peak_alpha, (r, g, b))
rings = [
    (0.18, 0.045, 70,  (160, 175, 200)), # Galle (broad, faint inner ring)
    (0.45, 0.008, 170, (190, 205, 225)), # Le Verrier (narrow, bright)
    (0.56, 0.060, 65,  (155, 170, 195)), # Lassell (faint sheet)
    (0.66, 0.007, 130, (185, 200, 220)), # Arago (narrow)
    (0.86, 0.012, 220, (210, 225, 245)), # Adams (outermost, brightest)
]

for x in range(width):
    u = x / (width - 1)
    r_acc, g_acc, b_acc, a_acc = 0.0, 0.0, 0.0, 0.0
    for center, spread, alpha, (r, g, b) in rings:
        w = math.exp(-0.5 * ((u - center) / spread) ** 2)
        a_acc += alpha * w
        r_acc = max(r_acc, r * w)
        g_acc = max(g_acc, g * w)
        b_acc = max(b_acc, b * w)

    a_val = min(255, int(a_acc))
    if a_val > 0:
        color = (min(255, int(r_acc)), min(255, int(g_acc)), min(255, int(b_acc)), a_val)
        for y in range(height):
            pixels[x, y] = color

img.save("assets/textures/neptune_ring_1d.png")
