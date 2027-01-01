// ?g_Va012D5A68@@3PAP6AXPAVRva008CCED0BytecodeRunner@@PAURva008CCED0BytecodeRunnerExecContext@@@ZA
// cl: /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc
// Apt bytecode opcode dispatch table (retail .data 0x012D5A68).

class BfmeA1213;
class BfmeA1214;
class BfmeA1215;
class BfmeA1216;
class BfmeA1217;
class BfmeA1218;
class BfmeA1219;
class BfmeA1231;
class BfmeA1239;
class BfmeA1240;
class BfmeB1231;
struct BfmeCallback8C5700;
struct BfmeCursor8CAE00;
struct BfmeCursor8CB180;
struct BfmeCursor8CB2A0;
struct BfmePrototypeCall8CDE30;
struct BfmeReadCursor8C5A20;
struct BfmeReadPair8C5A20;
class BfmeStack7490;
struct BfmeStack8C8120;
struct BfmeStack8C9DE0;
struct BfmeStack8CAFF0;
struct BfmeStack8CB020;
struct BfmeStack8CB2A0;
class BfmeStackB4;
struct BfmeState8CB180;
class Rva008AE770Stack;
struct Rva008C6DC0Holder;
struct Rva008C7C80State;
class Rva008CAE40Array;
class Rva008CAEA0Array;
class Rva008CAF00Array;
struct Rva008CB1C0Reader;
struct Rva008CB1C0Target;
struct Rva008CB260Reader;
struct Rva008CB260Target;
struct Rva008CB2F0Stack;
struct Rva008CD210Context;
struct Rva008CD210State;
struct Rva008CD740Context;
struct Rva008CD8E0Context;
struct Rva008CDAD0Context;
struct Rva008CDAD0State;
struct Rva008CE1E0Context;
struct Rva008CE1E0State;
struct Rva008CE430Context;
struct Rva008CE910Context;
struct Rva008CEDA0Context;
struct Rva008CEDA0State;
struct Rva008CEE40Context;
class Rva008CF3C0State;
struct Rva008D1540Context;
struct Rva008D16A0Context;
struct Rva008D19C0Stack;
class Rva8C77F0State;
class Rva8CCD60State;
struct Rva8CD130Context;
class Rva8CD130State;
struct Rva8CD2F0Context;
class Rva8CD2F0State;
struct Rva8CD3F0Context;
class Rva8CD3F0State;
struct Rva8CD490Context;
class Rva8CD490State;
struct Rva8CD520Context;
class Rva8CD520State;
struct Rva8CDA60Context;
class Rva8CDA60State;
struct Rva8CE530Context;
class Rva8CE530State;
struct Rva8CE5C0Cursor;
class Rva8CE5C0State;
struct Rva8CE890Context;
struct Rva8CEE00Cursor;
class Rva8CEE00State;
struct Rva8CF1B0Cursor;
class Rva8CF1B0State;
struct Rva8D0B00Context;
class Rva8D0B00State;
struct Rva8D0D80Context;
class Rva8D0D80State;
struct Stack008C7950;
struct Stack008C8240;
struct Stack008C8500;
struct Stack008C8840;
struct Stack008C9B70;
struct Stack008CA6A0;
struct TraceStateRva008C7D30;
class Rva008CCED0BytecodeRunner;
struct Rva008CCED0BytecodeRunnerExecContext;

