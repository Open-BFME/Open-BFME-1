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
struct Rva00891B80Block;
class EAStringC
{
	Rva00891B80Block *m_block;
public:
	class StringDataC;
	EAStringC();
	~EAStringC();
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
extern "C" EAStringC bfmeObjDAE[178];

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
								(int)&bfmeObjDAE[route[0]]);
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
	void produce(void *entry, BfmeN1034 *node, int value, int tail);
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
					(int)&bfmeObjDAE[route[0]]);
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

struct Rva008A0F20Header;
class BfmeNodeDX;
class BfmeNode1220;
class BfmeSlotDispatcher1281 : public BfmeBroadcast1282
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
	char m_padding000[0x14];
	int m_count14;
	BfmeNodeDX *m_entries18[512];
    char m_padding818[8];
    int m_count;
    BfmeNodeDX *m_slots[64];
    int field924;
    Rva008A0F20Header *field928[64];
	int m_secondaryCount;
	BfmeNodeDX *m_secondary[512];
	char m_padding122c[0x125c - 0x122c];
	BfmeNodeDX *m_node125c;
	BfmeNodeDX *m_node1260;
	bool m_flag1264;
	union { BfmeNodeDX *m_node1268; Rva008A0F20Header *field1268; };
	union { BfmeNodeDX *m_node126c; BfmeNode1220 *m_root; };
	int m_mode1270;
	int m_group1274;
	int m_slot1278;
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

// Reverse-order point pick over the holder's node entries at 0x008BAEA0: each active node's
// flagged elements are composed with the entry transform, then hit-tested as a mesh (type 1,
// thiscall helper 0x008BAD90) or as an open rectangle (type 2).
struct BfmeM1208
{
	float m00;
	float m10;
	float m01;
	float m11;
	float tx;
	float ty;
};

void bfmeMul1208(const BfmeM1208 *left, const BfmeM1208 *right, BfmeM1208 *out);

struct BfmeTransform2_1290
{
	float m00;
	float m10;
	float m01;
	float m11;
	float tx;
	float ty;
};
struct BfmeVector2_1290
{
	float x;
	float y;
};

class BfmeTriangle1290
{
public:
	BfmeVector2_1290 points[3];
};

struct BfmePickObject1284
{
	int m_type;
	int m_unused04;
	float m_xA08;
	float m_yA0c;
	float m_xB10;
	float m_yB14;
};

struct BfmePickElement1284
{
	unsigned char m_flags;
	char m_padding01[3];
	BfmePickObject1284 *m_object04;
	char m_padding08[4];
	BfmeM1208 m_transform;
	char m_padding24[0x44 - 0x24];
};

struct BfmeMesh1290
{
	char m_padding00[0x14];
	int m_triangleCount;
	char m_padding18[4];
	BfmeVector2_1290 *m_vertices;
	short *m_indices;
	int m_elementCount;
	BfmePickElement1284 *m_elements;
};

struct BfmePickDescriptor1284
{
	char m_padding00[8];
	BfmeMesh1290 m_mesh08;
};

struct BfmePickInfo1284
{
	char m_padding00[0x0c];
	BfmePickDescriptor1284 *m_descriptor0c;
};

struct BfmePickNode1284
{
	void *m_vtable;
	unsigned int m_flags04;
	char m_padding08[0x50 - 8];
	BfmePickInfo1284 *m_info50;
};

struct BfmePickEntry1284
{
	BfmePickNode1284 *m_node;
	BfmeM1208 m_transform04;
};

struct BfmePickWorld1284
{
	char m_padding000[0x818];
	int m_entryCount;
	BfmePickEntry1284 *m_entries;
};

BfmePickWorld1284 *g_bfmeHolderBU = 0;

class BfmePicker1284
{
public:
	bool bfmeMeshHitTest1290(BfmeMesh1290 *mesh, const BfmeTransform2_1290 *transform,
		int pointX, int pointY);
	BfmePickNode1284 *bfmePick1284(int pointX, int pointY);
};

BfmePickNode1284 *BfmePicker1284::bfmePick1284(int pointX, int pointY)
{
	int visited = 0;
	for (int entryIndex = g_bfmeHolderBU->m_entryCount - 1; entryIndex >= 0; --entryIndex) {
		BfmePickNode1284 *node = g_bfmeHolderBU->m_entries[entryIndex].m_node;
		if (((unsigned char)(~(node->m_flags04 >> 15)) & 1) != 0)
			continue;

		BfmeMesh1290 *mesh = &node->m_info50->m_descriptor0c->m_mesh08;
		for (int elementIndex = 0; elementIndex < mesh->m_elementCount; ++elementIndex) {
			if ((mesh->m_elements[elementIndex].m_flags & 8) == 0)
				continue;

			BfmeM1208 transform = mesh->m_elements[elementIndex].m_transform;
			bfmeMul1208(&g_bfmeHolderBU->m_entries[entryIndex].m_transform04,
				&transform, &transform);
			BfmePickObject1284 *object = mesh->m_elements[elementIndex].m_object04;
			if (object->m_type == 1) {
				if (bfmeMeshHitTest1290(mesh, (const BfmeTransform2_1290 *)&transform,
					pointX, pointY))
					return g_bfmeHolderBU->m_entries[entryIndex].m_node;
			} else if (object->m_type == 2) {
				float xA = object->m_xA08;
				float xB = object->m_xB10;
				float yA = object->m_yA0c;
				float yB = object->m_yB14;
				if ((float)pointX > transform.m10 * yA + transform.m00 * xA + transform.tx &&
					(float)pointX < transform.m10 * yB + transform.m00 * xB + transform.tx &&
					(float)pointY > transform.m11 * yA + transform.m01 * xA + transform.ty &&
					(float)pointY < transform.m11 * yB + transform.m01 * xB + transform.ty)
					return g_bfmeHolderBU->m_entries[entryIndex].m_node;
			}
		}
		if (++visited == g_bfmeHolderBU->m_entryCount)
			return 0;
	}
	return 0;
}

// Retail 0x008BAC30 (37 B): file-static affine transform of one mesh vertex; point in
// ECX, transform in EAX, result in EDX through MSVC's private static convention.
static void rva008BAC30(const BfmeVector2_1290 *point, const BfmeTransform2_1290 *transform,
	BfmeVector2_1290 *out)
{
	out->x = transform->m00 * point->x + transform->m01 * point->y + transform->tx;
	out->y = transform->m10 * point->x + transform->m11 * point->y + transform->ty;
}

