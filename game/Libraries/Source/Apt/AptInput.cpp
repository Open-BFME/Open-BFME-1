// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
// The stand-in callee has no body of its own: the ledger pins the name to the
// address its call was byte-matched against, so the call must reach the body
// defined there.  A TU-local alias onto the row at that address (its ?j_ ILT
// stub where the address holds one, which is the spelling retail's REL32
// encodes) adds no code; tools/alias_guard.py judges each pair `ok`.
#pragma comment(linker, "/alternatename:?bfmeAllows1285@BfmeRouteManager1285@@QAE_NPAUBfmeNode1285@@@Z=?bfmeAllows@Gen_008A0C30@@QBE_NPAVBfmeNodeDX@@@Z")
#pragma comment(linker, "/alternatename:?bfmeBroadcast1285@BfmeBroadcast1285@@QAEXPAUBfmeNode1285@@H@Z=?bfmeBroadcast1282@BfmeBroadcast1282@@QAEXPAUBfmeEntry1282@@H@Z")
#pragma comment(linker, "/alternatename:?bfmeFind1034F@BfmeTab1034@@QAEPAVBfmeN1034@@H@Z=?bfmeFind1024@BfmeTab1024@@QAEHH@Z")
#pragma comment(linker, "/alternatename:?bfmeFind1285@BfmeLookup1285@@QAEPAUBfmeNode1285@@H@Z=?bfmeFind1024@BfmeTab1024@@QAEHH@Z")
#pragma comment(linker, "/alternatename:?bfmeFlush1282@BfmeBroadcast1282@@QAEXXZ=?flush@Rva008A1940Queue@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeFlush1285@BfmeBroadcast1285@@QAEXXZ=?flush@Rva008A1940Queue@@QAEXXZ")
#pragma comment(linker, "/alternatename:?bfmeGetLookup1282@BfmeEntrySource1282@@QAEPAVBfmeTab1034@@XZ=?bfmeValue@Gen_008C41D0@@QBEHXZ")
#pragma comment(linker, "/alternatename:?bfmeGetLookup1285@BfmeEntrySource1285@@QAEPAVBfmeLookup1285@@XZ=?bfmeValue@Gen_008C41D0@@QBEHXZ")
#pragma comment(linker, "/alternatename:?bfmeSubmit1285@BfmeRouteManager1285@@QAEXPAXPAUBfmeNode1285@@HH@Z=?bfmeSubmit1282@BfmeRouteManager1282@@QAEXPAXPAVBfmeN1034@@HH@Z")

extern "C" int __cdecl isdigit(int value);
extern "C" int __cdecl atoi(const char *text);

struct BfmeStringData1285
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned int m_capacity;
	char m_text[1];
};

struct BfmeString1285
{
	BfmeStringData1285 *m_data;
};

struct BfmeNode1285;
struct BfmeDescriptor1285;

struct BfmeIterator1285
{
	BfmeStringData1285 *m_name;
	BfmeNode1285 *m_taggedNode;
};

class BfmeIteratorList1285
{
public:
	BfmeIterator1285 *bfmeFirst1285();
	BfmeIterator1285 *bfmeNext1285(BfmeIterator1285 *iterator);
};

struct BfmeNodeInfo1285
{
	char m_padding00[0x0c];
	BfmeDescriptor1285 *m_descriptor0c;
	BfmeIteratorList1285 *m_list10;
	char m_padding14[4];
	int m_flags18;
};

struct BfmeNode1285
{
	virtual void bfmeAttachVirtual1285();
	virtual void bfmeReleaseVirtual1285();

	unsigned int m_flags04;
	char m_padding08[4];
	BfmeString1285 m_name0c;
	char m_padding10[0x3c];
	BfmeNode1285 *m_next4c;
	BfmeNodeInfo1285 *m_info50;

	void bfmeSetState1285(int state);
};

class BfmeLookup1285
{
public:
	BfmeNode1285 *bfmeFind1285(int key);
};

class BfmeEntrySource1285
{
public:
	BfmeLookup1285 *bfmeGetLookup1285();
};

struct BfmeRecord1285
{
	int m_mask;
	void *m_payload;
};

struct BfmeAudio1285
{
	char m_padding00[8];
	void *m_handle08;
};

struct BfmeDescriptor1285
{
	char m_padding00[0x34];
	int m_count34;
	BfmeRecord1285 *m_records38;
	BfmeAudio1285 **m_audio3c;
};

struct BfmeRoute1285
{
	int m_mask;
	int m_index;
	int m_code;
};

