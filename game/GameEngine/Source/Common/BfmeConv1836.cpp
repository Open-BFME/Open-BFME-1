void * __cdecl bfmeCall1WB(void *buffer, void *seventh, void *eighth, void *slot, void *sixth);
void __cdecl bfmeCall2WB(void *out, void *buffer, void *made, void *second, void *third, void *fourth, int zero);

class BfmeOwnerWB
{
public:
	void *bfmeMakeWB(void *out, void *second, void *third, void *fourth, void *fifth, void *sixth, void *seventh, void *eighth);
};

void *BfmeOwnerWB::bfmeMakeWB(void *out, void *second, void *third, void *fourth, void *fifth, void *sixth, void *seventh, void *eighth)
{
	char buffer[0x40];

	void *made = bfmeCall1WB(buffer, seventh, eighth, (char *)this + 0xc, sixth);

	bfmeCall2WB(out, buffer, made, second, third, fourth, 0);

	return out;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?bfmeCall1WB@@YAPAXPAX0000@Z=?__write_formatted_time@_STL@@YAPADPADDDABV_Time_Info@1@PBUtm@@@Z")
#pragma comment(linker, "/alternatename:?bfmeCall2WB@@YAXPAX00000H@Z=??$__put_time@V?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@_STL@@@_STL@@YA?AV?$ostreambuf_iterator@GV?$char_traits@G@_STL@@@0@PAD0V10@ABVios_base@0@G@Z")