// ?rva008BAC30Caller@@YAXPBUBfmeVector2_1290@@PBUBfmeTransform2_1290@@PAU1@@Z absent-from-retail
// TU-local caller that keeps the static above alive with retail's register convention.
void rva008BAC30Caller(const BfmeVector2_1290 *point, const BfmeTransform2_1290 *transform,
	BfmeVector2_1290 *out)
{
	rva008BAC30(point, transform, out);
}

static int bfmeContains1283(const BfmeTriangle1290 *triangle, float x, float y)
{
	int inside = 0;
	if (((triangle->points[0].y <= y && y < triangle->points[2].y) || (triangle->points[2].y <= y && y < triangle->points[0].y)) &&
		triangle->points[0].x + (triangle->points[2].x - triangle->points[0].x) * (y - triangle->points[0].y) / (triangle->points[2].y - triangle->points[0].y) > x)
		inside = 1;

	if (((triangle->points[1].y <= y && y < triangle->points[0].y) || (triangle->points[0].y <= y && y < triangle->points[1].y)) &&
		triangle->points[1].x + (triangle->points[0].x - triangle->points[1].x) * (y - triangle->points[1].y) / (triangle->points[0].y - triangle->points[1].y) > x)
		inside = !inside;

	if (((triangle->points[2].y <= y && y < triangle->points[1].y) || (triangle->points[1].y <= y && y < triangle->points[2].y)) &&
		triangle->points[2].x + (triangle->points[1].x - triangle->points[2].x) * (y - triangle->points[2].y) / (triangle->points[1].y - triangle->points[2].y) > x)
		inside = !inside;

	return inside;
}

bool BfmePicker1284::bfmeMeshHitTest1290(BfmeMesh1290 *mesh,
	const BfmeTransform2_1290 *transform, int pointX, int pointY)
{
	float x = pointX;
	BfmeMesh1290 *meshView = mesh;
	int triangleCount = meshView->m_triangleCount;
	float y = pointY;
	int i = 0;
	mesh = reinterpret_cast<BfmeMesh1290 *>(triangleCount);
	if ((int)mesh > 0) {
		BfmeVector2_1290 *vertices = meshView->m_vertices;
		const BfmeTransform2_1290 *transformView = *reinterpret_cast<const BfmeTransform2_1290 * volatile *>(&transform);
		short *indices = meshView->m_indices;
		do {
			BfmeTriangle1290 triangle;
			const BfmeVector2_1290 &source0 = vertices[indices[0]];
			float x0 = *(volatile const float *)&transformView->m01;
			x0 = x0 * source0.y;
			x0 = x0 + *(volatile const float *)&transformView->m00 * source0.x;
			triangle.points[0].x = x0 + transformView->tx;
			float y0 = source0.x * transformView->m10;
			y0 = y0 + source0.y * transformView->m11;
			triangle.points[0].y = y0 + transformView->ty;
			const BfmeVector2_1290 &source1 = vertices[indices[1]];
			float x1 = source1.x * transformView->m00;
			x1 = x1 + source1.y * transformView->m01;
			triangle.points[1].x = x1 + transformView->tx;
			float y1 = source1.y * transformView->m11;
			y1 = y1 + source1.x * transformView->m10;
			triangle.points[1].y = y1 + transformView->ty;
			const BfmeVector2_1290 &source2 = vertices[indices[2]];
			float x2 = source2.x * transformView->m00;
			x2 = x2 + *(volatile const float *)&transformView->m01 * source2.y;
			triangle.points[2].x = x2 + transformView->tx;
			float y2 = source2.y * transformView->m11;
			y2 = y2 + *(volatile const float *)&transformView->m10 * source2.x;
			triangle.points[2].y = y2 + transformView->ty;
			if (bfmeContains1283(&triangle, x, y))
				return true;
			++i;
			indices += 3;
		} while (i < (int)mesh);
	}
	return false;
}

class BfmeNodeDX;
class Gen_008A0C30
{
public:
	bool bfmeAllows(BfmeNodeDX *node) const;
};

//
// BfmeSlotDispatcher1281::bfmeResolve1281, retail 0x008BC3E0, 767 bytes.
// Identity: targets/game/reverse/identity_evidence/008bc3e0-slot-resolver.md
//
// Looks up the handler that a focus button group names (up, down, ...) in the
// focused clip, follows a string value to the object it names, runs a function
// value on the Apt interpreter and hands back an object that can take input.

struct BfmeStringData3AF0
{
	unsigned short m_refCount;
	unsigned short m_length;
	unsigned short m_capacity;
	unsigned short m_flags;
};

struct BfmeStringPool3AF0
{
	void *m_alloc;
	void (__cdecl *m_free)(void *storage);
};

struct Rva00891B80Block;

extern BfmeStringPool3AF0 *g_rva01337A30AllocPair;

class BfmeStrVKI
{
public:
	void bfmeSetVKI(const char *);
	BfmeStrVKI(const char *s) { bfmeSetVKI(s); }
	BfmeStrVKI()
	{
		m_block = (BfmeStringData3AF0 *)&g_rva012D5298Empty;
		++m_block->m_refCount;
	}
	__forceinline ~BfmeStrVKI()
	{
		BfmeStringData3AF0 *block = m_block;
		if (--block->m_refCount == 0)
			g_rva01337A30AllocPair->m_free(block);
	}
	unsigned short length() const { return m_block->m_length; }

	BfmeStringData3AF0 *m_block;
};

struct BfmeNode1285;

// The pinned spelling takes the address of the key string as an int.

struct Rva008BC3E0Scope
{
	char m_unreconstructed_00[0x10];
	BfmeLookup1285 *table() const { return m_table; }

	BfmeLookup1285 *m_table;
};

// An Apt value: the low six bits of m_flags are its type.
class BfmeNode1220
{
public:
	bool bfmeAllows1220();
	int bfmeTest1220(int *key, int zero);
	virtual void slot00(); virtual void slot04();
	virtual void slot08(); virtual void slot0C();
	virtual void slot10(); virtual void slot14();
	virtual void slot18(); virtual void slot1C();
	virtual void slot20(); virtual void slot24();
	virtual void slot28(); virtual void slot2C();
	virtual void slot30(); virtual void slot34();
	virtual void slot38(); virtual void slot3C();
	virtual void slot40(); virtual void slot44();
	virtual void slot48(); virtual int slot4C();

