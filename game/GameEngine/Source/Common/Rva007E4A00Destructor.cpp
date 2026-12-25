// ??1Rva007E4A00@@QAE@XZ present-unmatched
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

extern "C" void *bfmeVft1050F[];

class Gen009A4D60_0081C330
{
public:
	void gen009A4D60( void );
	void gen0081C330( void );
};

// upstream layout: inputs/reference/CnC_Generals_Zero_Hour/GeneralsMD/Code/GameEngine/Include/GameClient/VideoPlayer.h
class VideoPlayer
{
public:
	virtual ~VideoPlayer( void );
};

class Rva007E4A00 : public VideoPlayer
{
public:
	virtual ~Rva007E4A00( void );
};

Rva007E4A00::~Rva007E4A00( void )
{
	((Gen009A4D60_0081C330 *)this)->gen009A4D60();
	((Gen009A4D60_0081C330 *)this)->gen0081C330();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?gen0081C330@Gen009A4D60_0081C330@@QAEXXZ=?m@Gen_0081c330@@QAEXXZ")
#pragma comment(linker, "/alternatename:?gen009A4D60@Gen009A4D60_0081C330@@QAEXXZ=?m@Gen_009a4d60@@QAEXXZ")
