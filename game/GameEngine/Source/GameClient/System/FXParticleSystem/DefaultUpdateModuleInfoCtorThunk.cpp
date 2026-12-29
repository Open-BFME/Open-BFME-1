// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

// The matched destructor body; the implicit destructor below is one jump to it.
// The int constructor only keeps this view from emitting the real default one.
class __declspec( novtable ) Snapshot { public: explicit Snapshot( int ) {} public: virtual ~Snapshot(); };

namespace FXParticleSystem {

extern "C" void __identifier("?setRange@GameClientRandomVariable@@QAEXMMW4DistributionType@1@@Z")() throw(...);
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/ClientRandomValue.h
class GameClientRandomVariable
{
public:
    enum DistributionType
    {
        CONSTANT,
        UNIFORM
    };

    GameClientRandomVariable()
        : m_distribution(CONSTANT), m_minimum(0.0f), m_maximum(0.0f)
    {
    }

    __forceinline void setRange(float minimum, float maximum, DistributionType distribution)
    {
        union { void (*symbol)(); void (GameClientRandomVariable::*member)(float, float, DistributionType); } call;
        call.symbol = &__identifier("?setRange@GameClientRandomVariable@@QAEXMMW4DistributionType@1@@Z");
        (this->*call.member)(minimum, maximum, distribution);
    }

    DistributionType m_distribution;
    float m_minimum;
    float m_maximum;
};

class SnapshotInfo : public ::Snapshot
{
public:
    SnapshotInfo() : ::Snapshot( 0 ) {}
    virtual const char *GetSnapshotName();
    virtual void LoadPostProcess();
    virtual void DoXfer(void *);
};

class DefaultUpdateModuleInfo : public SnapshotInfo
{
public:
    DefaultUpdateModuleInfo();
    virtual ~DefaultUpdateModuleInfo();

private:
    GameClientRandomVariable m_var0;
    GameClientRandomVariable m_var1;
    GameClientRandomVariable m_var2;
    GameClientRandomVariable m_var3;
    GameClientRandomVariable m_var4;
    int m_extra;
};

// ??0DefaultUpdateModuleInfo@FXParticleSystem@@QAE@XZ
DefaultUpdateModuleInfo::DefaultUpdateModuleInfo()
{
    m_var0.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var1.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var2.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var3.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_var4.setRange(0.0f, 0.0f, GameClientRandomVariable::UNIFORM);
    m_extra = 1;
}

}
