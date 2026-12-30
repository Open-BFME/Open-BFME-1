// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Native BFME GameInfo::adjustSlotsForMap at 00620B00 (1308 bytes).
// Derived from GameInfo.cpp, Copyright 2025 Electronic Arts Inc., GPL-3.0-or-later.
// Evidence: targets/game/reverse/identity_evidence/00620b00-gameinfo-adjust-slots.md.
#define __PLACEMENT_VEC_NEW_INLINE
#define _STLP_NO_EXCEPTIONS 1
#include "ascii_string.h"
#include "unicode_string.h"
#include "../../Include/Common/bfme_table_slot.h"
extern "C" void __identifier("?get@Rva0006E6F0Null@@QAEPAXXZ")() throw(...);
extern "C" void __identifier("?get@Rva0006E700Null@@QAEPAXXZ")() throw(...);

inline UnicodeString::UnicodeString() { m_text = 0; }
inline UnicodeString::UnicodeString(const UnicodeString &s) {
  ((StringBase<unsigned short> *)this)
      ->StringBase<unsigned short>::StringBase(
          *(const StringBase<unsigned short> *)&s);
}
inline UnicodeString::~UnicodeString() {
  ((StringBase<unsigned short> *)this)->releaseBuffer();
}
inline UnicodeString &UnicodeString::operator=(const UnicodeString &s) {
  ((StringBase<unsigned short> *)this)
      ->set(*(const StringBase<unsigned short> *)&s);
  return *this;
}
#include "../../Include/Common/ScalarTypes.h"
enum { MAX_SLOTS = 8 };
#include "../../Include/Common/Enums/SlotState.h"







// setStateLocal at 0061F210 copies IP and the complete port/padding word to +30/+34.
struct GameSlotConnectInfo {
  GameSlotConnectInfo() : m_ip(0), m_port(0) {}
  unsigned int m_ip;
  unsigned short m_port;
  char m_padding[2];
};
class GameTextInterface {
public:
  virtual void slot00();
  virtual void slot04();
  virtual void slot08();
  virtual void slot0c();
  virtual void slot10();
  virtual void slot14();
  virtual void slot18();
  virtual void slot1c();
  virtual void slot20();
  virtual void slot24();
  virtual UnicodeString fetch(const char *, bool * = 0);
};
extern GameTextInterface *TheGameText;
// Scoped BFME layout: the older GameInfo reference shim places IP/NAT
// incorrectly.
// GameSlot's own bodies live in GameSlot.cpp / GameInfo.cpp (reset 0x0061F1xx,
// isAI, isOccupied, getSlot@GameInfo, setState); this scoped view only needs
// them inlined into adjustSlotsForMap, so they carry TU-unique spellings: same
// instructions and the same vtable slot order, but no second COMDAT under
// retail's mangled names.
class GameSlot {
public:
  // Retail inlines the constructor here. The int keeps this copy off the name of
  // the shared out-of-line body, retail 0x0061F0C0.
  explicit GameSlot(int);
  GameSlot(const GameSlot &);
  // Implicit destruction releases both native string members without re-seating
  // the vptr.
  virtual void resetLocal();
  void setStateLocal(SlotState state, UnicodeString name,
                const GameSlotConnectInfo *connectInfo) {
    if (!(isAILocal() && (state == SLOT_EASY_AI || state == SLOT_MED_AI ||
                     state == SLOT_BRUTAL_AI))) {
      m_color = -1;
      m_startPos = -1;
      m_playerTemplate = -1;
      m_teamNumber = -1;
    }
    if (state == SLOT_PLAYER) {
      resetLocal();
      m_state = state;
      m_name = name;
    } else {
      m_state = state;
      m_isAccepted = true;
      m_hasMap = true;
      switch (state) {
      case SLOT_OPEN:
        m_name = TheGameText->fetch("GUI:Open");
        break;
      case SLOT_EASY_AI:
        m_name = TheGameText->fetch("GUI:EasyAI");
        break;
      case SLOT_MED_AI:
        m_name = TheGameText->fetch("GUI:MediumAI");
        break;
      case SLOT_BRUTAL_AI:
        m_name = TheGameText->fetch("GUI:HardAI");
        break;
      default:
        m_name = TheGameText->fetch("GUI:Closed");
        break;
      }
    }
    m_connectInfo = *connectInfo;
  }
  bool isOccupiedLocal() const { return m_state == SLOT_PLAYER || isAILocal(); }
  bool isAILocal() const {
    return m_state == SLOT_EASY_AI || m_state == SLOT_MED_AI ||
           m_state == SLOT_BRUTAL_AI;
  }

private:
  SlotState m_state;
  bool m_isAccepted, m_hasMap, m_isMuted;
  int m_color, m_startPos, m_playerTemplate, m_teamNumber;
  int m_origColor, m_origStartPos, m_origPlayerTemplate;
  UnicodeString m_name;
  AsciiString m_slotNameKeyText;
  GameSlotConnectInfo m_connectInfo;
  int m_nat;
  unsigned int m_lastFrameInGame;
  bool m_disconnected;
public:
	BFME_TABLE_BASE
	BFME_TABLE_SLOT( tableSlot01, GameSlot, "?get@Rva0006E6F0Null@@QAEPAXXZ" )
	BFME_TABLE_SLOT( tableSlot02, GameSlot, "?get@Rva0006E700Null@@QAEPAXXZ" )
};
typedef char GameSlotSizeCheck[sizeof(GameSlot) == 0x44 ? 1 : -1];

