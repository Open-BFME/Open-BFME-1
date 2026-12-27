extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc /D_STLP_USE_STATIC_LIB /D_STLP_NO_EXCEPTIONS /Igame/GameEngine/Source/Common/System /Igame/GameEngine/Include /Igame/GameEngine/Include/Precompiled /Igame/Libraries/Source/WWVegas/WWLib

class ThingTemplate;
class AsciiString;
class UnicodeString;

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/LanguageFilter.h
struct UnicodeStringLessThan
{
};

namespace _STL
{
template <class First, class Second>
struct pair
{
};

template <class Pair>
struct _Select1st
{
};

template <class Type>
struct less
{
};

template <class Type>
class allocator
{
};

template <class Key, class Value, class Select, class Compare, class Allocator>
class _Rb_tree
{
public:
	~_Rb_tree();
};

extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
class ThingTemplateRbTreeDestructorShim
{
public:
	__forceinline void destroy()
	{
		union { void (*symbol)(); void (ThingTemplateRbTreeDestructorShim::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_000e9640_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
};

extern "C" void __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ")() throw(...);
class AsciiStringRbTreeDestructorShim
{
public:
	__forceinline void destroy()
	{
		union { void (*symbol)(); void (AsciiStringRbTreeDestructorShim::*member)(); } call;
		call.symbol = &__identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_00077fc0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ");
		(this->*call.member)();
	}
};

class UnicodeStringRbTreeDestructorShim
{
public:
	__forceinline void destroy() { union { void (*raw)(); void (UnicodeStringRbTreeDestructorShim::*call)(); } u; u.raw = __identifier("??1?$_Rb_tree@HU?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@U?$_Select1st@U?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHUGen_t_0044ddd0_p4pod@@@_STL@@@2@@_STL@@QAE@XZ"); (this->*u.call)(); }
};

_Rb_tree<ThingTemplate const *, pair<ThingTemplate const *const, int>, _Select1st<pair<ThingTemplate const *const, int> >, less<ThingTemplate const *>, allocator<pair<ThingTemplate const *const, int> > >::~_Rb_tree()
{
	((ThingTemplateRbTreeDestructorShim *)this)->destroy();
}

_Rb_tree<AsciiString, pair<AsciiString const, bool>, _Select1st<pair<AsciiString const, bool> >, less<AsciiString>, allocator<pair<AsciiString const, bool> > >::~_Rb_tree()
{
	((AsciiStringRbTreeDestructorShim *)this)->destroy();
}

_Rb_tree<UnicodeString, pair<UnicodeString const, bool>, _Select1st<pair<UnicodeString const, bool> >, UnicodeStringLessThan, allocator<pair<UnicodeString const, bool> > >::~_Rb_tree()
{
	((UnicodeStringRbTreeDestructorShim *)this)->destroy();
}
}
