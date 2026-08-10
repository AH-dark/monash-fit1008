// Typst styling injected into pandoc's default template via --include-in-header.
// Applies to every Markdown file exported by the "Markdown: export PDF" task.

// Block code: tinted panel with a left accent bar. Breakable, because an
// unbreakable block taller than the page gets silently clipped by typst.
#show raw.where(block: true): it => block(
  width: 100%,
  breakable: true,
  above: 1.1em,
  below: 1.1em,
  fill: rgb("#f6f8fa"),
  stroke: (left: 2.5pt + rgb("#b9c2cc")),
  radius: (right: 2pt),
  inset: (x: 0.85em, y: 0.7em),
  it,
)

// Inline code: subtle chip so identifiers stand out inside prose.
#show raw.where(block: false): it => box(
  fill: rgb("#eef1f4"),
  inset: (x: 0.3em),
  outset: (y: 0.3em),
  radius: 2pt,
  it,
)

// Tables: no justification and no hyphenation, otherwise short cells get
// stretched into unreadable word spacing and identifiers are split mid-token.
#show table: it => {
  set par(justify: false)
  set text(size: 0.92em, hyphenate: false)
  set align(left + top)
  it
}

#set table(inset: (x: 0.6em, y: 0.55em))

#show table.cell.where(y: 0): set text(weight: "bold")

// Headings: a little more air above than below, so sections read as groups.
#show heading: set block(above: 1.5em, below: 0.75em)
#show heading.where(level: 1): set text(size: 1.2em)
#show heading: set par(justify: false)
