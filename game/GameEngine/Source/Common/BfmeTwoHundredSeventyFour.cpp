// cl: /Od
// A count that starts at nothing handed to the worker below, built without
// optimisation. The frame holds more than this body names; only its size is
// knowable. The callee is pinned by address.

class BfmeThingPO
{
public:
	void bfmeGoPO(void);

	void bfmeDoPO(int *count);
};

// symbols.csv pins bfmeDoPO at 0x0082F580, the matched body ?bfmePushV34@@YGXPAH@Z
// (BfmeConv1475.cpp). That body reads ecx as this and pops its one argument,
// so the member call here binds to it unchanged.
#pragma comment(linker, "/alternatename:?bfmeDoPO@BfmeThingPO@@QAEXPAH@Z=?bfmePushV34@@YGXPAH@Z")

void BfmeThingPO::bfmeGoPO(void)
{
	unsigned char spare[0x40];

	int got = 0;

	bfmeDoPO(&got);
}
