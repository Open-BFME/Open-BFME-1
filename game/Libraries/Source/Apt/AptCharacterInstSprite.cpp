// cl: /DNDEBUG /MD /EHsc

struct Rva008D1EE0Node
{
	unsigned char m_padding00[ 0x4C ];
	Rva008D1EE0Node *m_next;
};

class Rva008D1EE0Chain
{
public:
	bool contains( void *needle );

private:
	unsigned char m_padding00[ 0x4C ];
	Rva008D1EE0Node *m_first;
};

bool Rva008D1EE0Chain::contains( void *needle )
{
	Rva008D1EE0Node *node = m_first;
	if ( node != 0 )
	{
		do
		{
			if ( needle == node )
				return true;
			node = node->m_next;
		}
		while ( node != 0 );
	}
	return false;
}

class BfmeThingEB
{
public:
	int m_bfmeHead[11];					// +0x00
	float m_bfmeValue;					// +0x2C
};

class Gen_008D1EB0
{
public:
	bool bfmeIdle(void) const;

private:
	int m_bfmeHead[18];					// +0x00
	BfmeThingEB *m_bfmeThing;				// +0x48
	Gen_008D1EB0 *m_bfmeNext;				// +0x4C
};

// ?bfmeIdle@Gen_008D1EB0@@QBE_NXZ
bool Gen_008D1EB0::bfmeIdle(void) const
{
	const Gen_008D1EB0 *node = this;

	while (node != 0)
	{
		BfmeThingEB *thing = node->m_bfmeThing;

		if (thing != 0 && thing->m_bfmeValue < 0.5f)
			return false;

		node = node->m_bfmeNext;
	}

	return true;
}

// Queues the clip events of one Apt character instance, retail 0x008D22C0,
// 1357 bytes: AptCIH::queueClipEvents in the Open BFME 2 sources
// (Libraries/Source/Apt/AptCharacterInstSprite.cpp), kept here under the name
// its callers already use.
//
// First come the clip actions placed on the character. Load actions go to the
// front of the queue, init and unload actions (4 and 0x200) run at once, a key
// press action needs its key code to match, and all others are appended. With
// `flag` set, the script handlers of the event (onPress, onEnterFrame, ...) are
// then looked up on the instance and queued too. BFME 1 differs from the BFME 2
// twin in the init and unload arm, which here puts the interpreter's value
// stack aside, runs the byte code directly and restores the stack afterwards,
// and in the inherited handlers, which are cloned for this owner first.

class BfmeItemDX;
void __cdecl bfmePush(BfmeItemDX *item);
extern void *(__cdecl *Rva008C5D70Alloc)(unsigned int);
extern void (__cdecl *TheBfmeFree)(void *storage, unsigned int size);
void *Rva008BA7D0(unsigned int size);
void *Rva008BA840(unsigned int size);

class BfmeNodeDX;
class AptValue;

class BfmeTab1034
{
public:
	class BfmeN1034 *bfmeFind1034F(int key);
};

// The property table every Apt value can return: two links with a tag in bit 0.
class AptNativeHash
{
public:
	AptValue *Lookup(int *key) { return (AptValue *)((BfmeTab1034 *)this)->bfmeFind1034F((int)key); }
	AptValue *getNext() const { return (AptValue *)(m_next08 & ~1u); }
	AptValue *getFirst() const { return (AptValue *)(m_first0C & ~1u); }
	char m_pad00[8];
	unsigned int m_next08;
	unsigned int m_first0C;
};

class AptValue
{
public:
	virtual void AddRef();
	virtual void Release();
	virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
	virtual AptNativeHash *GetNativeHashVirtual();	// slot 6
	virtual void slot07(); virtual void slot08(); virtual void slot09(); virtual void slot10();
	virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
	virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18();
	virtual int slot19();							// 1 or 2 for the two script function kinds

	bool isPermanent() const { return (m_flags >> 30) & 1; }
	unsigned int m_flags;
};

