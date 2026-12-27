// cl: /DNDEBUG /MD /Igame/Libraries/Source/WWVegas/WWMath /Igame/Libraries/Source/WWVegas/WWLib /Igame/Libraries/Source/WWVegas/WWSaveLoad /Igame/Libraries/Source/WWVegas/WW3D2 /Igame/Libraries/Source/WWVegas/Wwutil /Igame/Libraries/Source/WWVegas/WWDownload /Igame/Libraries/Source/Compression /Igame/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/shims/sweep
// Retail 0x00C6DF10 is the dynamic initializer of streak.cpp's file-scope
// _LineRenderer at 0x013466C8: it runs the SegLineRendererClass constructor and
// registers the 0x00C712B0 cleanup. The object is 0x50 bytes (the next one is
// at 0x01346718). streak.cpp compiles against Zero Hour's 0x4C-byte layout, so
// the object is defined here, where the class has its retail size.
#include "seglinerenderer.h"

extern "C" { SegLineRendererClass __identifier("?TheBfmeObject_00C712B0@@3VGen_00C712B0Target@@A"); }
