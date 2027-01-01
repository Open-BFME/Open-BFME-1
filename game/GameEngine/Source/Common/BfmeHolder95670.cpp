extern void (*TheBfmeFree)(void *p, unsigned int bytes);

class BfmeDropObjectA
{
public:
	~BfmeDropObjectA(void);

	void operator delete(void *p, unsigned int bytes) { TheBfmeFree(p, bytes); }

private:
	char m_bfmePad[0x18];
};

// Retail caller 0x00896AF0 constructs this four-byte incoming reference by
// copying the pointer, incrementing its count, and registering its stack slot
// for exception cleanup. The callee retains its member then releases this
// by-value parameter; a raw pointer declaration hides the caller lifetime.
class BfmeRefVGO
{
public:
 BfmeRefVGO(const BfmeRefVGO &other) : m_bfmeP(other.m_bfmeP)
 {
  if(m_bfmeP) ++*(int*)m_bfmeP;
 }
 ~BfmeRefVGO()
 {
  if(m_bfmeP && --*(int*)m_bfmeP==0) delete m_bfmeP;
 }
 BfmeDropObjectA *m_bfmeP;
};

class Gen_00895670
{
public:
 Gen_00895670(BfmeRefVGO obj, void *extra);
private:
 void *m_zero;
 BfmeDropObjectA *m_obj;
 void *m_extra;
 char m_flag;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in AptLinkerLoad00896AF0.cpp.
inline __declspec(noinline) Gen_00895670::Gen_00895670(BfmeRefVGO obj, void *extra)
{
 m_zero=0;
 m_obj=obj.m_bfmeP;
 if(obj.m_bfmeP) ++*(int*)obj.m_bfmeP;
 m_extra=extra;
 m_flag=0;
}

struct ForceGen_00895670Gen_00895670Tag {};
inline void *operator new(unsigned int, void *memory, ForceGen_00895670Gen_00895670Tag *)
{
	return memory;
}

// ?forceGen_00895670Gen_00895670@@YAXPAXVBfmeRefVGO@@0@Z absent-from-retail
void forceGen_00895670Gen_00895670(void *memory, BfmeRefVGO obj, void *extra)
{
	new (memory, (ForceGen_00895670Gen_00895670Tag *)0) Gen_00895670(obj, extra);
}
