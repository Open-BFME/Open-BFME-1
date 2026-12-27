// cl: /DNDEBUG /MD /EHsc
//
// Implicit destructors of two module data classes. Their friend_newModuleData
// constructors (0x00125AF0, 0x00125B10) install tables 0x0108E788 and
// 0x0108E7E0, whose slot 0 reaches these bodies. Neither resets its own table
// first, as MSVC leaves that out of an implicit destructor; the one store is
// Snapshot's, recorded under the name used below.
// Evidence: targets/game/reverse/identity_evidence/0008a430-subsystems-not-module-data.md

class Inner01073744
{
public:
	virtual ~Inner01073744() {}
};

template <typename T> class StringBase
{
	friend class ModuleDataString;

private:
	void releaseBuffer();
};

class ModuleDataString
{
public:
	__forceinline ~ModuleDataString() { reinterpret_cast<StringBase<char> *>(this)->releaseBuffer(); }

private:
	void *m_data;
};

// 0x00126CF0
class SpawnPointProductionExitUpdateModuleData : public Inner01073744
{
private:
	int m_tag;
	ModuleDataString m_spawnPointBoneNameData;
};

// 0x00126DD0
class HijackerUpdateModuleData : public Inner01073744
{
private:
	int m_tag;
	ModuleDataString m_attachToBone;
	ModuleDataString m_parachuteName;
};

void forceModuleDataStringDestructors(const SpawnPointProductionExitUpdateModuleData &spawn,
	const HijackerUpdateModuleData &hijacker)
{
	SpawnPointProductionExitUpdateModuleData spawnCopy(spawn);
	HijackerUpdateModuleData hijackerCopy(hijacker);
}
