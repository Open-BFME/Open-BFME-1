// cl: /DNDEBUG /DWIN32 /MD
// Open-BFME: the OnlineQuickMatch APT vtable update slot at 0x0055B9A0.

class BfmeAptScreenOnlineQuickMatch
{
public:
	void update();
	bool rva005588E0Ready();
	bool rva00558A30Ready();
	bool rva00559E60Ready();
	// Nothing defines this name; its pin is the five-byte ILT ?j_0004a9d0@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?rva00559E60Ready@BfmeAptScreenOnlineQuickMatch@@QAE_NXZ=?j_0004a9d0@@YAXXZ")
	void _bfme_sendStartQuickMatchRequest();
	// Nothing defines this name; its pin is the five-byte ILT ?j_00006d8e@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?_bfme_sendStartQuickMatchRequest@BfmeAptScreenOnlineQuickMatch@@QAEXXZ=?j_00006d8e@@YAXXZ")


private:
	unsigned char m_unmodelled_000[ 0x54 ];
	bool m_ready;
	bool m_startRequested;
};

void BfmeAptScreenOnlineQuickMatch::update()
{
	if ( !m_ready && rva005588E0Ready() && rva00558A30Ready()
		&& rva00559E60Ready() )
	{
		m_ready = true;
	}

	if ( m_startRequested )
	{
		_bfme_sendStartQuickMatchRequest();
		m_startRequested = false;
	}
}
