// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib
// RVA 0x00574500, 1152 bytes: the score screen's window message handler.
// Resting the mouse on a unit row for ten messages shows whether the unit may be
// renamed and keeps that tooltip up after seven; selecting a row opens the rename
// entry on the unit's current name; finishing the entry accepts it.
// Body follows AptScoreScreen::OnSystemMsg of the Open-BFME-2 reference; the BFME 1
// spelling is unproven, so the name keeps the address.
// The mouse arm returns by itself: with a break VC7.1 keeps x in EBP, not EBX.
#include "ascii_string.h"
#include "unicode_string.h"
inline UnicodeString::UnicodeString() { m_text=0; }
inline UnicodeString::UnicodeString(const UnicodeString& s) { ((StringBase<unsigned short>*)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short>*)&s); }
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short>*)this)->releaseBuffer(); }
inline UnicodeString& UnicodeString::operator=(const UnicodeString& s) { ((StringBase<unsigned short>*)this)->set(*(const StringBase<unsigned short>*)&s); return *this; }
class BfmeMsgHandler { public: int defaultHandler(int,void*,void*); };
class GameWindow { public: int winEnable(bool); };
void* GadgetListBoxGetItemData(GameWindow*,int,int);
int GadgetListBoxGetEntryBasedOnXY(GameWindow*,int,int,int&,int&);
void GadgetTextEntrySetText(GameWindow*,UnicodeString);
class LivingWorldArmy { public: AsciiString getName() const; };
struct ScoreRecord00574500 { char at00[0x78]; UnicodeString at78; };
enum KindOfType { Kind00574500=0x59 };
class ThingTemplate { public: bool isKindOf(KindOfType) const; };
struct Template00574500 { char at00[0xc]; UnicodeString at0c; };
class BfmeThingFactory { public: const ThingTemplate* findTemplate(const AsciiString&); };
class ThingFactory;
extern ThingFactory* TheThingFactory;
class WindowManager { public: void unidentified_00015235(int,const char*,int,const void*,int,int,int,int); };
extern WindowManager* g_rva012F19E8WindowManager;
class GameWindowManager { public:
virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9(); virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23(); virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29(); virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35(); virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41(); virtual void slot42(); virtual void slot43();
virtual int winSetFocus(GameWindow*);
};
extern GameWindowManager* TheWindowManager;
class GameTextInterface { public:
virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8();
virtual UnicodeString fetch(AsciiString,bool* =0);
};
extern GameTextInterface* TheGameText;
struct RGBColor;
class Mouse { public: void setCursorTooltip(UnicodeString,int,const RGBColor*,float); };
extern Mouse* TheMouse;
class BfmeAptScreenScoreScreen : public BfmeMsgHandler {
public:
 int rva00574500(int message,unsigned int argument,unsigned int data);
 void _bfme_renameAccept(const char*);
 char at00[0x250]; int m_movie; char at254[0xbc];
 GameWindow* m_listBox; GameWindow* m_textEntry; ScoreRecord00574500* m_record; int m_row;
 int at320; int m_x; int m_y; int m_hoverTicks; AsciiString m_tooltip;
};
int BfmeAptScreenScoreScreen::rva00574500(int message,unsigned int data1,unsigned int data2) {
 switch(message) {
 case 0x18: {
  if((GameWindow*)data1!=m_listBox) break;
  int x=data2&0xffff;
  int y=data2>>16;
  if(x==m_x && y==m_y) ++m_hoverTicks; else m_hoverTicks=0;
  int row,column;
  GadgetListBoxGetEntryBasedOnXY((GameWindow*)data1,x,y,row,column);
  if(m_hoverTicks==10) {
   if(column!=0) {
    AsciiString label("APT:NULL");
    TheMouse->setCursorTooltip(TheGameText->fetch(label),-1,0,1.0f);
    m_tooltip=label;
   }
   if(column==0) {
    AsciiString label;
    m_record=(ScoreRecord00574500*)GadgetListBoxGetItemData(m_listBox,row,0);
    if(m_record) {
     const ThingTemplate* type=0;
     if(TheThingFactory) type=((BfmeThingFactory*)TheThingFactory)->findTemplate(((const LivingWorldArmy*)m_record)->getName());
     if(type && type->isKindOf(Kind00574500)) { label="TOOLTIP:YouMayNotRenameAHero"; TheMouse->setCursorTooltip(TheGameText->fetch(label),-1,0,1.0f); }
     else { label="TOOLTIP:ClickToRenameThisUnit"; TheMouse->setCursorTooltip(TheGameText->fetch(label),-1,0,1.0f); }
    }
    m_tooltip=label;
   }
  } else if(m_hoverTicks>7 && column==0) TheMouse->setCursorTooltip(TheGameText->fetch(m_tooltip),-1,0,1.0f);
  m_x=x;
  m_y=y;
  return 1; }
 case 0x4014: {
  if((GameWindow*)data1!=m_listBox || !m_listBox || !m_textEntry || (int)data2<0) break;
  int row=(int)data2;
  m_record=(ScoreRecord00574500*)GadgetListBoxGetItemData(m_listBox,row,0);
  if(!m_record) break;
  m_row=row;
  const ThingTemplate* type=0;
  if(TheThingFactory) {
   type=((BfmeThingFactory*)TheThingFactory)->findTemplate(((const LivingWorldArmy*)m_record)->getName());
   if(type && type->isKindOf(Kind00574500)) { m_record=0; m_row=-1; break; }
  }
  UnicodeString name;
  ScoreRecord00574500* record=m_record; const UnicodeString& recordName=record->at78;
  if(recordName.isNotEmpty()) name=recordName;
  else if(type) name=((const Template00574500*)type)->at0c;
  GadgetTextEntrySetText(m_textEntry,name);
  TheWindowManager->winSetFocus(m_textEntry);
  m_listBox->winEnable(false);
  int movie=m_movie; g_rva012F19E8WindowManager->unidentified_00015235(movie,"openRenamePersistentUnit",0,0,0,0,0,0);
  break; }
 case 0x4030:
  if((GameWindow*)data1==m_textEntry && !data2 && m_record) {
   _bfme_renameAccept(0);
   g_rva012F19E8WindowManager->unidentified_00015235(m_movie,"closeRenamePersistentUnit",0,0,0,0,0,0);
  }
  break;
 default: return defaultHandler(message,(void*)data1,(void*)data2);
 }
 return 1;
}
