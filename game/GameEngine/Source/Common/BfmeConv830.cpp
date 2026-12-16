
class BfmeObjE65
{
public:
	void sendSignal(int code, int zero);
	// Nothing defines this name; its pin is the five-byte ILT ?j_00014506@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?sendSignal@BfmeObjE65@@QAEXHH@Z=?j_00014506@@YAXXZ")
};

class BfmeMgr089_E5E
{
public:
	void forwardObj(void *obj);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0001d0de@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?forwardObj@BfmeMgr089_E5E@@QAEXPAX@Z=?j_0001d0de@@YAXXZ")
};
// Retail's singleton at 0x012F0898 is GameLogic *TheGameLogic;
// BfmeMgr089_E5E is this TU's view of that pointee.
class GameLogic;
extern GameLogic *TheGameLogic;

class BfmeObjE61
{
public:
	void action4(void *p2, void *p3, void *p4, void *p5);
	// Nothing defines this name; its pin is the five-byte ILT ?j_000287ae@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?action4@BfmeObjE61@@QAEXPAX000@Z=?j_000287ae@@YAXXZ")
};

class BfmeObjNotify3F0
{
public:
	void notify(void *param, int flag);
};

// Retail's global at 0x012ED748 is EA's `PlayerList *ThePlayerList`, defined
// once in game/GameEngine/Source/Common/RTS/PlayerList.cpp. BfmeMgrD74 is this
// TU's local view of the iterator surface, so cast at the use.
class PlayerList;

class BfmeMgrD74
{
public:
	BfmeObjNotify3F0* getNext(short *pIter);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002ee60@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?getNext@BfmeMgrD74@@QAEPAVBfmeObjNotify3F0@@PAF@Z=?j_0002ee60@@YAXXZ")
};
extern PlayerList *ThePlayerList;
static inline BfmeMgrD74 *localThePlayerList() { return (BfmeMgrD74 *)ThePlayerList; }

class BfmeMgrF07
{
public:
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void* vfn26(void *key);
	int findSomething(void *key, int zero);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004b290@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?findSomething@BfmeMgrF07@@QAEHPAXH@Z=?j_0004b290@@YAXXZ")
};
// Retail 0x012f076c: use the existing data owner; retain the local pointee view.
extern class ScriptEngine *TheScriptEngine;

void __stdcall bfmeLookupAndSend650(void *key)
{
	BfmeObjE65 *obj = (BfmeObjE65*)reinterpret_cast<BfmeMgrF07 *>(TheScriptEngine)->vfn26(key);
	if (obj) {
		obj->sendSignal(8, 0);
	}
}

void __stdcall bfmeLookupAndForward5E0(void *key)
{
	void *obj = reinterpret_cast<BfmeMgrF07 *>(TheScriptEngine)->vfn26(key);
	if (obj) {
		((BfmeMgr089_E5E *)TheGameLogic)->forwardObj(obj);
	}
}

void __stdcall bfmeLookupAndAction610(void *key, void *p2, void *p3, void *p4, void *p5)
{
	BfmeObjE61 *obj = (BfmeObjE61*)reinterpret_cast<BfmeMgrF07 *>(TheScriptEngine)->vfn26(key);
	if (obj) {
		obj->action4(p2, p3, p4, p5);
	}
}

void __stdcall bfmeIterateAndNotify3F0(void *key, void *param)
{
	key = (void*)reinterpret_cast<BfmeMgrF07 *>(TheScriptEngine)->findSomething(key, 0);
	if ((unsigned short)(int)key != 0) {
		do {
			BfmeObjNotify3F0 *obj = localThePlayerList()->getNext((short*)&key);
			if (obj) {
				obj->notify(param, 0);
			}
		} while (*(short*)&key != 0);
	}
}

void __stdcall bfmeIterateAndNotify510(void *key, void *param)
{
	key = (void*)reinterpret_cast<BfmeMgrF07 *>(TheScriptEngine)->findSomething(key, 0);
	if ((unsigned short)(int)key != 0) {
		do {
			BfmeObjNotify3F0 *obj = localThePlayerList()->getNext((short*)&key);
			if (obj) {
				obj->notify(param, 1);
			}
		} while (*(short*)&key != 0);
	}
}
