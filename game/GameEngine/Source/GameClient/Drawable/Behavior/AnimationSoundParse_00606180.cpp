// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib /Iinputs/reference/shims/iniexception
//
// Retail 0x00606180 (1417 bytes): the INI field parser of an AnimationSound
// line. The keywords and the five error texts are read from the retail body.
// It reads the sound, the optional RequiredMC and ExcludedMC lists of model
// conditions, then for each Animation the frame numbers, and inserts one
// AnimationSoundInfo per frame into the tree at instance+8.
//
// The function's own name is unproven, so it keeps its address. The
// AnimationSoundInfo constructor is the landed 0x00605270; the tree insert at
// 0x00605F00 is reached through its ILT thunk 0x0000AAB5.

#include "../../../../../Libraries/Source/string/StringBase.h"
template<> inline bool StringBase<char>::isEmpty() const { return !m_data || m_data->length == 0; }
template<> inline const char *StringBase<char>::str() const { return m_data ? m_data->data : ""; }
#include "ascii_string.h"
#include <string.h>

extern "C" __declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long *);
class INI {
public:
 const char *getNextSubToken(const char *);
 const char *getNextToken(const char *);
 const char *getNextTokenOrNull(const char *);
 static float scanReal(const char *);
 const char *seps606180() const { return *(const char **)((const char *)this + 0x41c); }
};
#include "Common/INIException.h"
class RefCountedThing {
public:
 virtual ~RefCountedThing();
 long m_refCount;
 void Release_Ref() { if (InterlockedDecrement(&m_refCount) <= 0) delete this; }
};
// Its destructor is the out-of-line body 0x000877B0, reached through ILT 0x000362FF.
struct AudioEventInfoRef {
 RefCountedThing *m_referent;
 ~AudioEventInfoRef();
};
// The same handle where retail has the release inline (the record's own member).
struct AudioEventInfoMember {
 RefCountedThing *m_referent;
 ~AudioEventInfoMember() { if (m_referent) m_referent->Release_Ref(); }
};
class ModelConditionFlags {
public:
 unsigned int m_words[10];
 ModelConditionFlags() { memset(m_words,0,sizeof(m_words)); }
 bool setBitByName(const char *name);
 void set(unsigned int i) { m_words[i >> 5] |= 1u << (i & 31); }
};
class AnimationSoundInfo {
public:
 AnimationSoundInfo(const AudioEventInfoRef &, const AsciiString &, float,
                    const ModelConditionFlags &, const ModelConditionFlags &);
 AsciiString m_animation;
 AudioEventInfoMember m_sound;
 float m_frame;
 ModelConditionFlags m_required;
 ModelConditionFlags m_excluded;
 unsigned char m_hasModelConditions;
};
class AudioManager {
public:
 virtual void slot000(); virtual void slot004(); virtual void slot008(); virtual void slot00c();
 virtual void slot010(); virtual void slot014(); virtual void slot018(); virtual void slot01c();
 virtual void slot020(); virtual void slot024(); virtual void slot028(); virtual void slot02c();
 virtual void slot030(); virtual void slot034(); virtual void slot038(); virtual void slot03c();
 virtual void slot040(); virtual void slot044(); virtual void slot048(); virtual void slot04c();
 virtual void slot050(); virtual void slot054(); virtual void slot058(); virtual void slot05c();
 virtual void slot060(); virtual void slot064(); virtual void slot068(); virtual void slot06c();
 virtual void slot070(); virtual void slot074(); virtual void slot078(); virtual void slot07c();
 virtual void slot080(); virtual void slot084(); virtual void slot088(); virtual void slot08c();
 virtual void slot090(); virtual void slot094(); virtual void slot098(); virtual void slot09c();
 virtual void slot0a0(); virtual void slot0a4(); virtual void slot0a8(); virtual void slot0ac();
 virtual void slot0b0(); virtual void slot0b4(); virtual void slot0b8(); virtual void slot0bc();
 virtual void slot0c0(); virtual void slot0c4(); virtual void slot0c8(); virtual void slot0cc();
 virtual void slot0d0(); virtual void slot0d4(); virtual void slot0d8(); virtual void slot0dc();
 virtual void slot0e0(); virtual void slot0e4(); virtual void slot0e8(); virtual void slot0ec();
 virtual void slot0f0(); virtual void slot0f4(); virtual void slot0f8(); virtual void slot0fc();
 virtual void slot100(); virtual void slot104(); virtual void slot108(); virtual void slot10c();
 virtual void slot110(); virtual void slot114();
 virtual AudioEventInfoRef findAudioEventInfo(const AsciiString &);
};
extern AudioManager *TheAudio;
struct Rva00606180Iterator { void *node; };
class Rva00606180Tree {
public:
 Rva00606180Iterator insert(const AnimationSoundInfo &);
};
extern void j_0000aab5(void);
// ?insert@Rva00606180Tree@@QAE?AURva00606180Iterator@@ABVAnimationSoundInfo@@@Z absent-from-retail
inline Rva00606180Iterator Rva00606180Tree::insert(const AnimationSoundInfo &info)
{
 union {
  void (*raw)(void);
  Rva00606180Iterator (Rva00606180Tree::*member)(const AnimationSoundInfo &);
 } call;
 call.raw=j_0000aab5;
 return (this->*call.member)(info);
}
extern "C" void __identifier("?getSingleBitFromName@?$BitFlags@$0BDA@@@SAHPBD@Z")() throw(...);
static __forceinline int bfmeLookup_001c62b0(void *a1)
{
    typedef int (__cdecl *Function)(void *);
    return reinterpret_cast<Function>(&__identifier("?getSingleBitFromName@?$BitFlags@$0BDA@@@SAHPBD@Z"))(a1);
}

