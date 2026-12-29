extern "C" void __identifier("??0Rva006910F0Handle@@QAE@XZ")() throw(...);
// cl: /DNDEBUG /MD /EHsc

class BfmeBinkPlayerMember
{
public:
	__forceinline BfmeBinkPlayerMember() { union { void (*raw)(); void (BfmeBinkPlayerMember::*call)(); } u; u.raw = __identifier("??0Rva006910F0Handle@@QAE@XZ"); (this->*u.call)(); }
	~BfmeBinkPlayerMember();

private:
	unsigned int m_value;
};

class Rva00691200Holder
{
public:
	Rva00691200Holder() : m_surface(0) { }
	~Rva00691200Holder();

private:
	void *m_surface;
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngineDevice/Include/VideoDevice/Bink/BinkVideoPlayer.h
class BinkVideoPlayer
{
public:
	BinkVideoPlayer();

private:
	void *m_player;
	Rva00691200Holder m_ownedPointers;
	unsigned int m_state;
	BfmeBinkPlayerMember m_member;
	bool m_flag10;
	bool m_flag11;
	bool m_flag12;
	bool m_flag13;
	bool m_flag14;
};

// ??0BinkVideoPlayer@@QAE@XZ
BinkVideoPlayer::BinkVideoPlayer() :
	m_player(0),
	m_ownedPointers(),
	m_state(1),
	m_member(),
	m_flag10(false),
	m_flag11(false),
	m_flag12(false),
	m_flag13(false),
	m_flag14(false)
{
}
