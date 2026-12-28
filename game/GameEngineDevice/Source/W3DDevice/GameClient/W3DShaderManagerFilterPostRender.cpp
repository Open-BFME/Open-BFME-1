// cl: /DNDEBUG /MD
// readable body of ?filterPostRender@W3DShaderManager@@SA_NW4FilterTypes@@W4FilterModes@@AAUCoord2D@@AA_N@Z: game/GameEngineDevice/Source/W3DDevice/GameClient/W3DShaderManager.cpp

struct Coord2D;

#include "../../../../GameEngine/Include/Common/Enums/FilterTypes.h"




#include "../../../../GameEngine/Include/Common/Enums/FilterModes.h"




// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DShaderManager.h
class W3DFilterInterface
{
public:
	virtual int init();
	virtual int shutdown();
	virtual bool preRender(bool &skipRender, int &scenePassMode);
	virtual bool postRender(FilterModes mode, Coord2D &scrollDelta, bool &doExtraRender, int callerStackWord);
};

// W3DShaderManager.cpp owns the table at 0x012F9CCC.
extern "C" W3DFilterInterface * __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")[10];
#define W3DFilters __identifier("?W3DFilterTable@@3PAPAVW3DFilterInterface@@A")

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/W3DDevice/GameClient/W3DShaderManager.h
class W3DShaderManager
{
public:
	static bool filterPostRender(FilterTypes filter, FilterModes mode, Coord2D &scrollDelta, bool &doExtraRender);
	static bool filterPostRenderRetail(FilterTypes filter, FilterModes mode, Coord2D &scrollDelta,
		bool &doExtraRender, int callerStackWord);

protected:
	static FilterTypes m_currentFilter;
};

// ?filterPostRender@W3DShaderManager@@SA_NW4FilterTypes@@W4FilterModes@@AAUCoord2D@@AA_N@Z
bool W3DShaderManager::filterPostRenderRetail(FilterTypes filter, FilterModes mode, Coord2D &scrollDelta,
	bool &doExtraRender, int callerStackWord)
{
	if (W3DFilters[filter])
		return W3DFilters[filter]->postRender(mode, scrollDelta, doExtraRender, callerStackWord);

	m_currentFilter = FT_NULL_FILTER;
	return false;
}
