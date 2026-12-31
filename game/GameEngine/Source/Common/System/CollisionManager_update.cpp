// The virtual update at 0x009A2560 forwards through the implementation
// pointer stored by CollisionManager::CollisionManager at +0x0C.
class CollisionManagerImpl
{
public:
	void Update();
};

class CollisionManager
{
public:
	virtual void update();

private:
	char m_beforeData[8];
	CollisionManagerImpl *m_data;
};

void CollisionManager::update()
{
	m_data->Update();
}
