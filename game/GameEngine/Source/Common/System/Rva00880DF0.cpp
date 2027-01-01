// cl: /O2 /Ob2 /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib
#include "PreRTS.h"
#include "../../../../Libraries/Source/subsystem/SubsystemInterface.h"

class Rva009F2620 : public SubsystemInterface
{
public:
    virtual void method();
};
void Rva009F2620::method() { init(); }
