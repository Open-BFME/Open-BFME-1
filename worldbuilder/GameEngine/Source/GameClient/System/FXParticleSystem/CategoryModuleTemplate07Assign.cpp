// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's CategoryModuleTemplate<8> assignment, retail 0x003517C: the
// null-preserving two-byte member copy at this+8 and `ret 4`, 27 bytes.
// Retail keeps the `(other != 0) ? other + 8 : 0` guard as the neg/sbb/and
// mask, which is the WorldBuilder `-O1` profile's form of the same source; the
// game target's copy in CategoryModuleTemplate07AssignThunk.cpp is built with
// `/O2 /Ob2` and is 35 bytes there. This unit therefore carries its own body and
// only `-I` flags, and defines nothing but the claimed `PROC`.
namespace FXParticleSystem
{

template <int N>
class CategoryModuleTemplate
{
public:
	CategoryModuleTemplate &operator=(const CategoryModuleTemplate &that);

private:
	void *m_v0;
	void *m_v4;
	unsigned short m_word;
};

template <int N>
CategoryModuleTemplate<N> &CategoryModuleTemplate<N>::operator=(const CategoryModuleTemplate &other)
{
	const CategoryModuleTemplate *o = &other;
	const unsigned short *p = o ? (const unsigned short *)((const char *)o + 8) : 0;
	m_word = *p;
	return *this;
}

template class CategoryModuleTemplate<8>;

}
