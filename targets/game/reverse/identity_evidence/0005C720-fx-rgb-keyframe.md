# FXParticleSystem RGBColorKeyframe ownership

The retail and WorldBuilder PE exports both identify
`FXParticleSystem::RGBColorKeyframe::operator=`. The game body at
RVA 0x0005C720 is 35 bytes and the editor body at 0x00035032 is 19 bytes.
Both images place the assignment after the same class's constructor and
between the Keyframe and RandomAlphaKeyframe pairs. The game and editor
constructors at 0x0005C700 and 0x00035018 have different instruction
sequences and keep their separate implementations.

The game assignment copies four 32-bit fields and returns its receiver.
The 16-byte stride is also witnessed by DefaultColorModuleInfo's eight
records in the copy at 0x005EC3E0. See
[the copy evidence](005ec3e0-bfme2-donor.md). The existing FX header
contains that array and RandomAlphaKeyframe. The FX implementation
already defines Keyframe's assignment. This is the basis for using the
same files for RGBColorKeyframe. The image does not identify a particular
source line for the assignment.

Open-BFME-2 e2e99959 groups this type and RandomAlphaKeyframe with RGB
operators in `Code/Libraries/Source/WWVegas/WWMath/color.cpp`. That
grouping would leave a particle type in the shared color API. The
BFME2-Rebuild d4b755ce mapped sources and headers yielded no corresponding
definition. Zero Hour's `GeneralsMD/Code/GameEngine/Include/GameClient/ParticleSys.h`
groups the particle keyframe with its consumers. The BFME 1 field layout,
class identity and copy code are unchanged.
