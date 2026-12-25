# The status mask is BitFlags<86, ObjectStatusType>

Retail's thunk table contradicts every ledger name that spells the object status
mask `BitFlags<86>`. Trying the class and enum names of the reference headers as
a second template argument, against four thunked functions that take the same
mask, left one spelling that `tools/ilt_oracle.py` confirms for all four,
`BitFlags<86, ObjectStatusType>`, with `ObjectID` as the id type:

- `??0Object@@QAE@PBVThingTemplate@@ABV?$BitFlags@$0FG@W4ObjectStatusType@@@@PAVTeam@@W4ObjectID@@@Z` at 0x001D29A0
- `?friend_createObject@GameLogic@@QAEPAVObject@@PBVThingTemplate@@ABV?$BitFlags@$0FG@W4ObjectStatusType@@@@PAVTeam@@W4ObjectID@@@Z` at 0x003830C0
- `?newObject@ThingFactory@@QAEPAVObject@@PBVThingTemplate@@PAVTeam@@ABV?$BitFlags@$0FG@W4ObjectStatusType@@@@W4ObjectID@@@Z` at 0x00138520
- `?setStatus@Object@@QAEXABV?$BitFlags@$0FG@W4ObjectStatusType@@@@_N@Z` at 0x001C7370

Their chance windows are 1.8e-3, 3.3e-4, 5.2e-4 and 5.2e-4. The search tried
about 770,000 mask spellings with up to nine access and id variants per
function; the expected number that fits all four by chance is below 0.001.

This change corrects the caller 0x003830C0 and the constructor pin it uses. The
old pin spelled the compiler's virtual base flag as a fifth source argument.
Object now has a virtual base in the caller's source, so the compiler passes the
flag itself, and all 115 bytes still match.

pin-identity-override: ??0Object@@QAE@PBVThingTemplate@@ABV?$BitFlags@$0FG@W4ObjectStatusType@@@@PAVTeam@@W4ObjectID@@@Z 0x00047F5A caller=0x003830C0 the matched caller's compiled call names this constructor and the thunk table confirms the decoration
