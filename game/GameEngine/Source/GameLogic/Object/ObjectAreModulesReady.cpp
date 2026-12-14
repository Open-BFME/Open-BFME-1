// cl: /DNDEBUG /MD /EHsc
// Retail 0x002ED260, 7 bytes: Object::areModulesReady reads the flag at +0x295.
// Homed here (it was a COMDAT emitted from Player.cpp's non-retail
// becomingTeamMember copy, which duplicated PlayerBattlePlanBonuses.cpp's
// retail-proven body).

typedef bool Bool;

class Object
{
public:
	/**
	 * @ai-generated
	 */
	Bool areModulesReady() const;

private:
	unsigned char m_unmodelled000[0x295];
	Bool m_modulesReady;
};

Bool Object::areModulesReady() const
{
	return m_modulesReady;
}