class AptScriptFunction : public AptValue
{
public:
	char m_body08[0x18];
	void *m_argument20;
	int m_argument24;
	BfmeNodeDX *m_owner28;
	char m_pad2C[4];
	void *m_argument30;
};

class Rva008BA800HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };
class Rva008BA870HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };
class Rva008C48C0HeaderedDelete { public: static void operator delete(void *storage, unsigned int size); };

class Rva8CE5C0Value;
class Rva8CE5C0Object : public AptScriptFunction, public Rva008BA800HeaderedDelete
{
public:
	Rva8CE5C0Object(void *record, Rva8CE5C0Value *top, int property, void *context);
	static void *operator new(unsigned int size) { return Rva008BA7D0(size); }
};

class Rva008D62F0Object : public AptScriptFunction, public Rva008BA870HeaderedDelete
{
public:
	Rva008D62F0Object(void *record, Rva8CE5C0Value *top, int property, void *context);
	static void *operator new(unsigned int size) { return Rva008BA840(size); }
};

class Rva8CBC80Derived : public AptValue, public Rva008C48C0HeaderedDelete
{
public:
	Rva8CBC80Derived();
	__forceinline static void *operator new(unsigned int size)
	{
		void *raw = Rva008C5D70Alloc(size + 8);
		void *block = (char *)raw + 8;
		bfmePush((BfmeItemDX *)block);
		return block;
	}
	char m_payload[0x10];
};

struct AptValueStack
{
	int m_count;
	int m_capacity;
	AptValue **m_values;

	__forceinline void push(AptValue *value)
	{
		m_values[m_count] = value;
		++m_count;
		if (!value->isPermanent())
			value->AddRef();
	}
	__forceinline void pushAlways(AptValue *value)
	{
		m_values[m_count] = value;
		++m_count;
		value->AddRef();
	}
	AptValue *at(int depth) { return m_values[m_count - depth - 1]; }
	AptValue *top() { return m_values[m_count - 1]; }
	__forceinline void popAlways()
	{
		m_values[m_count - 1]->Release();
		--m_count;
	}
};

// A stack with storage of its own, used to put the interpreter's values aside.
struct AptSavedStack : public AptValueStack
{
	AptSavedStack(int capacity)
	{
		m_count = 0;
		m_capacity = capacity;
		m_values = (AptValue **)Rva008C5D70Alloc(m_capacity * 4);
	}
	~AptSavedStack() { if (m_values) TheBfmeFree(m_values, m_capacity * 4); }
};

struct Rva008AE770Stack
{
	AptValueStack values;		// +0x00
	AptValueStack scopes;		// +0x0C
	char m_pad18[0x18];
	AptValueStack receivers;	// +0x30
};
extern Rva008AE770Stack Rva008AE770TheStack;

class BfmeA1232 { public: void bfmePop1232(int count); };
class Rva008CCED0BytecodeRunner { public: unsigned char *run(void *stream, void *receiver, int length); };
class BfmeR1226 { public: void bfmeLine1226(char *text); };

struct BfmePickWorld1284;
extern BfmePickWorld1284 *g_bfmeHolderBU;
extern void *g_bfmeExtra1282;

class BfmeOtherLP;
class BfmeThingLP { public: void bfmePushLP(void *entry, BfmeOtherLP *owner, int value); };
class BfmeRingRef0890;
class BfmeRing008A0890 { public: void insert(int entry, BfmeRingRef0890 *owner, int value); };
class BfmeN1034;
class BfmeRouteManager1282
{
public:
	void bfmeSubmit1282(void *owner, BfmeN1034 *node, int zero, int value);
	void produce(void *owner, BfmeN1034 *node, int zero, int value);
};

struct BfmeSlot1220
{
	bool isPermanent() const { return (m_flags >> 30) & 1; }
	unsigned int m_flags;
	int m_index;
};
extern volatile BfmeSlot1220 g_bfmeSlots1220[14];
// The interned handler names; the array is defined as bfmeObjDAE in
// Rva00C6DC90ArrayInit.cpp.
#define g_bfmeRouteKeys1282 __identifier("bfmeObjDAE")
extern "C" int g_bfmeRouteKeys1282[];

