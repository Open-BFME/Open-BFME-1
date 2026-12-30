// cl: /DNDEBUG /MD /EHsc
// W3DGameLogic::createGhostObjectManager, retail 0x006BADB0, 86 bytes: slot +0x28 of
// W3DGameLogic's table, between createTerrainLogic and createBuffLogic. It allocates
// the 0x14 bytes of W3DGhostObjectManager and runs its constructor 0x006BC8C0. See
// targets/game/reverse/identity_evidence/file-library-filesystem.md.
class GhostObjectManager;

class W3DGhostObjectManager
{
public:
	W3DGhostObjectManager();
	char m_storage[0x14];
};

class W3DGameLogic
{
protected:
	virtual GhostObjectManager *createGhostObjectManager();
};

GhostObjectManager *W3DGameLogic::createGhostObjectManager()
{
	return reinterpret_cast<GhostObjectManager *>( new W3DGhostObjectManager );
}
