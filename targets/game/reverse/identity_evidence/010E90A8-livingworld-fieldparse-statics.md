# LivingWorldPlayerArmy's `m_fieldParseTable` static

The `?m_fieldParseTable@LivingWorldPlayerArmy@@2QBUFieldParse@@B` member the
LivingWorld army loader hands to `INI::initFromINI`. It is `@@2` (public static
data), so the definition lands in the owner TU with no access bridge, and the VA
occurs exactly once in the image -- the load-immediate at the `initFromINI` call
in `ParseLivingWorldPlayerArmy` (0x00366410).

| VA | size | symbol | owner TU | call site |
| --- | --- | --- | --- | --- |
| 0x010E90A8 | 144 B | `?m_fieldParseTable@LivingWorldPlayerArmy@@2QBUFieldParse@@B` | `GameLogic/LivingWorld/INILivingWorldPlayerArmy.cpp` | `ParseLivingWorldPlayerArmy` 0x00366410 |

Entries read straight out of `.rdata` (keyword pointer, decorated parser,
userData, offset), closed by the all-zero 16-byte terminator:

```
Name                 parseAsciiString  +0x0C
DisplayNameTag       parseAsciiString  +0x48
Color                parseRGBColor     +0x18
NightColor           parseRGBColor     +0x1C
ArmyEntry            ?j_0002446f       +0
SurvivalThreshhold   parseInt          +0x44
MinCommandPoints     parseInt          +0x50
ReplenishArmyName    parseAsciiString  +0x54
```

`ArmyEntry` stores the ILT stub 0x0002446F; the resolver follows an `E9` stub to
the named target, so the stub spelling stays.

`Name` was already pinned. Six keyword literals were new and each occurs once
standalone immediately in front of the table that stores it:
`ReplenishArmyName` 0x010E9034, `MinCommandPoints` 0x010E904C,
`SurvivalThreshhold` 0x010E9060, `ArmyEntry` 0x010E9078, `NightColor`
0x010E9084, `DisplayNameTag` 0x010E9094.

`Color` is this lane's "one literal name, several retail sites" case, and here it
is settled by evidence rather than by a guess: the text occurs three times in the
image (0x0107C750, 0x01108CAA, 0x0113F855), so the standalone-occurrence rule
cannot choose, but the slot word at 0x010E90A8+0x20 is 0x0107C750, so that copy
-- and only that copy -- is pinned.

The row is byte-equal to retail under `add_data_match.py` (16 relocations on
target) and `./build.sh` is green on the TU (Functions 11/11; Body guard OK;
DIR32 OK).

## Not part of this commit

`?m_fieldParseTable@LivingWorldCampaign@@2QBUFieldParse@@B` 0x010EC7CC (48 B,
`INILivingWorldCampaign.cpp`) was reconstructed in the same pass -- same recipe,
`Act`/`?j_0003e2d4` +0 and `IsEvilCampaign`/`parseBool` +0x1C -- but a rebase
showed another worker had already landed that row and that definition upstream,
so this commit deliberately drops the duplicate instead of fighting over it.
