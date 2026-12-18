# Contains inline-emitter hypothesis blocked by canonical-header adoption

Target base: cb56f8e9862ce88ac82ec2fbcfb7686a4a47bb45. Donor reference:
Open-BFME-2 e2e99959950e6eebfe1ced5663aa05de320afc52, official refresh
2026-12-06. No production source, headers, pins, aliases or ledger rows changed.

The native comparator export is StringBase<char>::compare: export1398,
ILT000220C5 -> body0005FEB0/92B. The existing AsciiString alias row
is not another native identity or authority to add an import/alias.

In Rva003B9100Contains.cpp the genuine204B+79B consumers inline their
comparison. The unused TU-local static operator== alone references an
incidental92B AsciiString comparator. Explicit private MSVC7.1 trials:

- forceinline wrapper and forceinline comparator: comparator remains92B.
- imported forceinline comparator with retained wrapper: wrapper grows12->95B;
  reject, despite both row bodies staying exact.
- remove wrapper, compare directly, import-forceinline comparator: removes
  104B text+32B associated FPO; all12 retained runtime nodes exact, no new
  UNDEF/weak/import/directives. Private diagnostic only, never normal admission.
- same direct/wrapper-free combination with only forceinline:92B remains.

The104B variant becomes a normal adopt_header.py offender: one scalar-member
AsciiString view, no remaining conflicting free operator, no existing blocked
TSV entry. AGENTS requires the canonical header. Do not retain an artificial
operator or add a TSV/tool/alias exemption to keep the private result.

An isolated canonical ascii_string.h adoption compiles both rows strictly,
but retains the92B comparator, removes only12B wrapper+16B FPO, and adds the
three existing string_base.h /alternatename directives. This does not establish
the proposed104B repair. No production changes were made. Preserve the current
canonical-header requirement; revisit only with new identity/emission evidence.
The ordinary whole-program baseline refresh is reusable currentness work,
not task credit. Task credit, new functions, linked bytes and runtime credit:0.

Minimal rejected private variant (against the base above): add
`__declspec(dllimport) __forceinline` to `Int compare(const AsciiString &that) const`,
delete the complete four-line `static bool operator==` definition, and replace
`m_vec[i] == name` by `m_vec[i].compare(name) == 0`. Its compare body is unchanged.
This describes the resumable diagnostic patch, not an accepted source solution.