struct AptClipActionRecord
{
	unsigned int flags;
	unsigned int keyCode;
	const unsigned char *actions;
};
struct AptClipActionSet
{
	int count;
	AptClipActionRecord *items;
};
struct AptSpriteCharacter
{
	char m_pad00[0x20];
	AptClipActionSet *mpClipActions;
};

class BfmeNodeDX : public AptValue
{
public:
	bool bfmeEmit1281(int mask, void *value, int flag);
	bool isTextInst() const { return (m_flags & 0x3f) == 15 && !(((unsigned char)~(m_flags >> 15)) & 1); }
	char m_head[0x50 - 8];
	AptSpriteCharacter *mpCharacter;	// +0x50
};

static __forceinline AptValue *findChild(AptNativeHash *hash, const volatile BfmeSlot1220 &slot)
{
	AptValue *link = hash->getFirst();
	AptValue *next = hash->getNext();
	while (link) {
		AptValue *found = (AptValue *)((BfmeTab1034 *)link->GetNativeHashVirtual())->bfmeFind1034F((int)&g_bfmeRouteKeys1282[slot.m_index]);
		if (found)
			return found;
		link = next;
		if (next)
			next = next->GetNativeHashVirtual()->getNext();
	}
	return 0;
}

static __forceinline void routeEvent(void *owner, AptValue *node, int event, void *value)
{
	if (event == 0x4000 || event == 0x2000)
		((BfmeRouteManager1282 *)g_bfmeHolderBU)->produce(owner, (BfmeN1034 *)node, 0, (int)value);
	else
		((BfmeRouteManager1282 *)g_bfmeHolderBU)->bfmeSubmit1282(owner, (BfmeN1034 *)node, 0, (int)value);
}

