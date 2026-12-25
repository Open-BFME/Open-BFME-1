// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc /Iinputs/reference/shims/zhcanonascii /Iinputs/reference/shims/sweep /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Include /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/Compression /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/debug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWLib /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WW3D2 /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWMath /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWDebug /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Libraries/Source/WWVegas/WWSaveLoad /Iinputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/Main
// Retail GameClient layout proof: the vptr occupies +0x00, the inherited
// AsciiString occupies +0x04..+0x0B, and the client frame is at +0x0C.
// Keep this claim isolated from the still-vendored full GameClient class.
// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/GameClient.h
class GameClient
{
public:
	virtual void setFrame( unsigned int frame );
	virtual unsigned int getFrame( void );

private:
	char m_inheritedLayout[ 8 ];
	unsigned int m_frame;
};

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in GameClient.cpp,
// W3DGameClient.cpp.
inline __declspec(noinline) void GameClient::setFrame( unsigned int frame )
{
	m_frame = frame;
}

// Select-any COMDAT: a strong definition would collide in the link with the
// inline copies in GameClient.cpp,
// W3DGameClient.cpp.
inline __declspec(noinline) unsigned int GameClient::getFrame( void )
{
	return m_frame;
}

// ?forceGameClientGetFrame@@YAXPAVGameClient@@@Z absent-from-retail
void forceGameClientGetFrame(GameClient *object)
{
	object->GameClient::getFrame();
}

// ?forceGameClientSetFrame@@YAXPAVGameClient@@I@Z absent-from-retail
void forceGameClientSetFrame(GameClient *object, unsigned int frame)
{
	object->GameClient::setFrame(frame);
}
