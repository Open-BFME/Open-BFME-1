# 0x008C3F10 is AptCIH::ClearCIH

Target: retail 1.03 unpacked `lotrbfme.exe`, RVA `0x008C3F10`, 701 bytes,
`__thiscall` with one byte-tested stack argument (`ret 4`). The row was
`Rva008C3F10Value::cleanup`.

## The class is AptCIH (BFME 1 evidence)

BFME 1's `worldbuilder.exe` keeps EA's asserts from
`Z:\LOTR\Code\Libraries\Source\Apt\AptCIH.h`. Each `isXxxInst()` assert is
preceded by the test it names, a compare of the value's type code:

| Type code | Assert text | AptCIH.h line | WorldBuilder site |
| ---: | --- | ---: | --- |
| 12 | `isShapeInst()` | 149 | `0x00D9E130` |
| 13 | `isSpriteInst()` | 114 | `0x00D92C50` |
| 14 | `isButtonInst()` | 139 | `0x00D92CC0` |
| 15 | `isTextInst()` | 124 | `0x00D9DFE0` |
| 16 | `isStaticTextInst()` | 129 | `0x00D9E050` |
| 17 | `isMorphInst()` | 134 | `0x00D9E0C0` |
| 18 | `isAnimationInst()` | 144 | `0x00D82750` |

The shape at every site is `call <type getter>; cmp eax, <code>; jne fail;
call <defined test>; test al, al`. `AptActionInterpreter.cpp` line 1114 asserts
`pCBValue->c_cih()->isSpriteInst()`, so these are methods of the class
`c_cih()` returns, declared in `AptCIH.h`.

Retail inlines the same tests: `(flags & 0x3F) == code` with the defined bit
(`flags >> 15`) checked. The body at `0x008C3F10` applies them to `this`: code
18 twice and code 13 once. So `this` is an `AptCIH`.

## The method is ClearCIH

- `targets/game/reverse/ea_evidence.csv` labels `0x008C3F10`
  `AptCIH::ClearCIH` (route `chain`, basis `aligned`): the label BFME 2's
  WorldBuilder passes from the paired function, whose file string is
  `Apt\AptCIH.cpp`.
- BFME 1's WorldBuilder path evidence places the body in
  `Libraries/Source/Apt/AptCIH.cpp` (`wb1`).
- The body's work fits the name: it removes `this` from the pool's lists
  (`AptAnimationPoolData::removeFromBIL` among them), clears the pool's two
  focus pointers if they are `this`, and releases the character data at
  `+0x50`.

The label route alone was `aligned`, not `strong`, which is why
`tools/ea_queue.py` did not serve it. The class identity above is independent
of the label and agrees with it.

## What is not established

- The parameter's type. Retail tests one byte; BFME 2's row spells it `int`.
  The BFME 1 row keeps `char`.
- The member names and the full layout of `AptCIH`. The sources keep their
  address-named fields.

`Manager008C3F10::remove008A1C20` (`0x008A1C20`) takes this class by pointer,
so its decorated name changes with the class name. Its own name is unchanged.
