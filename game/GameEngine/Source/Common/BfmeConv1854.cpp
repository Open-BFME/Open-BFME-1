class BfmeStateXV
{
public:
	char bfmeKindXV();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00012e3b@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeKindXV@BfmeStateXV@@QAEDXZ=?j_00012e3b@@YAXXZ")
};

class BfmeThingXV
{
public:
	virtual void bfmeT0XV();
	virtual void bfmeT1XV();
	virtual void bfmeT2XV();
	virtual void bfmeT3XV();
	virtual void bfmeT4XV();
	virtual void bfmeT5XV();
	virtual void bfmeT6XV();
	virtual void bfmeT7XV();
	virtual void bfmeT8XV();
	virtual void bfmeT9XV();
	virtual BfmeStateXV *bfmeStateXV();

	void bfmeStartXV();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ae5f@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStartXV@BfmeThingXV@@QAEXXZ=?j_0002ae5f@@YAXXZ")
	void bfmeStopXV();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00025806@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?bfmeStopXV@BfmeThingXV@@QAEXXZ=?j_00025806@@YAXXZ")

	unsigned char m_bfmeHeadXV[0x364];
	char m_bfmeDoneXV;
};

void __stdcall bfmeCheckXV(BfmeThingXV *thing, char flag)
{
	BfmeStateXV *state = thing->bfmeStateXV();

	if (state == 0)
		return;

	if (flag == 0)
	{
		if (state->bfmeKindXV() == 1 && thing->m_bfmeDoneXV == 0)
			thing->bfmeStartXV();
	}
	else
	{
		if (state->bfmeKindXV() == 0 && thing->m_bfmeDoneXV != 0)
			thing->bfmeStopXV();
	}
}
