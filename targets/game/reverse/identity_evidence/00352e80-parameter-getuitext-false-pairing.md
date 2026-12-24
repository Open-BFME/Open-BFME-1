# Parameter::getUiText at 0x00352E80: RELATION is not renamed

Removing the Zero Hour `?getUiText@Parameter@@QBE?AVAsciiString@@XZ` body from
`Scripts.cpp` moves its two cleanup rows, `uw_00c19370` and `uw_00c19378`, to
`ParameterGetUiText.cpp`, the source of the matched retail body. That move makes
`tools/name_regression.py` compare the two sources, and it pairs `RELATION` with
`Rva00352E80Type57`.

The pairing is false. `ParameterGetUiText.cpp` is unchanged by the move. Its
`ParameterType` enum declares both names: `RELATION` is 19 and
`Rva00352E80Type57` is 57, and the switch has a separate case for each
(`RELATION` formats `Relation '%s'`). Retail adds parameter kinds that Zero Hour
lacks; type 57 is one of them and has no independent name.

The moved rows keep their names, addresses and sizes. Their labels come from the
retail unwind map of 0x00352E80.
