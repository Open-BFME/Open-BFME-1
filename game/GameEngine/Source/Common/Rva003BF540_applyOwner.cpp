// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
//
// Rva003BF540::applyOwner, retail 0x003BF190, 444 bytes.
//
// Identity: reviewed ILT 0x00025798 and the three calls from the matched
// Rva003BF540::run at 0x003BF3C0. The body forwards the node to
// Rva003BF540::run(arg) (0x003BF010), then under the same gates run uses
// (campaign open, allowed, not disabled, none ready, a control bar) looks the
// node's name (0x003A4390, the string at node +0x04) up in the game logic
// (0x00383890), builds a label from it (0x003870F0), appends "Army" unless the
// node byte at +0x44 is set, fetches the label's text through GameText slot 9
// when the label is non-empty, and hands a temporary 12-byte message (ctor
// 0x003BD700, dtor 0x003BD770) to the control bar (0x004C15D0).
//
// An empty label still posts the message, with empty text: retail's isEmpty
// branch jumps past the fetch straight to the message construction.

#include "ascii_string.h"
#include "unicode_string.h"

inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::~UnicodeString()
{
	((StringBase<unsigned short> *)this)->releaseBuffer();
}
inline UnicodeString &UnicodeString::operator=(const UnicodeString &other)
{
	((StringBase<unsigned short> *)this)->set(
		*(const StringBase<unsigned short> *)&other);
	return *this;
}

// The singleton at 0x012F706C is retail's ?g_bfmeGameCW@@3PAVBfmeGameCW@@A
// (dir32_addresses.csv). Preserve the global declaration and use the native
// campaign predicate view for the call through ILT 0x000485D1.
class BfmeGameCW;

class Rva0060D480CampaignGate
{
public:
	bool isOpen() const;
};

// Retail 0x012F706C is ?TheLivingWorldManager@@3PAVLivingWorldManager@@A (data_rows.csv,
// LivingWorld/LivingWorldManager.cpp); g_bfmeGameCW was only a pin.
class LivingWorldManager;
extern LivingWorldManager *TheLivingWorldManager;
#define g_bfmeGameCW ( *(BfmeGameCW **)&TheLivingWorldManager )

class Gen_00609320
{
public:
	int bfmeDisabled() const;
};

// Retail 0x012F7048 is ?g_rva012F7048LivingWorld@@3PAVRva006092D0State@@A (data_rows.csv,
// GameClient/LivingWorld.cpp); g_bfmeStateDF was only a pin.
class Rva006092D0State;
extern Rva006092D0State *g_rva012F7048LivingWorld;
#define g_bfmeStateDF ( *(Gen_00609320 **)&g_rva012F7048LivingWorld )

class Rva003BF010Arg;

// 0x003A4390: return by value the string member at +4; matched as
// ?getName@Rva003A4390Owner@@QAE?AVAsciiString@@XZ (Rva003A4390NameGetter.cpp).
class Rva003A4390Owner
{
public:
	AsciiString getName();
};

class Gen003BD7D0Node : public Rva003A4390Owner
{
public:

	char m_pad00[0x44];
	bool m_at44;
};

struct Rva00367E30Logic
{
	AsciiString rva003870f0(const AsciiString &name);
};

// The real GameLogic singleton (VA 0x012F0898), reached through this TU's own
// view of the object.
class GameLogic;
extern GameLogic *TheGameLogic;

// Retail reaches 0x00383890 (findByField10) through ILT 0x00045C87; nothing
// defines a Rva00367E30Logic::rva00383890 symbol.
extern "C" void __identifier("?invoke@Rva00383890@@QAEXXZ")();

// The ledger claims 0x003BD700 as Rva003BD700's constructor and 0x003BD770 as
// Rva003BD770's destructor; retail pairs them on one frame slot here, so the
// temporary is an Rva003BD700 whose destruction routes through the claimed
// destructor. vptr, wide string at +4, int at +8 (sizeof 12).
class UnicodeString;

class Rva003BD770
{
public:
	~Rva003BD770();
};

class Rva003BD700
{
public:
	Rva003BD700(const UnicodeString &s, int n);
	~Rva003BD700()
	{
		((Rva003BD770 *)this)->~Rva003BD770();
	}

private:
	void *m_at00;
	void *m_at04;
	int m_at08;
};

struct BfmeMsgDN;

class ControlBar
{
public:
	void bfmeShowDN(BfmeMsgDN *msg);
};

extern ControlBar *TheControlBar;

class GameTextInterface
{
public:
	virtual void vfn00();
	virtual void vfn01();
	virtual void vfn02();
	virtual void vfn03();
	virtual void vfn04();
	virtual void vfn05();
	virtual void vfn06();
	virtual void vfn07();
	virtual void vfn08();
	virtual UnicodeString fetch(AsciiString label, bool *exists = 0);
};

extern GameTextInterface *TheGameText;

// ILT 0x00025A77 targets the ledger-owned 0x003BED00 predicate.
class Rva003BDEC0
{
public:
	bool allowed();
};

// ILT 0x0000EA7F targets the native readiness scan at 0x003BD830.
class Rva003BD830Owner
{
public:
	bool anyReady() const;
};

class Rva003BF540
{
public:
	void run(Rva003BF010Arg *arg);
	void applyOwner(Gen003BD7D0Node *owner);
};

void Rva003BF540::applyOwner(Gen003BD7D0Node *owner)
{
	run((Rva003BF010Arg *)owner);

	if (owner == 0
		|| !reinterpret_cast<Rva0060D480CampaignGate *>(g_bfmeGameCW)->isOpen() || !reinterpret_cast<Rva003BDEC0 *>(this)->allowed()
		|| static_cast<unsigned char>(g_bfmeStateDF->bfmeDisabled()) || reinterpret_cast<Rva003BD830Owner *>(this)->anyReady() || TheControlBar == 0)
		return;

	typedef int (Rva00367E30Logic::*FindFn)(const AsciiString &name);
	union { void (*fn)(); FindFn call; } find = { __identifier("?invoke@Rva00383890@@QAEXXZ") };
	int id = (((Rva00367E30Logic *)TheGameLogic)->*find.call)(owner->getName());
	if (id < 0)
		return;

	AsciiString label = ((Rva00367E30Logic *)TheGameLogic)->rva003870f0(owner->getName());
	if (!owner->m_at44)
		label += "Army";

	UnicodeString text;
	if (!label.StringBase<char>::isEmpty())
		text = TheGameText->fetch(label);

	TheControlBar->bfmeShowDN((BfmeMsgDN *)&static_cast<const Rva003BD700 &>(
		Rva003BD700(*(const UnicodeString *)&text, id)));
}
