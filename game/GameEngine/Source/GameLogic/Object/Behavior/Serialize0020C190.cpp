// Retail RVA 0x0020C190; address-derived owner. Versioned field transfer.
// Xfer slots are witnessed at +0x28/+0x68/+0x74/+0x78/+0x8c.
// The local version constructor preserves retail stack-slot allocation.
// ThrowInfo VA 0x011DFE5C is the RTTI-proven eight-byte XferException.
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib /Igame/GameEngine/Source/Common/System
// stlport
#define _STLP_NO_EXCEPTIONS 1
#include <list>
#include "../../../../../Libraries/Source/string/StringBase.h"
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length==0; }
#include "ascii_string.h"
#include "../../../../../Libraries/Source/xfer/xfer.h"
class XferException { public: XferException(int,const char*,...); XferException(const XferException&); ~XferException(); char* text; int tag; };
struct TransferVersion0020C190 : Xfer::Version { TransferVersion0020C190(unsigned char a,unsigned char b) { data[0]=a;data[1]=b; } };
class Serialize0020C190;
class BfmeSeedTarget;
class FlagPairTarget;
class Rva001EF3D0Caller { public: void invoke(FlagPairTarget*); };
class Gen002B2080 { public: void handle(FlagPairTarget*); };
class BfmeSubAccept_00029DAC { public: void bfmeAccept(BfmeSeedTarget*); };
class ThingTemplate;
class BfmeThingFactory { public: const ThingTemplate* findTemplate(const AsciiString&); };
class ThingFactory;
extern ThingFactory* TheThingFactory;
#define Rva01336E50EmptyString AsciiString::TheEmptyString
Xfer* xferListInt(Xfer*,_STL::list<int>*);
BfmeSeedTarget* bfmeHandOver_0000FFE2(BfmeSeedTarget*,void*);
struct Template0020C190 { char pad00[0x20]; AsciiString name20; };
class Serialize0020C190 { public:
 char pad00[0x34]; Template0020C190* field34; int field38,field3C,field40;
 _STL::list<int> list44; int field48; bool flag4C,flag4D,flag4E; char pad4F; int field50; unsigned field54,field58;
 void xfer(Xfer*);
};

// The XferException throw record at VA 0x011DFE5C is recorded as
// ?g_guardTargetTypeThrowInfo@@3HA. A throw expression would mint the compiler's
// private name for it, so the exception is built in eight bytes of stack
// storage and thrown through the recorded name.
extern void __declspec(noreturn) __stdcall _CxxThrowException(void *, void *);
extern int g_guardTargetTypeThrowInfo;
struct XferErrorStorage { char *text; int tag; };
#define THROW_XFER_EXCEPTION(args) do { XferErrorStorage xferErrorStorage; \
	((XferException *)&xferErrorStorage)->XferException::XferException args; \
	_CxxThrowException(&xferErrorStorage, &g_guardTargetTypeThrowInfo); } while (0)
void Serialize0020C190::xfer(Xfer* xfer) {
 ((Rva001EF3D0Caller*)this)->invoke((FlagPairTarget*)xfer);
 TransferVersion0020C190 version(1,3);
 *xfer==version;
 if(version.data[1]>=3) ((Gen002B2080*)this)->handle((FlagPairTarget*)xfer);
 if(!xfer->IsLightCRC()) {
 *xfer==flag4E;
 if(version.data[1]>=2) {
  ((BfmeSubAccept_00029DAC*)((char*)this+0x2c))->bfmeAccept((BfmeSeedTarget*)xfer);
  *xfer==field58;
 }
 AsciiString name;
 name=field34 ? field34->name20 : Rva01336E50EmptyString;
 *xfer==name;
 if(xfer->IsLoading()) {
  field34=0;
  if(!name.isEmpty()) {
   field34=(Template0020C190*)((BfmeThingFactory*)TheThingFactory)->findTemplate(name);
   if(!field34) THROW_XFER_EXCEPTION((5,0));
  }
 }
 *xfer==field38; *xfer==field3C; *xfer==field40;
 if(xfer->IsLoading()) list44.clear();
 xferListInt(xfer,&list44);
 bfmeHandOver_0000FFE2((BfmeSeedTarget*)xfer,&field48);
 *xfer==flag4C; *xfer==flag4D; *xfer==field50; *xfer==field54;
}
}