	int kind() const { return m_flags & 0x3f; }
	unsigned char invalid() const { return (unsigned char)~(m_flags >> 15) & 1; }
	unsigned char marked() const { return (unsigned char)(m_flags >> 30) & 1; }
	__forceinline bool hasTable() const
	{
		return (kind() == 13 && !invalid()) || (kind() == 18 && !invalid());
	}
	__forceinline bool accepts() const
	{
		return (kind() == 14 && !invalid()) || (kind() == 13 && !invalid())
			|| (kind() == 18 && !invalid());
	}
	unsigned m_flags;
	BfmeStrVKI m_text;
	char m_unreconstructed_0C[0x14];
	BfmeNode1220 *m_target;
	char m_unreconstructed_24[0x28];
	BfmeNode1220 *m_focus;
	Rva008BC3E0Scope *m_scope;
};

// Splits a target path into the object it names and the last name in it.
bool rva008C6320(BfmeNode1220 *scope, BfmeNode1220 *context, const BfmeStrVKI *path,
	BfmeNode1220 **selected, BfmeStrVKI *key);

class Rva008CF740Value;
class Rva008CF740
{
public:
	void run(Rva008CF740Value *context, Rva008CF740Value *function, int argumentCount);
};

class BfmeR1226
{
public:
	void bfmeLine1226(char *name);
};

class BfmeNodeDX;

struct BfmePickWorld1284;
extern BfmePickWorld1284 *g_bfmeHolderBU;

class AptValue;

struct Rva008AE770Stack
{
	__forceinline BfmeNode1220 *top() { return (BfmeNode1220 *)m_items[m_count - 1]; }
	__forceinline void pop()
	{
		BfmeNode1220 *value = top();
		if (!value->marked())
			value->slot04();
		--m_count;
	}

	int m_count;		// 0x01338748
	int m_unknown04;
	AptValue **m_items;		// 0x01338750
};
extern Rva008AE770Stack Rva008AE770TheStack;

void BfmeSlotDispatcher1281::bfmeResolve1281(int group, int slot, void **result, bool *handled)
{
	*result = 0;
	*handled = false;
	if (!m_root)
		return;
	if (slot != 0)
		return;

	const EAStringC *const g_bfmeRouteKeys1282 = bfmeObjDAE;
	const EAStringC *key;
	switch (group)
	{
	case 14: key = &g_bfmeRouteKeys1282[19]; break;
	case 15: key = &g_bfmeRouteKeys1282[3]; break;
	case 1: key = &g_bfmeRouteKeys1282[10]; break;
	case 2: key = &g_bfmeRouteKeys1282[13]; break;
	default: return;
	}

	BfmeNode1220 *scope = m_root->m_focus;
	Rva008BC3E0Scope *state = scope->m_scope;
	BfmeNode1220 *value = (BfmeNode1220 *)state->table()->bfmeFind1285((int)key);
	if (!value)
		return;

	if ((value->kind() == 1 || value->kind() == 42) && !value->invalid())
	{
		BfmeStrVKI name;
		BfmeNode1220 *resolved;
		int type = value->kind();
		BfmeNode1220 *stringValue = type == 1 ? value : value->m_target;
		rva008C6320(scope, 0, &stringValue->m_text, &resolved, &name);
		if (resolved)
		{
			if (name.length() == 0 && resolved->accepts())
			{
				*result = resolved;
			}
			else if (name.length() > 0 && resolved->hasTable())
			{
				BfmeNode1220 *found = (BfmeNode1220 *)resolved->m_scope->table()->bfmeFind1285((int)&name);
				if (found)
					value = found;
			}
		}
	}

	if (value->kind() == 10 && !value->invalid())
	{
		// Both arms make the same call. Retail has the pushes and the receiver
		// in the order that the compiler gives to two merged tails.
		if (value->slot4C() == 1)
			((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)scope,
				(Rva008CF740Value *)value, 0);
		else
			((Rva008CF740 *)&Rva008AE770TheStack)->run((Rva008CF740Value *)scope,
				(Rva008CF740Value *)value, 0);
		((BfmeR1226 *)&Rva008AE770TheStack)->bfmeLine1226("_handleFocusButton");

		value = Rva008AE770TheStack.top();
		if (value->kind() >= 12 && value->kind() <= 19 && !value->invalid())
		{
			value->slot00();
			Rva008AE770TheStack.pop();
		}
		else
		{
			Rva008AE770TheStack.pop();
			*handled = true;
			return;
		}
	}
	else
	{
		value->slot00();
	}

	if (value->accepts() && !((Gen_008A0C30 *)g_bfmeHolderBU)->bfmeAllows((BfmeNodeDX *)value))
		*result = value;
	value->slot04();
}

// BfmeSlotDispatcher1281::bfmeDispatchDirect1281 (retail 0x008BB720, 1679 B).
// Identity: the matched caller bfmeRouteEncoded1281 (AptInput.cpp, 0x008BCCC0)
// calls it for encoded kind 0, and symbols.csv pins the name at 0x008BB720.
// Member names keep their offsets: no layout witness exists for this class.
// The tail blocks are bfmeBroadcast1282 (0x008BAAB0) inlined for modes
// 0x10, 0x20 and 2; the mode 1 broadcast stays an out-of-line call.

class BfmeNodeDX;

class Gen_008D1EB0
{
public:
	bool bfmeIdle() const;
};

class Rva008D1EE0Chain
{
public:
	bool contains(void *node);
};

struct Rva8BB1A0BoundsSource;

struct Rva8BB1A0BoundsCheckThunk
{
	bool contains(Rva8BB1A0BoundsSource *source, void *unused);
};

class BfmeN1034;

struct BfmeRecord1281
{
	int m_mask;
	void *m_payload;
};

struct BfmeAudio1281
{
	char m_padding00[8];
	void *m_handle08;
};

struct BfmeDescriptor1281
{
	char m_padding00[0x34];
	int m_count34;
	BfmeRecord1281 *m_records38;
	BfmeAudio1281 **m_audio3c;
};

