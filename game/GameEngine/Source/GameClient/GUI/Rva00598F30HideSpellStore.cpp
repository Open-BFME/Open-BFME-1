// cl: /DNDEBUG /DWIN32 /MD /EHsc
//
// Hides the purchase-science window, retail 0x00598F30 (47 bytes). Its own name
// is unknown. A free function: 0x0049FFA8 (setControlBarSchemeByPlayer), 0x004A2307, 0x0050E9B4
// and 0x00569A6A reach it through ILT 0x0003576F without loading ecx, and
// ControlBar::hidePurchaseScience at 0x0049D0A0 is a jump to it.

// The BFME purchase-science path uses these singleton slots directly.  The
// ZH declarations describe a different window and Shell layout, so the
// retail offsets stay local to this recovered body.
struct BfmePurchaseScienceWindowView
{
	char m_pad000[0x254];
	unsigned char m_hidden;
};

class BfmeAptScreenSpellStore;
extern BfmeAptScreenSpellStore *g_purchaseScienceWindow;
class Shell;
extern Shell *TheShell;

struct BfmeShellStateView
{
	char m_pad000[0x50];
	unsigned char m_isShellActive;
};

// ILT 0x000290D2 -> 0x00465B80, matched ?apply@Rva00465B80@@QAEXXZ (sets the
// byte at +0x1AC to 1), called on the window manager at 0x012F19E8.
class Rva00465B80
{
public:
	void apply();
};
class WindowManager;
extern WindowManager *g_rva012F19E8WindowManager;

__declspec(noinline) void rva00598F30( void );

// Retail's incremental-link entry at 0x0003576F, a jump to the body below.
void j_0003576f_rva00598F30( void )
{
	rva00598F30();
}

void rva00598F30( void )
{
	BfmePurchaseScienceWindowView *purchaseWindow =
		reinterpret_cast<BfmePurchaseScienceWindowView *>(reinterpret_cast<int &>(g_purchaseScienceWindow));
	if(purchaseWindow == 0 || purchaseWindow->m_hidden)
		return;
	purchaseWindow->m_hidden = true;
	reinterpret_cast<BfmeShellStateView *>(TheShell)->m_isShellActive = true;
	((Rva00465B80 *)g_rva012F19E8WindowManager)->apply();
}
