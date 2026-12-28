// cl: /O2 /Ob0

struct CloudEffect
{
	CloudEffect &operator=(const CloudEffect &);
};

extern "C" CloudEffect __identifier("?TheCloudEffectSaved@@3UCloudEffect@@A");
#define g_rva0040b7d0_src __identifier("?TheCloudEffectSaved@@3UCloudEffect@@A")
extern "C" CloudEffect __identifier("?TheCloudEffectActive@@3UCloudEffect@@A");
#define g_rva0040b7d0_dst __identifier("?TheCloudEffectActive@@3UCloudEffect@@A")

void rva0040b7d0()
{
	g_rva0040b7d0_dst = g_rva0040b7d0_src;
}
