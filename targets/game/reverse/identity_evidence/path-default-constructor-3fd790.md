# Path default constructor at 0x003FD790 (34 bytes)

Retail pins ??0Path@@QAE@XZ at the five-byte ILT 0x000335B4, which jumps to
the 34-byte body 0x003FD790 (pin_consistency: owned-by ??0Rva003FD790).
Pathfinder::buildActualPath (0x003E10F0, matched) calls the ILT immediately
after the pool allocation of the Path object and then calls
Pathfinder::prependCells and Path::optimize on it. AICommandParmsStorage::doXfer
constructs the Path through the same ILT and then calls Path::xfer00401C70.
The body zeroes the fields (+0x00 .. +0x20, bytes at +0x0C and +0x0D) that the
matched Path::xfer, appendNode and ~Path (0x003FEB80) members read, so the
address-derived class Rva003FD790 is the Path class itself.

Source: unchanged body; only the class and constructor are renamed to Path. The
non-retail AIPathfind.cpp Path::Path definition is removed because the link
kept it over retail's copy (wrong_selected in link_queue.csv).
