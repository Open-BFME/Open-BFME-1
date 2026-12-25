#include "game_client_random_variable.h"

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in T1Base005FDE80Ctor.cpp.
inline __declspec(noinline) GameClientRandomVariable &GameClientRandomVariable::operator=(const GameClientRandomVariable &that)
{
    struct Raw {
        unsigned int distribution;
        float minimum;
        float maximum;
    };

    *(Raw *)this = *(const Raw *)&that;
    return *this;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in ParticleSys.cpp.
inline __declspec(noinline) GameClientRandomVariable::DistributionType GameClientRandomVariable::getDistributionType() const
{
    return distribution;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in ParticleSys.cpp.
inline __declspec(noinline) float GameClientRandomVariable::getMinimumValue() const
{
    return minimum;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in ParticleSys.cpp.
inline __declspec(noinline) float GameClientRandomVariable::getMaximumValue() const
{
    return maximum;
}

// getValue() and setRange() are defined once, in random_value.cpp (retail 0x00096F60 / 0x00096F40).

bool operator==(const GameClientRandomVariable &left, const GameClientRandomVariable &right)
{
    return left.distribution == right.distribution &&
        left.minimum == right.minimum &&
        left.maximum == right.maximum;
}

bool operator!=(const GameClientRandomVariable &left, const GameClientRandomVariable &right)
{
    return !(left == right);
}

// ?forceGameClientRandomVariableAssign@@YAPAXXZ absent-from-retail
void *forceGameClientRandomVariableAssign()
{
	GameClientRandomVariable & (GameClientRandomVariable::*function)(const GameClientRandomVariable &that) = &GameClientRandomVariable::operator=;
	return *(void **)&function;
}

// ?forceGameClientRandomVariableGetDistributionType@@YAPAXXZ absent-from-retail
void *forceGameClientRandomVariableGetDistributionType()
{
	GameClientRandomVariable::DistributionType (GameClientRandomVariable::*function)() const = &GameClientRandomVariable::getDistributionType;
	return *(void **)&function;
}

// ?forceGameClientRandomVariableGetMaximumValue@@YAPAXXZ absent-from-retail
void *forceGameClientRandomVariableGetMaximumValue()
{
	float (GameClientRandomVariable::*function)() const = &GameClientRandomVariable::getMaximumValue;
	return *(void **)&function;
}

// ?forceGameClientRandomVariableGetMinimumValue@@YAPAXXZ absent-from-retail
void *forceGameClientRandomVariableGetMinimumValue()
{
	float (GameClientRandomVariable::*function)() const = &GameClientRandomVariable::getMinimumValue;
	return *(void **)&function;
}