struct BfmeNodeInfo1281
{
	char m_padding00[0x0c];
	BfmeDescriptor1281 *m_descriptor0c;
	char m_padding10[8];
	int m_flags18;
	int m_state1c;
	char m_padding20[0x74 - 0x20];
	unsigned char m_flags74;
};

class BfmeD1046
{
public:
	void bfmeReset1046( int value );
};

struct BfmeStateRecord1285
{
	int m_mask;
	int m_value;
	int m_gap08;
	float m_weight;
	char m_gap10[ 0x24 - 0x10 ];
	float m_tail;
	char m_gap28[ 0x44 - 0x28 ];
};

struct BfmeStateDescriptor1285
{
	char m_gap00[ 0x2c ];
	int m_count;
	BfmeStateRecord1285 *m_records;
};

struct BfmeNodeState1285
{
	char m_gap00[ 0x0c ];
	BfmeStateDescriptor1285 *m_descriptor;
	char m_gap10[ 0x1c - 0x10 ];
	int m_state;
	BfmeD1046 m_slot;
};

class BfmeSubmitter1283
{
public:
	void bfmeSubmit1283( int a0, int a1, int a2, int a3, int a4, int a5,
		int a6, float *weight, int a8, int a9, int a10, int a11 );
};

struct BfmeEntry1282;
struct BfmePickNode1284;

class BfmeNodeDX
{
public:
	virtual void bfmeAttach1281();
	virtual void bfmeRelease1281();

	bool bfmeEmit1281(int mode, void *tail, int flag);

	unsigned int m_flags04;
	char m_padding08[0x44];
	BfmeEntrySource1282 *m_source4c;
	BfmeNodeInfo1281 *m_info50;
};

// BfmeOtherLP and BfmeThingLP are real classes (defined in
// game/GameEngine/Source/Common/BfmeTwoHundredThirtyTwo.cpp); no header declares
// them, so name the callee by its defining spelling with a declaration-only
// slice: this body only calls bfmePushLP, never a layout.
class BfmeOtherLP;

// Gate debt ?g_bfmeRouteTable1282@@3PAUBfmeRoute1281@@A: reference BfmeRoute1285.

typedef BfmeRoute1285 BfmeRoute1281;

class AptValue;

// Retail 0x013377D8: use the existing data owner; retain the local pointee view.
extern AptValue *g_bfmeFallbackDB;
extern BfmeRoute1285 g_bfmeRouteTable1282[7];

// The play callback cell 0x01337884 is defined as g_bfmeSlot19VB.

static inline bool bfmeBit15Clear(const BfmeNodeDX *node)
{
	return (static_cast<unsigned char>(~(node->m_flags04 >> 15)) & 1) != 0;
}

