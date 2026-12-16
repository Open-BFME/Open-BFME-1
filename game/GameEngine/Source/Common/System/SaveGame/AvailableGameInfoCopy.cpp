// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/asciistring_downloadmanager /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib
/*
** Command & Conquer Generals Zero Hour(tm)
** Copyright 2025 Electronic Arts Inc.
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
*/

#include "Common/AsciiString.h"

// The member copy is retail 0x0010DB80, reached through the ILT at 0x00029B86
// (?j_00029b86@@YAXXZ -> 0x0010DB80). That body is the row
// ??0Gen_0010DB80@@QAE@ABV0@@Z, matched in Common/BfmeNineMemberCopyWL.cpp
// (189 B, the nine-member copy constructor), and nothing defines the
// SaveGameInfo spelling this view declared -- so the call was unresolved. Call
// the row's own name instead: it is one body, thiscall to thiscall, and the
// caller keeps the same bytes because the REL32 still encodes the ILT the
// compiler emits for it.
class Gen_0010DB80
{
public:
	Gen_0010DB80(const Gen_0010DB80 &other);

private:
	// 0x30 bytes: the copy leaves the two pointers that follow at +0x34 and
	// +0x38, so the sub-object occupies +0x04..+0x34 of AvailableGameInfo.
	char m_data[0x30];
};

struct AvailableGameInfo
{
	AvailableGameInfo(const AvailableGameInfo &other);
// Nothing defines the SaveGameInfo spelling; its pin is the five-byte ILT
// ?j_00029b86@@YAXXZ, a matched gen-thunk to the matched 189 B nine-member copy
// constructor at 0x0010DB80 the retail call reaches, so bind it there.
#pragma comment(linker, "/alternatename:??0SaveGameInfo@@QAE@ABV0@@Z=?j_00029b86@@YAXXZ")

	AsciiString filename;
	Gen_0010DB80 saveGameInfo;
	AvailableGameInfo *next;
	AvailableGameInfo *prev;
};

AvailableGameInfo::AvailableGameInfo(const AvailableGameInfo &other) :
	filename(other.filename),
	saveGameInfo(other.saveGameInfo),
	next(other.next),
	prev(other.prev)
{
}
