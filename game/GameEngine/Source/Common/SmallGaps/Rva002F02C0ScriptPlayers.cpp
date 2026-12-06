// ?scriptPlayers002F02C0Call@@YGXH@Z
class ScriptEngine { public: int resolvePlayerMask(int param, int flag); };
// Nothing defines this name; its pin is the five-byte ILT ?j_0004b290@@YAXXZ
// (game/gen_small/thunks_036.cpp, matched gen-thunk, target 0x0074cb60), so bind it there.
#pragma comment(linker, "/alternatename:?resolvePlayerMask@ScriptEngine@@QAEHHH@Z=?j_0004b290@@YAXXZ")
extern ScriptEngine* TheScriptEngine;
// The per-player script call at thunk 0x00035887 is rowed as
// ?set@Rva000C98F0@@QAEXXZ (0x000C98F0, 11 bytes); the receiver is respelled to
// that class so the call emits the row's name.
struct Rva000C98F0 { void set(); };
struct Rva002EE330Player { char m_pad[0x294]; unsigned char m_flag294; unsigned char m_flag295; void onScript002F02C0(); };
struct Rva002EE330PlayerList { Rva002EE330Player* nextFromMask(unsigned short* mask); };
// Nothing defines this name; its pin is the five-byte ILT ?j_0002ee60@@YAXXZ
// (game/gen_small/thunks_022.cpp, matched gen-thunk, target 0x004df4a0), so bind it there.
#pragma comment(linker, "/alternatename:?nextFromMask@Rva002EE330PlayerList@@QAEPAURva002EE330Player@@PAG@Z=?j_0002ee60@@YAXXZ")
class PlayerList;
extern PlayerList* ThePlayerList;
static inline Rva002EE330PlayerList* thePlayersView() { return (Rva002EE330PlayerList*)ThePlayerList; }
void __stdcall scriptPlayers002F02C0Call(int param)
{
	param = TheScriptEngine->resolvePlayerMask(param, 0);
	while ((unsigned short)param) {
		Rva002EE330Player* player = thePlayersView()->nextFromMask((unsigned short*)&param);
		if (player)
			((Rva000C98F0 *)player)->set();
	}
}
