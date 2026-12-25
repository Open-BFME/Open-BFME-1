// ?scriptPlayers002F0F60Apply@@YGXPAURva002F0F60Script@@H@Z
class ScriptEngine { public: int resolvePlayerMask(void* param, int flag); };
extern ScriptEngine* TheScriptEngine;
struct Rva002F0F60Script { char m_pad[0x10]; int m_param; };
struct Rva002F0F60Arg { int m_0; int m_4; int m_value; };
struct Rva002EE330Sub { void apply(int value); };
struct Rva002EE330Player { char m_pad[0x30]; Rva002EE330Sub m_sub; };
struct Rva002EE330PlayerList { Rva002EE330Player* nextFromMask(unsigned short* mask); };
// Nothing defines this name; its pin is the five-byte ILT ?j_0002ee60@@YAXXZ
// (game/gen_small/thunks_022.cpp, matched gen-thunk, target 0x004df4a0), so bind it there.
#pragma comment(linker, "/alternatename:?nextFromMask@Rva002EE330PlayerList@@QAEPAURva002EE330Player@@PAG@Z=?j_0002ee60@@YAXXZ")
// ?ThePlayerList@@3PAVPlayerList@@A -- retail 0x012ED748, defined once in
// Common/RTS/PlayerList.cpp. The view above is this TU's own layout of it.
class PlayerList;
extern PlayerList *ThePlayerList;
void __stdcall scriptPlayers002F0F60Apply(Rva002F0F60Script* script, int arg)
{
	int value = ((Rva002F0F60Arg*)arg)->m_value;
	arg = TheScriptEngine->resolvePlayerMask(&script->m_param, 0);
	while ((unsigned short)arg) {
		Rva002EE330Player* player = ((Rva002EE330PlayerList*)ThePlayerList)->nextFromMask((unsigned short*)&arg);
		if (player)
			player->m_sub.apply(value);
	}
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?apply@Rva002EE330Sub@@QAEXH@Z=?m@Gen_000c7c00@@QAEXH@Z")
#pragma comment(linker, "/alternatename:?resolvePlayerMask@ScriptEngine@@QAEHPAXH@Z=?getPlayerMaskFromAsciiString@BfmeScriptEngine_getPlayerMaskFromAsciiString@@QAEGABVAsciiString@@PA_N@Z")
