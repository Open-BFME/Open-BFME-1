// cl: /DNDEBUG /MD /EHsc
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?initialize@ElvenTextAssets00471900@@QAEXXZ")() throw(...);
extern "C" void __identifier("?draw@Rva00470C90@@QAEXPAVText00470C90@@PBUICoord2D@@I@Z")() throw(...);
extern "C" void __identifier("?getField74@Rva00471460@@QBEHXZ")() throw(...);
extern "C" void __identifier("?get@Rva00471470Owner@@QBEHXZ")() throw(...);
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@AAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
#pragma comment(linker, "/alternatename:?releaseBuffer@BFMERetailAsciiString@@QAEXXZ=?releaseBuffer@?$StringBase@D@@AAEXXZ")
//
// The deleting-destructor caller at 0x00471850 pairs this body with the
// credited constructor at 0x00471390.  The vtable at 0x010F756C identifies
// the object, and the destructor releases both pointer ranges, the owned
// object, and the name string.

namespace _STL {

template <bool Threads, int Instance>
class __node_alloc {
  static void _M_deallocate(void *memory, unsigned int bytes);

public:
  static void deallocate(void *memory, unsigned int bytes) {
    if (bytes > 128)
      ::operator delete(memory);
    else
      _M_deallocate(memory, bytes);
  }
};

}

class BfmeOwnedWB {
public:
  virtual ~BfmeOwnedWB();
};

class BFMERetailAsciiString {
public:

  void releaseBuffer();

private:
  char *m_data;
};
// Destroys through a differently named helper so this TU emits no
// ??1BFMERetailAsciiString COMDAT: retail has exactly one selected copy of that
// thunk (the ledger's 0x0000D828 carve) and every emitter here collided with it
// (census duplicate, 28 units). The body is unchanged, so call sites still
// inline to ?releaseBuffer@BFMERetailAsciiString at 0x00887940.
class BfmeRetString : public BFMERetailAsciiString
{
public:
	BfmeRetString() { }
	~BfmeRetString() { releaseBuffer(); }
};


struct BfmePointerVectorWB {
  BfmeOwnedWB **m_start;
  BfmeOwnedWB **m_finish;
  BfmeOwnedWB **m_capacity;

  __forceinline ~BfmePointerVectorWB() {
    BfmeOwnedWB **start = m_start;
    if (start != 0) {
      unsigned int bytes = (unsigned int)((m_capacity - start) * 4);
      _STL::__node_alloc<true, 0>::deallocate(start, bytes);
    }
  }
};

class BfmeEmptyWB {
public:
  __forceinline ~BfmeEmptyWB() {}
};

__declspec(novtable) class BfmeGuardWB {
public:
  __forceinline virtual ~BfmeGuardWB() {}
  BFME_TABLE_BASE
  virtual void method1() = 0;
  virtual void method2() = 0;
  virtual void method3() = 0;
  virtual void method4() = 0;

public:
  char m_padding[0x18];
};

class Gen_00471390 : public BfmeGuardWB {
public:
  virtual ~Gen_00471390();
  BFME_TABLE_SLOT( method1, BfmeGuardWB, "?initialize@ElvenTextAssets00471900@@QAEXXZ" )
  BFME_TABLE_SLOT( method2, BfmeGuardWB, "?draw@Rva00470C90@@QAEXPAVText00470C90@@PBUICoord2D@@I@Z" )
  BFME_TABLE_SLOT( method3, BfmeGuardWB, "?getField74@Rva00471460@@QBEHXZ" )
  BFME_TABLE_SLOT( method4, BfmeGuardWB, "?get@Rva00471470Owner@@QBEHXZ" )

private:
  BfmePointerVectorWB m_first;
  BfmePointerVectorWB m_second;
  BfmeOwnedWB *m_owned;
  int m_unused;
  BfmeRetString m_name;
  char m_tail[0x10];
};

// ??1Gen_00471390@@UAE@XZ
Gen_00471390::~Gen_00471390() {
  BfmeOwnedWB **finish = m_second.m_finish;
  for (BfmeOwnedWB **it = m_second.m_start; it != finish; ++it) {
    BfmeOwnedWB *owned = *it;
    if (owned)
      delete owned;
  }

  if (m_owned)
    delete m_owned;
  m_owned = 0;
}

void bfmeInvokeGen00471390Dtor(Gen_00471390 *object) {
  object->~Gen_00471390();
}
