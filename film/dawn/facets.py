"""Translate the triangular paper folds in the deck's SVG to a C++ initializer."""
from pathlib import Path
from xml.etree import ElementTree

source = Path(__file__).resolve().parents[2] / "src/dawn/mark.svg"
root = ElementTree.parse(source).getroot()
print("constexpr Facet facets[] = {")
if not 1 <= len(root) <= 255:
    raise ValueError('Use between 1 and 255 triangular folds')
for face in root:
    if not face.tag.endswith("polygon"):
        raise ValueError("Use solid triangular polygons for the bird")
    points = [int(n) for n in face.attrib["points"].replace(",", " ").split()]
    color = bytes.fromhex(face.attrib["fill"].removeprefix("#"))
    if len(points) != 6 or len(color) != 3:
        raise ValueError("Expected three x,y pairs and an RGB color")
    print("  {" + ", ".join(map(str, [*points, *color])) + "},")
print("};")