// BfmeOtherLP and BfmeThingLP are real classes (defined in
// game/GameEngine/Source/Common/BfmeTwoHundredThirtyTwo.cpp); no header declares
// them, so name the callee by its defining spelling with a declaration-only
// slice: the body only has to reach bfmePushLP, never a layout.
class BfmeOtherLP;

class BfmeThingLP
{
public:
	void bfmePushLP(void *what, BfmeOtherLP *other, int note);
};

class BfmeRouteManager1285
{
public:
	bool bfmeAllows1285(BfmeNode1285 *node);
	void bfmeSubmit1285(void *entry, BfmeNode1285 *node, int zero, int encoded);
};

class BfmeBroadcast1285
{
public:
	void bfmeAdvance1285();
	void bfmeBroadcast1285(BfmeNode1285 *entry, int mode);
	void bfmeFlush1285();

private:
	char m_padding00[0x14];
	int m_count14;
	BfmeNode1285 *m_entries18[512];
	char m_padding818[0x126c - 0x818];
	BfmeNode1285 *m_current126c;
};

// The shared empty EA string block at 0x012D5298 is a single global, EA's
// EAStringC::StringDataC g_rva012D5298Empty, defined once in
// game/GameEngine/Source/Common/Data/Rva012D5298.cpp.  MSVC mangles a
// global's type into its name, so the reference must carry that exact
// spelling or the link fails.  EAStringC itself has no header here, so declare
// only the nested class; every access goes through the TU-local view below.
class EAStringC
{
public:
	class StringDataC;
};
extern EAStringC::StringDataC g_rva012D5298Empty;

static __forceinline BfmeStringData1285 *localEmptyString1285()
{
	return (BfmeStringData1285 *)&g_rva012D5298Empty;
}

extern const float g_bfmeDirectionWeight1285;

// AptInput reaches the same singleton through two independently witnessed class slices.
// Retail 0x013377D8: use the existing data owner; retain the local pointee view.
extern struct BfmePickWorld1284 *g_bfmeHolderBU;
extern const float g_rva01075350;
extern void *g_bfmeExtra1282;
// Retail 0x012D5980, seven routes: every loop here stops at entry 7.
BfmeRoute1285 g_bfmeRouteTable1282[7] =
{
	{ 0x800, 0x71, 1 },
	{ 0x400, 0x70, 0 },
	{ 0x1000, 0x72, 1 },
	{ 0x2000, 0x74, 1 },
	{ 0x4000, 0x73, 1 },
	{ 0x8000, 0x67, 0 },
	{ 0x10000, 0x66, 0 },
};
extern "C" int __identifier("bfmeObjDAE")[1];
#define g_bfmeRouteKeys1282 __identifier("bfmeObjDAE")
// The play callback cell 0x01337884 is defined as g_bfmeSlot19VB.
extern void (*g_bfmeSlot19VB)();
#define g_bfmePlay1282 ((void (__cdecl *)(void *, int))g_bfmeSlot19VB)

static __forceinline int bfmeAbs1285(int value)
{
	return value < 0 ? -value : value;
}

static __declspec(noinline) float bfmeDirectionalScore1285(
	int direction, int referenceFirst, int referenceSecond,
	int candidateFirst, int candidateSecond)
{
	int dy;
	int dx = candidateSecond - referenceSecond;
	dy = candidateFirst - referenceFirst;
	switch (direction) {
	case 14:
		if (dx >= 0)
			return -1.0f;
		{
			int primary = bfmeAbs1285(dx);
			int perpendicular = bfmeAbs1285(dy);
			return (float)perpendicular * g_bfmeDirectionWeight1285 + primary;
		}
	case 15:
		if (dx <= 0)
			return -1.0f;
		return (float)bfmeAbs1285(dy) * g_bfmeDirectionWeight1285 + dx;
	case 1:
		if (dy >= 0)
			return -1.0f;
		{
			int primary = bfmeAbs1285(dy);
			int perpendicular = bfmeAbs1285(dx);
			return (float)perpendicular * g_bfmeDirectionWeight1285 + primary;
		}
	case 2:
		if (dy <= 0)
			return -1.0f;
		return (float)bfmeAbs1285(dx) * g_bfmeDirectionWeight1285 + dy;
	}
	return -1.0f;
}

