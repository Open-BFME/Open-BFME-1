// cl: /O2
class AssetManagerImpl {
public:
 const char *GetString(unsigned int key);
};
class AssetRegistry;
extern "C" AssetRegistry *__identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A");
#define g_theAssetRegistry __identifier("?g_q1Receiver0134FAAC@@3PAVQ1Receiver0134FAAC@@A")
const char *Rva009EC0D0AssetRegistryName(unsigned int key)
{
 if (!g_theAssetRegistry)
  return "<no asset manager>";
 return ((AssetManagerImpl *)g_theAssetRegistry)->GetString(key);
}
