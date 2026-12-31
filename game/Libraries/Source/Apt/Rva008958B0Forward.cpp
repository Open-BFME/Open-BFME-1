// cl: /O2 /MD /EHsc

class BfmeStrVKI;

class Gen_uw_00893e70
{
public:
	void rva00895790(const BfmeStrVKI &key, int expected, int replacement, int fallback);
};

class Rva008958B0
{
public:
    void invoke(const void *key);
};

// ?invoke@Rva008958B0@@QAEXPBX@Z
// Open BFME 2 Code/Libraries/Source/Apt/AptValue/PlaybackBufferResize.cpp.
void Rva008958B0::invoke(const void *key)
{
    reinterpret_cast<Gen_uw_00893e70 *>(this)->rva00895790(
        *static_cast<const BfmeStrVKI *>(key), 1, 3, 2);
}
