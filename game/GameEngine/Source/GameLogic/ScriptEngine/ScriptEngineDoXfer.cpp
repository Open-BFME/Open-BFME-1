// ?DoXfer@ScriptEngine@@MAEXAAVXfer@@@Z
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common
// stlport
//
// ScriptEngine::DoXfer, retail 0x00349B80, 5993 bytes: saves and loads the
// running scripts, counters, flags, named objects, fades, reveals and object
// type lists. It is entered through the Snapshot base, so the layout below
// starts 8 bytes into the ScriptEngine of ScriptEngineReset.cpp.
#include "ascii_string.h"
#include "../../../../Libraries/Source/xfer/xfer.h"
#include "System/snapshot.h"
#define _BFME_RETAIL_TREE_INSERT_LAYOUT
#include <map>
#include <vector>
#include <list>
#include <utility>
struct XferException {
	void *text;
	int tag;
};
extern "C" XferException *__cdecl __identifier("??0XferException@@QAA@HPBDZZ")(XferException *, int, const char *, ...) throw(...);
#define bfmeFormatText __identifier("??0XferException@@QAA@HPBDZZ")
void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
static __forceinline void invalid_data() {
	XferException e;
	bfmeFormatText(&e, 5, 0);
	_CxxThrowException(&e, &g_guardTargetTypeThrowInfo);
}
extern "C" void __identifier("?xfer@SequentialScript@@UAEXPAVXfer@@@Z")() throw(...);
extern "C" void __identifier("?name@Rva00339A70Named@@QBEPBDXZ")() throw(...);
extern "C" void __identifier("?loadPostProcess@SequentialScript@@MAEXXZ")() throw(...);
// The ledger records the vtable of SequentialScript under this name.
class Bfme5CtorA0 : public Snapshot {
public:
	__declspec(dllimport) __forceinline Bfme5CtorA0() {}
	virtual const char *GetSnapshotName()
	{
		union { void (*symbol)(); const char * (Bfme5CtorA0::*member)(); } call;
		call.symbol = &__identifier("?name@Rva00339A70Named@@QBEPBDXZ");
		return (this->*call.member)();
	}
	virtual void LoadPostProcess()
	{
		union { void (*symbol)(); void (Bfme5CtorA0::*member)(); } call;
		call.symbol = &__identifier("?loadPostProcess@SequentialScript@@MAEXXZ");
		(this->*call.member)();
	}
	virtual void DoXfer(Xfer &a1)
	{
		union { void (*symbol)(); void (Bfme5CtorA0::*member)(Xfer &); } call;
		call.symbol = &__identifier("?xfer@SequentialScript@@UAEXPAVXfer@@@Z");
		(this->*call.member)(a1);
	}
};
typedef Bfme5CtorA0 SequentialScriptVtable;
class __declspec(novtable) SequentialScript : public SequentialScriptVtable {
public:
	SequentialScript()
	    : team(0), object(0), script(0), instruction(-1), loops(0), frames(-1), paused(false),
	      field28(0) {}
	void *team;
	unsigned object;
	AsciiString name0c, name10;
	void *script;
	int instruction, loops, frames;
	bool paused;
	void *field28;
};
class ObjectTypes : public Snapshot {
public:
	ObjectTypes();
	virtual ~ObjectTypes();
	virtual const char *GetSnapshotName();
	virtual void LoadPostProcess();
	virtual void DoXfer(Xfer &);
	unsigned fields[4];
};
enum ObjectID { INVALID_ID = 0 };
struct Rva00349B80Object {
	char pad[0x74];
	ObjectID id;
	ObjectID getID() const { return id; }
};
#include <hash_map>
namespace _STL {
template <> struct hash<ObjectID> {
	size_t operator()(ObjectID id) const { return (size_t)id; }
};
} // namespace _STL
typedef _STL::hash_map<ObjectID, Rva00349B80Object *, _STL::hash<ObjectID>,
                       _STL::equal_to<ObjectID> >
    ObjectPtrHash;