void BfmeSlotDispatcher1281::bfmeDispatchDirect1281(unsigned int encoded)
{
	BfmeNodeDX *selected = reinterpret_cast<BfmeNodeDX *>(g_bfmeFallbackDB);
	int visited = 0;
	int index;
	for (index = 0; index < 512; ++index) {
		if (visited == m_secondaryCount)
			break;
		BfmeNodeDX *entry = m_secondary[index];
		if (entry == 0 || reinterpret_cast<Gen_008A0C30 *>(g_bfmeHolderBU)->bfmeAllows(entry))
			continue;
		unsigned int flags = entry->m_flags04;
		if ((flags & 0x3f) != 0xf || (static_cast<unsigned char>(~(flags >> 15)) & 1) != 0)
			entry->bfmeEmit1281(8, (void *)encoded, 1);
		if ((bfmeBit15Clear(m_node125c) || m_flag1264 == true) &&
			reinterpret_cast<Gen_008D1EB0 *>(entry)->bfmeIdle()) {
			flags = entry->m_flags04;
			if ((((flags & 0x3f) == 0xf &&
				  (static_cast<unsigned char>(~(flags >> 15)) & 1) == 0 &&
				  (entry->m_info50->m_flags74 & 8) != 0) ||
				 reinterpret_cast<BfmeNode1220 *>(entry)->bfmeAllows1220()) &&
				reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(reinterpret_cast<Rva8BB1A0BoundsSource *>(entry), (void *)encoded)) {
				if (bfmeBit15Clear(selected) ||
					(!reinterpret_cast<Rva008D1EE0Chain *>(entry)->contains(selected) &&
					 reinterpret_cast<Rva008D1FB0 *>(entry)->method(selected)))
					selected = entry;
			}
		}
		++visited;
	}

	m_node1268 = selected;
	if (!bfmeBit15Clear(m_node125c)) {
		if (!bfmeBit15Clear(m_node1260) && !reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(reinterpret_cast<Rva8BB1A0BoundsSource *>(m_node125c), (void *)encoded)) {
			m_node125c->bfmeEmit1281(0x10000, (void *)encoded, 1);
			m_node1260 = reinterpret_cast<BfmeNodeDX *>(g_bfmeFallbackDB);
		} else if (bfmeBit15Clear(m_node1260) && reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(reinterpret_cast<Rva8BB1A0BoundsSource *>(m_node125c), (void *)encoded)) {
			m_node125c->bfmeEmit1281(0x8000, (void *)encoded, 1);
			m_node1260 = m_node125c;
		}
	}

	if (!bfmeBit15Clear(selected) && selected != m_node1260) {
		BfmeNodeDX *previous = m_node1260;
		if (!bfmeBit15Clear(previous) && previous != m_node125c)
			previous->bfmeEmit1281(0x4000, (void *)encoded, 1);
		m_node1260 = selected;
		selected->bfmeEmit1281(0x2000, (void *)encoded, 1);
	} else if (!bfmeBit15Clear(m_node1260) && selected != m_node1260 &&
			   bfmeBit15Clear(m_node125c) && !reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(reinterpret_cast<Rva8BB1A0BoundsSource *>(m_node1260), (void *)encoded)) {
		m_node1260->bfmeEmit1281(0x4000, (void *)encoded, 1);
		m_node1260 = reinterpret_cast<BfmeNodeDX *>(g_bfmeFallbackDB);
	}

	m_group1274 = encoded >> 17;
	m_slot1278 = (encoded >> 2) & 0x7fff;
	BfmeNodeDX *picked = reinterpret_cast<BfmeNodeDX *>(
		reinterpret_cast<BfmePicker1284 *>(this)->bfmePick1284(m_group1274, m_slot1278));
	if (reinterpret_cast<Gen_008A0C30 *>(g_bfmeHolderBU)->bfmeAllows(picked))
		picked = 0;
	else if (picked != 0)
		picked->bfmeAttach1281();

	if (m_mode1270 != 0) {
		BfmeNodeDX *current = m_node126c;
		if (current != 0 && !bfmeBit15Clear(current)) {
			if (picked != current) {
				if (current->m_info50->m_state1c == 4) {
					reinterpret_cast<BfmeNode1285 *>(current)->bfmeSetState1285(2);
					BfmeNodeDX *entry = m_node126c;
					BfmeDescriptor1281 *descriptor = entry->m_info50->m_descriptor0c;
					for (int record = 0; record < descriptor->m_count34; ++record) {
						BfmeRecord1281 *item = &descriptor->m_records38[record];
						if ((item->m_mask & 0x10) != 0)
							reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
								&item->m_payload,
								reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
								reinterpret_cast<int>(g_bfmeExtra1282));
					}
					if ((entry->m_info50->m_flags18 & 0x10000) != 0) {
						int *route = &g_bfmeRouteTable1282[0].m_index;
						for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
							if ((route[-1] & 0x10000) != 0) {
								BfmeN1034 *node = entry->m_source4c->bfmeGetLookup1282()->bfmeFind1034F(
									(int)&bfmeObjDAE[route[0]]);
								if (node != 0) {
									int code = ((route[1] & 0x7f) << 10) | 5;
									reinterpret_cast<BfmeRouteManager1282 *>( g_bfmeHolderBU )
										->bfmeSubmit1282(entry, node, 0, code);
								}
							}
						}
					}
					bfmeFlush1282();
				}
			} else if (current->m_info50->m_state1c == 2) {
				reinterpret_cast<BfmeNode1285 *>(current)->bfmeSetState1285(4);
				BfmeNodeDX *entry = m_node126c;
				BfmeDescriptor1281 *descriptor = entry->m_info50->m_descriptor0c;
				for (int record = 0; record < descriptor->m_count34; ++record) {
					BfmeRecord1281 *item = &descriptor->m_records38[record];
					if ((item->m_mask & 0x20) != 0)
						reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
							&item->m_payload,
							reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
							reinterpret_cast<int>(g_bfmeExtra1282));
				}
				if ((entry->m_info50->m_flags18 & 0x8000) != 0) {
					int *route = &g_bfmeRouteTable1282[0].m_index;
					for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
						if ((route[-1] & 0x8000) != 0) {
							BfmeN1034 *node = entry->m_source4c->bfmeGetLookup1282()->bfmeFind1034F(
								(int)&bfmeObjDAE[route[0]]);
							if (node != 0) {
								int code = ((route[1] & 0x7f) << 10) | 5;
								reinterpret_cast<BfmeRouteManager1282 *>( g_bfmeHolderBU )
									->bfmeSubmit1282(entry, node, 0, code);
							}
						}
					}
				}
				bfmeFlush1282();
			}
		} else {
			if (picked == 0)
				return;
			if (!bfmeBit15Clear(picked)) {
				BfmeNodeDX *entry = picked;
				BfmeDescriptor1281 *descriptor = entry->m_info50->m_descriptor0c;
				for (int record = 0; record < descriptor->m_count34; ++record) {
					BfmeRecord1281 *item = &descriptor->m_records38[record];
					if ((item->m_mask & 0x20) != 0)
						reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
							&item->m_payload,
							reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
							reinterpret_cast<int>(g_bfmeExtra1282));
				}
				if ((entry->m_info50->m_flags18 & 0x8000) != 0) {
					int *route = &g_bfmeRouteTable1282[0].m_index;
					for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
						if ((route[-1] & 0x8000) != 0) {
							BfmeN1034 *node = entry->m_source4c->bfmeGetLookup1282()->bfmeFind1034F(
								(int)&bfmeObjDAE[route[0]]);
							if (node != 0) {
								int code = ((route[1] & 0x7f) << 10) | 5;
								reinterpret_cast<BfmeRouteManager1282 *>( g_bfmeHolderBU )
									->bfmeSubmit1282(entry, node, 0, code);
							}
						}
					}
				}
				bfmeFlush1282();
			}
		}
	} else if (picked != m_node126c) {
		if (m_node126c != 0 && !bfmeBit15Clear(m_node126c)) {
			reinterpret_cast<BfmeNode1285 *>(m_node126c)->bfmeSetState1285(1);
			BfmeNodeDX *entry = m_node126c;
			BfmeDescriptor1281 *descriptor = entry->m_info50->m_descriptor0c;
			for (int record = 0; record < descriptor->m_count34; ++record) {
				BfmeRecord1281 *item = &descriptor->m_records38[record];
				if ((item->m_mask & 2) != 0)
					reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
						&item->m_payload,
						reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
						reinterpret_cast<int>(g_bfmeExtra1282));
			}
			if ((entry->m_info50->m_flags18 & 0x4000) != 0) {
				int *route = &g_bfmeRouteTable1282[0].m_index;
				for (; (int)route < (int)&g_bfmeRouteTable1282[7].m_index; route += 3) {
					if ((route[-1] & 0x4000) != 0) {
						BfmeN1034 *node = entry->m_source4c->bfmeGetLookup1282()->bfmeFind1034F(
							(int)&bfmeObjDAE[route[0]]);
						if (node != 0) {
							int code = ((route[1] & 0x7f) << 10) | 5;
							reinterpret_cast<BfmeRouteManager1282 *>( g_bfmeHolderBU )
								->bfmeSubmit1282(entry, node, 0, code);
						}
					}
				}
			}
			if (descriptor->m_audio3c != 0 && descriptor->m_audio3c[0] != 0)
				g_bfmePlay1282(descriptor->m_audio3c[0]->m_handle08, 0);
			bfmeFlush1282();
		}
		if (m_node126c != 0)
			m_node126c->bfmeRelease1281();
		m_node126c = picked;
		if (picked == 0)
			return;
		picked->bfmeAttach1281();
		if (!bfmeBit15Clear(picked)) {
			reinterpret_cast<BfmeNode1285 *>(m_node126c)->bfmeSetState1285(2);
			bfmeBroadcast1282(reinterpret_cast<BfmeEntry1282 *>(picked), 1);
		}
	}
	if (picked != 0)
		picked->bfmeRelease1281();
}

