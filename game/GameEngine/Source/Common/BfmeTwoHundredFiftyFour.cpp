// cl: /Od
// A place handed on together with a count that starts at nothing, built without
// optimisation. The frame is far larger than the one word this body names, so
// something else stood there in the original; only its size is knowable.

class BfmeThingOS
{
public:
	void bfmeGoOS(void *what);

	void bfmeDoOS(void *what, int *count);
};

void BfmeThingOS::bfmeGoOS(void *what)
{
	unsigned char spare[0x64];

	int got = 0;

	bfmeDoOS(what, &got);
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeDoOS@BfmeThingOS@@QAEXPAXPAH@Z=?bfmeInsertV45@@YGPAHPAH0@Z")