static __declspec(noinline) bool bfmeParseSuffix1285(
	BfmeString1285 *value, int *first, int *second)
{
	BfmeStringData1285 *data = value->m_data;
	if (data == localEmptyString1285())
		return false;

	char *cursor = &data->m_text[data->m_length - 1];
	if (!isdigit(*cursor))
		return false;
	while (isdigit(*cursor)) {
		--cursor;
	}
	if (second != 0)
		*second = atoi(cursor + 1);
	if (*cursor-- != '_')
		return false;
	if (!isdigit(*cursor))
		return false;
	while (isdigit(*cursor)) {
		--cursor;
	}
	if (first != 0)
		*first = atoi(cursor + 1);
	return true;
}

BfmeNode1285 *bfmeFindDirectional1285(
	int direction, BfmeNode1285 *current, BfmeNode1285 *reference)
{
	while (current != 0) {
		float bestScore = 1000000000.0f;
		int referenceFirst = 0;
		int referenceSecond = 0;
		BfmeNode1285 *bestNode = 0;
		if (reference != 0) {
			bfmeParseSuffix1285(&reference->m_name0c, &referenceFirst, &referenceSecond);
		}

		for (BfmeIterator1285 *iterator = current->m_info50->m_list10->bfmeFirst1285();
			 iterator != 0;
			 iterator = current->m_info50->m_list10->bfmeNext1285(iterator)) {
			BfmeNode1285 *candidate = reinterpret_cast<BfmeNode1285 *>(
				reinterpret_cast<unsigned int>(iterator->m_taggedNode) & ~1U);
			unsigned int flags = candidate->m_flags04;
			int kind = flags & 0x3f;
			if (kind < 12 || kind > 19 ||
				(static_cast<unsigned char>(~(flags >> 15)) & 1) != 0 ||
				reference == candidate || (kind != 13 && kind != 18 && kind != 14)) {
				continue;
			}

			int candidateSecond;
			int candidateFirst;
			if (!bfmeParseSuffix1285(reinterpret_cast<BfmeString1285 *>(iterator),
				&candidateFirst, &candidateSecond)) {
				continue;
			}
			if (reinterpret_cast<BfmeRouteManager1285 *>( g_bfmeHolderBU )
				->bfmeAllows1285(candidate))
				continue;
			if (reference == 0) {
				bestNode = candidate;
				break;
			}

			float score = bfmeDirectionalScore1285(direction, referenceFirst,
				referenceSecond, candidateFirst, candidateSecond);
			if (score >= g_rva01075350 && score < bestScore) {
				bestScore = score;
				bestNode = candidate;
			}
		}

		if (bestNode != 0) {
			unsigned int flags = bestNode->m_flags04;
			if ((flags & 0x3f) != 13 ||
				(static_cast<unsigned char>(~(flags >> 15)) & 1) != 0)
				return bestNode;
			reference = 0;
			current = bestNode;
		} else {
			reference = current;
			current = current->m_next4c;
		}
	}

	return 0;
}

void BfmeBroadcast1285::bfmeAdvance1285()
{
	int first;
	int second;
	if (m_current126c != 0 &&
		bfmeParseSuffix1285(&m_current126c->m_name0c, &first, &second)) {
		return;
	}

	if (m_current126c != 0) {
		m_current126c->bfmeSetState1285(1);
		BfmeNode1285 *entry = m_current126c;
		BfmeDescriptor1285 *descriptor = entry->m_info50->m_descriptor0c;
		for (int index = 0; index < descriptor->m_count34; ++index) {
			BfmeRecord1285 *record = &descriptor->m_records38[index];
			if ((record->m_mask & 2) != 0) {
				reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
					&record->m_payload,
					reinterpret_cast<BfmeOtherLP *>(entry->m_next4c),
					reinterpret_cast<int>(g_bfmeExtra1282));
			}
		}

		if ((entry->m_info50->m_flags18 & 0x4000) != 0) {
			int *route = &g_bfmeRouteTable1282[0].m_index;
			for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
				if ((route[-1] & 0x4000) != 0) {
					BfmeNode1285 *node =
						reinterpret_cast<BfmeEntrySource1285 *>(entry->m_next4c)
							->bfmeGetLookup1285()->bfmeFind1285(
								(int)&g_bfmeRouteKeys1282[route[0]]);
					if (node != 0) {
						int encoded = ((route[1] & 0x7f) << 10) | 5;
						reinterpret_cast<BfmeRouteManager1285 *>( g_bfmeHolderBU )
							->bfmeSubmit1285(entry, node, 0, encoded);
					}
				}
			}
		}

		if (descriptor->m_audio3c != 0 && descriptor->m_audio3c[0] != 0) {
			g_bfmePlay1282(descriptor->m_audio3c[0]->m_handle08, 0);
		}
		bfmeFlush1285();
	}

	if (m_current126c != 0)
		m_current126c->bfmeReleaseVirtual1285();
	m_current126c = 0;

	int seen = 0;
	BfmeNode1285 **slot = m_entries18;
	for (int index = 0; index < 512; ++index, ++slot) {
		if (seen == m_count14)
			break;
		if (*slot != 0) {
			if ((*slot)->m_name0c.m_data != localEmptyString1285() &&
				bfmeParseSuffix1285(&(*slot)->m_name0c, &first, &second)) {
				m_current126c = m_entries18[index];
				m_current126c->bfmeAttachVirtual1285();
				break;
			}
			++seen;
		}
	}

	if (m_current126c != 0) {
		m_current126c->bfmeSetState1285(2);
		bfmeBroadcast1285(m_current126c, 1);
	}
}

