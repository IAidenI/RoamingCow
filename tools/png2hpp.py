import re
import json
from pathlib import Path
from PIL import Image


def cpp_name(*parts):
    # "cow", "idle" -> COW_IDLE  |  "head-north" -> HEAD_NORTH
    return re.sub(r"\W", "_", "_".join(parts)).upper()


class Png2hpp:
    def __init__(self, asset_dir, output_file, transparent=0xFF000000, sprite_header="sprite.hpp"):
        png_dir = Path(asset_dir, "png")
        self.files = sorted(png_dir.glob("*.png"))
        if not self.files:
            raise SystemExit(f"Aucun .png trouvé dans {png_dir}/")

        self.output_file = Path(output_file)
        self.transparent = transparent
        self.sprite_header = sprite_header

        self.metadata = {}
        for path in Path(asset_dir, "json").glob("*.json"):
            with open(path, "r", encoding="utf-8") as f:
                self.metadata[path.stem] = json.load(f)

    # --- pixels d'une zone de l'image -> liste de COLORREF ---
    def pixels(self, img, x0, y0, w, h):
        values = []
        for y in range(y0, y0 + h):
            for x in range(x0, x0 + w):
                r, g, b, a = img.getpixel((x, y))
                # COLORREF = 0x00BBGGRR
                values.append(self.transparent if a < 128 else (b << 16) | (g << 8) | r)
        return values

    # --- une constante Sprite<W, H> ---
    def sprite(self, name, values, w, h):
        rows = ",\n    ".join(
            ", ".join(f"0x{v:08X}" for v in values[y * w:(y + 1) * w]) for y in range(h)
        )
        return f"constexpr Sprite<{w}, {h}> {name} = {{{{\n    {rows}\n}}}};\n"

    # --- PNG sans JSON : l'image entière = un sprite ---
    def convert_single(self, path):
        img = Image.open(path).convert("RGBA")
        w, h = img.size
        return self.sprite(cpp_name(path.stem), self.pixels(img, 0, 0, w, h), w, h)

    # --- PNG + JSON : une constante par frame + un tableau par animation ---
    def convert_sheet(self, path, data):
        img = Image.open(path).convert("RGBA")
        fw, fh = data["frame_w"], data["frame_h"]
        sp = data.get("spacing", 0)
        out = []

        for anim, info in data["anims"].items():
            base = cpp_name(path.stem, anim)
            row, count = info["row"], info["frames"]

            x_end = count * fw + (count - 1) * sp
            y_end = row * (fh + sp) + fh
            if x_end > img.width or y_end > img.height:
                raise SystemExit(f"{path.name} : l'animation '{anim}' dépasse de l'image "
                                f"({img.width}x{img.height})")

            frames = []
            for i in range(count):
                name = f"{base}_{i}"
                x0 = i * (fw + sp)
                y0 = row * (fh + sp)
                out.append(self.sprite(name, self.pixels(img, x0, y0, fw, fh), fw, fh))
                frames.append(name)

            out.append(f"constexpr std::array<Sprite<{fw}, {fh}>, {count}> {base} = "f"{{ {', '.join(frames)} }};\n")
            out.append(f"constexpr int  {base}_FPS  = {info['fps']};\n")
        return "".join(out)

    def run(self):
        parts = [
            "// Fichier généré par png2hpp.py, ne pas modifier à la main\n",
            "#pragma once\n",
            "#include <array>\n",
            f'#include "{self.sprite_header}"\n\n',
        ]
        for path in self.files:
            if path.stem in self.metadata:
                parts.append(self.convert_sheet(path, self.metadata[path.stem]))
            else:
                parts.append(self.convert_single(path))

        self.output_file.parent.mkdir(parents=True, exist_ok=True)
        self.output_file.write_text("".join(parts), encoding="utf-8")
        print(f"{len(self.files)} fichier(s) -> {self.output_file}")


if __name__ == "__main__":
    Png2hpp("assets", "headers/sprites.hpp").run()
