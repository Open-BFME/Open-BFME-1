// cl: /O1 /Oi /MD
// The effect expression virtual machine, fxlvm.obj of the Summer 2003 D3DX.
// Every name and signature is the archive's own symbol. An expression operates
// on vectors of doubles; each operation takes the component count, the operand
// pointers and the destination.
//
// FXLLog and FXLACos test or read ppArgs[i] where their siblings index
// ppArgs[0]. That is what the shipped code does, so it is kept.
//
// Matched: every function except FXLLog, FXLDot, FXLDotSwiz, FXLGetArguments
// and FXLExecutePreSort. Those five stay on d3dx9.lib. The archive member's
// @comp.id is 13.00.9178; 13.10.3077 calls __ftol2 for __ftol and orders the
// x87 operand loads of fyl2x and fmulp differently. They are written out here
// because the register conventions of the static helpers depend on their
// callers being in the same unit.

typedef long HRESULT;

extern "C"
{
	double __cdecl acos(double x);
	double __cdecl asin(double x);
	double __cdecl atan(double x);
	double __cdecl atan2(double y, double x);
	double __cdecl cos(double x);
	double __cdecl fabs(double x);
	double __cdecl floor(double x);
	double __cdecl log(double x);
	double __cdecl pow(double x, double y);
	double __cdecl sin(double x);
	double __cdecl sqrt(double x);
	void *__cdecl memcpy(void *dest, const void *source, unsigned int size);
	void *__cdecl memset(void *dest, int value, unsigned int size);

	HRESULT __stdcall D3DXFindShaderComment(const unsigned long *pFunction,
		unsigned long fourCC, const void **ppData, unsigned int *pSizeInBytes);
}

struct D3DXVECTOR3
{
	D3DXVECTOR3() {}

	float x;
	float y;
	float z;
};

float __stdcall D3DXPerlinNoise(const D3DXVECTOR3 *pPosition);

namespace D3DXShader
{

static void __stdcall FXLMov(unsigned long count, double **ppArgs, double *pResult)
{
	memcpy(pResult, ppArgs[0], count * sizeof(double));
}

static void __stdcall FXLNeg(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = -ppArgs[0][i];
}

static void __stdcall FXLRcp(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = 1.0 / ppArgs[0][i];
}

static void __stdcall FXLFrc(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] - floor(ppArgs[0][i]);
}

static void __stdcall FXLExp(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = pow(2.0, ppArgs[0][i]);
}

static void __stdcall FXLLog(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		if (ppArgs[i][0] >= 0.0)
			pResult[i] = log(ppArgs[0][i]) * 1.4426950408889634;
		else
			pResult[i] = 0.0;
}

static void __stdcall FXLSqrt(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = sqrt(fabs(ppArgs[0][i]));
}

static void __stdcall FXLSin(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = sin(ppArgs[0][i]);
}

static void __stdcall FXLCos(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = cos(ppArgs[0][i]);
}

static void __stdcall FXLASin(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = asin(ppArgs[0][i]);
}

static void __stdcall FXLACos(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = acos(ppArgs[i][0]);
}

static void __stdcall FXLATan(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = atan(ppArgs[0][i]);
}

static void __stdcall FXLMin(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] < ppArgs[1][i] ? ppArgs[0][i] : ppArgs[1][i];
}

static void __stdcall FXLMax(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] > ppArgs[1][i] ? ppArgs[0][i] : ppArgs[1][i];
}

static void __stdcall FXLLt(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] < ppArgs[1][i] ? 1.0 : 0.0;
}

static void __stdcall FXLGe(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] >= ppArgs[1][i] ? 1.0 : 0.0;
}

static void __stdcall FXLAdd(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] + ppArgs[1][i];
}

static void __stdcall FXLMul(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = ppArgs[0][i] * ppArgs[1][i];
}