class BfmeN1034;

class BfmeTab1034
{
public:
	BfmeN1034 *bfmeFind1034F(int key);
};

class BfmeEntrySource1282
{
public:
	BfmeTab1034 *bfmeGetLookup1282();
};

struct BfmeRecord1282
{
	int m_mask;
	void *m_payload;
};

struct BfmeAudio1282
{
	char m_padding00[8];
	void *m_handle08;
};

struct BfmeDescriptor1282
{
	char m_padding00[0x34];
	int m_count34;
	BfmeRecord1282 *m_records38;
	BfmeAudio1282 **m_audio3c;
};

struct BfmeEntryInfo1282
{
	char m_padding00[0x0c];
	BfmeDescriptor1282 *m_descriptor0c;
	char m_padding10[8];
	int m_flags18;
};

struct BfmeEntry1282
{
	char m_padding00[0x4c];
	BfmeEntrySource1282 *m_source4c;
	BfmeEntryInfo1282 *m_info50;
};

class BfmeRouteManager1282
{
public:
	void bfmeSubmit1282(void *entry, BfmeN1034 *node, int zero, int encoded);
};

class BfmeBroadcast1282
{
public:
	void bfmeBroadcast1282(BfmeEntry1282 *entry, int mode);
	void bfmeFlush1282();
};

void BfmeBroadcast1282::bfmeBroadcast1282(BfmeEntry1282 *entry, int mode)
{
	BfmeDescriptor1282 *descriptor = entry->m_info50->m_descriptor0c;
	for (int index = 0; index < descriptor->m_count34; ++index) {
		BfmeRecord1282 *record = &descriptor->m_records38[index];
		if ((record->m_mask & mode) != 0)
			reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
				&record->m_payload,
				reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
				reinterpret_cast<int>(g_bfmeExtra1282));
	}

	int routeMask = 0;
	if ((mode & 8) != 0) routeMask = 0x800;
	if ((mode & 4) != 0) routeMask |= 0x400;
	if ((mode & 0x40) != 0) routeMask |= 0x1000;
	if ((mode & 1) != 0) routeMask |= 0x2000;
	if ((mode & 2) != 0) routeMask |= 0x4000;
	if ((mode & 0x20) != 0) routeMask |= 0x8000;
	if ((mode & 0x10) != 0) routeMask |= 0x10000;

	if ((entry->m_info50->m_flags18 & routeMask) != 0) {
		int *route = &g_bfmeRouteTable1282[0].m_index;
		for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
			if ((route[-1] & routeMask) != 0) {
				BfmeN1034 *node = entry->m_source4c->bfmeGetLookup1282()->bfmeFind1034F(
					(int)&g_bfmeRouteKeys1282[route[0]]);
				if (node != 0) {
					int encoded = ((route[1] & 0x7f) << 10) | 5;
					reinterpret_cast<BfmeRouteManager1282 *>( g_bfmeHolderBU )
						->bfmeSubmit1282(entry, node, 0, encoded);
				}
			}
		}
	}

	if (descriptor->m_audio3c != 0) {
		switch (mode) {
		case 2:
			if (descriptor->m_audio3c[0] != 0)
				g_bfmePlay1282(descriptor->m_audio3c[0]->m_handle08, 0);
			break;
		case 1:
			if (descriptor->m_audio3c[1] != 0)
				g_bfmePlay1282(descriptor->m_audio3c[1]->m_handle08, 0);
			break;
		case 4:
			if (descriptor->m_audio3c[2] != 0)
				g_bfmePlay1282(descriptor->m_audio3c[2]->m_handle08, 0);
			break;
		case 8:
			if (descriptor->m_audio3c[3] != 0)
				g_bfmePlay1282(descriptor->m_audio3c[3]->m_handle08, 0);
			break;
		}
	}
	bfmeFlush1282();
}

