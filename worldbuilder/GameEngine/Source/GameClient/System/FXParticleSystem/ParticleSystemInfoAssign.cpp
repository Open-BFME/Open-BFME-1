// cl: -Igame/GameEngine/Source/Common/System -Igame/GameEngine/Include/Common -Igame/Libraries/Source/WWVegas/WWMath -Igame/Libraries/Source/WWVegas/WWLib -Igame/GameEngine/Source/GameClient/System/FXParticleSystem
// The editor's `ParticleSystemInfo` assignment, retail 0x00351C1, 236 bytes.
// The game target's copy in `fx_particle_system_bulk.cpp` is 341 bytes of the
// same statement series against the same member offsets; the editor build emits
// the 236-byte form here, including the three `StringBase<char>::set` calls for
// the members at +0x10, +0x68 and +0x78 and the four-byte `movsd` runs for the
// 12- and 16-byte blocks.
//
// The class is declared here with its frozen member offsets instead of included
// from `fx_particle_system.h`: the header's inline `StringBase` and destructor
// bodies would be emitted from this unit and the editor verifier requires a
// `worldbuilder/` source's authored definitions to be exactly the claimed set.
// `StringBase<char>::set` is only declared, so the three calls relocate to the
// image's exported `?set@?$StringBase@D@@QAEXABV1@@Z`.
template <class T>
class StringBase
{
public:
	void set(const StringBase<T> &that);
};

namespace FXParticleSystem
{

class ParticleSystemInfo
{
public:
	ParticleSystemInfo &operator=(const ParticleSystemInfo &that);
};

ParticleSystemInfo &ParticleSystemInfo::operator=(const ParticleSystemInfo &that)
{
	const unsigned char *source = (const unsigned char *)&that;
	unsigned char *destination = (unsigned char *)this;
	destination[4] = source[4];
	*(unsigned int *)(destination + 8) = *(const unsigned int *)(source + 8);
	*(unsigned int *)(destination + 0x0c) = *(const unsigned int *)(source + 0x0c);
	((StringBase<char> *)(destination + 0x10))->set(*(const StringBase<char> *)(source + 0x10));

	struct ThreeDwords {
		unsigned int value0;
		unsigned int value1;
		unsigned int value2;
	};

	*(ThreeDwords *)(destination + 0x14) = *(const ThreeDwords *)(source + 0x14);
	*(unsigned int *)(destination + 0x20) = *(const unsigned int *)(source + 0x20);
	*(unsigned int *)(destination + 0x24) = *(const unsigned int *)(source + 0x24);
	*(ThreeDwords *)(destination + 0x28) = *(const ThreeDwords *)(source + 0x28);
	*(ThreeDwords *)(destination + 0x34) = *(const ThreeDwords *)(source + 0x34);
	*(unsigned int *)(destination + 0x40) = *(const unsigned int *)(source + 0x40);
	*(ThreeDwords *)(destination + 0x44) = *(const ThreeDwords *)(source + 0x44);
	*(ThreeDwords *)(destination + 0x50) = *(const ThreeDwords *)(source + 0x50);
	*(ThreeDwords *)(destination + 0x5c) = *(const ThreeDwords *)(source + 0x5c);
	((StringBase<char> *)(destination + 0x68))->set(*(const StringBase<char> *)(source + 0x68));
	*(ThreeDwords *)(destination + 0x6c) = *(const ThreeDwords *)(source + 0x6c);
	((StringBase<char> *)(destination + 0x78))->set(*(const StringBase<char> *)(source + 0x78));
	*(unsigned int *)(destination + 0x7c) = *(const unsigned int *)(source + 0x7c);
	destination[0x80] = source[0x80];
	destination[0x81] = source[0x81];
	destination[0x82] = source[0x82];
	destination[0x83] = source[0x83];

	struct FourDwords {
		unsigned int value0;
		unsigned int value1;
		unsigned int value2;
		unsigned int value3;
	};

	*(FourDwords *)(destination + 0x84) = *(const FourDwords *)(source + 0x84);
	*(unsigned int *)(destination + 0x94) = *(const unsigned int *)(source + 0x94);
	return *this;
}

}
