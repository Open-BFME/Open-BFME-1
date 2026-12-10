// cl: /O2
// 0x007E93C0: FESL 'acct' request -- TXN from a global then name/password/
// email/DOB/country/parentalEmail/mail flags.

class Rva007E8810Message
{
public:
	void addString(const char *key, const char *value);
	void addInt(const char *key, int value);
	void addBool(const char *key, bool value);

	char m_head[0x1C];
	unsigned int m_category;
};

// retail 0x007E8AC0
class Rva007E8AC0 { public: void run(); };

// VA 0x0130A4F4 is the +4 (transaction-name) field of the 12-byte Rva007F01F0
// slot at 0x0130A4F0 ("AddAccount"): StaticRva007F01F0Initializers.cpp defines it
// once and its .CRT initializer 0x00C6C820 constructs it through 0x007F01F0.
class Rva007F01F0;
extern Rva007F01F0 bfmeRva0130A4F0Slot;

void __stdcall Rva007E93C0(Rva007E8810Message *msg, const char *name,
	const char *password, const char *email, int dobDay, int dobMonth,
	int dobYear, const char *countryCode, const char *parentalEmail,
	bool eaMailFlag, bool thirdPartyMailFlag)
{
	const char *txn = reinterpret_cast<const char *const *>(&bfmeRva0130A4F0Slot)[1];
	((Rva007E8AC0*)msg)->run();
	msg->m_category = 'acct';
	msg->addString("TXN", txn);
	msg->addString("name", name);
	msg->addString("password", password);
	msg->addString("email", email);
	msg->addInt("DOBDay", dobDay);
	msg->addInt("DOBMonth", dobMonth);
	msg->addInt("DOBYear", dobYear);
	msg->addString("countryCode", countryCode);
	if (parentalEmail && *parentalEmail)
		msg->addString("parentalEmail", parentalEmail);
	msg->addBool("eaMailFlag", eaMailFlag);
	msg->addBool("thirdPartyMailFlag", thirdPartyMailFlag);
}

// The four FESL message field accessors this unit calls are out-of-line members
// of Rva007E8810Message that no unit defines, while the ledger already rows a
// matched body at each of their pinned addresses. symbols.csv pins the call
// spellings here to those addresses, so each alias names the body retail runs:
//   addBool  0x007E8980  51 B  ?go@Rva007E8980@@QAEXHE@Z             (Common/Rva007E8980Guard.cpp)
//   addInt   0x007E88D0  44 B  ?bfmeGoCIB@BfmeThingCIB@@QAEXPAX0@Z   (Common/BfmeConv606.cpp)
//   addString 0x007E8A10 44 B  ?addString@BfmeC994@@QAEXPBD0@Z        (Common/BfmeConv607.cpp)
#pragma comment(linker, "/alternatename:?addBool@Rva007E8810Message@@QAEXPBD_N@Z=?go@Rva007E8980@@QAEXHE@Z")
#pragma comment(linker, "/alternatename:?addInt@Rva007E8810Message@@QAEXPBDH@Z=?bfmeGoCIB@BfmeThingCIB@@QAEXPAX0@Z")
#pragma comment(linker, "/alternatename:?addString@Rva007E8810Message@@QAEXPBD0@Z=?addString@BfmeC994@@QAEXPBD0@Z")
