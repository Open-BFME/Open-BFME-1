// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /Igame/Libraries/Source/WWVegas/WWLib
// stlport
// Retail 0x002A9850, 2,403 bytes plus its two switch tables:
// SpecialAbilityUpdate::triggerAbilityEffect. Zero Hour's function of the same
// name gives the frame (experience, skill points, trigger sound, one case per
// special power type, stealth loss); Open BFME 2's gives the grab cases.
// identity_evidence/002a9850-specialabilityupdate-triggerabilityeffect.md
#define _STLP_NO_EXCEPTIONS 1
#include <bitset>
#include "ascii_string.h"
template <class T> __declspec(noinline) bool StringBase<T>::isEmpty() const
{
    return m_data == 0 || m_data->length == 0;
}
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
#pragma intrinsic(sin, cos)

#include "../../../../Include/Common/ObjectID.h"
#include "../../../../../Libraries/Include/Lib/Coord2D.h"
#include "../../../../../Libraries/Include/Lib/Coord3D.h"
#include "../../../../Include/Common/Enums/SpecialPowerType.h"

class Object;
class Team;
class Module;
class ThingTemplate;
class FXList;
class Weapon;

static __forceinline void setCoord(Coord3D &to, const Coord3D *from)
{
    to.x = from->x;
    to.y = from->y;
    to.z = from->z;
}
static __forceinline float sinf(float angle)
{
    return (float)sin(angle);
}
static __forceinline float cosf(float angle)
{
    return (float)cos(angle);
}
struct GrabRotation
{
    float x, y, z;
    __forceinline GrabRotation(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
    __forceinline void rotate(float sine, float cosine)
    {
        float oldX = x, oldY = y;
        x = cosine * oldX - sine * oldY;
        y = sine * oldX + cosine * oldY;
    }
    __forceinline void rotate(float angle)
    {
        rotate(sinf(angle), cosf(angle));
    }
};
class Matrix3D
{
  public:
    float Get_Z_Rotation() const;
    float m_row[3][4];
};
template <int N> class BitFlags
{
  public:
    _STL::bitset<N> bits;
};

enum KindOfType
{
    KINDOF_002A9850_06 = 0x06,
    KINDOF_002A9850_62 = 0x62,
    KINDOF_002A9850_83 = 0x83,
    KINDOF_002A9850_87 = 0x87
};
enum WeaponSlotType
{
    PRIMARY_WEAPON = 0,
    SECONDARY_WEAPON = 1
};
enum CommandSourceType
{
    CMD_FROM_AI = 2
};
enum DisabledType
{
    DISABLED_RVA3 = 3
};
enum EvaMessage
{
    EVA_002A9850_10 = 0x10
};
enum NameKeyType
{
    NAMEKEY_INVALID = 0
};

class NameKeyGenerator
{
  public:
    NameKeyType nameToKey(const char *);
};
extern NameKeyGenerator *TheNameKeyGenerator;

#include "../../../../../Libraries/Source/templates/templates_referenceptr.h"
class AudioEventInfo;

class AudioEventRTS
{
  public:
    AudioEventRTS(const AudioEventRTS &);
    AudioEventRTS(const ReferencePtr<const AudioEventInfo> &, ObjectID);
    ~AudioEventRTS();
    void setObjectID(ObjectID);
    void *m_vtable;
    char m_unrecovered04[108];
};
class AudioManager
{
  public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual unsigned addAudioEvent(const AudioEventRTS *);
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6C();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7C();
    virtual void slot80();
    virtual void slot84();
    virtual void slot88();
    virtual void slot8C();
    virtual void slot90();
    virtual void slot94();
    virtual void slot98();
    virtual void slot9C();
    virtual void slotA0();
    virtual void slotA4();
    virtual void slotA8();
    virtual void slotAC();
    virtual bool isCurrentlyPlaying(unsigned);
};

extern AudioManager *TheAudio;

class DamageInfo
{
  public:
    DamageInfo();
    char m_unrecovered00[8];
    int m_sourceID;
    char m_unrecovered0C[4];
    int m_damageType;
    int m_deathType;
    int m_rva18;
    float m_amount;
    char m_unrecovered20[60];
};
class Rva000EDC40
{
  public:
    ~Rva000EDC40();
};
class DelayedLuaEventList
{
  public:
    DelayedLuaEventList();
    ~DelayedLuaEventList()
    {
        ((Rva000EDC40 *)this)->~Rva000EDC40();
    }
    char m_unrecovered00[16];
    int m_value;
    char m_unrecovered14[4];
    int m_type;
    char m_unrecovered1C[48];
};
class BfmeOwnerBR
{
  public:
    void bfmeGo939B(int, Object *, DelayedLuaEventList *);
};
class LuaScriptEngine;
extern LuaScriptEngine *TheLuaScriptEngine;

class ExperienceTracker
{
  public:
    void addExperiencePoints(float, bool, bool, bool, bool);
};
class Player
{
  public:
    bool addSkillPoints(float, bool);
    char m_rva000[0x230];
    Team *m_defaultTeam;
};
class Rva000C98C0
{
  public:
    void subtract(int);
};
class LightPointSystem;
extern LightPointSystem *TheLightPointSystem;

class GameLogic
{
  public:
    Object *findObjectByID(int);
    unsigned getFrame() const
    {
        return m_frame;
    }
    char m_rva00[0x3C];
    unsigned m_frame;
};
extern GameLogic *TheGameLogic;

class BfmeA1275
{
  public:
    int bfmeGo1275(int, int, int, int);
};
class Rva001AA5B0Receiver
{
  public:
    Object *invoke(const Coord3D *);
};
class TerrainLogic;
extern TerrainLogic *TheTerrainLogic;

class BfmeThingFactory
{
  public:
    const ThingTemplate *findTemplate(const AsciiString &);
};

class ThingFactory
{
  public:
    Object *newObject(const ThingTemplate *, Team *, const BitFlags<86> &, unsigned);
};
extern ThingFactory *TheThingFactory;

class Eva
{
  public:
    bool setShouldPlay(EvaMessage, const Coord3D *);
};
extern Eva *TheEva;

class FXList
{
  public:
    static void doFXPos(const FXList *, const Coord3D *, const Matrix3D *, float, const Coord3D *);
};
class Drawable
{
  public:
    const Matrix3D *getTransformMatrix() const;
};

class Overridable
{
  public:
    virtual ~Overridable();
    Overridable *friend_getFinalOverride();
    const Overridable *friend_getFinalOverride() const;
    Overridable *m_nextOverride;
};
class SpecialPowerTemplate : public Overridable
{
  public:
    SpecialPowerType getSpecialPowerType() const;
    SpecialPowerType getType() const
    {
        return getFO()->m_type;
    }
    int getCost() const
    {
        return getFO()->m_rva20;
    }
    __forceinline const SpecialPowerTemplate *getFO() const
    {
        Overridable *next = m_nextOverride;
        if (next)
        {
            if (next->m_nextOverride)
                next = next->m_nextOverride->friend_getFinalOverride();
            return (const SpecialPowerTemplate *)next;
        }
        return this;
    }
    char m_rva08[12];
    SpecialPowerType m_type;
    char m_rva18[8];
    int m_rva20;
};
class SpecialPowerModuleInterface
{
  public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void startPowerRecharge();
};

class ContainModuleInterface
{
  public:
    virtual void slot00();
    virtual void slot04();
    virtual bool isGarrisonable() const;
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6C();
    virtual void slot70();
    virtual void slot74();
    virtual void slot78();
    virtual void slot7C();
    virtual void slot80();
    virtual bool isValidContainerFor(const Object *, bool) const;
    virtual void addToContain(Object *);
    virtual void slot8C();
    virtual void removeFromContain(Object *, bool);
    virtual void removeAllContained(bool);
};

class BodyModuleInterface
{
  public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3C();
    virtual void slot40();
    virtual void slot44();
    virtual void slot48();
    virtual void slot4C();
    virtual void slot50();
    virtual void slot54();
    virtual void slot58();
    virtual void slot5C();
    virtual void slot60();
    virtual void slot64();
    virtual void slot68();
    virtual void slot6C();
    virtual AsciiString getGrabObject() const;
    virtual const FXList *getGrabFX() const;
    virtual float getGrabDamage() const;
    virtual Coord2D getGrabOffset() const;
};

class AICommandInterface
{
  public:
    void aiAttackObject(Object *, int, CommandSourceType);
};
class AIUpdateInterface
{
  public:
    AICommandInterface *getCommands()
    {
        return (AICommandInterface *)((char *)this + 0x20);
    }
};
class WeaponSet
{
  public:
    Weapon *getWeaponInWeaponSlot(WeaponSlotType) const;
};
class Thing
{
  public:
    bool isKindOf(KindOfType) const;
};
class BFMESelectionStatusBits
{
  public:
    bool test(unsigned) const;
};
class Rva002A6180
{
  public:
    SpecialPowerModuleInterface *forward();
};
class BfmeThingCOA
{
  public:
    void bfmeGoCOA();
};
class Rva00267D00
{
  public:
    void m00267D00(char);
};
class StealthUpdate
{
  public:
    void markAsDetected(unsigned, bool);
    void disguiseAsObject(const Object *);
};
class Object
{
  public:
    virtual void slot00();
    virtual void slot04();
    virtual void slot08();
    virtual void slot0C();
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1C();
    virtual void slot20();
    virtual void slot24();
    virtual Drawable *getDrawable();
    virtual void slot2C();
    virtual void slot30();
    virtual void slot34();
    virtual void attemptDamage(DamageInfo *);
    ObjectID getID() const
    {
        return m_id;
    }
    Team *getTeam() const
    {
        return m_team;
    }
    float getOrientation() const
    {
        return m_transform.Get_Z_Rotation();
    }
    const Coord3D *getPosition() const
    {
        return &m_position;
    }
    SpecialPowerModuleInterface *getSpecialPowerModule(const SpecialPowerTemplate *) const;
    Player *getControllingPlayer() const;
    void setProducer(const Object *);
    void setWeaponLock(int, int);
    bool isLocallyControlled() const;
    void defect(Team *, unsigned);
    void setDisabledUntil(DisabledType, unsigned);
    bool applyAttributeModifier(const AsciiString &, int);
    void notifyModelConditionChanged();
    bool isKindOf(KindOfType kind) const
    {
        return ((const Thing *)this)->isKindOf(kind);
    }
    __forceinline void setModelConditionState(int bit)
    {
        if (!m_modelConditionFlags.bits.test(bit))
        {
            m_modelConditionFlags.bits.set(bit);
            notifyModelConditionChanged();
        }
    }
    __forceinline void clearModelConditionState(int bit)
    {
        if (m_modelConditionFlags.bits.test(bit))
        {
            m_modelConditionFlags.bits.reset(bit);
            notifyModelConditionChanged();
        }
    }
    char m_rva04[4];
    Matrix3D m_transform;
    Coord3D m_position;
    char m_rva44[0x30];
    ObjectID m_id;
    char m_rva78[0x98];
    BitFlags<320> m_modelConditionFlags;
    char m_rva138[0xC4];
    ContainModuleInterface *m_contain;
    BodyModuleInterface *m_body;
    AIUpdateInterface *m_ai;
    char m_rva208[8];
    ExperienceTracker *m_xp;
    Object *m_containedBy;
    char m_rva218[0x24];
    Team *m_team;
    char m_rva240[0x24];
    WeaponSet m_weaponSet;

