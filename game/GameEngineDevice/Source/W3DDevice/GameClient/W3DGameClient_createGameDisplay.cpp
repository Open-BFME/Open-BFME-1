// cl: /DNDEBUG /MD /EHsc
// W3DGameClient::createGameDisplay at 0x006FB520, reached through ILT 0x0000B9D8.
// BFME's W3DDisplay is 0x2A8 bytes; the Zero Hour header inline allocates 0xD8.

class Display;

class W3DDisplay
{
public:
	W3DDisplay();

private:
	char m_storage[0x2a8];
};

class W3DGameClient
{
protected:
	virtual Display *createGameDisplay(void);
};

Display *W3DGameClient::createGameDisplay(void)
{
	return reinterpret_cast<Display *>(new W3DDisplay);
}
