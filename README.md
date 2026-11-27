# DOS Game Common

Small, allocation-free building blocks shared by Danila's DOS games. The code
targets C89-era compilers and lets each game provide its own graphics backend,
font, palette, timing, and content.

## Credit crawl

`credit_crawl.c` renders a perspective text crawl through two callbacks: one
that tests a font pixel and one that fills a rectangle. Text and colors remain
owned by the calling game. Rendering can be split into even and odd font-row
passes, which keeps the work per frame practical for planar VGA hardware.

Add `include` to the compiler's header search path and compile
`src/credit_crawl.c` into the game. See `tests/test_credit_crawl.c` for a small
integration example.

To see the renderer in a small DOS showcase, run:

```sh
make run-credits-starwars-crawl
```

This builds a VGA perspective-crawl demo with Open Watcom and launches it in
DOSBox-X. The first run downloads the pinned Open Watcom toolchain. The crawl
loops, and any key restores text mode and exits. DOSBox-X must be installed and
available on `PATH`.

The bootstrap shares checksum-verified Watcom downloads under
`${XDG_CACHE_HOME:-$HOME/.cache}/open-watcom`. Extracted tools stay in this checkout.

## License

[MIT](LICENSE)
