// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /game/GameEngine/Include /game/GameEngine/Include/Precompiled /game/Libraries/Source/WWVegas/WWLib

class W3DShadowTexture;

class BFMEShadowManagerLayout
{
public:
    W3DShadowTexture *getTexture(const char *name);
};

class W3DProjectedShadowManager
{
    friend class BFMEShadowManagerLayout;

private:
    W3DShadowTexture *getTexture(const char *name);
};

W3DShadowTexture *BFMEShadowManagerLayout::getTexture(const char *name)
{
    return ((W3DProjectedShadowManager *)this)->getTexture(name);
}
