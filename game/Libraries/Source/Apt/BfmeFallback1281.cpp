// cl: /O2 /DNDEBUG /DWIN32 /D_WINDOWS /MD
// 0x008BC710 (1,444 bytes with its switch tables): BfmeSlotDispatcher1281's fallback for
// a key no slot handled. It drives keyboard and pad navigation over Apt buttons: the
// four directions move the focus to the nearest button, key 0 presses and releases the
// focused one. Only caller: bfmeRouteEncoded1281 (0x008BCCC0, AptInput.cpp).

struct BfmeAudio1282
{
	char m_padding00[8];
	void *m_handle08;
};

struct BfmeRecord1282
{
	int m_mask;
	void *m_payload;
};

struct BfmeDescriptor1282
{
	char m_padding00[0x34];
	int m_count34;
	BfmeRecord1282 *m_records38;
	BfmeAudio1282 **m_audio3c;
};

struct BfmeNodeInfo1285
{
	char m_padding00[0x0c];
	BfmeDescriptor1282 *m_descriptor0c;
	char m_padding10[8];
	int m_flags18;
	int m_kind1c;
};

struct BfmeNode1285
{
	virtual void bfmeAttachVirtual1285();
	virtual void bfmeReleaseVirtual1285();

	unsigned int m_flags04;
	char m_padding08[0x44];
	BfmeNode1285 *m_next4c;
	BfmeNodeInfo1285 *m_info50;

	void bfmeSetState1285(int state);
};

struct BfmeRoute1285
{
	int m_mask;
	int m_index;
	int m_code;
};

class BfmeOtherLP;
class BfmeThingLP
{
public:
	void bfmePushLP(void *what, BfmeOtherLP *other, int note);
};

class Gen_008C41D0
{
public:
	int bfmeValue() const;
};

class BfmeTab1024
{
public:
	int bfmeFind1024(int key);
};

class BfmeN1034;
class BfmeRouteManager1282
{
public:
	void bfmeSubmit1282(void *entry, BfmeN1034 *node, int zero, int encoded);
};

class Rva008A1940Queue
{
public:
	void flush();
};

class BfmeBroadcast1285
{
public:
	void bfmeAdvance1285();
};

struct BfmeEntry1282;
class BfmeBroadcast1282
{
public:
	void bfmeBroadcast1282(BfmeEntry1282 *entry, int mode);
};

BfmeNode1285 *bfmeFindDirectional1285(int direction, BfmeNode1285 *current, BfmeNode1285 *reference);

extern struct BfmePickWorld1284 *g_bfmeHolderBU;
extern void *g_bfmeExtra1282;
extern BfmeRoute1285 g_bfmeRouteTable1282[7];
extern "C" int __identifier("bfmeObjDAE")[1];
#define g_bfmeRouteKeys1282 __identifier("bfmeObjDAE")
// The play callback cell 0x01337884 is defined as g_bfmeSlot19VB.
extern void (*g_bfmeSlot19VB)();
#define g_bfmePlay1282 ((void (__cdecl *)(void *, int))g_bfmeSlot19VB)

class BfmeSlotDispatcher1281
{
public:
	void bfmeFallback1281(void *result, int group, int slot);

private:
	// The body of bfmeBroadcast1282 (0x008BAAB0), expanded in line for a fixed mode.
	__forceinline void broadcast(BfmeNode1285 *entry, int mode)
	{
		BfmeDescriptor1282 *descriptor = entry->m_info50->m_descriptor0c;
		for (int index = 0; index < descriptor->m_count34; ++index) {
			BfmeRecord1282 *record = &descriptor->m_records38[index];
			if ((record->m_mask & mode) != 0)
				reinterpret_cast<BfmeThingLP *>(this)->bfmePushLP(
					&record->m_payload,
					reinterpret_cast<BfmeOtherLP *>(entry->m_next4c),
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
					int node = reinterpret_cast<BfmeTab1024 *>(
						reinterpret_cast<Gen_008C41D0 *>(entry->m_next4c)->bfmeValue())
							->bfmeFind1024((int)&g_bfmeRouteKeys1282[route[0]]);
					if (node != 0) {
						int encoded = ((route[1] & 0x7f) << 10) | 5;
						reinterpret_cast<BfmeRouteManager1282 *>(g_bfmeHolderBU)
							->bfmeSubmit1282(entry, reinterpret_cast<BfmeN1034 *>(node), 0, encoded);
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
		reinterpret_cast<Rva008A1940Queue *>(this)->flush();
	}

	char pad[0x1240];
	BfmeNode1285 *m_owner1240;
	char pad1244[0x28];
	BfmeNode1285 *m_current126c;
	volatile int m_pressed1270;		// the first of two stores in a row survives in retail
};

void BfmeSlotDispatcher1281::bfmeFallback1281(void *result, int group, int slot)
{
	BfmeNode1285 *&node = reinterpret_cast<BfmeNode1285 *&>(result);

	switch (group) {
	case 1:
	case 2:
	case 14:
	case 15:
		if (m_pressed1270 == 0 && slot == 0) {
			reinterpret_cast<BfmeBroadcast1285 *>(this)->bfmeAdvance1285();
			if (m_current126c != 0) {
				if (node == 0) {
					node = bfmeFindDirectional1285(group, m_current126c->m_next4c, m_current126c);
				} else {
					unsigned int flags = node->m_flags04;
					if (((flags & 0x3f) == 13 && (static_cast<unsigned char>(~(flags >> 15)) & 1) == 0) ||
						((flags & 0x3f) == 18 && (static_cast<unsigned char>(~(flags >> 15)) & 1) == 0))
						node = bfmeFindDirectional1285(group, node, 0);
				}
				if (node != 0) {
					m_current126c->bfmeSetState1285(1);
					node->bfmeSetState1285(2);
					broadcast(m_current126c, 2);
					reinterpret_cast<BfmeBroadcast1282 *>(this)->bfmeBroadcast1282(
						reinterpret_cast<BfmeEntry1282 *>(node), 1);
					if (m_current126c != 0)
						m_current126c->bfmeReleaseVirtual1285();
					m_current126c = node;
					node->bfmeAttachVirtual1285();
				}
			}
		}
		break;

	case 0:
		if (m_current126c == 0) {
			bool pressed = slot == 0;
			m_pressed1270 = pressed;
			m_pressed1270 = slot != 1;
			return;
		}
		if (m_pressed1270 == 0 && slot == 0) {
			m_pressed1270 = 1;
			m_current126c->bfmeSetState1285(4);
			broadcast(m_current126c, 4);
		}
		if (m_pressed1270 != 0 && slot == 1) {
			m_pressed1270 = 0;
			if (m_current126c->m_info50->m_kind1c == 2) {
				m_current126c->bfmeSetState1285(1);
				broadcast(m_current126c, 0x40);
				if (m_current126c != 0) {
					m_current126c->bfmeSetState1285(2);
					if (m_owner1240 == m_current126c->m_next4c)
						broadcast(m_current126c, 8);
					else
						reinterpret_cast<BfmeBroadcast1282 *>(this)->bfmeBroadcast1282(
							reinterpret_cast<BfmeEntry1282 *>(m_current126c), 1);
				}
			} else {
				m_current126c->bfmeSetState1285(2);
				broadcast(m_current126c, 8);
			}
		}
		break;
	}
}
