// cl: /DNDEBUG /MD /EHsc
// Open-BFME5: lift parseWeaponBoneName to clean C++.

#include "../../../Libraries/Source/WWVegas/WWLib/ascii_string.h"

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/Common/INI.h
class INI
{
public:
	const char *getNextToken(const char *separators = 0);
	AsciiString getNextAsciiString();
	static int scanIndexList(const char *token, const char *const *names);
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/Module/W3DModelDraw.h
class ModelConditionInfo
{
public:
	void addPublicBone(const AsciiString &boneName) const;
};

extern const char *const TheWeaponSlotTypeNames[];

// ?parseWeaponBoneName@@YAXPAVINI@@PAX1PBX@Z
void parseWeaponBoneName(INI *ini, void *instance, void *store, const void *)
{
	ModelConditionInfo *self = (ModelConditionInfo *)instance;
	AsciiString *bones = (AsciiString *)store;
	int slot = INI::scanIndexList(ini->getNextToken(), TheWeaponSlotTypeNames);
	bones[slot] = ini->getNextAsciiString();
	bones[slot].StringBase<char>::toLower();
	if (bones[slot].StringBase<char>::isNone())
		bones[slot].clear();

	if (self)
		self->addPublicBone(bones[slot]);
}
