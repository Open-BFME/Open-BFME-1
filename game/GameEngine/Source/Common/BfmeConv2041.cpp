extern const float g_rva01075350;
extern volatile float g_rva001B59ScaleConstant;
extern const float g_bfmeFallbackET = 99999.0f;

class BfmeCfgET
{
public:
	unsigned char m_bfmeHeadET[0x1d4];
	float m_bfmeKET;
};

class BfmeThingET
{
public:
	unsigned char m_bfmeHeadET[0x204];
	BfmeCfgET *m_bfmeCfgET;
};

// The override walk is Overridable::getFinalOverride (row 0x00087A80) and the
// turn-rate receiver is Locomotor::getMaxTurnRate (row 0x001B5860); the ledger
// owns both bodies under those names, so the calls are respelled to them.
class Object;

class Overridable
{
public:
	const Overridable *getFinalOverride() const;
};

class Locomotor
{
public:
	float getMaxTurnRate(Object *object) const;
};

class BfmeTmplET
{
public:
	void *m_bfmeVfET;
	BfmeTmplET *m_bfmeOverET;
	unsigned char m_bfmeHeadET[0x1c];
	float m_bfmeFactorET;
};

class BfmeHostET
{
public:
	float bfmeComputeET(BfmeThingET *t, float *out);

	void *m_bfmeVfET;
	BfmeTmplET *m_bfmeTmplET;
};

float BfmeHostET::bfmeComputeET(BfmeThingET *t, float *out)
{
	float k = t->m_bfmeCfgET->m_bfmeKET;
	BfmeTmplET *o = m_bfmeTmplET;
	const BfmeTmplET *r;

	if (o != 0 && o->m_bfmeOverET != 0)
		r = (const BfmeTmplET *)((const Overridable *)o->m_bfmeOverET)->getFinalOverride();
	else
		r = o;

	k = g_rva001B59ScaleConstant * r->m_bfmeFactorET * k;

	float v = ((const Locomotor *)this)->getMaxTurnRate((Object *)t);
	float x;

	if (v > g_rva01075350)
		x = k / v;
	else
		x = g_bfmeFallbackET;

	if (out != 0)
	{
		*out = k > g_rva01075350 ? x / k : g_rva01075350;
	}

	return x;
}