  protected:
    Module *findModule(NameKeyType) const;
    friend class SpecialAbilityUpdate;
};


// Header-inline AsciiString::isEmpty; the grab object test above calls the pooled copy.
class Rva002A9850String
{
  public:
    __forceinline bool isEmpty() const
    {
        return m_data == 0 || m_data[2] == 0;
    }
    const unsigned short *m_data;
};

class SpecialAbilityUpdateModuleData
{
  public:
    char m_rva000[0x158];
    AudioEventRTS m_triggerSound;
    char m_rva1C8[12];
    ReferencePtr<const AudioEventInfo> m_rva1D4;
    const SpecialPowerTemplate *m_specialPowerTemplate;
    char m_rva1DC[12];
    AsciiString m_rva1E8;
    char m_rva1EC[20];
    int m_awardXPForTriggering;
    int m_skillPointsForTriggering;
    int m_rva208;
    char m_rva20C[36];
    int m_rva230;
    unsigned m_rva234;
    char m_rva238[16];
    bool m_loseStealthOnTrigger;
};
class SpecialAbilityUpdate
{
  protected:
    virtual void triggerAbilityEffect();
    Object *getObject() const
    {
        return m_object;
    }
    const SpecialAbilityUpdateModuleData *getSpecialAbilityUpdateModuleData() const
    {
        return m_moduleData;
    }
    const SpecialAbilityUpdateModuleData *m_moduleData;
    Object *m_object;
    char m_rva00C[24];
    int m_rva024;
    char m_rva028[124];
    unsigned m_rva0A4;
    char m_rva0A8[4];
    ObjectID m_targetID;
    Coord3D m_targetPos;
    char m_rva0BC[35];
    bool m_rva0DF;
};

void SpecialAbilityUpdate::triggerAbilityEffect()
{
    const SpecialAbilityUpdateModuleData *data = getSpecialAbilityUpdateModuleData();
    const SpecialPowerTemplate *spTemplate = data->m_specialPowerTemplate;
    Object *self = getObject();
    Object *object = getObject();
    Object *target = TheGameLogic->findObjectByID(m_targetID);

    SpecialPowerModuleInterface *spmInterface =
        self->getSpecialPowerModule(data->m_specialPowerTemplate);
    if (spmInterface)
        spmInterface->startPowerRecharge();
    ++m_rva024;

    if (data->m_awardXPForTriggering)
    {
        ExperienceTracker *xpTracker = object->m_xp;
        if (xpTracker)
            xpTracker->addExperiencePoints((float)data->m_awardXPForTriggering, true, true, true, false);
    }
    int skillPoints = data->m_skillPointsForTriggering != -1 ? data->m_skillPointsForTriggering
                                                             : data->m_awardXPForTriggering;
    if (skillPoints > 0)
    {
        Player *player = object->getControllingPlayer();
        if (player)
            player->addSkillPoints((float)skillPoints, false);
    }
    if (TheLightPointSystem)
    {
        Player *player = object->getControllingPlayer();
        if (player)
            ((Rva000C98C0 *)player)->subtract(spTemplate->getCost());
    }

    AudioEventRTS sound = data->m_triggerSound;
    sound.setObjectID(object->getID());
    TheAudio->addAudioEvent(&sound);
    if (data->m_rva1D4.m_obj && !TheAudio->isCurrentlyPlaying(m_rva0A4))
    {
        AudioEventRTS loop(data->m_rva1D4, object->getID());
        m_rva0A4 = TheAudio->addAudioEvent(&loop);
    }

    switch (spTemplate->getType())
    {
    case 0x27:
    case 0x28:
        if (m_rva024 == 1)
        {
            ContainModuleInterface *contain = object->m_contain;
            if (!contain)
                break;
            if (!target)
            {
                if (!((BfmeA1275 *)TheTerrainLogic)->bfmeGo1275((int)&m_targetPos, 0x40a00000, 1, 1))
                    break;
                target = ((Rva001AA5B0Receiver *)TheTerrainLogic)->invoke(&m_targetPos);
                if (!target)
                    break;
                m_targetID = target->getID();
            }
            bool createGrabObject = false;
            if (target->isKindOf(KINDOF_002A9850_83) && spTemplate->getSpecialPowerType() == 0x28)
                createGrabObject = true;
            if ((target->isKindOf(KINDOF_002A9850_87) && spTemplate->getSpecialPowerType() == 0x27) ||
                createGrabObject)
            {
                BodyModuleInterface *body = target->m_body;
                if (!body)
                    return;
                if (!body->getGrabObject().StringBase<char>::isEmpty())
                {
                    const ThingTemplate *thing =
                        reinterpret_cast<BfmeThingFactory *>(TheThingFactory)->findTemplate(target->m_body->getGrabObject());
                    Object *created = TheThingFactory->newObject(thing, 0, BitFlags<86>(), 0);
                    if (created)
                    {
                        created->setProducer(object);
                        contain->addToContain(created);
                    }
                }
                DamageInfo damage;
                damage.m_damageType = 5;
                damage.m_rva18 = 1;
                damage.m_sourceID = 0;
                damage.m_amount = target->m_body->getGrabDamage();
                damage.m_deathType = 7;
                target->attemptDamage(&damage);

                Coord3D pos;
                setCoord(pos, getObject()->getPosition());
                Coord2D offset = target->m_body->getGrabOffset();
                float angle = getObject()->getOrientation();
                GrabRotation rotated(offset.x, offset.y, 0.0f);
                rotated.rotate(angle);
                pos.x += rotated.x;
                pos.y += rotated.y;
                pos.z += rotated.z;
                FXList::doFXPos(target->m_body->getGrabFX(), &pos,
                                getObject()->getDrawable()->getTransformMatrix(), 100.0f, &pos);
            }
            else if (contain->isValidContainerFor(target, true))
            {
                Object *container = target->m_containedBy;
                if (container)
                {
                    ContainModuleInterface *old = container->m_contain;
                    if (old)
                        old->removeFromContain(target, true);
                }
                contain->addToContain(target);
                if (target->isKindOf(KINDOF_002A9850_62))
                    target->setModelConditionState(94);
            }
            break;
        }
        if (m_rva024 == 2)
        {
            if (!target)
                break;
            if (target->isKindOf(KINDOF_002A9850_06))
                target->setModelConditionState(90);
            else if (target->isKindOf(KINDOF_002A9850_62))
            {
                ContainModuleInterface *contain = object->m_contain;
                if (contain)
                    contain->removeFromContain(target, false);
                getObject()->clearModelConditionState(94);
                target->clearModelConditionState(94);
                if (data->m_rva208)
                {
                    if (data->m_rva208 == 1)
                        getObject()->clearModelConditionState(96);
                    else if (data->m_rva208 == 2)
                        getObject()->clearModelConditionState(97);
                    else if (data->m_rva208 == 3)
                        getObject()->clearModelConditionState(98);
                }
                m_rva0DF = true;
            }
        }
        // the second trigger goes on to the attack below
    case 0x15:
        if (target)
        {
            const Weapon *weapon = object->m_weaponSet.getWeaponInWeaponSlot(SECONDARY_WEAPON);
            if (weapon)
            {
                object->setWeaponLock(SECONDARY_WEAPON, 1);
                AIUpdateInterface *ai = object->m_ai;
                if (ai)
                    ai->getCommands()->aiAttackObject(target, 0x7fffffff, CMD_FROM_AI);
            }
        }
        break;
    case 0x2b:
    {
        AIUpdateInterface *ai = object->m_ai;
        if (ai && target)
        {
            object->setWeaponLock(PRIMARY_WEAPON, 1);
            if (object->m_weaponSet.getWeaponInWeaponSlot(PRIMARY_WEAPON))
                ai->getCommands()->aiAttackObject(target, 0x7fffffff, CMD_FROM_AI);
        }
        break;
    }
    case 0x66:
    {
        static NameKeyType key_AutoHealBehavior = TheNameKeyGenerator->nameToKey("AutoHealBehavior");
        Module *heal = object->findModule(key_AutoHealBehavior);
        if (heal)
            ((BfmeThingCOA *)heal)->bfmeGoCOA();
        break;
    }
    case 0x6f:
    {
        DelayedLuaEventList events;
        events.m_value = object->getID();
        events.m_type = 3;
        ((BfmeOwnerBR *)TheLuaScriptEngine)->bfmeGo939B(8, object, &events);
        break;
    }
    case 0x6b:
        if (((BFMESelectionStatusBits *)object)->test(0x10b))
        {
            static NameKeyType key_SpecialDisguiseUpdate =
                TheNameKeyGenerator->nameToKey("SpecialDisguiseUpdate");
            Module *disguise = object->findModule(key_SpecialDisguiseUpdate);
            if (disguise)
                ((Rva00267D00 *)disguise)->m00267D00(false);
        }
        break;
    case 0x1a:
    case 0x1d:
    {
        if (!target)
            return;
        if (target->getTeam() == object->getTeam())
            return;
        ContainModuleInterface *contain = target->m_contain;
        if (contain && contain->isGarrisonable())
        {
            contain->removeAllContained(true);
            break;
        }
        if (target->isLocallyControlled())
            TheEva->setShouldPlay(EVA_002A9850_10, 0);
        Team *team = object->getControllingPlayer()->m_defaultTeam;
        target->defect(team, 1);
        SpecialPowerModuleInterface *mySPM = ((Rva002A6180 *)this)->forward();
        if (mySPM && spTemplate->getSpecialPowerType() == 0x1a)
            mySPM->startPowerRecharge();
        break;
    }
    case 0x20:
    {
        static NameKeyType key_StealthUpdate = TheNameKeyGenerator->nameToKey("StealthUpdate");
        if (target)
        {
            StealthUpdate *update = (StealthUpdate *)object->findModule(key_StealthUpdate);
            if (update)
                update->disguiseAsObject(target);
        }
        break;
    }
    }

    if (data->m_loseStealthOnTrigger)
    {
        static NameKeyType key_StealthUpdate = TheNameKeyGenerator->nameToKey("StealthUpdate");
        StealthUpdate *stealth = (StealthUpdate *)object->findModule(key_StealthUpdate);
        if (stealth)
            stealth->markAsDetected(0, true);
    }
    if (data->m_rva234 > 0)
        object->setDisabledUntil(DISABLED_RVA3, TheGameLogic->getFrame() + data->m_rva234);
    if (!((const Rva002A9850String *)&data->m_rva1E8)->isEmpty())
        object->applyAttributeModifier(data->m_rva1E8, data->m_rva230);
}
