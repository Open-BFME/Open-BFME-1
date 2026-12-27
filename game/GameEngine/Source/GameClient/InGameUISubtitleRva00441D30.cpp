// cl: /DNDEBUG /MD /EHsc /O2 /Ob2 /Igame/Libraries/Source/WWVegas/WWLib
// Complete 585B InGameUI slot-19 body and its 233B private helper.
// Canonical string headers; address-qualified BFME ABI views, never instantiated
// as substitute native owners. Evidence: 00441d30-coupled-subtitle-recovery.md.
#include <stddef.h>
#include "unicode_string.h"
#include "ascii_string.h"
template<> inline bool StringBase<unsigned short>::isEmpty() const { return !m_data || m_data->length == 0; }
template<> inline unsigned short StringBase<unsigned short>::getCharAt(int index) const { return m_data ? m_data->data[index] : 0; }
inline UnicodeString::UnicodeString() {m_text=0;}
inline UnicodeString::UnicodeString(const UnicodeString &o) {((StringBase<unsigned short>*)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short>*)&o);}
inline UnicodeString::UnicodeString(const UnicodeString &o,int start,int len) {((StringBase<unsigned short>*)this)->StringBase<unsigned short>::StringBase(*(const StringBase<unsigned short>*)&o,start,len);}
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short>*)this)->releaseBuffer(); }
class AsciiString;class GameFont;class DisplayString;class DisplayStringManager;
extern DisplayStringManager *TheDisplayStringManager;
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" void __identifier("?UpdateDiplomacyBriefingText@@YAXABVUnicodeString@@_N@Z")() throw(...);extern "C" void __identifier("?adjustFontSize@GlobalLanguageData@@QAEHH@Z")() throw(...);extern "C" void __identifier("?getFont@FontLibraryBFMERetail@@QAEPAVGameFont@@PAVAsciiString@@ME@Z")() throw(...);
class FontLibrary { public: GameFont *getFont(AsciiString*,float,bool); };
class GlobalLanguage { public: int adjustFontSize(int); };
extern GlobalLanguage *TheGlobalLanguageData;extern FontLibrary *TheFontLibrary;
class Rva00441D30Calls {};
typedef int (Rva00441D30Calls::*Adjust)(int);
typedef GameFont *(Rva00441D30Calls::*Font)(const AsciiString&,float,bool);
__forceinline Adjust adjustCall(){union{void(*raw)();Adjust m;}p;p.raw=__identifier("?adjustFontSize@GlobalLanguageData@@QAEHH@Z");return p.m;}
__forceinline Font fontCall(){union{void(*raw)();Font m;}p;p.raw=__identifier("?getFont@FontLibraryBFMERetail@@QAEPAVGameFont@@PAVAsciiString@@ME@Z");return p.m;}
// Address-qualified ABI view for the native display's BFME slots, including
// native UnicodeString transport and its canonical substring constructor.
class Rva0043E5C0Display {
public:
 virtual void s0()=0;
 virtual void s4(UnicodeString)=0;
 virtual UnicodeString s8()=0;
 virtual void sc()=0;virtual void s10()=0;virtual void s14()=0;virtual void s18(GameFont*)=0;virtual void s1c()=0;
 virtual void s20()=0;virtual void s24()=0;virtual void s28()=0;virtual void s2c()=0;
 virtual void s30()=0;virtual void s34()=0;virtual void s38()=0;
 virtual void s3c(int*,int*)=0;virtual void s40()=0;virtual void s44()=0;virtual void s48()=0;
 virtual void s4c()=0;virtual void s50()=0;virtual void s54()=0;virtual void s58(unsigned short)=0;
 virtual void s5c(const UnicodeString&)=0;
};
static int rva0043e5c0(Rva0043E5C0Display *display,const UnicodeString&text,int index)
{
 int end=index;
 while(end<text.getLength() && text.getCharAt(end)!=10) ++end;
 if(end>index) {
  UnicodeString old=display->s8();
  display->s4(UnicodeString(text,index,end-index));
  int width,height;display->s3c(&width,&height);
  display->s4(old);
  return width;
 }
 return 0;
}
// Absent-from-retail caller preserves the real helper's nonconstant index domain.
int forceRva0043E5C0(Rva0043E5C0Display *d,const UnicodeString &s,int i) {return rva0043e5c0(d,s,i);}
class Rva00441D30Manager {public:
virtual void s0()=0;virtual void s4()=0;virtual void s8()=0;virtual void sc()=0;virtual void s10()=0;
virtual void s14()=0;virtual void s18()=0;virtual void s1c()=0;virtual void s20()=0;virtual Rva0043E5C0Display *s24()=0;
};
struct Rva00441D30Record {
 UnicodeString f00;unsigned f04;Rva0043E5C0Display *f08[4];int f18[4];Rva0043E5C0Display *f28;
 unsigned f2c,f30,f34,f38;unsigned f3c,f40;bool f44;
};
class Rva00441D30 {
public:
 void method(UnicodeString text,int duration);
 __forceinline Rva00441D30Record *&record(){return *(Rva00441D30Record**)((char*)this+0x818);}
};
class Rva00441D30OwnerSlots { public:
 virtual void s00()=0;virtual void s04()=0;virtual void s08()=0;virtual void s0c()=0;
 virtual void s10()=0;virtual void s14()=0;virtual void s18(GameFont*)=0;virtual void s1c()=0;
 virtual void s20()=0;virtual void s24()=0;virtual void s28()=0;virtual void s2c()=0;
 virtual void s30()=0;virtual void s34()=0;virtual void s38()=0;virtual void s3c()=0;
 virtual void s40()=0;virtual void s44()=0;virtual void s48()=0;virtual void s4c()=0;
 virtual void s50()=0;virtual void s54()=0;
};
void Rva00441D30::method(UnicodeString text,int duration)
{
 ((Rva00441D30OwnerSlots*)this)->s54();
 ((void(*)(const UnicodeString&,bool))__identifier("?UpdateDiplomacyBriefingText@@YAXABVUnicodeString@@_N@Z"))(text,false);
 StringBase<unsigned short> &base=*(StringBase<unsigned short>*)&text;
 if(base.isEmpty() || duration<=0) return;
 int keepDuration=duration; duration=32;base.concat((unsigned short*)&duration,1);
 record()=new Rva00441D30Record;
 ((StringBase<unsigned short>*)&record()->f00)->set(base);
 record()->f30=keepDuration;record()->f38=0;record()->f34=0;
 record()->f3c=timeGetTime();record()->f04=0;record()->f44=false;
 for(int i=1;i<4;++i){record()->f08[i]=0;record()->f18[i]=0;}
 GameFont *font=(((Rva00441D30Calls*)TheFontLibrary)->*fontCall())(*(AsciiString*)((char*)this+0x878),
 (float)(((Rva00441D30Calls*)TheGlobalLanguageData)->*adjustCall())(*(int*)((char*)this+0x87c)),*(bool*)((char*)this+0x880));
 record()->f2c=0;
 record()->f08[0]=((Rva00441D30Manager*)TheDisplayStringManager)->s24();
 record()->f08[0]->s14();record()->f08[0]->s18(font);
 if(*(bool*)((char*)this+0x874)) record()->f18[0]=-rva0043e5c0((Rva0043E5C0Display*)record()->f08[0],record()->f00,0)/2;
 record()->f28=((Rva00441D30Manager*)TheDisplayStringManager)->s24();record()->f28->s14();record()->f28->s18(font);
 record()->f40=(((unsigned char)*(int*)((char*)this+0x868)<<24)|((unsigned char)*(int*)((char*)this+0x85c)<<16)|((unsigned char)*(int*)((char*)this+0x860)<<8)|(unsigned char)*(int*)((char*)this+0x864));
 if(float(*(int*)((char*)this+0x890))<1.0f) *(int*)((char*)this+0x890)=1;
}

