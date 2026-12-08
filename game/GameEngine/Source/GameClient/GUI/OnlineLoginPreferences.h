#pragma once

// The OnlineLogin constructor at 0x005538A0 constructs this member at +0x3C.
// The next control starts at +0x74. Both lifetime functions are provided by
// the matched GameSpyLoginPreferences units.
class GameSpyLoginPreferences
{
public:
	GameSpyLoginPreferences();
	virtual ~GameSpyLoginPreferences();

private:
	unsigned char m_unmodelled[0x38 - sizeof(void *)];
};
