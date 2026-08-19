"""Convert GPX track points to the firmware's headerless latitude,longitude CSV."""

from __future__ import annotations

import argparse
import csv
from pathlib import Path

import gpxpy


def convert(input_path: Path, output_path: Path) -> int:
    with input_path.open("r", encoding="utf-8") as source:
        document = gpxpy.parse(source)

    points = [
        (point.latitude, point.longitude)
        for track in document.tracks
        for segment in track.segments
        for point in segment.points
    ]

    with output_path.open("w", newline="", encoding="utf-8") as target:
        csv.writer(target).writerows(points)

    return len(points)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="Input GPX track")
    parser.add_argument("output", type=Path, help="Output headerless lat,lon CSV")
    args = parser.parse_args()
    count = convert(args.input, args.output)
    print(f"Wrote {count} waypoints to {args.output}")


if __name__ == "__main__":
    main()
