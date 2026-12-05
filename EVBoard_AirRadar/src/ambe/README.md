# AMBE+2 decoder

DMR voice decoder used by the DMR page (LISTEN). The files come from
[OpenDMR](https://github.com/MW0MWZ/OpenDMR): the decoder is mbelib-neo, the Golay code is
from OP25 / MBEEncoder. See CREDITS. License: GNU GPL v2.0 (LICENSE).

Changes for this board: thread-local variables are plain statics (one decoding task), the
23 kB DCT table is allocated in PSRAM (`ambe2450_prepare`), and `dmr_ambe.cpp` is a small
wrapper that takes frames in DMR over-the-air bit order (de-interleaving tables from DSD).

The source code is provided for educational purposes. The AMBE+2 algorithm may be covered by
patents in some countries; check the rules where you live before using it.
