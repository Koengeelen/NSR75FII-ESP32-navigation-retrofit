"""Download and convert route tiles for a 128x64 monochrome display experiment."""

from __future__ import annotations

import argparse
import csv
import math
import os
from io import BytesIO
from pathlib import Path

import requests
from PIL import Image, ImageDraw

ZOOM = 15
DISPLAY_SIZE = (128, 64)


def deg2num(latitude: float, longitude: float, zoom: int) -> tuple[int, int]:
    latitude_rad = math.radians(latitude)
    scale = 2.0**zoom
    x = int((longitude + 180.0) / 360.0 * scale)
    y = int(
        (1.0 - math.log(math.tan(latitude_rad) + 1 / math.cos(latitude_rad)) / math.pi)
        / 2.0
        * scale
    )
    return x, y


def deg2pixel(latitude: float, longitude: float, zoom: int) -> tuple[float, float]:
    latitude_rad = math.radians(latitude)
    scale = 2.0**zoom
    x = (longitude + 180.0) / 360.0 * scale * 256
    y = (
        1.0
        - math.log(math.tan(latitude_rad) + 1 / math.cos(latitude_rad)) / math.pi
    ) / 2.0 * scale * 256
    return x, y


def download_tile(x: int, y: int, z: int, api_key: str) -> Image.Image:
    url = f"https://api.maptiler.com/maps/basic/256/{z}/{x}/{y}.png"
    response = requests.get(
        url,
        params={"key": api_key},
        headers={"User-Agent": "NSR75FII-tile-tool/1.0"},
        timeout=30,
    )
    response.raise_for_status()
    return Image.open(BytesIO(response.content)).convert("RGB")


def process(csv_path: Path, output_dir: Path, api_key: str) -> int:
    output_dir.mkdir(parents=True, exist_ok=True)
    processed: set[tuple[int, int]] = set()

    with csv_path.open(newline="", encoding="utf-8") as source:
        for row in csv.reader(source):
            if len(row) != 2:
                raise ValueError("Expected headerless latitude,longitude rows")
            latitude, longitude = map(float, row)
            x, y = deg2num(latitude, longitude, ZOOM)
            if (x, y) in processed:
                continue

            image = download_tile(x, y, ZOOM, api_key)
            px, py = deg2pixel(latitude, longitude, ZOOM)
            ImageDraw.Draw(image).ellipse(
                (int(px % 256) - 2, int(py % 256) - 2, int(px % 256) + 2, int(py % 256) + 2),
                fill="red",
            )
            image = image.resize(DISPLAY_SIZE, Image.Resampling.LANCZOS)
            image = image.convert("L").point(lambda value: 0 if value < 200 else 255, "1")
            image.save(output_dir / f"tile_{ZOOM}_{x}_{y}_bw.bmp")
            processed.add((x, y))

    return len(processed)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Headerless latitude,longitude CSV")
    parser.add_argument("output_dir", type=Path, help="Directory for generated BMP files")
    args = parser.parse_args()

    api_key = os.environ.get("MAPTILER_API_KEY")
    if not api_key:
        raise SystemExit("Set MAPTILER_API_KEY in the environment")

    count = process(args.input, args.output_dir, api_key)
    print(f"Generated {count} unique tiles in {args.output_dir}")


if __name__ == "__main__":
    main()
