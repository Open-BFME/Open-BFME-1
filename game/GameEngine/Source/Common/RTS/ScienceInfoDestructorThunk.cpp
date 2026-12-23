// cl: /DNDEBUG /MD /EHsc /Igame/Libraries/Source/WWVegas/WWLib

#include "unicode_string.h"

// Retail inlines ~UnicodeString: temporaries are released by a direct call to
// StringBase<unsigned short>::releaseBuffer (0x008881D0), not the ??1UnicodeString stub.
inline UnicodeString::~UnicodeString() { ((StringBase<unsigned short> *)this)->releaseBuffer(); }

class ScienceVecStandIn
{
public:
    ~ScienceVecStandIn();

private:
    void *m_begin;
    void *m_end;
    void *m_capacity;
};

extern "C" const void *__identifier("??_7Overridable@@6B@")[];

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Overridable.h
class __declspec(novtable) OverridableView
{
public:
    virtual ~OverridableView()
    {
        *(const void ***)this = __identifier("??_7Overridable@@6B@");
        if (m_nextOverride)
            delete m_nextOverride;
        m_nextOverride = 0;
    }

private:
    OverridableView *m_nextOverride;
    bool m_isOverride;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/Science.h
class ScienceInfo : public OverridableView
{
protected:
    virtual ~ScienceInfo();

private:
    int m_science;
    UnicodeString m_name;
    UnicodeString m_description;
    ScienceVecStandIn m_rootSciences;
    int m_sciencePurchasePointCost;
    bool m_grantable;
};

ScienceInfo::~ScienceInfo()
{
}