// ?bfmeSetState1285@BfmeNode1285@@QAEXH@Z -- retail 0x008D3050 (127 bytes).
// BFME 2 donor: AptCIHLevel006E0B80.cpp / AptCIH::rva006E1F00.
// Preserve the indexed mask test separately from the selected record reference.
// The matched dispatcher above establishes the inherited method spelling.
void BfmeNode1285::bfmeSetState1285(int state)
{
    BfmeNodeState1285 *info = reinterpret_cast<BfmeNodeState1285 *>(m_info50);
    if (state == info->m_state)
        return;
    info->m_state = state;
    info->m_slot.bfmeReset1046(0);
    for (int i = 0; i < info->m_descriptor->m_count; ++i)
    {
        if (info->m_state & info->m_descriptor->m_records[i].m_mask)
        {
            BfmeStateRecord1285 &record = info->m_descriptor->m_records[i];
            ((BfmeSubmitter1283 *)&info->m_slot)->bfmeSubmit1283(
                0, i, record.m_value, 0, (int)this, 0, -1,
                &record.m_tail, (int)&record.m_weight, 0, 0, 0);
        }
    }
}

void BfmeSlotDispatcher1281::bfmePrepare1281(int group, int slot, unsigned int encoded)
{
	BfmeNodeDX *selected = reinterpret_cast<BfmeNodeDX *>(g_bfmeFallbackDB);
	int consumed = 0;
	bool emitted20 = false;
	bool emitted10 = false;
	int visited = 0;
	int index;
	for (index = 0; index < 512; ++index) {
		if (visited == m_secondaryCount)
			break;
		BfmeNodeDX *entry = m_secondary[index];
		if (entry == 0 || reinterpret_cast<Gen_008A0C30 *>(g_bfmeHolderBU)->bfmeAllows(entry))
			continue;
		if (g_bfmeDispatchEnabled1281 != 0 &&
			reinterpret_cast<Gen_008D1EB0 *>(entry)->bfmeIdle()) {
			unsigned int flags = entry->m_flags04;
			if ((((flags & 0x3f) == 0xf &&
				  (static_cast<unsigned char>(~(flags >> 15)) & 1) == 0 &&
				  (entry->m_info50->m_flags74 & 8) != 0) ||
				 reinterpret_cast<BfmeNode1220 *>(entry)->bfmeAllows1220()) &&
				reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(
					reinterpret_cast<Rva8BB1A0BoundsSource *>(entry), (void *)encoded)) {
				if (bfmeBit15Clear(selected) ||
					(!reinterpret_cast<Rva008D1EE0Chain *>(entry)->contains(selected) &&
					 reinterpret_cast<Rva008D1FB0 *>(entry)->method(selected)))
					selected = entry;
			}
		}
		switch (slot) {
		case 1:
			if (group == 0) {
				if (g_bfmeDispatchEnabled1281 != 0) {
					entry->bfmeEmit1281(0x20, (void *)encoded, 1);
					emitted20 = true;
				}
			} else {
				entry->bfmeEmit1281(0x80, (void *)encoded, 0);
			}
			break;
		case 0:
			if (group == 0) {
				if (g_bfmeDispatchEnabled1281 != 0) {
					entry->bfmeEmit1281(0x10, (void *)encoded, 1);
					emitted10 = true;
				}
			} else {
				entry->bfmeEmit1281(0x40, (void *)encoded, 0);
				if (consumed == 0)
					consumed = entry->bfmeEmit1281(0x20000, (void *)encoded, 1);
			}
			break;
		}
		++visited;
	}

	m_node1268 = selected;
	if (emitted20) {
		BfmeNodeDX *current = m_node125c;
		if (!bfmeBit15Clear(current)) {
			if (reinterpret_cast<Rva8BB1A0BoundsCheckThunk *>(this)->contains(
					reinterpret_cast<Rva8BB1A0BoundsSource *>(current), (void *)encoded) && selected == m_node125c)
				m_node125c->bfmeEmit1281(0x800, (void *)encoded, 1);
			else
				m_node125c->bfmeEmit1281(0x1000, (void *)encoded, 1);
			m_flag1264 = true;
		}
	}
	if (emitted10 && !bfmeBit15Clear(selected)) {
		selected->bfmeEmit1281(0x400, (void *)encoded, 1);
		m_node125c = selected;
	}

	if (slot != 0 || consumed != 0)
		return;
	visited = 0;
	for (index = 0; index < 512; ++index) {
		if (visited == m_count14)
			return;
		BfmeNodeDX *entry = m_entries18[index];
		if (entry == 0 || reinterpret_cast<Gen_008A0C30 *>(g_bfmeHolderBU)->bfmeAllows(entry))
			continue;
		BfmeDescriptor1281 *descriptor = entry->m_info50->m_descriptor0c;
		for (int record = 0; record < descriptor->m_count34; ++record) {
			if ((descriptor->m_records38[record].m_mask & 0xfe00) != 0 &&
				group == ((entry->m_info50->m_descriptor0c->m_records38[record].m_mask >> 9) & 0x7f)) {
				reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
					&descriptor->m_records38[record].m_payload,
					reinterpret_cast<BfmeOtherLP *>(entry->m_source4c),
					reinterpret_cast<int>(g_bfmeExtra1282));
				return;
			}
		}
		++visited;
	}
}

class BfmeNodeDX;

struct BfmePickWorld1284;			// retail global 0x013377D8, defined in AptInput.cpp

// the 0x008A0C30 slot's owner is Gen_008A0C30 (functions.csv), not the global's type

void BfmeSlotDispatcher1281::bfmeDispatchVisible1281(int, void *tail)
{
	int visited = 0;
	for (int index = 0; index < 512 && visited != m_secondaryCount; ++index) {
		BfmeNodeDX *entry = m_secondary[index];
		if (entry != 0) {
			if (!reinterpret_cast<Gen_008A0C30 *>(g_bfmeHolderBU)->bfmeAllows(entry)) {
				entry->bfmeEmit1281(0x40, tail, 0);
				++visited;
			}
		}
	}

	visited = 0;
	for (int index = 0; index < 64 && visited != m_count; ++index) {
		BfmeNodeDX *entry = m_slots[index];
		if (entry != 0) {
			bfmeApplySlot1281(entry, 0x40, tail);
			++visited;
		}
	}
}

