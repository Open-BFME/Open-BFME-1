// cl: /Od
// stlport
#include <string>

namespace _STL
{
	template <> unsigned int basic_string<char>::rfind(const char *, unsigned int, unsigned int) const;
}

int stringLength(const char *s);

class BfmeThingPC
{
public:
	void bfmeGoPC(void *one, void *two);
};

void BfmeThingPC::bfmeGoPC(void *one, void *two)
{
	((const _STL::string *)this)->rfind(
		(const char *)one, (unsigned int)two, stringLength((const char *)one));
}
