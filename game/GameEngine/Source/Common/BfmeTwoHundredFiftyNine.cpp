// cl: /Od
// stlport
#include <string>

namespace _STL
{
	template <> unsigned int basic_string<char>::find_first_of(const char *, unsigned int, unsigned int) const;
}

int stringLength(const char *s);

class BfmeThingOX
{
public:
	void bfmeGoOX(void *one, void *two);
};

void BfmeThingOX::bfmeGoOX(void *one, void *two)
{
	((const _STL::string *)this)->find_first_of(
		(const char *)one, (unsigned int)two, stringLength((const char *)one));
}
