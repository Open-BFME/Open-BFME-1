// cl: /O2 /DNDEBUG /MD
// The carved 5-byte ILT at 0x0002E802 routes to the matched
// QuickMatchPreferences constructor at 0x000AB6D0.

class QuickMatchPreferences
{
public:
	QuickMatchPreferences();
};

class Rva0002E802QuickMatchPreferences
{
public:
	void forward();
};

// ??0Rva0002E802QuickMatchPreferences@@QAE@XZ
void Rva0002E802QuickMatchPreferences::forward()
{
	((QuickMatchPreferences *)this)->QuickMatchPreferences::QuickMatchPreferences();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:?run@Rva000AB6D0QuickMatchCtor@@QAEXXZ=??0QuickMatchPreferences@@QAE@XZ")