// ?setBitByName@ModelConditionFlags@@QAE_NPBD@Z absent-from-retail
// The inlined form of the bit setter at 0x001C62B0.
inline bool ModelConditionFlags::setBitByName(const char *name)
{
 int bit=bfmeLookup_001c62b0((void *)name);
 if (bit<0)
  return false;
 set(bit);
 return true;
}

// ?parseAnimationSound00606180@@YAXPAVINI@@PAX1PBX@Z
void parseAnimationSound00606180(INI *ini, void *instance, void *, const void *)
{
 if (!instance) return;
 char soundKey[]="Sound";
 char requiredKey[]="RequiredMC";
 char excludedKey[]="ExcludedMC";
 char animationKey[]="Animation";
 char framesKey[]="Frames";
 AsciiString sound(ini->getNextSubToken(soundKey));
 if (sound.isEmpty())
  throw INIException(3,"AnimationSound line: sound name cannot empty");
 AudioEventInfoRef info=TheAudio->findAudioEventInfo(sound);
 if (!info.m_referent)
  throw INIException(3,"AnimationSound line: unknown sound '%s'",sound.str());
 const char *token=ini->getNextTokenOrNull(ini->seps606180());
 ModelConditionFlags required;
 ModelConditionFlags excluded;
 if (token && !_strcmpi(token,requiredKey)) {
  token=ini->getNextToken(ini->seps606180());
  bool done=false;
  do {
   if (!required.setBitByName(token))
    throw INIException(3,"AnimationSound line: unknown model condition '%s' in %s list",token,requiredKey);
   token=ini->getNextTokenOrNull(ini->seps606180());
   if (token && !_strcmpi(token,requiredKey))
    token=ini->getNextTokenOrNull(ini->seps606180());
   if (!token || !_strcmpi(token,excludedKey) || !_strcmpi(token,animationKey) || !_strcmpi(token,framesKey))
    done=true;
  } while (!done);
 }
 if (token && !_strcmpi(token,excludedKey)) {
  token=ini->getNextToken(ini->seps606180());
  bool done=false;
  do {
   if (!excluded.setBitByName(token))
    throw INIException(3,"AnimationSound line: unknown model condition '%s' in %s list",token,excludedKey);
   token=ini->getNextTokenOrNull(ini->seps606180());
   if (token && !_strcmpi(token,excludedKey))
    token=ini->getNextTokenOrNull(ini->seps606180());
   if (!token || !_strcmpi(token,animationKey) || !_strcmpi(token,framesKey))
    done=true;
  } while (!done);
 }
 do {
  if (!token || _strcmpi(token,animationKey))
   throw INIException(3,"AnimationSound line: expected '%s' next, got '%s'",animationKey,token?token:"<End of line>");
  AsciiString animation(ini->getNextToken(ini->seps606180()));
  token=ini->getNextSubToken(framesKey);
  do {
   float frame=INI::scanReal(token);
   AnimationSoundInfo item(info,animation,frame,required,excluded);
   ((Rva00606180Tree *)((char *)instance+8))->insert(item);
   token=ini->getNextTokenOrNull(ini->seps606180());
  } while (token && _strcmpi(token,animationKey));
 } while (token);
}
