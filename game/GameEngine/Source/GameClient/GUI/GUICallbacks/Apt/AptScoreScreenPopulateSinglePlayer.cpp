// The Battle for Middle-earth score screen: fills the single player page.
// cl: /DNDEBUG /MD /EHsc /Iinputs/reference/shims/stringbaseunicode /Igame/Libraries/Source/WWVegas/WWLib /D_STLP_USE_STATIC_LIB
// stlport

// Retail 0x00575B70..0x005768C5. The matched _bfme_showScoreScreen caller
// reaches it through ILT 0x0003D08C. Field names keep their offsets where the
// role is unproven. WorldBuilder calls this AptScoreScreen::CollectGameData,
// a name that the retail thunk order does not support for this address.
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include <wchar.h>
template <>
inline void StringBase<unsigned short>::set(const unsigned short *s) {
  set(s, wcslen(s));
}
template <> inline int StringBase<unsigned short>::getLength() const {
  return m_data ? m_data->length : 0;
}
template <>
inline const unsigned short *StringBase<unsigned short>::str() const {
  static const unsigned short TheNullChr = 0;
  return m_data ? m_data->data : &TheNullChr;
}
#include "Common/UnicodeString.h"
#include <algorithm>
#include <list>
#include <vector>
namespace _STL {
template <> __forceinline void vector<bool>::clear() {
  iterator e = end();
  iterator last = end();
  iterator r =
      __copy(last, e, begin(), random_access_iterator_tag(), (ptrdiff_t *)0);
  this->_M_finish = r;
}
} // namespace _STL
inline UnicodeString::~UnicodeString() {
  ((StringBase<wchar_t> *)this)->releaseBuffer();
}
extern "C" void __identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?getSelectedPortraitImage@ThingTemplatePortraitShim@@QBEPBVImage@@XZ")() throw(...);
extern "C" void __identifier("?rva003C8A50@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@ABVAsciiString@@@Z")() throw(...);
extern "C" void __identifier("?bfmeGoBIF@BfmeThingBIF@@QAEXPAX0@Z")() throw(...);
extern "C" void __identifier("?set@Rva000E8900@@QAEXHHH@Z")() throw(...);
extern "C" void __identifier("?getButtonImage@CommandButton@@QBEPBVImage@@XZ")() throw(...);
template <class M> __forceinline M retailMethod(void (*raw)()) {
  union {
    void (*entry)();
    M method;
  } f;
  f.entry = raw;
  return f.method;
}
struct LivingWorldArmy {
  char field00[0x0c];
  int field0c;
  char field10[0x29];
  bool field39;
  char field3a[2];
  int field3c;
  int field40;
  int field44;
  char field48[4];
  AsciiString field4c;
  char field50[0x28];
  UnicodeString field78;
  char field7c[0x38];