static void __stdcall FXLATan2(unsigned long count, double **ppArgs, double *pResult)
{
	for (unsigned long i = 0; i < count; i++)
		pResult[i] = atan2(ppArgs[0][i], ppArgs[1][i]);
}

static void __stdcall FXLDot(unsigned long count, double **ppArgs, double *pResult)
{
	*pResult = 0.0;
	for (unsigned long i = 0; i < count; i++)
		*pResult += ppArgs[0][i] * ppArgs[1][i];
}

// Operands arrive one pointer per component, the second vector after the first.
static void __stdcall FXLDotSwiz(unsigned long count, double **ppArgs, double *pResult)
{
	count /= 4;
	*pResult = 0.0;
	for (unsigned long i = 0; i < count; i++)
		*pResult += *ppArgs[i] * *ppArgs[i + count];
}

enum FXL_REGISTER
{
	FXLR_LITERAL = 1,
	FXLR_INPUT = 2,
	FXLR_CONSTANT = 3,
	FXLR_OUTPUT = 4,
	FXLR_TEMP = 5,
	FXLR_OBJECT = 7
};

// Each operand is a list of relative indices followed by the register itself.
// The masks wrap an index to the size of its register file.
HRESULT __stdcall FXLGetArguments(unsigned long argCount, unsigned long count,
	double *pLiterals, double *pInputs, void **ppObjects, double *pConstants,
	double *pOutputs, double *pTemps, unsigned long *&pToken, double **ppArgs,
	unsigned long constantMask, unsigned long inputMask, unsigned long objectMask,
	unsigned long outputMask, unsigned long literalCount, unsigned long tempMask,
	int isDestination)
{
	for (unsigned long i = 0; i < argCount; i++)
	{
		unsigned long relativeCount = *pToken++;
		unsigned long index = 0;
		unsigned long type;

		for (unsigned long j = 0; j < relativeCount; j++)
		{
			type = *pToken++;
			index = *pToken++ + index * 4;

			if (type == FXLR_TEMP)
				index = (unsigned long)pTemps[index & tempMask];
			if (type == FXLR_LITERAL)
				index = (unsigned long)pLiterals[index % literalCount];
			else if (type == FXLR_INPUT)
				index = (unsigned long)pInputs[index & inputMask];
			else if (type == FXLR_CONSTANT)
				index = (unsigned long)pConstants[index & constantMask];
			else if (type == FXLR_OUTPUT)
				index = (unsigned long)pOutputs[index & outputMask];
		}

		type = *pToken++;
		index = *pToken++ + index * 4;

		if (type == FXLR_TEMP)
			ppArgs[i] = &pTemps[index & tempMask];
		else if (type == FXLR_INPUT)
			ppArgs[i] = &pInputs[index & inputMask];
		else if (type == FXLR_CONSTANT)
			ppArgs[i] = &pConstants[index & constantMask];
		else if (type == FXLR_OUTPUT)
			ppArgs[i] = &pOutputs[index & outputMask];
		else if (type == FXLR_OBJECT)
			ppArgs[i] = (double *)&ppObjects[index & objectMask];
		else if (type == FXLR_LITERAL && !isDestination)
			ppArgs[i] = &pLiterals[index % literalCount];
	}
	return 0;
}

// Finds the literal ('CLIT') and code ('FXLC') comments of a compiled program.
HRESULT __stdcall FXLPreSort(void *pFunction, unsigned long **ppCode,
	unsigned long **ppLiterals)
{
	const unsigned long *pVersion = (const unsigned long *)pFunction;
	HRESULT hr;

	if (*pVersion != 0x46580200 && *pVersion != 0x54580100)
		return 0x80004005;

	hr = D3DXFindShaderComment(pVersion, 0x434C5846, (const void **)ppCode, 0);
	if (hr < 0 || hr == 1)
		return hr;

	hr = D3DXFindShaderComment(pVersion, 0x54494C43, (const void **)ppLiterals, 0);
	if (hr < 0 || hr == 1)
		return hr;

	if (!*ppCode || !*ppLiterals)
		return 0x80004005;
	return 0;
}

