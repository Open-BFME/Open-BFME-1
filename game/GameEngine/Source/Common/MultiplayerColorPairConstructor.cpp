// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
/*
** Command & Conquer Generals Zero Hour(tm)
** Copyright 2025 Electronic Arts Inc.
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
*/

// Give VC7.1 a declared pair destructor that explicit instantiation can emit.
#define _STLP_TRIVIAL_DESTRUCTOR_BUG
#include <utility>

class AsciiString;

#include "../../../Libraries/Source/string/StringBase.h"

// Retail inlines the forwarding copy and calls the narrow StringBase body.
#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

#include "../../../Libraries/Source/WWVegas/WWMath/color.h"

class MultiplayerColorDefinition
{
private:
	AsciiString m_tooltipName;
	RGBColor m_rgbValue;
	int m_color;
	RGBColor m_rgbValueNight;
	int m_colorNight;
};

typedef std::pair<const int, MultiplayerColorDefinition> MultiplayerColorPair;

// The map subscript at 0x0008F160 reaches this key/value constructor via 0x00048FEA.
template MultiplayerColorPair::pair(const int &, const MultiplayerColorDefinition &);
template MultiplayerColorPair::pair(const MultiplayerColorPair &);
template MultiplayerColorPair::~pair();
