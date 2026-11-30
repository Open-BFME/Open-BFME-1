// cl: /DNDEBUG /MD /GX
// retail 0x004CE820, 35 bytes: ?getName@LANGameInfo@@QAE?AVUnicodeString@@XZ
//
// Identity: retail's incrementally-linked thunk table names slot 0x00041FC9
// LANGameInfo::getName and that slot is `e9 67 a8 04 00` = `jmp 0x004CE820`
// (targets/game/reverse/symbols.csv), so this body is LANGameInfo's name
// getter, non-const, copy-constructing the wide string member at this+0x3a0.
// Corroborated by LANGameInfo's other out-of-line bodies in the same run
// (?getPlayerName@LANGameInfo@@QAE?AVUnicodeString@@H@Z at 0x004C8800).
//
// This file used to row the body under an address-derived name because it is
// byte-identical to the staging-room getter at 0x00385F20 apart from the member
// offset (0x3a0 vs 0x418).  The thunk table is what tells them apart:
// tools/ilt_oracle.py check CONTRADICTS ?getGameName@GameSpyStagingRoom@@QBE at
// this address (p_false 8.48e-04) and CONFIRMS it "exact" at 0x00385F20, so the
// Open-BFME5 getGameName claim here is retired and the address keeps the name
// its own thunk proves.
// Evidence: targets/game/reverse/identity_evidence/00385f20-getGameName.md

class UnicodeString;

template <class Character>
class StringBase
{
	friend class UnicodeString;

public:
	~StringBase();

private:
	StringBase( const StringBase &other );
};

// Retail's UnicodeString holds nothing of its own, so its copy constructor is
// the base forwarding one retail inlines: the body's only call is
// ??0?$StringBase@G@@AAE@ABV0@@Z at 0x00888400.
class UnicodeString : public StringBase<unsigned short>
{
public:
	UnicodeString( const UnicodeString &other ) : StringBase<unsigned short>( other ) {}
	~UnicodeString() {}
};

class LANGameInfo
{
public:
	UnicodeString getName( void );
};

// retail 0x004CE820, the wide name string at +0x3a0
UnicodeString LANGameInfo::getName( void )
{
	return *reinterpret_cast<const UnicodeString *>(
		reinterpret_cast<const char *>( this ) + 0x3a0 );
}
