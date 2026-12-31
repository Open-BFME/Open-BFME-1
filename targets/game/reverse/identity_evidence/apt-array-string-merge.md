# Apt array and string source ownership

## Evidence for the files

The [WorldBuilder path comparison](apt-worldbuilder-consolidation.md)
anchors `AptArray.cpp` at BFME 1 RVAs 0x008B8D60, 0x008B8E10,
0x008B8E70 and 0x008B91F0. The registration routine at 0x008BA0B0
references eleven different callback addresses at twelve operand sites.
Reading all twelve operands from retail confirms the existing callback
symbols. Ten callbacks and the registration routine now share the array
source. Slice at 0x008B9F30 still requires a different constructor call.

The [string placement evidence](apt-string-placement.md) anchors
`string/EAString.cpp` at 0x0089E1F0, 0x0089E2B0, 0x0089E570,
0x0089E680, 0x0089EDF0 and 0x0089F730. The merged methods share
the same one-pointer string view and eight-byte buffer header. The
UTF-8 functions cover encoding, decoding and scanning the payload.
[The decoder at 0x0089DD40](0089dd40.md) has no direct caller witness.
Its placement is inferred from its operation and the adjacent codec
group. Its identity stays address-qualified.

BFME2-Rebuild d4b755ce groups array methods and string codecs under
`src/Code/Libraries/Source/Apt/AptArray.cpp` and
`src/Code/Libraries/Source/Apt/string/EAString.cpp`. Compare the split
sources in Open-BFME-2 e2e99959 and the linked placement records.
The additional assignments are structural inferences. The instructions,
layouts, callback operands and function identities come from BFME 1.

## Verification

The 41 original units reduce to three with Slice retained. The scoped
build verifies 86 functions including all 19 cleanup rows and one data
row. The unwind maps identify twelve array states and seven string
states. The relocation ledger reports 267 compiler references in each
build. Five references to the sort function and receiver change their
object qualifier. All sites, targets, relocation kinds and addends agree.

The 27 calls removed from the external report now resolve within the
same object. Their original symbols and retail destinations agree.
These include two calls to Left and five to Mid. Both Left and the
suffix routine already emitted their own ChangeBuffer implementation.

## Declaration comparisons

The naming checker compares a removed fragment against the entire
destination. The following comparisons refer to pre-existing declarations
or alternate views of the same header.

- `field00` and `m_bfmePad08` — The old BfmeN1242 byte array covered +0 through +0x1F. The shared declaration retains the words at +0 and +4 and covers only +8 through +0x1F with m_bfmePad08. The elements pointer is still at +0x20.

- `m_uHash` and `m_hash` — The final halfword at +6 in the shared EAStringData is hash. The assignment at 0x008A0480 copies that halfword. The m_hash declaration belongs to the distinct UTF-8 cursor view at 0x0089F810.

- `m_maxSize` and `BfmeUtf8String008A01F0` — The capacity word remains EAStringData::maxSize at +4. BfmeUtf8String008A01F0 is the uppercase conversion wrapper and has no capacity member of its own.

- `m_size` and `Rva8CD130String` — The four paths of setCodepoint0089DE40 still write the length to EAStringData::size at +2. Rva8CD130String is a separate string view used by find0089FF80.

- `Mid` and `rva0089F0E0` — Both Mid overloads remain defined. The call here still reaches the one-argument Mid. The function at 0x0089F0E0 constructs a suffix and has its own independent ledger row.

- `StringDataC` and `Rva8CD130String` — EAStringC::StringDataC is still declared and types the empty string global. Rva8CD130String has a separate append and find interface.

- `Left` and `rva0089F0E0` — TrimRight at 0x0089F530 still calls Left at 0x0089F010. The suffix function at 0x0089F0E0 has an independent entry and was never that callee.

- `m_flags` and `m_hash` — UTF8_Initialize008A0320 clears the last halfword of the same eight-byte header at +6. The destination spells this slot EAStringData::hash. The separate m_hash member belongs to the cursor view. The clear alone does not establish the meaning of this word.
