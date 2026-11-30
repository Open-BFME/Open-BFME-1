// ?scriptPlayers002EE390Clear295@@YGXH@Z
class ScriptEngine { public: int resolvePlayerMask(int param, int flag); };
// Nothing defines this name; its pin is the five-byte ILT ?j_0004b290@@YAXXZ
// (game/gen_small/thunks_036.cpp, matched gen-thunk, target 0x0074cb60), so bind it there.
#pragma comment(linker, "/alternatename:?resolvePlayerMask@ScriptEngine@@QAEHHH@Z=?j_0004b290@@YAXXZ")
extern ScriptEngine* TheScriptEngine;
struct Rva002EE330Player { char m_pad[0x294]; unsigned char m_flag294; unsigned char m_flag295;  };
struct Rva002EE330PlayerList { Rva002EE330Player* nextFromMask(unsigned short* mask); };
// Nothing defines this name; its pin is the five-byte ILT ?j_0002ee60@@YAXXZ
// (game/gen_small/thunks_022.cpp, matched gen-thunk, target 0x004df4a0), so bind it there.
#pragma comment(linker, "/alternatename:?nextFromMask@Rva002EE330PlayerList@@QAEPAURva002EE330Player@@PAG@Z=?j_0002ee60@@YAXXZ")
// ThePlayerList (retail 0x012ED748) is PlayerList*; keep the local view, cast at the use.
class PlayerList;
extern PlayerList* ThePlayerList;
void __stdcall scriptPlayers002EE390Clear295(int param)
{
	param = TheScriptEngine->resolvePlayerMask(param, 0);
	while ((unsigned short)param) {
		Rva002EE330Player* player = ((Rva002EE330PlayerList*)ThePlayerList)->nextFromMask((unsigned short*)&param);
		if (player)
			player->m_flag295 = 0;
	}
}