// BfmeSlotDispatcher1281::bfmeApplySlot1281 (retail 0x008BB200, 468 B).
// Identity: bfmeDispatchVisible1281 above (matched, 0x008BC090) calls it with
// mode 0x40, and symbols.csv pins this address-derived name at 0x008BB200;
// retail ends with ret 0xC at +0x1D1 and INT3 follows.
// For each of the six {mask, key} records at VA 0x012D59D4 whose mask meets
// `mode`, look the key up on the entry (0x0089C290); a live node of type 10
// with bit 15 set is either handed to the route manager (0x008A08F0) as is,
// when the entry already owns it, or cloned for the entry through the 0x34-byte
// headered objects built at 0x008D6290 / 0x008D62F0. The retail unwind map
// proves the clone pair: state 0 frees through operator delete 0x008BA800,
// state 1 through 0x008BA870. No layout witness exists, so members keep their
// offsets. Spellings the bytes decide: `tail` is read through its address
// (retail never keeps it in a register), the 7-bit field is extracted before
// the 8-bit one, the owned-node path is the else arm (retail places it last),
// and each clone arm reloads the detail pointer itself (MSVC hoists the pair
// into EBP but keeps the two submissions apart).

class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);

struct BfmeRouteMask1281
{
	int m_mask;
	int m_key;
};

class BfmeN1034;

class Rva008BA800HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

class Rva008BA870HeaderedDelete
{
public:
	static void operator delete(void *storage, unsigned int size);
};

struct Rva8CE5C0Detail
{
	int m_unused00;
	int m_value04;
};

class Rva8CE5C0Value
{
public:
	virtual void addRef();
	virtual void release();
	virtual void slot02(); virtual void slot03(); virtual void slot04();
	virtual void slot05(); virtual void slot06(); virtual void slot07();
	virtual void slot08(); virtual void slot09(); virtual void slot10();
	virtual void slot11(); virtual void slot12(); virtual void slot13();
	virtual void slot14(); virtual void slot15(); virtual void slot16();
	virtual void slot17(); virtual void slot18();
	virtual int kind4C();

	unsigned m_flags;
	char m_gap08[0x18];
	int m_value20;
	int m_value24;
	void *m_owner28;
	char m_gap2c[4];
	Rva8CE5C0Detail *m_detail30;
};

// 0x34-byte clones; operator new is the headered allocator inlined
// (out-of-line copy at 0x008BA840).
class Rva8CE5C0Object : public Rva8CE5C0Value, public Rva008BA800HeaderedDelete
{
public:
	Rva8CE5C0Object(void *record, Rva8CE5C0Value *top, int property, void *context);
	__forceinline static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
};

class Rva008D62F0Object : public Rva8CE5C0Value, public Rva008BA870HeaderedDelete
{
public:
	Rva008D62F0Object(void *record, Rva8CE5C0Value *top, int property, void *context);
	__forceinline static void *operator new(unsigned int bytes)
	{
		char *raw = (char *)Rva008C5D70Alloc(bytes + 8);
		char *block = raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
};

void BfmeSlotDispatcher1281::bfmeApplySlot1281(void *entry, int mode, void *tail)
{
	// BFME 2 AptInput.cpp uses 0x80000 for the last mask and BFME 1 uses 0x40000.
	static BfmeRouteMask1281 eventNames[6] = {
		{ 0x80, 0x6A }, { 0x40, 0x69 }, { 0x10, 0x6C },
		{ 0x20, 0x6E }, { 0x08, 0x6D }, { 0x40000, 0x6F }
	};

	for (int *key = &eventNames[0].m_key; (int)key < (int)&eventNames[0].m_key + (int)sizeof(eventNames); key += 2) {
		if ((key[-1] & mode) == 0)
			continue;
		Rva8CE5C0Value *node = (Rva8CE5C0Value *)((BfmeNode1220 *)entry)->bfmeTest1220(
			(int *)&bfmeObjDAE[*key], 0);
		if (node == 0)
			continue;
		unsigned flags = node->m_flags;
		if ((flags & 0x8000) == 0 || (flags & 0x3f) != 10 ||
			((unsigned char)~(flags >> 15) & 1) != 0)
			continue;

		unsigned raw = *(unsigned *)&tail;
		unsigned bits = (raw >> 10) & 0x7f;
		unsigned type = (raw >> 2) & 0xff;
		int routeValue = 0;
		if (type == 1 && (bits & 7) != 0) {
			Rva8CE5C0Detail *info = node->m_detail30;
			routeValue = info->m_value04;
		}

		if (node->m_owner28 != entry) {
			Rva8CE5C0Detail *detail;
			if (node->kind4C() == 1) {
				detail = node->m_detail30;
				Rva8CE5C0Object *copy = new Rva8CE5C0Object(detail,
					(Rva8CE5C0Value *)node->m_value20, node->m_value24, entry);
				copy->m_flags = (copy->m_flags & 0xffffc07f) | 0x40;
				((BfmeRouteManager1282 *)g_bfmeHolderBU)->produce(entry, (BfmeN1034 *)copy, routeValue, (int)tail);
			} else {
				detail = node->m_detail30;
				Rva008D62F0Object *copy = new Rva008D62F0Object(detail,
					(Rva8CE5C0Value *)node->m_value20, node->m_value24, entry);
				copy->m_flags = (copy->m_flags & 0xffffc07f) | 0x40;
				((BfmeRouteManager1282 *)g_bfmeHolderBU)->produce(entry, (BfmeN1034 *)copy, routeValue, (int)tail);
			}
		} else {
			((BfmeRouteManager1282 *)g_bfmeHolderBU)->produce(entry, (BfmeN1034 *)node, 0, (int)tail);
		}
	}
}

// ?bfmeMirror1281@BfmeSlotDispatcher1281@@QAEXHHI@Z
//
// Retail 0x008BC120 (552 bytes of code, then a five entry jump table at
// 0x008BC348): sends one mouse event to every live Apt slot. Button presses go
// on as events 0x10 and 0x20 for group 0. Wheel events 3 and 4 set the scroll
// variable on the slot that has the focus when it is a scrollable kind, and are
// passed on as event 0x40000 otherwise. The Apt integer comes from the pooled
// constructor at 0x008A11E0, inlined here.

#include "../../../GameEngine/Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?bfmeBump@Gen_008991B0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?release@Rva00899560Value@@UAEXXZ")() throw(...);
extern "C" void __identifier("??_GMemoryPoolObject@@MAEPAXI@Z")() throw(...);
extern "C" void __identifier("??_GRva008A11A0SizedDeleting@@UAEPAXI@Z")() throw(...);
extern "C" void __identifier("?Init@CComModule@@QAEJPAX0@Z")() throw(...);
extern "C" void __identifier("?Rva008918B0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?Rva008918C0Noop@@YAXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008918A0@@QAEXXZ")() throw(...);
extern "C" void __identifier("?apply@Rva008D2A10@@QAEXXZ")() throw(...);
extern "C" void __identifier("?body@Rva00891860Body@@QAEXH@Z")() throw(...);
extern "C" void __identifier("?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z")() throw(...);
extern "C" void __identifier("?invoke@Rva00891810Object@@QAEXXZ")() throw(...);
extern "C" void __identifier("?link@Rva008D2A20Node@@QAEXXZ")() throw(...);
extern "C" void __identifier("?returnFalse@Rva00891890Object@@QAE_NHHH@Z")() throw(...);
extern "C" void __identifier("?value@Rva00891830False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891840Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891850Zero@@QBEHXZ")() throw(...);
extern "C" void __identifier("?value@Rva00891870False@@QBE_NXZ")() throw(...);
extern "C" void __identifier("?value@Rva008A1180Zero@@QBEHXZ")() throw(...);

struct Rva008D2A30Node
{
	void *m_vtable;
	unsigned int m_flags;
};

struct Rva00899560Pool
{
	int m_capacity;
	int m_count;
	Rva008D2A30Node **m_items;