static void __stdcall FXLNoise(unsigned long count, double **ppArgs, double *pResult)
{
	D3DXVECTOR3 position;
	unsigned long i;

	for (i = 0; i < count && i < 3; i++)
		((float *)&position)[i] = (float)ppArgs[0][i];
	for (; i < 3; i++)
		((float *)&position)[i] = 0.0f;
	*pResult = D3DXPerlinNoise(&position);
}

HRESULT __stdcall FXLExecutePreSort(unsigned long *pCode, unsigned long *pLiteralData,
	double *pConstants, double *pInputs, void **ppObjects, double *pOutputs,
	unsigned long constantMask, unsigned long inputMask, unsigned long objectMask,
	unsigned long outputMask)
{
	double temps[256];
	double *args[256];
	double *pResult;
	unsigned long literalCount = *pLiteralData++;
	double *pLiterals = (double *)pLiteralData;
	unsigned long instructionCount = *pCode++;

	for (unsigned long i = 0; i < instructionCount; i++)
	{
		unsigned long token = *pCode++;
		unsigned long argCount = *pCode++;
		unsigned long count = token & 0x000FFFFF;

		FXLGetArguments(argCount, count, pLiterals, pInputs, ppObjects, pConstants,
			pOutputs, temps, pCode, args, constantMask, inputMask, objectMask,
			outputMask, literalCount, 0xFF, 0);
		FXLGetArguments(1, count, pLiterals, pInputs, ppObjects, pConstants,
			pOutputs, temps, pCode, &pResult, constantMask, inputMask, objectMask,
			outputMask, literalCount, 0xFF, 1);

		switch (token & 0xFFF00000)
		{
		case 0x10000000: FXLMov(count, args, pResult); break;
		case 0x10100000: FXLNeg(count, args, pResult); break;
		case 0x10300000: FXLRcp(count, args, pResult); break;
		case 0x10400000: FXLFrc(count, args, pResult); break;
		case 0x10500000: FXLExp(count, args, pResult); break;
		case 0x10600000: FXLLog(count, args, pResult); break;
		case 0x10700000: FXLSqrt(count, args, pResult); break;
		case 0x10800000: FXLSin(count, args, pResult); break;
		case 0x10900000: FXLCos(count, args, pResult); break;
		case 0x10A00000: FXLASin(count, args, pResult); break;
		case 0x10B00000: FXLACos(count, args, pResult); break;
		case 0x10C00000: FXLATan(count, args, pResult); break;
		case 0x20000000: FXLMin(count, args, pResult); break;
		case 0x20100000: FXLMax(count, args, pResult); break;
		case 0x20200000: FXLLt(count, args, pResult); break;
		case 0x20300000: FXLGe(count, args, pResult); break;
		case 0x20400000: FXLAdd(count, args, pResult); break;
		case 0x20500000: FXLMul(count, args, pResult); break;
		case 0x20600000: FXLATan2(count, args, pResult); break;
		case 0x50000000: FXLDot(count, args, pResult); break;
		case 0x50200000: FXLNoise(count, args, pResult); break;
		case 0xF1000000: FXLDotSwiz(argCount, args, pResult); break;
		default: memset(pResult, 0, sizeof(double)); break;
		}
	}
	return 0;
}

HRESULT __stdcall FXLExecute(void *pFunction, double *pConstants, double *pInputs,
	void **ppObjects, double *pOutputs, unsigned long constantMask,
	unsigned long inputMask, unsigned long objectMask, unsigned long outputMask)
{
	unsigned long *pCode;
	unsigned long *pLiterals;
	HRESULT hr;

	hr = FXLPreSort(pFunction, &pCode, &pLiterals);
	if (hr < 0)
		return hr;
	return FXLExecutePreSort(pCode, pLiterals, pConstants, pInputs, ppObjects,
		pOutputs, constantMask, inputMask, objectMask, outputMask);
}

}
