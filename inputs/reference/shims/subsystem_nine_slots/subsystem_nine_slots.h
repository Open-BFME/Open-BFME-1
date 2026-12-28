// BFME shim: SubsystemInterface with retail's nine virtual slots. Zero Hour's has
// six. It takes Common/SubsystemInterface.h's include guard, so a unit includes it
// before anything else and every later header sees this base.
//
// Retail's own table (VA 0x01141640) and those of its derived classes agree:
//   0 destructor            3 postProcessLoad (0x00067930)   6 0x00067940
//   1 init                  4 reset                          7 0x009A16C0
//   2 the legend lookup     5 update                         8 0x009A16D0
//     (0x009A1A50)
// Slot 7 is Zero Hour's draw (identity_evidence/00711a40-rts2dscene-tables.md), which
// the ledger still calls unidentifiedSlot07. Slots 6 and 8 have no proven name. Bodies:
// SubsystemInterfacePostProcessLoad.cpp and Rva009A16C0.cpp.

#pragma once

#ifndef __SUBSYSTEMINTERFACE_H_
#define __SUBSYSTEMINTERFACE_H_

// Tells GameText.h and GameWindowManager.h to drop their stand-ins for slots 6 to 8.
#define BFME_SUBSYSTEM_NINE_SLOTS

#include "Common/INI.h"
#include "Common/STLTypedefs.h"

class Xfer;

class SubsystemInterface
{
public:
	SubsystemInterface();
	virtual ~SubsystemInterface();
	virtual void init() = 0;
	virtual Bool loadIniFilesFromLegend();
	virtual void postProcessLoad();
	virtual void reset() = 0;
	virtual void update() = 0;
	virtual Bool rva00067940(Int arg);
	virtual void unidentifiedSlot07();
	virtual void unidentifiedSlot08(Int arg);

	inline void UPDATE(void) { update(); }

protected:
	AsciiString m_name;

public:
	AsciiString getName(void) { return m_name; }
	void setName(AsciiString name) { m_name = name; }
};

#endif // __SUBSYSTEMINTERFACE_H_
