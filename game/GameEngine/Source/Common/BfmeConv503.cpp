class Rva0040C660BfmeSinkBOE
{
public:
	void bfmeDoBOE(void *one, void *two);
};

class CreditsManager;
extern CreditsManager *TheCredits;

void __stdcall bfmeGoBOE(void *one, void *two, void *three, void *four)
{
	Rva0040C660BfmeSinkBOE *sink = reinterpret_cast<Rva0040C660BfmeSinkBOE *>(TheCredits);
	if (sink != 0)
		sink->bfmeDoBOE(one, two);
}