typedef char Rva00441D30RecordSize[(sizeof(Rva00441D30Record)==0x48)?1:-1];
typedef char Rva00441D30MemberWidth[(sizeof(Adjust)==4 && sizeof(Font)==4)?1:-1];

// ?updateMilitarySubtitle@Rva0043E700InGameUI@@QAEXXZ
//
// Retail 0x0043E700 (1002 bytes): types out the mission briefing text started by the body above,
// then fades it. The name is the one the pin for its caller already used. Follows the subtitle
// block of Zero Hour's InGameUI::update, but counts milliseconds instead of frames. The font
// getters are called as real members: through the union views above MSVC 7.1 keeps the line
// pointer in a register across the call, and retail reads it again.
extern "C" void __identifier("?GameGetColorComponents@@YAXHPAE000@Z")() throw(...);		// ILT to 0x0040BD20, splits a colour into r, g, b, a

class Shell
{
public:
	unsigned char m_unmodelled_00[ 0x58 ];
	bool m_58;
};
extern Shell *TheShell;

enum ObjectID;
class AudioEventRTS
{
public:
	AudioEventRTS( const AsciiString &name, ObjectID owner = (ObjectID)0 );
	~AudioEventRTS();
	unsigned char m_storage[ 0x70 ];
};

class AudioManager
{
public:
	virtual void s00()=0;virtual void s04()=0;virtual void s08()=0;virtual void s0c()=0;
	virtual void s10()=0;virtual void s14()=0;virtual void s18()=0;virtual void s1c()=0;
	virtual void s20()=0;virtual void s24()=0;virtual void s28()=0;virtual void s2c()=0;
	virtual void s30()=0;virtual void s34()=0;virtual void s38()=0;virtual void s3c()=0;
	virtual void s40()=0;
	virtual unsigned int addAudioEvent( const AudioEventRTS *event ) = 0;
};
extern AudioManager *TheAudio;