extern unsigned char g_bfmeDispatchEnabled1281;

class BfmeSlotDispatcher1281
{
public:
	void bfmeApplySlot1281(void *entry, int mode, void *tail);
	void bfmeDispatchDirect1281(unsigned int encoded);
	void bfmeDispatchVisible1281(int group, void *encoded);
	void bfmePrepare1281(int group, int slot, unsigned int encoded);
	void bfmeDispatchSlots1281(int enabled, int mode, void *tail);
	void bfmeMirror1281(int group, int slot, unsigned int encoded);
	void bfmeResolve1281(int group, int slot, void **result, bool *handled);
	void bfmeFallback1281(void *result, int group, int slot);
	void bfmeRouteEncoded1281(unsigned int encoded);

private:
	char m_padding000[0x820];
	int m_count;
	void *m_slots[64];
};

void BfmeSlotDispatcher1281::bfmeDispatchSlots1281(int enabled, int mode, void *tail)
{
	int visited = 0;
	for (int index = 0; index < 64; ++index) {
		if (visited == m_count)
			break;
		void *entry = m_slots[index];
		if (entry != 0) {
			switch (mode) {
			case 0:
				if (enabled != 0)
					bfmeApplySlot1281(entry, 0x40, tail);
				break;
			case 1:
				if (enabled != 0)
					bfmeApplySlot1281(entry, 0x80, tail);
				break;
			}
			++visited;
		}
	}
}

void BfmeSlotDispatcher1281::bfmeRouteEncoded1281(unsigned int encoded)
{
	unsigned int kind = encoded & 3;
	if (kind == 0) {
		if (g_bfmeDispatchEnabled1281 != 0)
			bfmeDispatchDirect1281(encoded);
		return;
	}
	if (kind != 1)
		return;

	int group = encoded >> 17;
	if (group == 502 || group == 501) {
		bfmeDispatchVisible1281(group, (void *)encoded);
		return;
	}

	int slot = (encoded >> 10) & 0x7f;
	void *result = 0;
	bool handled;
	bfmePrepare1281(group, slot, encoded);
	bfmeDispatchSlots1281(group, slot, (void *)encoded);
	if (g_bfmeDispatchEnabled1281 != 0)
		bfmeMirror1281(group, slot, encoded);

	bfmeResolve1281(group, slot, &result, &handled);
	if (!handled)
		bfmeFallback1281(result, group, slot);
}

class Rva008D1FB0
{
public:
	bool method(void *other);

	char m_padding00[8];
	int m_key08;
	char m_padding0c[0x40];
	Rva008D1FB0 *m_next4c;
};

bool Rva008D1FB0::method(void *otherPointer)
{
	Rva008D1FB0 *other = (Rva008D1FB0 *)otherPointer;
	int count = 0;
	for (Rva008D1FB0 *entry = m_next4c; entry != 0; entry = entry->m_next4c)
		++count;
	if (this == other || count == 0)
		return false;

	int index = 0;
	if (count >= 0)
	{
		do
		{
			int ownCount = 0;
			for (Rva008D1FB0 *entry = m_next4c; entry != 0; entry = entry->m_next4c)
				++ownCount;
			int ownKey;
			if (index > ownCount)
				ownKey = -1;
			else
			{
				Rva008D1FB0 *entry = this;
				if (ownCount != index)
				{
					int steps = ownCount - index;
					do
					{
						--steps;
						entry = entry->m_next4c;
					} while (steps != 0);
				}
				ownKey = entry->m_key08;
			}

			int otherCount = 0;
			for (Rva008D1FB0 *entry = other->m_next4c; entry != 0; entry = entry->m_next4c)
				++otherCount;
			int otherKey;
			if (index > otherCount)
				otherKey = -1;
			else
			{
				Rva008D1FB0 *entry = other;
				if (otherCount != index)
				{
					int steps = otherCount - index;
					do
					{
						--steps;
						entry = entry->m_next4c;
					} while (steps != 0);
				}
				otherKey = entry->m_key08;
			}

			if (otherKey < ownKey)
				return true;
			if (otherKey > ownKey)
				return false;
			++index;
		} while (index <= count);
	}
	return false;
}


// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