  AsciiString getName() const;
};
struct ArmyRecords {
  LivingWorldArmy *m_first;
  ArmyRecords(LivingWorldArmy *first) : m_first(first) {}
  LivingWorldArmy &operator[](int index) const { return m_first[index]; }
};
struct LivingWorldPlayerArmy {
  char field00[0x30];
  _STL::vector<LivingWorldArmy> field30;
};
typedef _STL::vector<LivingWorldPlayerArmy *> ArmyVector;
extern "C" void __identifier("?collectModeFourArmyPointers@BfmeLivingWorldPlayerArmyCollection@@QAE?AVRvaPointerVector@@XZ")() throw(...);
class Rva00364E70Owner {
public:
  ArmyVector collect() {
    typedef ArmyVector (Rva00364E70Owner::*M)();
    return (this->*retailMethod<M>(__identifier("?collectModeFourArmyPointers@BfmeLivingWorldPlayerArmyCollection@@QAE?AVRvaPointerVector@@XZ")))();
  }
};
class GameLogic {
public:
  __declspec(noinline) ArmyVector rva00388BE0() { return field170.collect(); }
  char pad[0x170];
  Rva00364E70Owner field170;
};
class BfmeThingFactory {};
class Image;
struct Rva00575B70Template {
  char field00[0xd0];
  unsigned int fieldd0;
  char fieldd4[0x3fc];
  int field4d0;
  const Image *portrait() const {
    typedef const Image *(Rva00575B70Template::*M)() const;
    return (this->*retailMethod<M>(__identifier("?getSelectedPortraitImage@ThingTemplatePortraitShim@@QBEPBVImage@@XZ")))();
  }
};
struct S4SortElem12 {
  int m_bfmeKey;
  union {
    int m_bfmeFirst;
    bool flag;
  };
  const Image *m_bfmeSecond;
};
// Same 12 bytes under the element name the matched growth helper uses.
struct Rva00573DB0Element {
  int m_words[3];
};
struct S4Cmp00574DF0 {
  void *m_bfmeState;
  bool operator()(const S4SortElem12 &a, const S4SortElem12 &b) const {
    return a.m_bfmeKey < b.m_bfmeKey;
  }
};
struct Rva000E95A0Value {
  UnicodeString field00;
  int field04, field08;
};
class ScoreKeeper {
public:
  int getTotalUnitsDestroyed();
  int getTotalBuildingsDestroyed();
  int getTimeTakenScore();
  int countMissionObjectives(int *);
  int calculateScore();
  int getVictoryType();
  int field(int offset) const {
    return *(const int *)((const char *)this + offset);
  }
  int rva004() const { return *(const int *)((const char *)this + 4); }
  int rva08c() const { return *(const int *)((const char *)this + 0x8c); }
  int rva114() const { return *(const int *)((const char *)this + 0x114); }
  int rva124() const { return *(const int *)((const char *)this + 0x124); }
};
class Rva000E95A0Owner {
public:
  __declspec(noinline) Rva000E95A0Value value() { return field2e8; }
  char field00[0x2e8];
  Rva000E95A0Value field2e8;
};
class Rva000E92B0Owner {
public:
  void setWideString(UnicodeString);
};
class Rva003C0E60Owner {
public:
  __declspec(noinline) void insert(Rva000E95A0Value value) {
  fieldc0.push_back(value);
}
  char field00[0xc0];
  _STL::list<Rva000E95A0Value> fieldc0;
};
class LivingWorldRegionManager {};
class CampaignManager {
public:
  char field00[0x28];
  LivingWorldRegionManager *field28;
  int field2c;
  AsciiString field30;
  unsigned char isMissionObjectiveEligible(int);
  unsigned char isMissionObjectiveIndexed(int);
  unsigned char isMissionObjectiveComplete(int);
  AsciiString rva003BF580(int);
};
class Rva003BDF70Owner {
public:
  int combinedSpanCount();
};
extern "C" void __identifier("?bfmeLookupAI@BfmeTableAI@@QAE?AVAsciiStringAI@@V2@@Z")() throw(...);
class Rva00573580Lookup {
public:
  __declspec(noinline) AsciiString number(int n) {
  AsciiString key;
  key.format(AsciiString("%d"), n);
  return lookup(key);
}
  AsciiString lookup(AsciiString key) {
    typedef AsciiString (Rva00573580Lookup::*M)(AsciiString);
    return (this->*retailMethod<M>(__identifier("?bfmeLookupAI@BfmeTableAI@@QAE?AVAsciiStringAI@@V2@@Z")))(key);
  }
};
struct Rva00575B70Region {
  char field00[0x10];
  AsciiString field10;
  char field14[0x64];
  int field78, field7c, field80;
  int get78() const { return field78; }
  int get7c() const { return field7c; }
  int get80() const { return field80; }
  const Image *image() const {
    typedef const Image *(Rva00575B70Region::*M)() const;
    return (this->*retailMethod<M>(__identifier("?getButtonImage@CommandButton@@QBEPBVImage@@XZ")))();
  }
};
class BfmeThingBIF {
public:
  void bfmeGoBIF(void *name, void *image);
};
class WindowManager {
public:
  __forceinline void image(const AsciiString &key, const Image *image) {
    ((BfmeThingBIF *)this)->bfmeGoBIF((void *)&key, (void *)image);
  }
  void bfme_setAptText(const AsciiString &, const UnicodeString &);
};
class BfmeTableAI {
public:
  void rva00573C20(int, int, int);
};
class GameTextInterface {
public:
  virtual void slot00() = 0;
  virtual void slot04() = 0;
  virtual void slot08() = 0;
  virtual void slot0c() = 0;
  virtual void slot10() = 0;
  virtual void slot14() = 0;
  virtual void slot18() = 0;
  virtual void slot1c() = 0;
  virtual void slot20() = 0;
  virtual UnicodeString fetch(AsciiString, bool *) = 0;
};
class PlayerList {
public:
  char field00[0xc];
  char *field0c;
};
struct GlobalData {
  char field00[0x1224];
  int field1224, field1228, field122c, field1230, field1234, field1238,
      field123c;
  int field1240, field1244, field1248, field124c, field1250;
};
extern "C" PlayerList *__identifier("?ThePlayerList@@3PAVPlayerList@@A");
#define ThePlayers __identifier("?ThePlayerList@@3PAVPlayerList@@A")
extern "C" GlobalData *__identifier("?TheWritableGlobalData@@3PAVGlobalData@@A");
#define TheWritableGlobalData __identifier("?TheWritableGlobalData@@3PAVGlobalData@@A")
extern "C" CampaignManager *__identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A");
#define TheLivingWorldLogic __identifier("?TheLivingWorldLogic@@3PAVLivingWorldLogic@@A")
extern GameLogic *TheGameLogic;
extern "C" BfmeThingFactory *__identifier("?TheThingFactory@@3PAVThingFactory@@A");
#define TheThingFactory __identifier("?TheThingFactory@@3PAVThingFactory@@A")
extern "C" WindowManager *__identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A");
#define g_theWindowManager __identifier("?g_rva012F19E8WindowManager@@3PAVWindowManager@@A")
extern GameTextInterface *TheGameText;
// Seven {a, b, a*b} records at +0x294; roles unproven.
struct Rva00575B70Line {
  int field0, field4, field8;
};
// Shown mission objectives at +0x304.
struct MissionObjectiveResults {
  int m_count;
  unsigned char m_complete[8];
};
class BfmeAptScreenScoreScreen {
public:
  void _bfme_populateSinglePlayer();
  void _bfme_setScoreRegionBonus(int *, const AsciiString &, int);
  char field00[0x25c];
  int field25c;
  char field260[0x18];
  int field278, field27c, field280, field284, field288, field28c, field290;
  Rva00575B70Line field294[7];
  _STL::vector<bool> field2e8;
  int field2fc;
  AsciiString field300;
  MissionObjectiveResults m_objectives;
};
#define SCORE(N) (*(int *)(score + (N)))
// Clears one region bonus line. The filled branch is unreachable: retail keeps
// the unwind state number of a string whose code was removed (state 0x14 has
// no action), and this dead branch reproduces that number.
inline void setRegionBonusText(const AsciiString &key, bool filled) {
  if (filled) {
    UnicodeString text(L"x ");
    g_theWindowManager->bfme_setAptText(key, text);
  } else
    g_theWindowManager->bfme_setAptText(key, UnicodeString(L" "));
}
inline LivingWorldRegionManager *livingWorldRegions() {
  return TheLivingWorldLogic->field28;
}
void BfmeAptScreenScoreScreen::_bfme_populateSinglePlayer() {
  field25c = 0;
  char *player = 0;
  if (ThePlayers)
    player = ThePlayers->field0c;
  char *score = 0;
  if (player)
    score = player + 0x348;
  if (!score)
    return;
  ScoreKeeper *keeper = (ScoreKeeper *)score;
  field294[0].field0 = keeper->rva08c();
  field294[0].field4 = TheWritableGlobalData->field1224;
  field294[1].field0 = keeper->getTotalUnitsDestroyed();
  field294[1].field4 = TheWritableGlobalData->field1228;
  field294[2].field0 = keeper->rva114();
  field294[2].field4 = TheWritableGlobalData->field122c;
  field294[6].field0 = keeper->getTotalBuildingsDestroyed();
  field294[6].field4 = TheWritableGlobalData->field1230;
  field294[3].field0 = keeper->rva124();
  field294[3].field4 = TheWritableGlobalData->field1244;
  field294[4].field0 = keeper->rva004();
  field294[4].field4 = TheWritableGlobalData->field1240;
  field294[5].field0 = keeper->getTimeTakenScore();
  field294[5].field4 = 1;
  field278 = 0;
  int i = 0;
  do {
    field294[i].field8 = field294[i].field0 * field294[i].field4;
    field278 += field294[i].field8;
  } while (++i < 7);
  if (!TheLivingWorldLogic)
    return;
  m_objectives.m_count = 0;
  for (int objective = 0;
       objective <
       ((Rva003BDF70Owner *)TheLivingWorldLogic)->combinedSpanCount();
       ++objective) {
    if (!TheLivingWorldLogic->isMissionObjectiveEligible(objective))
      continue;
    if (!TheLivingWorldLogic->isMissionObjectiveIndexed(objective))
      continue;
    {
      MissionObjectiveResults &results = m_objectives;
      results.m_complete[results.m_count] =
          TheLivingWorldLogic->isMissionObjectiveComplete(objective);
    }
    AsciiString key;
    key.format(AsciiString("APT:objective%d"), m_objectives.m_count + 1);
    g_theWindowManager->bfme_setAptText(
        key,
        TheGameText->fetch(TheLivingWorldLogic->rva003BF580(objective), 0));
    ++m_objectives.m_count;
  }
  field27c =
      keeper->countMissionObjectives(0) * TheWritableGlobalData->field123c;
  if (!TheGameLogic || !TheThingFactory)
    return;
  _STL::vector<S4SortElem12> heroes;
  ArmyVector armies = TheGameLogic->rva00388BE0();
  for (unsigned i = 0; i < armies.size(); ++i) {
    LivingWorldPlayerArmy *army = armies[i];
    if (!army)
      return;
    _STL::vector<LivingWorldArmy> &records = army->field30;
    for (unsigned j = 0; j < records.size(); ++j) {
      typedef const Rva00575B70Template *(BfmeThingFactory::*M)(
          const AsciiString &);
      const Rva00575B70Template *object =
          (TheThingFactory->*retailMethod<M>(__identifier("?findTemplate@BfmeThingFactory@@QAEPBVThingTemplate@@ABVAsciiString@@@Z")))(
              ArmyRecords(records.begin())[(int)j].getName());
      if (object && (object->fieldd0 & 0x02000000)) {
        S4SortElem12 hero;
        hero.m_bfmeKey = object->field4d0;
        hero.flag = records[j].field39;
        hero.m_bfmeSecond = object->portrait();
        ((_STL::vector<Rva00573DB0Element> &)heroes)
            .push_back((const Rva00573DB0Element &)hero);
      }
    }
  }
  S4Cmp00574DF0 cmp, cmp2;
  if (heroes.begin() != heroes.end()) {
    _STL::__introsort_loop(heroes.begin(), heroes.end(), (S4SortElem12 *)0,
                           _STL::__lg(heroes.end() - heroes.begin()) * 2, cmp2);
    if (heroes.end() - heroes.begin() > 16) {
      _STL::__insertion_sort(heroes.begin(), heroes.begin() + 16, cmp);
      _STL::__unguarded_insertion_sort(heroes.begin() + 16, heroes.end(), cmp);
    } else
      _STL::__insertion_sort(heroes.begin(), heroes.end(), S4Cmp00574DF0(cmp));
  }
  field2e8.clear();
  unsigned upgrades = 0;
  for (unsigned index = 0; index < heroes.size(); ++index) {
    S4SortElem12 *hero = &heroes[index];
    AsciiString key;
    key.format(
        AsciiString(
            "SubMenus/HeroVeterancy/HeroSelection/HeroSelection%d/icon/Image"),
        field2e8.size() + 1);
    {
      typedef void (WindowManager::*ImageM)(const AsciiString &, const Image *);
      (g_theWindowManager->*retailMethod<ImageM>(__identifier("?bfmeGoBIF@BfmeThingBIF@@QAEXPAX0@Z")))(
          key, hero->m_bfmeSecond);
    }
    if (hero->flag)
      ++upgrades;
    field2e8.push_back(hero->flag);
  }
  SCORE(0x11c) = upgrades;
  field280 = TheWritableGlobalData->field1234 * upgrades;
  UnicodeString numberText;
  UnicodeString combined;
  numberText.translate(
      ((Rva00573580Lookup *)this)->number(TheWritableGlobalData->field1234));
  combined.set(L"x ");
  ((StringBase<wchar_t> *)&combined)
      ->concat(numberText.str(), numberText.getLength());
  g_theWindowManager->bfme_setAptText(AsciiString("APT:HeroPointsIncrement"),
                                      combined);
  field2fc = SCORE(0x120);
  field284 = TheWritableGlobalData->field1238 * field2fc;
  numberText.translate(
      ((Rva00573580Lookup *)this)->number(TheWritableGlobalData->field1238));
  combined.set(L"x ");
  ((StringBase<wchar_t> *)&combined)
      ->concat(numberText.str(), numberText.getLength());
  g_theWindowManager->bfme_setAptText(AsciiString("APT:UnitPointsIncrement"),
                                      combined);
  field300 = *(AsciiString *)(player + 0x28);
  field288 = 0;
  if (!TheLivingWorldLogic)
    return;
  AsciiString regionName = TheLivingWorldLogic->field30;
  typedef Rva00575B70Region *(LivingWorldRegionManager::*RegionM)(
      const AsciiString &);
  Rva00575B70Region *region =
      (livingWorldRegions()->*retailMethod<RegionM>(__identifier("?rva003C8A50@LivingWorldRegionManager@@QAEPAVLivingWorldRegion@@ABVAsciiString@@@Z")))(regionName);
  if (!region)
    return;
  typedef void (ScoreKeeper::*SetM)(int, int, int);
  (keeper->*retailMethod<SetM>(__identifier("?set@Rva000E8900@@QAEXHHH@Z")))(region->get78(), region->get7c(),
                                            region->get80());
  {
    int value, product;
    {
      value = SCORE(0x12c);
      ((BfmeTableAI *)this)->rva00573C20(0, 0, value);
      ((BfmeTableAI *)this)
          ->rva00573C20(0, 1, TheWritableGlobalData->field1248);
      product = TheWritableGlobalData->field1248 * value;
      ((BfmeTableAI *)this)->rva00573C20(0, 2, product);
      field288 += product;
    }
    {
      value = SCORE(0x134);
      ((BfmeTableAI *)this)->rva00573C20(1, 0, value);
      ((BfmeTableAI *)this)
          ->rva00573C20(1, 1, TheWritableGlobalData->field1250);
      product = TheWritableGlobalData->field1250 * value;
      ((BfmeTableAI *)this)->rva00573C20(1, 2, product);
      field288 += product;
    }
    {
      value = SCORE(0x130);
      ((BfmeTableAI *)this)->rva00573C20(2, 0, value);
      ((BfmeTableAI *)this)
          ->rva00573C20(2, 1, TheWritableGlobalData->field124c);
      product = TheWritableGlobalData->field124c * value;
      ((BfmeTableAI *)this)->rva00573C20(2, 2, product);
      field288 += product;
    }
  }
  field28c = keeper->calculateScore();
  field290 = keeper->getVictoryType();
  {
    AsciiString key("APT:ScoreMapName");
    g_theWindowManager->bfme_setAptText(key,
                                        TheGameText->fetch(region->field10, 0));
  }
  ((Rva000E92B0Owner *)score)
      ->setWideString(TheGameText->fetch(region->field10, 0));
  ((Rva003C0E60Owner *)TheLivingWorldLogic)
      ->insert(((Rva000E95A0Owner *)score)->value());
  {
    int regionIndex = 1;
    {
      AsciiString key("LW:RegionBonusArmy");
      _bfme_setScoreRegionBonus(&regionIndex, key, keeper->field(0x12c));
    }
    {
      AsciiString key("LW:RegionLegendaryBonus");
      _bfme_setScoreRegionBonus(&regionIndex, key, keeper->field(0x134));
    }
    {
      AsciiString key("LW:RegionBonusResource");
      _bfme_setScoreRegionBonus(&regionIndex, key, keeper->field(0x130));
    }
    for (int i = regionIndex; i <= 3;) {
      AsciiString empty("");
      AsciiString key;
      key.format(AsciiString("APT:ScoreRegionBonus%d"), i);
      setRegionBonusText(key, false);
      ++i;
    }
  }
  {
    AsciiString key("Result/Infos/ScoreMap/Picture/Image");
    g_theWindowManager->image(key, region->image());
  }
  {
    AsciiString key(
        "SubMenus/TerritoryBonus/TerritoryMap/TerritoryMap/Picture/Image");
    g_theWindowManager->image(key, region->image());
  }
}
