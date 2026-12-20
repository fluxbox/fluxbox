# fluxbox manual pages

The manual pages of fluxbox are written in markdown and converted into
roff(7) manual pages with lowdown(1): https://kristaps.bsd.lv/lowdown/

Edit the `.md` file in this directory, then run `make dist` here. It
converts the pages and copies the results as `<page>.<section>.in` into
the parent directory, where the regular build picks them up (and replaces
`@pkgdatadir@`). Check in both the `.md` file and the regenerated `.in`
file.

The translations in `de/` and `es/` have their own `Makefile`; their
output is not installed.

## Conventions

- The page header is lowdown metadata at the very top of the file:
  `title`, `section`, `date` (YYYY-MM-DD), `source` and `volume`.
- `# NAME`, `# SYNOPSIS`, ... are sections (`.SH`); `##` are subsections
  (`.SS`).
- **bold** is for literal text: commands, options, file names, resources.
  _italic_ is for placeholders the user replaces.
- Options, commands and resources are PHP Markdown Extra definition lists:
  the term on one line, the description on the next, starting with `:`
  followed by three spaces; continuation lines and further paragraphs are
  indented by four spaces. Nested lists are indented by another four.
- lowdown treats `<...>` as HTML and drops it from manual pages: write
  `&lt;` for a literal `<`. Escape a literal `[` as `\[`, `*` as `\*` and `_`
  as `\_`, also inside words: lowdown would turn XDG_CONFIG_HOME into
  italics and drop the underscores.
- `<!-- include file.md -->` on a line of its own is replaced by the
  content of `file.md` (see the `Makefile`), e.g. `client-patterns.md`.

## Other formats

lowdown writes other formats as well, e.g.

    lowdown -s -Thtml fluxbox.md > fluxbox.html
    lowdown -s -Tterm fluxbox.md
