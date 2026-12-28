#pragma once

#include "string_base.h"

// The editor's AsciiString. It adds no data to StringBase<char>, whose buffer header
// differs from the game's, so it cannot come from the game's ascii_string.h, which
// brings the game's StringBase with it. Only what WorldBuilder sources use so far is
// declared; signatures are the exported ones.
class AsciiString : public StringBase<char> {
public:
    AsciiString(const char *str, int len);
    AsciiString(const AsciiString &that, int start, int len);
    ~AsciiString();
};
