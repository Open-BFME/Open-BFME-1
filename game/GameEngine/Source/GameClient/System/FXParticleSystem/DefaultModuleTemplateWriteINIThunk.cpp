// cl: /DNDEBUG /MD /GX- /O2 /Ob2

// Open-BFME5: DefaultModuleTemplate<6>::writeINI (ledger $05)

class File
{
};

// Retail ILTs 0x460C9 and 0x4618C lead to the header and finish helpers.
void Rva005F2E00WriteCollisionHeader(const void *self, File *file, unsigned int *indent);
void Rva005EE1D0Finish(File *file, unsigned int *indent);

namespace FXParticleSystem
{

template <int Category>
class DefaultModuleTemplate
{
};

// MSVC mangles DefaultModuleTemplate<6> as @$05
template <>
class DefaultModuleTemplate<6>
{
public:
	virtual void writeINI(File &file, unsigned int value) const;
};

// ?writeINI@?$DefaultModuleTemplate@$05@FXParticleSystem@@UBEXAAVFile@@I@Z
void DefaultModuleTemplate<6>::writeINI(File &file, unsigned int value) const
{
	Rva005F2E00WriteCollisionHeader(this, &file, &value);
	Rva005EE1D0Finish(&file, &value);
}

}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?writeINI_part2@FXParticleSystem@@YAXPAVFile@@PAI@Z=?Rva005EE1D0Finish@@YAXPAVFile@@PAI@Z")
#pragma comment(linker, "/alternatename:?writeINI_part1@FXParticleSystem@@YAXPBXPAVFile@@PAI@Z=?Rva005F2E00WriteCollisionHeader@@YAXPBXPAVFile@@PAI@Z")