class AptActionInterpreter
{
public:
	struct LocalContextT;
	static void _FunctionAptActionEnd(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionCallMethod(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionCallFunction(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionInitObject(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionInitArray(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionTry(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionNewMethod(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionNewObject(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionWith(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionSetTarget(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionSetTarget2(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionStopDragMovie(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionStartDragMovie(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionToggleQuality(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionGotoLabel(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionStopSounds(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C6E20(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C6EE0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C6FA0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C7060(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionEquals(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionLessThan(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C72D0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C73B0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C7500(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C7BF0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008CB3C0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionRandom(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionImplementsOp(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008C8160(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void rva008C8350StackBuiltin(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008CDC00(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionSwap(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionToNumber(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionEquals2(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionBitAnd(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionBitOr(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionBitXor(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionBitLShift(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionBitRShift(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008CA3A0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionGotoFrame(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionStoreRegister(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionWaitForFrame(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionAptActionPush(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008CAAE0(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
	static void _FunctionRva008CAC20(AptActionInterpreter *, AptActionInterpreter::LocalContextT *);
};

void bfmeAdvanceCounter8C5700(void *, BfmeCallback8C5700 *);
void bfmeRetreatCounter8C5730(void *, BfmeCallback8C5700 *);
void aptMarkOwner(void *, Rva008C6DC0Holder *);
void aptClearOwnerFlag_008C6DF0(void *, Rva008C6DC0Holder *);
void bfmeSwapTop(BfmeStack7490 *);
void rva8C77F0PushStringLength(Rva8C77F0State *);
void stackSubstring008C7950(Stack008C7950 *);
void bfmeGo1217(BfmeA1217 *, const unsigned char **);
void Rva008CD050(Rva8CD130State *, Rva8CD130Context *);
void rva8CD130NamedDispatch(Rva8CD130State *, Rva8CD130Context *);
void Rva008C7C80(Rva008C7C80State *);
void rva8CD2F0GetProperty(Rva8CD2F0State *, Rva8CD2F0Context *);
void rva8CD3F0RouteDispatch(Rva8CD3F0State *, Rva8CD3F0Context *);
void bfmeGo1231(BfmeA1231 *, BfmeB1231 *);
void rva8CD490ResolveTop(Rva8CD490State *, Rva8CD490Context *);
void TraceRva008C7D30(TraceStateRva008C7D30 *);
void Rva008C57C0(void);
void bfmePopKeep(BfmeStackB4 *);
void Rva008C57D0(void);
void Rva008C57E0(void);
void IntegerString008C7F70(Stack008C7950 *);
void bfmePushInteger8C8120(BfmeStack8C8120 *);
void Rva008C57F0(void);
void Rva008C5800(void);
void Rva008C5810(void);
void clearObjectName008CD740(Rva008CF3C0State *, Rva008CD740Context *);
void clearNamedValue008CD8E0(Rva008CF3C0State *, Rva008CD8E0Context *);
void rva8CDA60StackDispatch(Rva8CDA60State *, Rva8CDA60Context *);
void Rva008C5820(void *, unsigned char *);
void ensureName008CDAD0(Rva008CDAD0State *, Rva008CDAD0Context *);
void bfmeExpandPrototype8CDE30(Rva8CCD60State *, const BfmePrototypeCall8CDE30 *);
void AddValues008C8500(Stack008C8500 *);
void LessThan008C8840(Stack008C8840 *);
void stackString008C9B70(Stack008C9B70 *);
void bfmeDuplicateStackTop8C9DE0(BfmeStack8C9DE0 *);
void rva8CDE50Continue(Rva8CEE00State *, Rva8CEE00Cursor *);
void rva008CE1E0StoreMember(Rva008CE1E0State *, Rva008CE1E0Context *);
void bfmeGo1239(BfmeA1239 *);
void bfmeGo1240(BfmeA1240 *);
class Rva008AE770Stack;
struct Rva008D0F10Context;
void rva008CEE40(Rva008AE770Stack *, Rva008CEE40Context *);
void bfmeExpandPrototype8CE410(Rva8CCD60State *, const BfmePrototypeCall8CDE30 *);
void rva008CAE40NodeAppend(Rva008CAE40Array *);
void rva008CAEA0NodeAppend(Rva008CAEA0Array *);
void rva008CAF00IntegerAppend(Rva008CAF00Array *);
void rva008CAF30Append(Rva008CAF00Array *);
void aptPopAfter008D19C0(Rva008D19C0Stack *, int);
void bfmeGo1211(int *, void *);
void aptPopAfter008D1A50(Rva008D19C0Stack *, int);
void bfmeGo1212(int *, void *);
void Rva008C5830(void);
void Greater008CA6A0(Stack008CA6A0 *);
void rva008D1CA0(Rva8D0D80State *, Rva8D0D80Context *);
void rva8CE890PushNamedString(Rva008AE770Stack *, Rva8CE890Context *);
void bfmeAppendGlobal8CB020(BfmeStack8CB020 *);
void rva8CE8D0PushZeroDispatch(Rva8CD130State *, Rva8CD130Context *);
void rva008CAF60Append(Rva008CAF00Array *);
void rva008CAF90Append(Rva008CAF00Array *);
void rva008CAFC0Append(Rva008CAF00Array *);
void bfmeAppendFallback8CAFF0(BfmeStack8CAFF0 *);
void DispatchLiteral008C5840(void *, const char **);
void bfmeReadAlignedPair8C5A20(BfmeReadPair8C5A20 *, BfmeReadCursor8C5A20 *);
void rva008CE740(Rva8CE5C0State *, Rva8CE5C0Cursor *);
void bfmeAdvanceCursor8CAE00(int *, BfmeCursor8CAE00 *);
void rva008D16A0Dispatch(Rva008AE770Stack *, Rva008D16A0Context *);
void rva8CE5C0AppendRecord(Rva8CE5C0State *, Rva8CE5C0Cursor *);
void bfmeGo1218(BfmeA1218 *, const unsigned char **);
void StringLiteralPush008CB050(Stack008C7950 *, const char **);
void bfmePushConstant8CB180(BfmeState8CB180 *, BfmeCursor8CB180 *);
void rva008CB1C0PushIndexed(Rva008CB1C0Target *, Rva008CB1C0Reader *);
void pushString008CE910(Rva008AE770Stack *, Rva008CE910Context *);
void pushOperandContinue008CE9E0(Rva8CEE00State *, Rva8CEE00Cursor *);
void PushStringGetVariable008CEB20(Stack008C7950 *, const char **);
void PushStringStoreMember008CEC60(Stack008C7950 *, const char **);
void rva8CEDA0PushConstantVariable(Rva008CEDA0State *, Rva008CEDA0Context *);
void rva8CEE00Dispatch(Rva8CEE00State *, Rva8CEE00Cursor *);
void bfmeGo1215(BfmeA1215 *, const unsigned char **);
void bfmeGo1213(BfmeA1213 *, const unsigned char **);
void bfmeGo1216(BfmeA1216 *, const unsigned char **);
void bfmeGo1214(BfmeA1214 *, const unsigned char **);
void rva008CB200PushFloat(Rva008CB1C0Target *, Rva008CB1C0Reader *);
void rva008CB260AppendToken(Rva008CB260Target *, Rva008CB260Reader *);
void bfmePushShort8CB2A0(BfmeStack8CB2A0 *, BfmeCursor8CB2A0 *);
void rva008CB2F0DecodeInteger(Rva008CB2F0Stack *, const unsigned char **);
void bfmeGo1219(BfmeA1219 *, const unsigned char **);

typedef void (__cdecl *Op)(Rva008CCED0BytecodeRunner *, Rva008CCED0BytecodeRunnerExecContext *);

Op g_Va012D5A68[186] =
{
	(Op)&AptActionInterpreter::_FunctionAptActionEnd,	// 0x00
	0,	// 0x01
	0,	// 0x02
	0,	// 0x03
	(Op)&bfmeAdvanceCounter8C5700,	// 0x04
	(Op)&bfmeRetreatCounter8C5730,	// 0x05
	(Op)&aptMarkOwner,	// 0x06
	(Op)&aptClearOwnerFlag_008C6DF0,	// 0x07
	(Op)&AptActionInterpreter::_FunctionAptActionToggleQuality,	// 0x08
	(Op)&AptActionInterpreter::_FunctionAptActionStopSounds,	// 0x09
	(Op)&AptActionInterpreter::_FunctionRva008C6E20,	// 0x0A
	(Op)&AptActionInterpreter::_FunctionRva008C6EE0,	// 0x0B
	(Op)&AptActionInterpreter::_FunctionRva008C6FA0,	// 0x0C
	(Op)&AptActionInterpreter::_FunctionRva008C7060,	// 0x0D
	(Op)&AptActionInterpreter::_FunctionAptActionEquals,	// 0x0E
	(Op)&AptActionInterpreter::_FunctionAptActionLessThan,	// 0x0F
	(Op)&AptActionInterpreter::_FunctionRva008C72D0,	// 0x10
	(Op)&AptActionInterpreter::_FunctionRva008C73B0,	// 0x11
	(Op)&bfmeSwapTop,	// 0x12
	(Op)&AptActionInterpreter::_FunctionRva008C7500,	// 0x13
	(Op)&rva8C77F0PushStringLength,	// 0x14
	(Op)&stackSubstring008C7950,	// 0x15
	0,	// 0x16
	(Op)&bfmeGo1217,	// 0x17
	(Op)&AptActionInterpreter::_FunctionRva008C7BF0,	// 0x18
	0,	// 0x19
	0,	// 0x1A
	0,	// 0x1B
	(Op)&Rva008CD050,	// 0x1C
	(Op)&rva8CD130NamedDispatch,	// 0x1D
	0,	// 0x1E
	0,	// 0x1F
	(Op)&AptActionInterpreter::_FunctionAptActionSetTarget2,	// 0x20
	(Op)&Rva008C7C80,	// 0x21
	(Op)&rva8CD2F0GetProperty,	// 0x22
	(Op)&rva8CD3F0RouteDispatch,	// 0x23
	(Op)&bfmeGo1231,	// 0x24
	(Op)&rva8CD490ResolveTop,	// 0x25
	(Op)&TraceRva008C7D30,	// 0x26
	(Op)&AptActionInterpreter::_FunctionAptActionStartDragMovie,	// 0x27
	(Op)&AptActionInterpreter::_FunctionAptActionStopDragMovie,	// 0x28
	(Op)&Rva008C57C0,	// 0x29
	(Op)&bfmePopKeep,	// 0x2A
	(Op)&AptActionInterpreter::_FunctionRva008CB3C0,	// 0x2B
	(Op)&AptActionInterpreter::_FunctionAptActionImplementsOp,	// 0x2C
	0,	// 0x2D
	0,	// 0x2E
	0,	// 0x2F
	(Op)&AptActionInterpreter::_FunctionAptActionRandom,	// 0x30
	(Op)&Rva008C57D0,	// 0x31
	(Op)&Rva008C57E0,	// 0x32
	(Op)&IntegerString008C7F70,	// 0x33
	(Op)&bfmePushInteger8C8120,	// 0x34
	(Op)&Rva008C57F0,	// 0x35
	(Op)&Rva008C5800,	// 0x36
	(Op)&Rva008C5810,	// 0x37
	0,	// 0x38
	0,	// 0x39
	(Op)&clearObjectName008CD740,	// 0x3A
	(Op)&clearNamedValue008CD8E0,	// 0x3B
	(Op)&rva8CDA60StackDispatch,	// 0x3C
	(Op)&AptActionInterpreter::_FunctionAptActionCallFunction,	// 0x3D
	(Op)&Rva008C5820,	// 0x3E
	(Op)&AptActionInterpreter::_FunctionRva008C8160,	// 0x3F
	(Op)&AptActionInterpreter::_FunctionAptActionNewObject,	// 0x40
	(Op)&ensureName008CDAD0,	// 0x41
	(Op)&AptActionInterpreter::_FunctionAptActionInitArray,	// 0x42
	(Op)&AptActionInterpreter::_FunctionAptActionInitObject,	// 0x43
	(Op)&AptActionInterpreter::rva008C8350StackBuiltin,	// 0x44
	(Op)&AptActionInterpreter::_FunctionRva008CDC00,	// 0x45
	(Op)&bfmeExpandPrototype8CDE30,	// 0x46
	(Op)&AddValues008C8500,	// 0x47
	(Op)&LessThan008C8840,	// 0x48
	(Op)&AptActionInterpreter::_FunctionAptActionEquals2,	// 0x49
	(Op)&AptActionInterpreter::_FunctionAptActionToNumber,	// 0x4A
	(Op)&stackString008C9B70,	// 0x4B
	(Op)&bfmeDuplicateStackTop8C9DE0,	// 0x4C
	(Op)&AptActionInterpreter::_FunctionAptActionSwap,	// 0x4D
	(Op)&rva8CDE50Continue,	// 0x4E
	(Op)&rva008CE1E0StoreMember,	// 0x4F
	(Op)&bfmeGo1239,	// 0x50
	(Op)&bfmeGo1240,	// 0x51
	(Op)&AptActionInterpreter::_FunctionAptActionCallMethod,	// 0x52
	(Op)&AptActionInterpreter::_FunctionAptActionNewMethod,	// 0x53
	(Op)&rva008CEE40,	// 0x54
	(Op)&bfmeExpandPrototype8CE410,	// 0x55
	(Op)&rva008CAE40NodeAppend,	// 0x56
	0,	// 0x57
	(Op)&rva008CAEA0NodeAppend,	// 0x58
	(Op)&rva008CAF00IntegerAppend,	// 0x59
	(Op)&rva008CAF30Append,	// 0x5A
	(Op)&aptPopAfter008D19C0,	// 0x5B
	(Op)&bfmeGo1211,	// 0x5C
	(Op)&aptPopAfter008D1A50,	// 0x5D
	(Op)&bfmeGo1212,	// 0x5E
	0,	// 0x5F
	(Op)&AptActionInterpreter::_FunctionAptActionBitAnd,	// 0x60
	(Op)&AptActionInterpreter::_FunctionAptActionBitOr,	// 0x61
	(Op)&AptActionInterpreter::_FunctionAptActionBitXor,	// 0x62
	(Op)&AptActionInterpreter::_FunctionAptActionBitLShift,	// 0x63
	(Op)&AptActionInterpreter::_FunctionAptActionBitRShift,	// 0x64
	(Op)&Rva008C5830,	// 0x65
	(Op)&AptActionInterpreter::_FunctionRva008CA3A0,	// 0x66
	(Op)&Greater008CA6A0,	// 0x67
	0,	// 0x68
	(Op)&rva008D1CA0,	// 0x69
	0,	// 0x6A
	0,	// 0x6B
	0,	// 0x6C
	0,	// 0x6D
	0,	// 0x6E
	0,	// 0x6F
	(Op)&rva8CE890PushNamedString,	// 0x70
	(Op)&bfmeAppendGlobal8CB020,	// 0x71
	(Op)&rva8CE8D0PushZeroDispatch,	// 0x72
	(Op)&rva008CAF60Append,	// 0x73
	(Op)&rva008CAF90Append,	// 0x74
	(Op)&rva008CAFC0Append,	// 0x75
	(Op)&bfmeAppendFallback8CAFF0,	// 0x76
	0,	// 0x77
	0,	// 0x78
	0,	// 0x79
	0,	// 0x7A
	0,	// 0x7B
	0,	// 0x7C
	0,	// 0x7D
	0,	// 0x7E
	0,	// 0x7F
	0,	// 0x80
	(Op)&AptActionInterpreter::_FunctionAptActionGotoFrame,	// 0x81
	0,	// 0x82
	(Op)&DispatchLiteral008C5840,	// 0x83
	0,	// 0x84
	0,	// 0x85
	0,	// 0x86
	(Op)&AptActionInterpreter::_FunctionAptActionStoreRegister,	// 0x87
	(Op)&bfmeReadAlignedPair8C5A20,	// 0x88
	0,	// 0x89
	(Op)&AptActionInterpreter::_FunctionAptActionWaitForFrame,	// 0x8A
	(Op)&AptActionInterpreter::_FunctionAptActionSetTarget,	// 0x8B
	(Op)&AptActionInterpreter::_FunctionAptActionGotoLabel,	// 0x8C
	0,	// 0x8D
	(Op)&rva008CE740,	// 0x8E
	(Op)&AptActionInterpreter::_FunctionAptActionTry,	// 0x8F
	0,	// 0x90
	0,	// 0x91
	0,	// 0x92
	0,	// 0x93
	(Op)&AptActionInterpreter::_FunctionAptActionWith,	// 0x94
	0,	// 0x95
	(Op)&AptActionInterpreter::_FunctionAptActionPush,	// 0x96
	0,	// 0x97
	0,	// 0x98
	(Op)&bfmeAdvanceCursor8CAE00,	// 0x99
	(Op)&rva008D16A0Dispatch,	// 0x9A
	(Op)&rva8CE5C0AppendRecord,	// 0x9B
	0,	// 0x9C
	(Op)&bfmeGo1218,	// 0x9D
	(Op)&AptActionInterpreter::_FunctionRva008CAAE0,	// 0x9E
	(Op)&AptActionInterpreter::_FunctionRva008CAC20,	// 0x9F
	0,	// 0xA0
	(Op)&StringLiteralPush008CB050,	// 0xA1
	(Op)&bfmePushConstant8CB180,	// 0xA2
	(Op)&rva008CB1C0PushIndexed,	// 0xA3
	(Op)&pushString008CE910,	// 0xA4
	(Op)&pushOperandContinue008CE9E0,	// 0xA5
	(Op)&PushStringGetVariable008CEB20,	// 0xA6
	(Op)&PushStringStoreMember008CEC60,	// 0xA7
	0,	// 0xA8
	0,	// 0xA9
	0,	// 0xAA
	0,	// 0xAB
	0,	// 0xAC
	0,	// 0xAD
	(Op)&rva8CEDA0PushConstantVariable,	// 0xAE
	(Op)&rva8CEE00Dispatch,	// 0xAF
	(Op)&bfmeGo1215,	// 0xB0
	(Op)&bfmeGo1213,	// 0xB1
	(Op)&bfmeGo1216,	// 0xB2
	(Op)&bfmeGo1214,	// 0xB3
	(Op)&rva008CB200PushFloat,	// 0xB4
	(Op)&rva008CB260AppendToken,	// 0xB5
	(Op)&bfmePushShort8CB2A0,	// 0xB6
	(Op)&rva008CB2F0DecodeInteger,	// 0xB7
	(Op)&bfmeGo1219,	// 0xB8
	0,	// 0xB9
};
