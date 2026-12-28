// cl:
// FXParticleSystem::CategoryModuleTemplate<8>'s copy constructor in the editor
// (0x00036D8D). It copies the base through the exported CategoryModuleTemplateBase
// constructor, then the word at +8, then stores the class's two exported vtables.
// The two classes are views: the vtable pointers are plain members, since declaring
// the virtuals would make this file emit the tables. The null test on the source is
// retail's, left over from a pointer conversion.
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@");
extern "C" const char __identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@");

namespace FXParticleSystem
{

template <int N>
class CategoryModuleTemplateBase
{
public:
    CategoryModuleTemplateBase(const CategoryModuleTemplateBase &that);

    const void *m_vtbl0;
    const void *m_vtbl4;
};

template <int N>
class CategoryModuleTemplate : public CategoryModuleTemplateBase<N>
{
public:
    CategoryModuleTemplate(const CategoryModuleTemplate &that);

    unsigned short m_word08;
};

template <>
CategoryModuleTemplate<8>::CategoryModuleTemplate(const CategoryModuleTemplate<8> &that)
    : CategoryModuleTemplateBase<8>(that)
{
    const CategoryModuleTemplate<8> *source = &that;
    m_word08 = *(const unsigned short *)(source ? (const char *)source + 8 : 0);
    m_vtbl0 = &__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6BModuleTemplate@1@@");
    m_vtbl4 = &__identifier("??_7?$CategoryModuleTemplate@$07@FXParticleSystem@@6B?$CategoryModuleInfo@$07@1@@");
}

}
