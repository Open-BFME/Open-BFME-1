// cl: /DNDEBUG /MD /EHsc /O2
//
// Open-BFME5: retail 0x000E9A40, 150 bytes. BfmeBaseVUQ (Snapshot) destructor
// family: own vtable 0x01084DF0 stored at entry, five destructible
// sub-objects torn down under an SEH frame (states 4..0), base vtable
// 0x01073744 restored implicitly via the base-class chain (no explicit call
// -- BfmeBaseVUQ's own destructor is trivial and MSVC inlines it).
//
// Unwind map (build/ehmap.py 0x011E89A8) confirms 5 states and that state
// 0's cleanup action calls ??1Snapshot@@UAE@XZ directly on `this`, i.e. the
// implicit base-class destructor -- matching BfmeBaseVUQ's real identity as
// Snapshot elsewhere in this codebase.
//
// Member shape read off the bytes:
//   +0x144  a ThingTemplate*-keyed _Rb_tree (retail dtor 0x0003D61D, already
//           matched/landed as the real STL symbol in
//           ThingTemplateRbTreeDestructorThunk.cpp) -- state 0, torn down LAST
//   +0x150  an array of 32 of the SAME tree shape (0xc bytes each = 0x180),
//           destroyed via the eh vector destructor iterator
//           (??_M@YGXPAXIHP6EX0@Z@Z); the per-element destructor pointer
//           pushed is the incremental-link thunk chain at 0x0001CDCD (->
//           0x000E9A30 -> 0x0003D61D), NOT the direct address the single
//           trees below call, so it needs its own address-derived pin --
//           state 1
//   +0x2D0  a second lone tree -- state 2
//   +0x2DC  a third lone tree -- state 3
//   +0x2E8  a StringBase<unsigned short> (UnicodeString) releaseBuffer
//           (retail 0x008881D0) -- state 4, torn down FIRST
//
// Identity: ScoreKeeper. The matched constructor (0x000EA390) stores the same
// vtable and builds the same members; ilt_oracle confirms ??1ScoreKeeper here.

class BfmeBaseVUQ
{
public:
	virtual ~BfmeBaseVUQ(void) { }
	// Retail's table 0x01073744 has three pure-call slots after the destructor.
	virtual void LoadPostProcess() = 0;
	virtual const char *GetSnapshotName() = 0;
	virtual void DoXfer(class Xfer &xfer) = 0;
};

extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
extern "C" void __identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ")() throw(...);

class BfmeMapTree000E9A40
{
public:
	__forceinline ~BfmeMapTree000E9A40(void)
	{
		union { void (*symbol)(); void (BfmeMapTree000E9A40::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}				// retail 0x0003D61D

private:
	unsigned char m_pad[0xc];
};

class BfmeArrTree000E9A40
{
public:
	__forceinline ~BfmeArrTree000E9A40() { union { void (*raw)(); void (BfmeArrTree000E9A40::*call)(); } u; u.raw = __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@@_STL@@QAE@XZ"); (this->*u.call)(); }				// retail 0x0001CDCD (thunk chain -> 0x0003D61D)

private:
	unsigned char m_pad[0xc];
};

class BfmeDtorMemberG000E9A40
{
public:
	__forceinline ~BfmeDtorMemberG000E9A40(void)
	{
		union { void (*symbol)(); void (BfmeDtorMemberG000E9A40::*member)(); } call;
		call.symbol = &__identifier("?releaseBuffer@?$StringBase@G@@AAEXXZ");
		(this->*call.member)();
	}			// retail 0x008881D0

private:
	void *m_data;
};

class ScoreKeeper : public BfmeBaseVUQ
{
public:
	virtual ~ScoreKeeper(void);
	virtual void bfmePure000E9A40(void) = 0;	// keeps MSVC from emitting its own vftable

private:
	unsigned char m_pad004[0x140];				// +0x04, untouched by this body
	BfmeMapTree000E9A40 m_map0;				// +0x144
	BfmeArrTree000E9A40 m_arr[0x20];			// +0x150
	BfmeMapTree000E9A40 m_map2;				// +0x2D0
	BfmeMapTree000E9A40 m_map3;				// +0x2DC
	BfmeDtorMemberG000E9A40 m_str;				// +0x2E8
};

// @??1ScoreKeeper@@UAE@XZ 0x000E9A40
ScoreKeeper::~ScoreKeeper(void)
{
}
