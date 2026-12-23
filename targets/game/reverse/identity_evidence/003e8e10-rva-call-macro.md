# 0x003E8E10: `RVA_CALL` in the banked attempt is a macro, not a name

The banked attempt `targets/game/reverse/attempts/0x003e8e10.cpp` reaches every
callee through a file-local macro:

    #define RVA_CALL(T,obj,fn) (((Rva003E8E10CallReceiver*)(obj))->*Rva003E8E10Pmf<T>(fn))

The macro names no game function. The callee is its second macro argument, an
address. The landed file calls the functions directly, so one use of the macro
lines up with the callee's name:

| Banked call | ILT | Body | Landed call |
|---|---|---|---|
| `RVA_CALL(Rva3E5E40,this,j_00036089)` | 0x00036089 | 0x003E5E40 | `rva003E5E40`, the name of that matched row (`?rva003E5E40@Pathfinder@@QAE_NPAVObject@@@Z`) |

No descriptive name is lost: the function had none in the attempt.
