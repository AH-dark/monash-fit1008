#!/usr/bin/env python3
"""Draw HD2/worked-example-1.svg and HD2/worked-example-2.svg.

The figures show the Binary Search Heap being built by inserting the pairs
[(1, "a"), (5, "b"), (3, "c"), (2, "d"), (4, "e")] with the priorities
[4, 9, 6, 8, 11], one tree rotation per panel. They are split in two so that
each one fits on a page of the report.

Run from the workspace root:

    uv run python HD2/worked_example.py
"""

from pathlib import Path

R = 18  # node radius
DX = 42  # horizontal gap between in-order neighbours
DY = 46  # vertical gap between levels
PAD = 16  # padding inside a panel
CAPTION = 22  # room under a panel for its caption
ARROW = 46  # horizontal room for the arrow between two panels
LABEL_W = 132  # room on the left for the row label
ROW_GAP = 14
MARGIN = 18

INSERTED = ("#dcfce7", "#15803d", "2.4")
PLAIN = ("#f1f5f9", "#64748b", "1.6")
EDGE = "#94a3b8"
INK = "#0f172a"
MUTED = "#475569"
FONT = "Helvetica Neue, Helvetica, Arial, sans-serif"


def node(key, priority, left=None, right=None):
    return {"key": key, "priority": priority, "left": left, "right": right}


def layout(root):
    """In-order position of every node: column index and depth."""
    places = {}
    order = []

    def walk(current, depth):
        if current is None:
            return
        walk(current["left"], depth + 1)
        places[id(current)] = (len(order), depth)
        order.append(current)
        walk(current["right"], depth + 1)

    walk(root, 0)
    return places, order


def esc(text):
    return text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def panel_size(root):
    places, order = layout(root)
    depth = max(d for _, d in places.values())
    width = 2 * (PAD + R) + (len(order) - 1) * DX
    height = 2 * (PAD + R) + depth * DY
    return width, height


def draw_panel(root, x0, y0, highlight, caption, body_height):
    places, order = layout(root)
    width, height = panel_size(root)
    # Bottom-align the trees in a row so their captions line up.
    y0 = y0 + body_height - height
    out = []

    def centre(current):
        column, depth = places[id(current)]
        return (x0 + PAD + R + column * DX, y0 + PAD + R + depth * DY)

    for current in order:
        x1, y1 = centre(current)
        for child in (current["left"], current["right"]):
            if child is not None:
                x2, y2 = centre(child)
                out.append(
                    f'<line x1="{x1}" y1="{y1}" x2="{x2}" y2="{y2}" '
                    f'stroke="{EDGE}" stroke-width="1.6" />'
                )

    for current in order:
        x1, y1 = centre(current)
        fill, stroke, stroke_width = INSERTED if current["key"] == highlight else PLAIN
        out.append(
            f'<circle cx="{x1}" cy="{y1}" r="{R}" fill="{fill}" '
            f'stroke="{stroke}" stroke-width="{stroke_width}" />'
        )
        out.append(
            f'<text x="{x1}" y="{y1 - 1}" text-anchor="middle" font-size="14" '
            f'font-weight="600" fill="{INK}">{current["key"]}</text>'
        )
        out.append(
            f'<text x="{x1}" y="{y1 + 11}" text-anchor="middle" font-size="9.5" '
            f'fill="{MUTED}">p{current["priority"]}</text>'
        )

    out.append(
        f'<text x="{x0 + width / 2}" y="{y0 + height + 13}" text-anchor="middle" '
        f'font-size="11.5" fill="{MUTED}">{esc(caption)}</text>'
    )
    return "\n".join(out), width


def draw_arrow(x0, y_centre):
    x1 = x0 + 12
    x2 = x0 + ARROW - 12
    return (
        f'<line x1="{x1}" y1="{y_centre}" x2="{x2}" y2="{y_centre}" stroke="{MUTED}" '
        f'stroke-width="1.6" marker-end="url(#head)" />'
    )


def build(rows):
    body = []
    y = MARGIN
    total_width = 0

    for label, panels in rows:
        body_height = max(panel_size(tree)[1] for tree, _, _ in panels)
        row_height = body_height + CAPTION

        if label:
            body.append(
                f'<text x="{MARGIN}" y="{y + body_height / 2 + 4}" font-size="12.5" '
                f'font-weight="600" fill="{INK}">{esc(label)}</text>'
            )

        x = MARGIN + LABEL_W
        for index, (tree, highlight, caption) in enumerate(panels):
            if index > 0:
                body.append(draw_arrow(x, y + body_height / 2))
                x += ARROW
            drawing, width = draw_panel(tree, x, y, highlight, caption, body_height)
            body.append(drawing)
            x += width

        total_width = max(total_width, x)
        y += row_height + ROW_GAP

    width = total_width + MARGIN
    height = y - ROW_GAP + MARGIN
    head = (
        '<defs><marker id="head" viewBox="0 0 10 10" refX="9" refY="5" '
        'markerWidth="6" markerHeight="6" orient="auto-start-reverse">'
        f'<path d="M 0 0 L 10 5 L 0 10 z" fill="{MUTED}" /></marker></defs>'
    )
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
        f'viewBox="0 0 {width} {height}" font-family="{FONT}">\n'
        f'<rect width="{width}" height="{height}" fill="#ffffff" />\n'
        f"{head}\n" + "\n".join(body) + "\n</svg>\n"
    )


def main():
    # Every state of the tree, in the order the program produces them.
    s1 = node(1, 4)

    s2a = node(1, 4, None, node(5, 9))
    s2b = node(5, 9, node(1, 4))

    s3a = node(5, 9, node(1, 4, None, node(3, 6)))
    s3b = node(5, 9, node(3, 6, node(1, 4)))

    s4a = node(5, 9, node(3, 6, node(1, 4, None, node(2, 8))))
    s4b = node(5, 9, node(3, 6, node(2, 8, node(1, 4))))
    s4c = node(5, 9, node(2, 8, node(1, 4), node(3, 6)))

    s5a = node(5, 9, node(2, 8, node(1, 4), node(3, 6, None, node(4, 11))))
    s5b = node(5, 9, node(2, 8, node(1, 4), node(4, 11, node(3, 6))))
    s5c = node(5, 9, node(4, 11, node(2, 8, node(1, 4), node(3, 6))))
    s5d = node(4, 11, node(2, 8, node(1, 4), node(3, 6)), node(5, 9))

    first = [
        ('insert (1, "a"), p = 4', [(s1, 1, "the tree was empty: new root")]),
        (
            'insert (5, "b"), p = 9',
            [(s2a, 5, "placed as a leaf"), (s2b, 5, "rotate left at 1")],
        ),
        (
            'insert (3, "c"), p = 6',
            [(s3a, 3, "placed as a leaf"), (s3b, 3, "rotate left at 1")],
        ),
        (
            'insert (2, "d"), p = 8',
            [
                (s4a, 2, "placed as a leaf"),
                (s4b, 2, "rotate left at 1"),
                (s4c, 2, "rotate right at 3"),
            ],
        ),
    ]

    second = [
        (
            'insert (4, "e"), p = 11',
            [(s5a, 4, "placed as a leaf"), (s5b, 4, "rotate left at 3")],
        ),
        (
            "(continued)",
            [(s5c, 4, "rotate left at 2"), (s5d, 4, "rotate right at 5: final tree")],
        ),
    ]

    for name, rows in [("worked-example-1.svg", first), ("worked-example-2.svg", second)]:
        target = Path(__file__).with_name(name)
        target.write_text(build(rows))
        print(f"wrote {target}")


if __name__ == "__main__":
    main()