class Rva0043E700InGameUI : public Rva00441D30OwnerSlots
{
public:
	void updateMilitarySubtitle();

	unsigned char m_unmodelled_004[ 0x818 - 0x004 ];
	Rva00441D30Record *m_subtitle;
	unsigned char m_unmodelled_81C[ 0x874 - 0x81C ];
	bool m_centerLines;
	unsigned char m_unmodelled_875[ 0x884 - 0x875 ];
	void *m_captionFont;
	int m_captionPointSize;
	bool m_captionBold;
	int m_captionSpeed;
};

void Rva0043E700InGameUI::updateMilitarySubtitle()
{
	if( !m_subtitle )
		return;

	unsigned int lastTime = m_subtitle->f3c;
	m_subtitle->f3c = timeGetTime();
	if( TheShell->m_58 )
		return;
	unsigned int delta = m_subtitle->f3c - lastTime > 100 ? 100 : m_subtitle->f3c - lastTime;
	m_subtitle->f38 += delta;

	if( m_subtitle->f44 )
	{
		if( m_subtitle->f38 > m_subtitle->f30 )
		{
			unsigned char red, green, blue, alpha;
			((void (*)( unsigned int, unsigned char *, unsigned char *, unsigned char *, unsigned char * ))__identifier("?GameGetColorComponents@@YAXHPAE000@Z"))(
				m_subtitle->f40, &red, &green, &blue, &alpha );
			int amount = (int)( delta * 0.1f + 1.0f );
			if( (int)alpha - amount < 0 )
			{
				s54();
				return;
			}
			alpha -= amount;
			m_subtitle->f40 = ( alpha << 24 ) | ( red << 16 ) | ( green << 8 ) | blue;
		}
		return;
	}

	if( m_subtitle->f34 < m_subtitle->f38 )
	{
		unsigned short letter = m_subtitle->f00.getCharAt( m_subtitle->f04 );
		m_subtitle->f08[ m_subtitle->f2c ]->s5c( m_subtitle->f28->s8() );
		m_subtitle->f28->s54();
		while( letter == ' ' )
		{
			m_subtitle->f08[ m_subtitle->f2c ]->s58( ' ' );
			m_subtitle->f04++;
			if( m_subtitle->f04 >= m_subtitle->f00.getLength() )
				break;
			letter = m_subtitle->f00.getCharAt( m_subtitle->f04 );
		}
		if( letter == '\n' )
		{
			m_subtitle->f2c++;
			if( m_subtitle->f2c < 4 )
			{
				Rva0043E5C0Display *&line = m_subtitle->f08[ m_subtitle->f2c ];
				line = ((Rva00441D30Manager *)TheDisplayStringManager)->s24();
				line->s14();
				line->s18( TheFontLibrary->getFont( (AsciiString *)&m_captionFont,
					(float)TheGlobalLanguageData->adjustFontSize( m_captionPointSize ), m_captionBold ) );
				m_subtitle->f34 = m_subtitle->f38 + m_captionSpeed;
				if( m_centerLines )
					m_subtitle->f18[ m_subtitle->f2c ] = -rva0043e5c0( line, m_subtitle->f00, m_subtitle->f04 + 1 ) / 2;
			}
			else
			{
				m_subtitle->f04 = m_subtitle->f00.getLength();
			}
		}
		else
		{
			m_subtitle->f28->s58( letter );
			static AudioEventRTS typing( "MissionBriefingCharacter" );
			TheAudio->addAudioEvent( &typing );
			m_subtitle->f34 = m_subtitle->f38 + m_captionSpeed;
		}
		m_subtitle->f04++;
		if( m_subtitle->f04 >= m_subtitle->f00.getLength() )
		{
			if( m_subtitle->f38 + 2000 > m_subtitle->f30 )
				m_subtitle->f30 = m_subtitle->f38 + 2000;
			m_subtitle->f44 = true;
		}
	}
}
