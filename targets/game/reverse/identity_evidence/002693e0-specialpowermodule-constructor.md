# 0x002693E0 SpecialPowerModule::SpecialPowerModule (426 bytes)

- `tools/ilt_oracle.py check ??0SpecialPowerModule@@QAE@PAVThing@@PBVModuleData@@@Z 0x002693E0`: CONFIRMED (exact, p_false 5.22e-04).
- symbols.csv already pins this name at ILT 0x00011E50, which jumps here. The constructors of the concrete special powers call it there.
- The body takes two arguments (`ret 8`), returns `this` and writes the three vftables of SpecialPowerModule. It then follows
  Zero Hour's constructor: clear the timers, start the recharge, pause if the module starts paused, add the weapon to the UI.
- Two byte dumps claimed these bytes, as `??1StopSpecialPowerModuleData@@UAE@XZ` and `??1DarknessSpecialPowerModuleData@@UAE@XZ`.
  Both names are wrong. A virtual destructor takes no arguments and does not register a weapon with the UI. Nothing in the
  tree calls either name.
