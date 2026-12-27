// cl: /DNDEBUG /DWIN32 /MD /EHsc
// Retail RVA 004C1B60 /156. Named UI callers establish the ControlBar
// receiver (the BfmeConv1022 caller loads VA012F33F8/TheControlBar); the method and temporary adapter retain address-derived names.
// The adapter installs vtable VA10FD964 with six slots. Its base table
// VA10EDAA0 contains a scalar destructor followed by five pure virtuals.
// Existing PartitionFilterPossibleToAttack labels on this table do not prove
// this UI adapter identity and are deliberately not used here.
// EH cleanupC290E0 reaches base destructor4C1150 installing10EDAA0.
class GameWindow { public: unsigned winGetStyle(); };
void *GadgetButtonGetData(GameWindow *);
struct BfmeMsgDN;
// The non-destructor slots are placeholders in this partial ABI view; only
// slot 1 is defined here. Their retail targets are 4C1AE0, 4C1160, 4C1C30,
// 4C1180 and 4C1240, in order. No semantic method identities are claimed.
class Rva004C1510Handle;
class Rva004C1150AdapterBase {
public:
 virtual ~Rva004C1150AdapterBase() {}
 virtual Rva004C1510Handle slot04() = 0;
 virtual void slot08() = 0;
 virtual void slot0C() = 0;
 virtual void slot10() = 0;
 virtual void slot14() = 0;
};
class Rva004C1510Handle {
public:
 Rva004C1510Handle(Rva004C1150AdapterBase *p):m_ptr(p) {}
 Rva004C1510Handle(Rva004C1510Handle &other):m_ptr(other.release()) {}
 ~Rva004C1510Handle() { delete m_ptr; }
 Rva004C1150AdapterBase *release() { Rva004C1150AdapterBase *p=m_ptr;m_ptr=0;return p; }
private:
 Rva004C1150AdapterBase *m_ptr;
};
class ControlBar;
extern "C" void __identifier("?get@Rva004C1160@@QAEHXZ")() throw(...);
extern "C" void __identifier("?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z")() throw(...);
extern "C" void __identifier("?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoCWD@@YAHXZ")() throw(...);
class Rva004C1B60Adapter:public Rva004C1150AdapterBase {
public:
 Rva004C1B60Adapter(ControlBar *owner,GameWindow *window,void *data)
  :m_owner(owner),m_window(window),m_data(data) {}
 virtual ~Rva004C1B60Adapter() {}
 virtual Rva004C1510Handle slot04();
 virtual void slot08()
 {
     union { void (*symbol)(); void (Rva004C1B60Adapter::*member)(); } call;
     call.symbol = &__identifier("?get@Rva004C1160@@QAEHXZ");
     (this->*call.member)();
 }
 virtual void slot0C()
 {
     union { void (*symbol)(); void (Rva004C1B60Adapter::*member)(); } call;
     call.symbol = &__identifier("?rva004C1C30@Rva004C1B60Adapter@@UAEXAAVUnicodeString@@000@Z");
     (this->*call.member)();
 }
 virtual void slot10()
 {
     union { void (*symbol)(); void (Rva004C1B60Adapter::*member)(); } call;
     call.symbol = &__identifier("?bfmeEquals@Gen_004c1180@@QBEHPBV1@@Z");
     (this->*call.member)();
 }
 virtual void slot14()
 {
     union { void (*symbol)(); void (Rva004C1B60Adapter::*member)(); } call;
     call.symbol = &__identifier("?bfmeGoCWD@@YAHXZ");
     (this->*call.member)();
 }
 ControlBar *m_owner;GameWindow *m_window;void *m_data;
};
class ControlBar {
public:
 void rva004C1B60(GameWindow *,void *);
 void bfmeShowDN(BfmeMsgDN *);
};
extern ControlBar *TheControlBar;
class WinInstanceData;
void commandButtonTooltip(GameWindow *window, WinInstanceData *, unsigned int)
{
 TheControlBar->rva004C1B60(window, 0);
}
void ControlBar::rva004C1B60(GameWindow *window,void *data)
{
 if(!data) {
  if(!window) return;
  if(window->winGetStyle()&1) {
   data=GadgetButtonGetData(window);
   if(!data) return;
  } else if(!(window->winGetStyle()&0x200) && !(window->winGetStyle()&0x80)) return;
 }
 Rva004C1B60Adapter adapter(this,window,data);
 bfmeShowDN((BfmeMsgDN *)&adapter);
}
// Slot 1 (4C1AE0): heap copy of the adapter handed back as the owning
// handle that caller 4C15D0 steals (see ControlBarRva004C1510Handle.cpp).
Rva004C1510Handle Rva004C1B60Adapter::slot04()
{
 Rva004C1510Handle h(new Rva004C1B60Adapter(*this));
 return h;
}
