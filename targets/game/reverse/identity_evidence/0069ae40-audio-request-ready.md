# 0x0069AE40: the audio request readiness test has no recorded member name

The bank draft `targets/game/reverse/attempts/0x0069ae40.cpp` called the body
`?validate@Rva006B9320Owner@@QAE_NPAURva006B9320Request@@@Z`. The landed row is
`?rva0069AE40@Rva006B9320Owner@@AAE_NPAURva006B9320Request@@@Z`.

- The class: the matched dispatcher
  `?process006B9320@Rva006B9320Owner@@QAEXPAURva006B9320Request@@PAEH@Z`
  (0x006B9320) calls the body on its own `this` through ILT 0x00037AC9, so the
  receiver keeps the dispatcher's class name. That file declares the call as a
  private member, which the landed row follows.
- The member: `python3 tools/ilt_oracle.py check
  '?validate@Rva006B9320Owner@@AAE_NPAURva006B9320Request@@@Z' 0x0069AE40`
  answers CONTRADICTED (p_false 8.48e-04), and so do the public and protected
  forms, const or not. Retail's incremental link table order refutes the
  name on this class. No export, string or matched caller names the member, so
  the landed row uses the address.
