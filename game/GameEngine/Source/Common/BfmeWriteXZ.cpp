class StreamWriter
{
public:
	void separate(int value);
	// Nothing defines this name; its pin is the five-byte ILT ?j_0002408c@@YAXXZ, a matched
	// gen-thunk that pin_consistency routes to the body the call was byte-matched
	// against, so bind it there.
	#pragma comment(linker, "/alternatename:?separate@StreamWriter@@QAEXH@Z=?j_0002408c@@YAXXZ")
};

struct BfmeVecXZ
{
	char m_pad00[4];
	float m_at04;
	float m_at08;
};

StreamWriter *formatReal(StreamWriter *stream, double value);

StreamWriter *bfmeWriteXZ(StreamWriter *stream, BfmeVecXZ *value)
{
	float second = value->m_at08;
	float first = value->m_at04;
	StreamWriter *result = formatReal(stream, first);
	result->separate(0x20);
	formatReal(result, second);
	return stream;
}
