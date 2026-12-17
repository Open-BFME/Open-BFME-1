// cl: /DNDEBUG /MD /EHsc
//
// Open-BFME5: LargeGroupAudioUnusedKnownKeys scalar-deleting destructor at
// retail RVA 0x003CDEA0 (30 bytes). The exact default/copy constructors at
// 0x003CD450/0x003CD590 install vtable 0x010EE0FC and the matched complete
// destructor at 0x003CDED0 tears down the key-map member at +0x0C. The
// authored constructor/destructor/collector TUs establish this named class
// and its layout.

class LargeGroupAudioUnusedKnownKeys
{
public:
	// A unit-only ctor: constructing through it emits the vftable and with it
	// ??_G. The implicit default ctor was a non-retail inline copy of the real
	// ??0LargeGroupAudioUnusedKnownKeys@@QAE@XZ (0x003CD450), and the copy ctor
	// has a retail twin (0x003CD590), so neither may be emitted here.
	// ??0LargeGroupAudioUnusedKnownKeys@@QAE@H@Z absent-from-retail
	explicit LargeGroupAudioUnusedKnownKeys(int) {}
	virtual ~LargeGroupAudioUnusedKnownKeys();
};

void forceLargeGroupAudioUnusedKnownKeysDeletingDestructor()
{
	LargeGroupAudioUnusedKnownKeys value(0);
}