	__forceinline void addPooled(Rva008D2A30Node *node)
	{
		if (m_count >= m_capacity)
			node->m_flags &= 0xbfffffff;
		else
		{
			m_items[m_count] = node;
			++m_count;
		}
	}
};

// Free list head of the pooled integers.
class Rva008D2A10;
extern "C" Rva008D2A10 *__identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A");
#define g_rva008D2A10 __identifier("?Rva008D29C0Head@@3PAURva008D29C0Node@@A")
extern "C" Rva00899560Pool *__identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A");
#define g_rva8CD130IdleHook __identifier("?g_rva01337810GcRoots@@3PAURva00899560Pool@@A")
extern void *(*Rva008C5D70Alloc)(unsigned int bytes);

struct Rva00899560Value
{
	unsigned int m_flags;

	__declspec(dllimport) __forceinline Rva00899560Value(int type)
	{
		unsigned int flags = (((m_flags & ~63) | type) & 0xf000803f) | 0x8000;
		m_flags = flags | 0x40000000;
		g_rva8CD130IdleHook->addPooled((Rva008D2A30Node *)this);
	}
#include "Rva00899560ValueSlots.inl"
};

struct Rva008A1110Value : Rva00899560Value
{
	union
	{
		Rva008A1110Value *m_next;
		int m_value;
	};

	__declspec(dllimport) __forceinline Rva008A1110Value(int value) : Rva00899560Value(7), m_value(value) {}
	void *operator new(unsigned int bytes) { return Rva008C5D70Alloc(bytes); }
	BFME_TABLE_SLOT( tableSlot02, Rva00899560Value, "?link@Rva008D2A20Node@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot03, Rva00899560Value, "?value@Rva008A1180Zero@@QBEHXZ" )
	BFME_TABLE_SLOT( tableSlot04, Rva00899560Value, "?getAiFreeToExit@AIUpdateInterface@@UBE?AW4AIFreeToExitType@@PBVObject@@@Z" )
	BFME_TABLE_SLOT( tableSlot12, Rva00899560Value, "?apply@Rva008D2A10@@QAEXXZ" )
	BFME_TABLE_SLOT( tableSlot13, Rva00899560Value, "??_GRva008A11A0SizedDeleting@@UAEPAXI@Z" )
};

class AptInteger
{
public:
	static __forceinline Rva008A1110Value *Create(int value)
	{
		Rva008A1110Value *object;
		if (g_rva008D2A10)
		{
			object = (Rva008A1110Value *)g_rva008D2A10;
			g_rva008D2A10 = (Rva008D2A10 *)object->m_next;
			g_rva8CD130IdleHook->addPooled((Rva008D2A30Node *)object);
			object->m_value = value;
			return object;
		}
		return new Rva008A1110Value(value);
	}
};

class Rva008A0F20Header
{
public:
	int isKind0F() const;
	void *vptr;
	unsigned int flags;
};

class Rva008AF650Object;
class AptValue;
bool rva008AF650Implementation(Rva008AF650Object *, BfmeStrVKI *, AptValue *);

void BfmeSlotDispatcher1281::bfmeMirror1281(int group, int slot, unsigned int encoded)
{
	int visited = 0;
	for (int index = 0; index < 64; ++index)
	{
		if (visited == field924)
			break;
		Rva008A0F20Header *entry = field928[index];
		if (entry)
		{
			switch (slot)
			{
			case 0:
				if (group == 0)
					bfmeApplySlot1281(entry, 0x10, (void *)encoded);
				break;
			case 1:
				if (group == 0)
					bfmeApplySlot1281(entry, 0x20, (void *)encoded);
				break;
			case 3:
			case 4:
			{
				unsigned int flags = entry->flags;
				int kind = flags & 63;
				if (kind >= 12 && kind <= 19 && !((unsigned char)~(flags >> 15) & 1) &&
					(unsigned char)entry->isKind0F())
				{
					if (field1268 == entry)
					{
						int amount = group;
						if (slot == 4)
							amount = -amount;
						Rva008A1110Value *integer = AptInteger::Create(amount);
						BfmeStrVKI name("scroll");
						rva008AF650Implementation((Rva008AF650Object *)entry, &name, (AptValue *)integer);
					}
				}
				else
					bfmeApplySlot1281(entry, 0x40000, (void *)encoded);
				break;
			}
			}
			++visited;
		}
	}
}
