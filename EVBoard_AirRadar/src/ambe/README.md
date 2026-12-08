# AMBE+2 decoder

DMR voice decoder used by the DMR page (LISTEN). The decoder sources come from
[OpenDMR](https://github.com/MW0MWZ/OpenDMR) / `mbelib-neo` (originally derived from `mbelib`
and using PFFFT for unvoiced synthesis), including its built-in Golay(23,12) ECC (`ecc.c` /
`ecc_const.c`). See CREDITS. License: GNU GPL v2.0 (LICENSE).

Changes for this board:
- Thread-local variables are plain statics (one decoding task).
- Both the ~23 kB DCT cosine table (`ambe2450_prepare`) and the ~7.8 kB `AmbeParms` decoder
  state (`dmrAmbeInit`) are allocated in PSRAM (with internal RAM fallback for `AmbeParms`).
- `dmr_ambe.cpp` de-interleaves DMR over-the-air 9-byte frames (tables `rW`/`rX`/`rY`/`rZ`
  from DSD) directly into `ambe_fr[4][24]` and calls `mbe_processAmbe3600x2450Frame()`,
  restoring full C0+C1 Golay error reporting, frame repeat, adaptive smoothing, muting, and
  tone-frame error gating. The unused duplicate G4KLX `cgolay24128` lookup tables (~40 kB
  flash) were removed in favor of `mbelib-neo`'s built-in `ecc.c`.
- Hardened `pffft_new_setup()`, `pffft_destroy_setup()`, and unvoiced FFT synthesis against
  allocation failures (NULL checks and graceful fallback).

The source code is provided for educational purposes. The AMBE+2 algorithm may be covered by
patents in some countries; check the rules where you live before using it.
