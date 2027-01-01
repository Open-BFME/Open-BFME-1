// cl: /Igame/GameEngine/Source/Common
// Retail exports Coord3D and Coord3DBase. Exporting a class makes the compiler emit its inline
// members and the assignments it generates itself. The file name is not EA's: WorldBuilder also
// builds MathCoord3D.cpp, and its verifier cannot place generated bodies.
#define MATH_COORD3D_EXPORT __declspec(dllexport)
#include "MathCoord3D.h"
