// ?getFileLengthMS@MilesAudioManager@@UBEMVAsciiString@@@Z
// Started from targets/game/reverse/attempts/0x0069f8f0.cpp (score 0.995).
// cl: /DNDEBUG /DWIN32 /MD /EHsc

#include "mss.h"

typedef void *HSTREAM;
extern "C" __declspec(dllimport) HSTREAM __stdcall AIL_open_stream(
	HDIGDRIVER driver, const char *filename, int stream_mem);
extern "C" __declspec(dllimport) void __stdcall AIL_stream_ms_position(
	HSTREAM stream, long *total_milliseconds, long *current_milliseconds);
extern "C" __declspec(dllimport) void __stdcall AIL_close_stream(HSTREAM stream);

#include "../../../GameEngine/Include/Common/ScalarTypes.h"


#define INT_TO_REAL(x) ((Real) (x))

// StringBase<char>::releaseBuffer (0x00887940): retail inlines ~AsciiString
// at every scope exit and calls it directly, never the 0x0005EE90 stub.
template <class T> class StringBase
{
	void releaseBuffer(void);
	friend class AsciiString;
};

class AsciiString
{
private:
	struct Data
	{
		int refCount;
		unsigned short length;
		unsigned short capacity;
	};

	Data *m_data;

public:
	~AsciiString() { ((StringBase<char> *)this)->releaseBuffer(); }

	Bool isEmpty() const
	{
		return m_data == 0 || m_data->length == 0;
	}

	// Retail 0x0005F270: mov eax,[ecx]; test; je; add eax,8; ret, and the null
	// branch returns the empty string. Without the test our emitted copy is a
	// shorter body that loses to the kept one.
	const char *str() const
	{
		return m_data ? reinterpret_cast<const char *>(m_data + 1) : "";
	}
};

// Only the digital-driver offset is observed by this body. The prefix includes
// the vptr already present in the retail MilesAudioManager object.
class MilesAudioManager
{
private:
	// The compiler supplies the four-byte vptr before this explicit prefix.
	unsigned char m_retailPrefix[0x95c];
	HDIGDRIVER m_digitalHandle;

public:
	virtual Real getFileLengthMS(AsciiString strToLoad) const;
};

Real MilesAudioManager::getFileLengthMS(AsciiString strToLoad) const
{
	if (strToLoad.isEmpty()) {
		return 0.0f;
	}

	const char *filename = strToLoad.str();
	HSTREAM stream = AIL_open_stream(m_digitalHandle, filename, 0);
	if (stream == 0) {
		return 0.0f;
	}

	long result;
	AIL_stream_ms_position(stream, &result, 0);
	AIL_close_stream(stream);

	return INT_TO_REAL(result);
}