struct GameLogic {
	char pad[0xb0];
	ObjectPtrHash m_objHash;
	Rva00349B80Object *find(ObjectID id) {
		if (id == INVALID_ID)
			return 0;
		ObjectPtrHash::iterator it = m_objHash.find(id);
		if (it == m_objHash.end())
			return 0;
		return (*it).second;
	}
};
extern "C" GameLogic *__identifier("?TheGameLogic@@3PAVGameLogic@@A");
#define TheGameLogic __identifier("?TheGameLogic@@3PAVGameLogic@@A")
class MidVirtualSlot90Receiver;
Xfer &Rva0010C3C0(MidVirtualSlot90Receiver *, void *);
void Rva0010BDE0(MidVirtualSlot90Receiver *, void *);
typedef std::pair<AsciiString, AsciiString> ScriptKey;
namespace _STL {
template <> struct less<ScriptKey> {
	bool operator()(const ScriptKey &a, const ScriptKey &b) const {
		return a.first.compare(b.first) < 0 ||
		       (!(b.first.compare(a.first) < 0) && a.second.compare(b.second) < 0);
	}
};
} // namespace _STL
struct TCounter {
	int value;
	bool countdown, milliseconds;
	TCounter() : value(0), countdown(false), milliseconds(false) {}
};
struct TFlag {
	bool value;
	TFlag() : value(false) {}
};
typedef std::map<ScriptKey, TCounter> CounterMap;
typedef std::map<ScriptKey, TFlag> FlagMap;
typedef std::map<ScriptKey, unsigned> ReferenceMap;
typedef std::map<ScriptKey, ObjectID> UnitReferenceMap;
// The flags of the impassable map. The ledger records this tree's insert and
// erase under these names.
struct Rva0033F870Value {
	bool value;
	Rva0033F870Value(bool flag) : value(flag) {}
};
struct Rva00077340Node;
class Rva00077340Owner {
public:
	void erase(Rva00077340Node *node);
};
typedef std::map<AsciiString, Rva0033F870Value> NameFlagMap;
typedef std::pair<const AsciiString, Rva0033F870Value> NameFlag;
typedef std::pair<AsciiString, Rva00349B80Object *> NamedRequest;
typedef std::vector<NamedRequest> NamedRequests;
struct NamedReveal {
	AsciiString field00, field04;
	float field08;
	AsciiString field0c;
};
struct AsciiStringCoord3DPair {
	AsciiString first;
	float x, y, z;
};
typedef std::list<AsciiString> StringList;
typedef std::list<std::pair<AsciiString, unsigned> > StringUnsignedList;
typedef std::list<AsciiStringCoord3DPair> StringCoordList;
Xfer *xferListAsciiString(Xfer *, StringList *);
Xfer *xferListAsciiStringUINT(Xfer *, StringUnsignedList *);
Xfer *xferListAsciiStringCoord3D(Xfer *, StringCoordList *);
struct XferTriple32 {
	int a, b, c;
};
extern "C" Xfer &xferRva00347BB0(Xfer &, int (&)[32]);
extern "C" Xfer &xferRva00347C40(Xfer &, XferTriple32 (&)[32]);
namespace _STL {
template <>
inline void
_Rb_tree<AsciiString, NameFlag, _Select1st<NameFlag>, less<AsciiString>,
         allocator<NameFlag> >::_M_erase(_Rb_tree_node<NameFlag> *node) {
	// STLport's own loop; retail unrolled its first level into the caller.
	while (node != 0) {
		((Rva00077340Owner *)this)->erase((Rva00077340Node *)_S_right(node));
		_Link_type left = _S_left(node);
		_Destroy(&node->_M_value_field);
		this->_M_header.deallocate(node, 1);
		node = left;
	}
}
template <>
__forceinline NamedRequest *__uninitialized_copy(NamedRequest *first, NamedRequest *last,
                                                 NamedRequest *result, const __false_type &) {
	NamedRequest *cur = result;
	for (; first != last; ++first, ++cur)
		_Construct(cur, *first);
	return cur;
}
template <>
__forceinline NamedRequest *__uninitialized_fill_n(NamedRequest *first, unsigned int n,
                                                   const NamedRequest &x, const __false_type &) {
	NamedRequest *cur = first;
	for (; n > 0; --n, ++cur)
		_Construct(cur, x);
	return cur;
}
template <>
__forceinline void
vector<NamedRequest>::_M_insert_overflow(NamedRequest *position, const NamedRequest &x,
                                         const __false_type &, size_type fill, bool atend) {
	const size_type oldSize = size();
	const size_type len = oldSize + (max)(oldSize, fill);
	NamedRequest *newStart = this->_M_end_of_storage.allocate(len);
	NamedRequest *newFinish = newStart;
	newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
	if (fill == 1) {
		_Construct(newFinish, x);
		++newFinish;
	} else
		newFinish = __uninitialized_fill_n(newFinish, fill, x, __false_type());
	if (!atend)
		newFinish = __uninitialized_copy(position, this->_M_finish, newFinish, __false_type());
	_M_clear();
	_M_set(newStart, newFinish, newStart + len);
}
template <> __forceinline void vector<NamedRequest>::push_back(const NamedRequest &x) {
	if (this->_M_finish != this->_M_end_of_storage._M_data) {
		_Construct(this->_M_finish, x);
		++this->_M_finish;
	} else
		_M_insert_overflow(this->_M_finish, x, __false_type(), 1UL, true);
}
} // namespace _STL
struct XferVersion {
	unsigned char minimum, current;
	XferVersion(unsigned char a, unsigned char b) : minimum(a), current(b) {}
};
struct Rva00349B80Breeze {
	float direction, directionX, directionY, intensity, lean, randomness;
	short period, version;
};
class Rva00349B80AttackPriority : public Snapshot {
public:
	virtual const char *GetSnapshotName();
	virtual void LoadPostProcess();
	virtual void DoXfer(Xfer &);
	void *fields[3];
};
class ScriptEngine : public Snapshot {
protected:
	virtual void DoXfer(Xfer &);
	std::vector<SequentialScript *> sequential;
	char beforeCounters[0x16038 - 0x10];
	CounterMap counters;
	FlagMap flags;
	UnitReferenceMap units;
	ReferenceMap teams;
	NameFlagMap impassable;
	Rva00349B80AttackPriority attackInfo[256];
	int numAttackInfo, endGameTimer, closeWindowTimer;
	AsciiString field17080;
	void *callingTeam, *callingObject, *conditionTeam, *conditionObject;
	NamedRequests named;
	bool firstUpdate;
	void *currentPlayer, *skirmishHumanPlayer;
	int fade;
	bool fadeActive;
	float minFade, maxFade, curFadeValue;
	int curFadeFrame, fadeFramesIncrease, fadeFramesHold, fadeFramesDecrease;
	unsigned frameObjectCountChanged, field170d4;
	char objectCounts[32][12];
	StringList completedVideo;
	StringUnsignedList testingSpeech, testingAudio;
	StringList uiInteractions, field17268;
	int triggeredSpecialPowers[32], midwaySpecialPowers[32], finishedSpecialPowers[32],
	    completedUpgrades[32];
	XferTriple32 acquiredSciences[32];
	StringCoordList toppleDirections;
	std::vector<NamedReveal> reveals;
	Rva00349B80Breeze breeze;
	int gameDifficulty;
	bool freezeByScript;
	std::vector<ObjectTypes *> types;
	bool difficultyBonus, chooseVictimAlwaysUsesNormal, shownMPLocalDefeatWindow;
};
void ScriptEngine::DoXfer(Xfer &xferRef) {
	Xfer *xfer = &xferRef;
	if (xfer->IsCRC())
		return;
	XferVersion version(1, 3);
	*xfer == (Xfer::Version &)version;
	*xfer == shownMPLocalDefeatWindow;
	*xfer == field17080;
	unsigned short sequentialCount = sequential.size();
	*xfer == sequentialCount;
	SequentialScript *script;
	if (xfer->IsStoring()) {
		for (std::vector<SequentialScript *>::iterator i = sequential.begin();
		     i != sequential.end(); ++i) {
			script = *i;
			*xfer == *script;
		}
	} else {
		if (sequential.size() != 0)
			invalid_data();
		for (unsigned short i = 0; i < (unsigned short)sequentialCount; ++i) {
			script = new SequentialScript;
			sequential.push_back(script);
			*xfer == *script;
		}
	}
	int n;
	unsigned short counterCount = counters.size();
	*xfer == counterCount;
	if (xfer->IsStoring()) {
		for (CounterMap::iterator i = counters.begin(), end = counters.end(); i != end; ++i) {
			*xfer == const_cast<AsciiString &>(i->first.first);
			*xfer == const_cast<AsciiString &>(i->first.second);
			*xfer == i->second.value;
			*xfer == i->second.countdown;
		}
	} else {
		counters.clear();
		for (n = 0; n < (unsigned short)counterCount; ++n) {
			ScriptKey key;
			*xfer == key.first;
			*xfer == key.second;
			TCounter value;
			*xfer == value.value;
			*xfer == value.countdown;
			counters.insert(std::make_pair(key, value));
		}
	}
	unsigned short flagCount = flags.size();
	*xfer == flagCount;
	if (xfer->IsStoring()) {
		for (FlagMap::iterator i = flags.begin(), end = flags.end(); i != end; ++i) {
			*xfer == const_cast<AsciiString &>(i->first.first);
			*xfer == const_cast<AsciiString &>(i->first.second);
			*xfer == i->second.value;
		}
	} else {
		flags.clear();
		for (n = 0; n < (unsigned short)flagCount; ++n) {
			ScriptKey key;
			*xfer == key.first;
			*xfer == key.second;
			TFlag value;
			*xfer == value.value;
			flags.insert(std::make_pair(key, value));
		}
	}
	unsigned short attackCount = (unsigned short)numAttackInfo;
	*xfer == attackCount;
	if ((unsigned short)attackCount > 256)
		invalid_data();
	for (int i = 0; i < (unsigned short)attackCount; ++i)
		*xfer == attackInfo[i];
	*xfer == numAttackInfo;
	*xfer == endGameTimer;
	*xfer == closeWindowTimer;
	unsigned short namedCount = named.size();
	*xfer == namedCount;
	AsciiString namedName;
	Rva00349B80Object *obj;
	ObjectID objectID;
	if (xfer->IsStoring()) {
		for (NamedRequests::iterator i = named.begin(); i != named.end(); ++i) {
			namedName = i->first;
			*xfer == namedName;
			obj = i->second;
			objectID = obj ? obj->getID() : INVALID_ID;
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &objectID);
		}
	} else {
		NamedRequest req;
		named.clear();
		for (unsigned short i = 0; i < (unsigned short)namedCount; ++i) {
			*xfer == namedName;
			Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &objectID);
			obj = TheGameLogic->find(objectID);
			if (!obj && objectID != INVALID_ID)
				invalid_data();
			req.first = namedName;
			req.second = obj;
			named.push_back(req);
		}
	}
	*xfer == firstUpdate;
	xfer->XferRawBytes(&fade, 4);
	*xfer == minFade;
	*xfer == maxFade;
	*xfer == curFadeValue;
	*xfer == curFadeFrame;
	*xfer == fadeFramesIncrease;
	*xfer == fadeFramesHold;
	*xfer == fadeFramesDecrease;
	xferListAsciiString(xfer, &completedVideo);
	xferListAsciiString(xfer, &uiInteractions);
	xferListAsciiStringUINT(xfer, &testingSpeech);
	xferListAsciiStringUINT(xfer, &testingAudio);
	xferListAsciiString(xfer, &field17268);
	xferRva00347BB0(*xfer, triggeredSpecialPowers);
	xferRva00347BB0(*xfer, midwaySpecialPowers);
	xferRva00347BB0(*xfer, finishedSpecialPowers);
	xferRva00347BB0(*xfer, completedUpgrades);
	xferRva00347C40(*xfer, acquiredSciences);
	xferListAsciiStringCoord3D(xfer, &toppleDirections);
	*xfer == breeze.direction;
	*xfer == breeze.directionX;
	*xfer == breeze.directionY;
	*xfer == breeze.intensity;
	*xfer == breeze.lean;
	*xfer == breeze.randomness;
	*xfer == breeze.period;
	*xfer == breeze.version;
	Rva0010BDE0((MidVirtualSlot90Receiver *)xfer, &gameDifficulty);
	*xfer == freezeByScript;
	unsigned short revealCount = reveals.size();
	*xfer == revealCount;
	*xfer == frameObjectCountChanged;
	*xfer == field170d4;
	if (xfer->IsStoring()) {
		for (std::vector<NamedReveal>::iterator i = reveals.begin(); i != reveals.end();
		     ++i) {
			*xfer == i->field00;
			*xfer == i->field04;
			*xfer == i->field08;
			*xfer == i->field0c;
		}
	} else {
		if (!reveals.empty())
			invalid_data();
		NamedReveal r;
		for (unsigned short i = 0; i < (unsigned short)revealCount; ++i) {
			*xfer == r.field00;
			*xfer == r.field04;
			*xfer == r.field08;
			*xfer == r.field0c;
			reveals.push_back(r);
		}
	}
	unsigned short typesCount = types.size();
	*xfer == typesCount;
	if (xfer->IsStoring()) {
		for (std::vector<ObjectTypes *>::iterator i = types.begin(); i != types.end(); ++i) {
			ObjectTypes *t = *i;
			*xfer == *(Snapshot *)t;
		}
	} else {
		if (!types.empty())
			invalid_data();
		for (unsigned short i = 0; i < (unsigned short)typesCount; ++i) {
			ObjectTypes *t = new ObjectTypes;
			*xfer == *(Snapshot *)t;
			types.push_back(t);
		}
	}
	*xfer == difficultyBonus;
	*xfer == chooseVictimAlwaysUsesNormal;
	if (xfer->IsLoading() && fade == 0) {
		fade = 4;
		curFadeFrame = 0;
		minFade = 1.0f;
		maxFade = 0;
		fadeFramesIncrease = 0;
		fadeFramesHold = 0;
		fadeFramesDecrease = 0;
		curFadeValue = 0;
	}
	if (version.current >= 2) {
#ifdef OUTER
		unsigned count;
#endif

		if (xfer->IsLoading()) {
			units.clear();
			unsigned count = 0;
			*xfer == count;
			for (unsigned i = 0; i < count; ++i) {
				AsciiString a, b;
				unsigned id;
				*xfer == a;
				*xfer == b;
				Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &id);
				ScriptKey key(a, b);
				unsigned zero = 0;
				std::pair<UnitReferenceMap::iterator, bool> result =
				    units.insert(std::make_pair(key, (ObjectID)zero));
				result.first->second = (ObjectID)id;
			}
			teams.clear();
			count = 0;
			*xfer == count;
			for (unsigned i = 0; i < count; ++i) {
				AsciiString a, b;
				unsigned id;
				*xfer == a;
				*xfer == b;
				*xfer == id;
				ScriptKey key(a, b);
				unsigned zero = 0;
				std::pair<ReferenceMap::iterator, bool> result =
				    teams.insert(std::make_pair(key, (ObjectID)zero));
				result.first->second = id;
			}
		} else if (xfer->IsStoring()) {
			unsigned count = units.size();
			*xfer == count;
			for (UnitReferenceMap::iterator i = units.begin(); i != units.end(); ++i) {
				ScriptKey key(i->first);
				unsigned id = i->second;
				*xfer == key.first;
				*xfer == key.second;
				Rva0010C3C0((MidVirtualSlot90Receiver *)xfer, &id);
			}
			count = teams.size();
			*xfer == count;
			for (ReferenceMap::iterator i = teams.begin(); i != teams.end(); ++i) {
				ScriptKey key(i->first);
				unsigned id = i->second;
				*xfer == key.first;
				*xfer == key.second;
				*xfer == id;
			}
		}
	}
	if (version.current >= 3) {
		if (xfer->IsStoring()) {
			unsigned count = impassable.size();
			*xfer == count;
			for (NameFlagMap::iterator i = impassable.begin(); i != impassable.end(); ++i) {
				AsciiString key(i->first);
				bool value = i->second.value;
				*xfer == key;
				*xfer == value;
			}
		} else if (xfer->IsLoading()) {
			impassable.clear();
			unsigned count = 0;
			*xfer == count;
			while (count > 0) {
				AsciiString key;
				bool value = false;
				*xfer == key;
				*xfer == value;
				impassable.insert(std::make_pair(key, value));
				--count;
			}
		}
	}
}
