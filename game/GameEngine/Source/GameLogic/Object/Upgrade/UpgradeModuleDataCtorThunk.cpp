// cl: /DNDEBUG /MD /EHs-c-

extern "C" void UpgradeModuleModuleDataCtor();

extern "C" void UpgradeModuleDataCtorThunk()
{
	UpgradeModuleModuleDataCtor();
}

// The callees below have a byte-matched retail body under another name;
// each alias lands on the address the pin or row already records.
#pragma comment(linker, "/alternatename:_UpgradeModuleModuleDataCtor=??0SymbioticStructuresBodyModuleData@@QAE@XZ")
