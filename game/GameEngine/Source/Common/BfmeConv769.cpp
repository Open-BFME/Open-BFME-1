int __stdcall bfmeCallDSC(void *what);
// Nothing defines this name; its pin is the ILT ?j_00027471@@YAXXZ
// (gen-thunk thunks_018.cpp; target 0x00490570), so bind it there.
#pragma comment(linker, "/alternatename:?bfmeCallDSC@@YGHPAX@Z=?j_00027471@@YAXXZ")


bool __stdcall bfmeGoDSC(void *what)
{
	return bfmeCallDSC(what) == 0;
}
