# doc-diagrams Specification

## Purpose
Conventions for the diagram-design SVG diagrams under docs/diagrams/ and how markdown embeds them.
## Requirements
### Requirement: Diagram source and exports
Every diagram under `docs/diagrams/` SHALL consist of an HTML source and its exported SVG in both a light and a `-dark` variant.

#### Scenario: Diagram has all four files
- **WHEN** a diagram named `<name>` exists in `docs/diagrams/`
- **THEN** `<name>.html`, `<name>.svg`, `<name>-dark.html` and `<name>-dark.svg` all exist

### Requirement: Themed embedding
Markdown SHALL embed each diagram with a `<picture>` element whose dark `<source>` uses the `-dark.svg` and whose `<img>` carries a full-sentence `alt`.

#### Scenario: Embed in a doc
- **WHEN** a markdown file shows a diagram
- **THEN** it uses `<picture>` with a `prefers-color-scheme: dark` source and a non-empty `alt`

### Requirement: Diagram index
`docs/diagrams.md` SHALL list every diagram in `docs/diagrams/`.

#### Scenario: New diagram added
- **WHEN** a diagram is added to `docs/diagrams/`
- **THEN** `docs/diagrams.md` embeds it in the same PR

### Requirement: No Mermaid
Docs SHALL NOT use Mermaid or ASCII-art diagrams where a diagram-design diagram covers the same content.

#### Scenario: Architecture changes
- **WHEN** the architecture changes
- **THEN** the HTML source is edited and both SVGs are re-exported in the same PR