inline GameSlot::GameSlot(int) { resetLocal(); }
// ?resetLocal@GameSlot@@UAEXXZ present-unmatched
inline void GameSlot::resetLocal() {
  m_state = SLOT_CLOSED;
  m_isAccepted = false;
  m_hasMap = true;
  m_color = -1;
  m_startPos = -1;
  m_playerTemplate = -1;
  m_teamNumber = -1;
  m_nat = 1;
  m_lastFrameInGame = 0;
  m_disconnected = false;
  GameSlotConnectInfo empty;
  m_connectInfo = empty;
  m_isMuted = false;
  m_origPlayerTemplate = -1;
  m_origStartPos = -1;
  m_origColor = -1;
  m_slotNameKeyText.clear();
}
class MapMetaData {
public:
  char m_unrecovered00[0x20];
  int m_numPlayers;
};
class MapCache {
public:
  const MapMetaData *findMap(AsciiString name);
};
extern MapCache *TheMapCache;
class GameInfo {
public:
  virtual void adjustSlotsForMap();
  void setSlot(int, GameSlot);
  // This always-false bounds condition is present in the original getSlotLocal
  // helper.
  GameSlot *getSlotLocal(int i) {
    if (m_slots == 0)
      return 0;
    if (i < 0 && i >= 8)
      return 0;
    return m_slots[i];
  }

private:
  char m_unrecovered04[0x10];
  GameSlot *m_slots[8];
  unsigned int m_localIP;
  int m_bfme38;
  AsciiString m_mapName;
};
void GameInfo::adjustSlotsForMap() {
  const MapMetaData *md = TheMapCache->findMap(m_mapName);
  if (md != NULL) {
    Int numPlayers = md->m_numPlayers;
    Int numPlayerSlots = 0;

    for (Int i = 0; i < MAX_SLOTS; ++i) {
      GameSlot *tempSlot = getSlotLocal(i);
      if (tempSlot->isOccupiedLocal())
        ++numPlayerSlots;
    }

    for (i = 0; i < MAX_SLOTS; ++i) {
      GameSlot *slot = getSlotLocal(i);
      if (numPlayers > numPlayerSlots) {
        if (!(slot->isOccupiedLocal())) {
          GameSlot newSlot(0);
          GameSlotConnectInfo connectInfo;
          connectInfo.m_port = 0;
          newSlot.setStateLocal(SLOT_OPEN, UnicodeString::TheEmptyString, &connectInfo);
          setSlot(i, newSlot);
          ++numPlayerSlots;
        }
      } else {
        if (!(slot->isOccupiedLocal())) {
          GameSlot newSlot(0);
          GameSlotConnectInfo connectInfo;
          connectInfo.m_port = 0;
          newSlot.setStateLocal(SLOT_CLOSED, UnicodeString::TheEmptyString, &connectInfo);
          setSlot(i, newSlot);
        }
      }
    }
  }
}
