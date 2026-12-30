// cl: /DNDEBUG /MD /GX

void j_0001e6aa();
extern "C" void __identifier("?get@Rva00662790Holder@@QAEIXZ")() throw(...);
extern "C" void __identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")() throw(...);
extern "C" void __identifier("?bfmeDescribeZP@BfmeOrderZP@@QAE?AVAsciiString@@XZ")() throw(...);
// Retail four-slot pointer table at VA0111A5A0; targets are exact ILT rows.
extern "C" const void *g_Va0111A5A0[4] = {
    reinterpret_cast<const void *>(&j_0001e6aa),
    reinterpret_cast<const void *>(&__identifier("?get@Rva00662790Holder@@QAEIXZ")),
    reinterpret_cast<const void *>(&__identifier("?unknownSlot08@NetCommandMsg@@UAE_NXZ")),
    reinterpret_cast<const void *>(&__identifier("?bfmeDescribeZP@BfmeOrderZP@@QAE?AVAsciiString@@XZ")),
};
extern "C" const void *bfmeVftNetCommandMsg[];
#pragma comment(linker, "/alternatename:_bfmeVftNetCommandMsg=??_7NetCommandMsg@@6B@")

class BFMENetRequestPlayerLeaveCommandMsg
{
public:
	void *construct();
	void destruct();
	void setRequestedPlayerID(int playerID);
	int getRequestedPlayerID();
};

// BFME command type 7 is NETCOMMANDTYPE_REQUESTPLAYERLEAVE, not ZH run-ahead.
void *BFMENetRequestPlayerLeaveCommandMsg::construct()
{
	char *base = reinterpret_cast<char *>(this);
	*reinterpret_cast<unsigned int *>(base + 0x08) = 0xffffffff;
	*reinterpret_cast<unsigned short *>(base + 0x10) = 0;
	*reinterpret_cast<unsigned int *>(base + 0x0c) = 0;
	*reinterpret_cast<unsigned int *>(base + 0x04) = 0;
	*reinterpret_cast<unsigned int *>(base + 0x18) = 1;
	*reinterpret_cast<unsigned int *>(base) = reinterpret_cast<unsigned int>(g_Va0111A5A0);
	*reinterpret_cast<unsigned int *>(base + 0x14) = 7;
	*reinterpret_cast<unsigned int *>(base + 0x1c) = 0xffffffff;
	return this;
}

void BFMENetRequestPlayerLeaveCommandMsg::destruct()
{
	*reinterpret_cast<unsigned int *>(this) =
		reinterpret_cast<unsigned int>(bfmeVftNetCommandMsg);
}

void BFMENetRequestPlayerLeaveCommandMsg::setRequestedPlayerID(int playerID)
{
	*reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x1c) = playerID;
}

int BFMENetRequestPlayerLeaveCommandMsg::getRequestedPlayerID()
{
	return *reinterpret_cast<int *>(reinterpret_cast<char *>(this) + 0x1c);
}

// Callers name this body from outside this file differently. A member wrapper would
// call the body and return, so the jump is written on the symbol itself.
extern "C" void __cdecl __identifier( "?construct@BFMENetRequestPlayerLeaveCommandMsg@@QAEPAXXZ" )();
// ??0BFMENetRequestPlayerLeaveCommandMsg@@QAE@XZ absent-from-retail (only a jump; the retail body is matched under the name called here)
extern "C" void __cdecl __identifier( "??0BFMENetRequestPlayerLeaveCommandMsg@@QAE@XZ" )()
{
	__identifier( "?construct@BFMENetRequestPlayerLeaveCommandMsg@@QAEPAXXZ" )();
}
