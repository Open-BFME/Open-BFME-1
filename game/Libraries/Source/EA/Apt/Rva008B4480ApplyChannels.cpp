// cl: /DNDEBUG /MD /EHsc
// RVA 008B4480: eight independently looked-up channels; address-derived layouts.
class AptValue { public: int toInteger() const; };
class BfmeTab1024 { public: int bfmeFind1024(int); };
struct Value008B4480 {
 int m_f0;
 union { unsigned m_flags; struct { unsigned m_type:6; unsigned rest:26; }; };
 char pad08[0x20]; float m_f28,m_f2C,m_f30,m_f34,m_f38,m_f3C,m_f40,m_f44;
};
struct Owner008B4480 { char pad00[0x20]; Value008B4480 *m_f20; };
struct Rva008AE770Stack
{
	int m_count;
	int m_rva0133874C;
	Value008B4480** m_rva01338750;
};
extern Rva008AE770Stack Rva008AE770TheStack;
extern AptValue *g_bfmeFallbackDB;
// Retail owns each of these as a zero dword in .data; the table below stores
// through their addresses, so they are this unit's definitions.
int key01338668 = 0;		// retail 0x01338668
int key01338670 = 0;		// retail 0x01338670
int key01338568 = 0;		// retail 0x01338568
int key0133856C = 0;		// retail 0x0133856C
int key01338514 = 0;		// retail 0x01338514
int key01338518 = 0;		// retail 0x01338518
int key013384F4 = 0;		// retail 0x013384F4
int key013384F8 = 0;		// retail 0x013384F8
AptValue *aptApplyChannels008B4480(Owner008B4480 *self,int argc) {
 if(argc<=0) goto done;
 {
  Rva008AE770Stack& stk = Rva008AE770TheStack;
  Value008B4480** args = stk.m_rva01338750;
  Value008B4480 *v=args[stk.m_count-1];
  Value008B4480 *out=self->m_f20;
  if(!((unsigned char)~(out->m_flags>>15)&1)) {
   unsigned bits=v->m_flags;
   if(bits&0x8000) {
    if(v->m_type==0x1b && !((unsigned char)~(bits>>15)&1)) {
     BfmeTab1024 *tab=(BfmeTab1024*)((char*)v+8);
     AptValue *value=(AptValue*)tab->bfmeFind1024((int)&key01338668);
     if(value) out->m_f2C=value->toInteger()*0.01f;
     value=(AptValue*)tab->bfmeFind1024((int)&key01338670);
     if(value) out->m_f3C=value->toInteger()*(1.0f/255.0f);
     value=(AptValue*)tab->bfmeFind1024((int)&key01338568);
     if(value) out->m_f30=value->toInteger()*0.01f;
     value=(AptValue*)tab->bfmeFind1024((int)&key0133856C);
     if(value) out->m_f40=value->toInteger()*(1.0f/255.0f);
     value=(AptValue*)tab->bfmeFind1024((int)&key01338514);
     if(value) out->m_f34=value->toInteger()*0.01f;
     value=(AptValue*)tab->bfmeFind1024((int)&key01338518);
     if(value) out->m_f44=value->toInteger()*(1.0f/255.0f);
     value=(AptValue*)tab->bfmeFind1024((int)&key013384F4);
     if(value) out->m_f28=value->toInteger()*0.01f;
     value=(AptValue*)tab->bfmeFind1024((int)&key013384F8);
     if(value) out->m_f38=value->toInteger()*(1.0f/255.0f);
    }
   }
  }
 }
done:
 return g_bfmeFallbackDB;
}