bool BfmeNodeDX::bfmeEmit1281(int mask, void *value, int flag)
{
	if (isTextInst())
		return false;
	AptSpriteCharacter *pChar = mpCharacter;
	bool bQueued = false;
	if (pChar->mpClipActions) {
		for (int i = 0; i < pChar->mpClipActions->count; ++i) {
			if (!(mask & pChar->mpClipActions->items[i].flags))
				continue;
			switch (mask) {
			case 2:
				((BfmeRing008A0890 *)g_bfmeHolderBU)->insert((int)&pChar->mpClipActions->items[i].actions, (BfmeRingRef0890 *)this, (int)g_bfmeExtra1282);
				bQueued = true;
				break;
			case 0x200:
			case 4: {
				Rva008AE770TheStack.scopes.pushAlways(new Rva8CBC80Derived);
				Rva008AE770TheStack.receivers.pushAlways(this);
				AptSavedStack saved(Rva008AE770TheStack.values.m_capacity);
				int count = Rva008AE770TheStack.values.m_count;
				for (int j = 0; j < count; ++j)
					saved.pushAlways(Rva008AE770TheStack.values.at(j));
				((BfmeA1232 *)&Rva008AE770TheStack)->bfmePop1232(count);
				((Rva008CCED0BytecodeRunner *)&Rva008AE770TheStack)->run((void *)pChar->mpClipActions->items[i].actions, this, -1);
				((BfmeR1226 *)&Rva008AE770TheStack)->bfmeLine1226("Action Init or Unload");
				int n = saved.m_count;
				for (int k = 0; k < n; ++k) {
					Rva008AE770TheStack.values.push(saved.top());
					saved.popAlways();
				}
				Rva008AE770TheStack.receivers.popAlways();
				Rva008AE770TheStack.scopes.popAlways();
				bQueued = true;
				break;
			}
			default:
				((BfmeThingLP *)g_bfmeHolderBU)->bfmePushLP(&pChar->mpClipActions->items[i].actions, (BfmeOtherLP *)this, (int)value);
				bQueued = true;
				break;
			case 0x20000: {
				unsigned int key = (unsigned int)value >> 17;
				if (pChar->mpClipActions->items[i].keyCode == key) {
					((BfmeRing008A0890 *)g_bfmeHolderBU)->insert((int)&pChar->mpClipActions->items[i].actions, (BfmeRingRef0890 *)this, (int)value);
					bQueued = true;
				}
				break;
			}
			}
		}
	}
	if (flag) {
		for (int j = 0; j < 14; ++j) {
			if (!(g_bfmeSlots1220[j].m_flags & mask))
				continue;
			AptNativeHash *hash = GetNativeHashVirtual();
			AptValue *handler = (AptValue *)((BfmeTab1034 *)hash)->bfmeFind1034F((int)&g_bfmeRouteKeys1282[g_bfmeSlots1220[j].m_index]);
			if (handler) {
				routeEvent(this, handler, g_bfmeSlots1220[j].m_flags, value);
				bQueued = true;
			} else {
				AptScriptFunction *child = (AptScriptFunction *)findChild(hash, g_bfmeSlots1220[j]);
				if (child && (child->m_flags & 0x8000)) {
					if (child->m_owner28 != this) {
						if (child->slot19() == 1) {
							void *detail = child->m_argument30;
							Rva8CE5C0Object *copy = new Rva8CE5C0Object(detail, (Rva8CE5C0Value *)child->m_argument20, child->m_argument24, this);
							copy->m_flags = (copy->m_flags & 0xffffc07f) | 0x40;
							routeEvent(this, copy, g_bfmeSlots1220[j].m_flags, value);
						} else {
							void *detail = child->m_argument30;
							Rva008D62F0Object *copy = new Rva008D62F0Object(detail, (Rva8CE5C0Value *)child->m_argument20, child->m_argument24, this);
							copy->m_flags = (copy->m_flags & 0xffffc07f) | 0x40;
							routeEvent(this, copy, g_bfmeSlots1220[j].m_flags, value);
						}
					} else {
						routeEvent(this, child, g_bfmeSlots1220[j].m_flags, value);
					}
					bQueued = true;
				}
			}
		}
	}
	return bQueued;
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:??0Rva008D62F0Object@@QAE@PAXPAVRva8CE5C0Value@@H0@Z=?bfmeGo1055C@BfmeB1055@@QAEPAV1@HHHH@Z")
#pragma comment(linker, "/alternatename:??0Rva8CE5C0Object@@QAE@PAXPAVRva8CE5C0Value@@H0@Z=?bfmeGo1055B@BfmeB1055@@QAEPAV1@HHHH@Z")

// Retail 0x008D1E70: 61 bytes; address-derived borrowed node view.
// Independent physical ABI: ECX receiver, one signed stack word, RET 4.
// Follows the link at +0x4C to count depth, then returns a word at +8
// or the all-ones sentinel. Pointer spelling describes word transport;
// native owner, declared field/return types and lifetime are unproven.
// This view is independent of nearby address views and has no constructors.
// Boundary: INT3 ends at 0x008D1E6F; RET 4 ends at 0x008D1EAD;
// INT3 padding 0x008D1EAD..AF precedes the next body at 0x008D1EB0.
// Source lever: merge the final field load; decrement the existing depth
// before following each link rather than materializing a second steps local.
struct Rva008D1E70Node
{
	unsigned char m_pad0[8];
	void* m_8;
	unsigned char m_padC[0x4c - 0xC];
	Rva008D1E70Node* m_4c;

	void* rva008D1E70(int n);
};

void* Rva008D1E70Node::rva008D1E70(int n)
{
	int depth = 0;
	Rva008D1E70Node* p = m_4c;
	while (p)
	{
		p = p->m_4c;
		++depth;
	}

	if (n > depth)
        return (void*)-1;
    Rva008D1E70Node* cur = this;
    if (depth != n) {
        depth -= n;
        do { --depth; cur = cur->m_4c; } while (depth);
    }
    return cur->m_8;
}

// Retail008D2130,393bytes: matched counter callbacks reach this existing
// opaque BfmeThingCBC::bfmeStepCBC spelling. No EA class identity asserted.
// Two constructor-expression lifetimes recover the native EH states.
// Evidence: targets/game/reverse/identity_evidence/008d2130-round57-native-lifetime.md
extern void *(*Rva008C5D70Alloc)(unsigned int);
extern void (*TheBfmeFree)(void *, unsigned int);
class BfmeThingBE {
public:
 BfmeThingBE();
 static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
 static void operator delete(void *p,unsigned n) { TheBfmeFree(p,n); }
 void *m_nested;
};
// Retail unwind state 0 pushes 16 and the allocation, then calls the 0x008976D0 thunk.
struct Gen_uws16_008976d0 { static void operator delete(void *,unsigned); };
// The sized delete at 0x008976D0 is the import jump that imports_000.cpp owns.
#pragma comment(linker, "/alternatename:??3Gen_uws16_008976d0@@SAXPAXI@Z=?ji_008976d0@@YAXXZ")
class Rva0089C860State : public Gen_uws16_008976d0 {
public:
 Rva0089C860State *initialize(int);
 static void *operator new(unsigned n) { return Rva008C5D70Alloc(n); }
 int m_value,m_first,m_second,m_third;
};
// Retail calls initialize() from an inlined constructor. That wrapper gets a name
// of its own, so that its copy does not claim ??0Rva0089C860State (0x0089C860).
// ??0Rva0089C860StateNew@@QAE@H@Z absent-from-retail
class Rva0089C860StateNew : public Rva0089C860State
{
public:
	Rva0089C860StateNew(int value) { initialize(value); }
};
#include "Rva008D2130List.h"
class BfmeD1046 { public:void bfmeReset1046(int); };
class BfmeA1227 {
public:
 void bfmeDump1227(void *,int);
 int m_bfme00;
 void *m_bfme04;
};
struct Rva008D2130Table { unsigned m_00,m_04; BfmeA1227 m_08; };
struct BfmeCounter8C5700 {
 char m_reserved[0x0c];
 Rva008D2130Table *m_0c;
 Rva0089C860State *m_10;
 int m_14;
 int m_count;
 unsigned m_flags;
 int m_20;
 Rva008D2130List m_24;
};
class BfmeThingCBC {
public:
 void bfmeStepCBC(int count);
 char m_reserved[0x50];
 BfmeCounter8C5700 *m_counter;
};
class BfmeNode1236List {
public:
 void bfmeProcess1236(void *walk,void *owner,int frame);
};
static __forceinline void Rva008D2130Dispatch(BfmeA1227 *frames,Rva008D2130List *list,BfmeThingCBC *owner,int index) {
 ((BfmeNode1236List *)frames)->bfmeProcess1236(list,owner,index);
}
void BfmeThingCBC::bfmeStepCBC(int count) {
 BfmeCounter8C5700 *counter=m_counter;
 if(count<0 || count>=counter->m_0c->m_08.m_bfme00 || count==counter->m_count) return;
 if(count==counter->m_count+1) {
  counter->m_count=count;
  Rva008D2130Dispatch(&counter->m_0c->m_08,&counter->m_24,this,count);
 } else {
  BfmeThingBE *old=counter->m_24.getState008BD690();
  BfmeThingBE *replacement=new BfmeThingBE;
  Rva0089C860State *temporary=new Rva0089C860StateNew(8);
  counter->m_24.setState008BD6A0(replacement);
  Rva0089C860State *previous=counter->m_10;
  counter->m_10=temporary;
  ((BfmeD1046 *)&counter->m_24)->bfmeReset1046(0);
  for(counter->m_count=0;counter->m_count<=count && counter->m_count<counter->m_0c->m_08.m_bfme00;++counter->m_count)
   Rva008D2130Dispatch(&counter->m_0c->m_08,&counter->m_24,this,counter->m_count);
  counter->m_count=count;
  counter->m_24.setState008BD6A0(old);
  counter->m_10=previous;
  counter->m_24.rva008BDE60(replacement,temporary,previous);
 }
 counter->m_24.m_04=counter->m_count;
 counter->m_0c->m_08.bfmeDump1227(this,counter->m_count);
}
