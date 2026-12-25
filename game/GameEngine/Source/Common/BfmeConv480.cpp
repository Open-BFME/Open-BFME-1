void __stdcall bfmeOneBKE(void *what);
void bfmeTwoBKE(void *what);

void __stdcall bfmeGoBKE(void *what)
{
	bfmeOneBKE(what);
	bfmeTwoBKE(what);
}

// Link-Census: the callees below have a byte-matched retail body under another name.
#pragma comment(linker, "/alternatename:?bfmeTwoBKE@@YAXPAX@Z=?setTerrainTextureFilters@@YAXI@Z")
#pragma comment(linker, "/alternatename:?bfmeOneBKE@@YGXPAX@Z=?invoke@Rva0090C610@@QAEXI@Z")
