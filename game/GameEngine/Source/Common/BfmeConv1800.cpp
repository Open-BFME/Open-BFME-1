class BfmeThingQZ
{
public:
	void bfmeGoQZ(void);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0003c740@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeGoQZ@BfmeThingQZ@@QAEXXZ=?j_0003c740@@YAXXZ")
};

void j_0002fc7a(); // ILT to 0x1f8ab0
typedef BfmeThingQZ * (__cdecl *Call)(void *);

class BfmeOwnerQZ
{
public:
	void bfmeRunQZ(void);

	unsigned char m_bfmeHeadQZ[8];
	void *m_bfmeKeyQZ;
};

void BfmeOwnerQZ::bfmeRunQZ(void)
{
	void *key = m_bfmeKeyQZ;
	BfmeThingQZ *thing = reinterpret_cast<Call>(&j_0002fc7a)(key);

	if (thing)
		thing->bfmeGoQZ();
}
