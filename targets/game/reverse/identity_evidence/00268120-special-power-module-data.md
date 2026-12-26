# Table 0x010B7858 and SpecialPowerModuleData

Table `0x010B7858` holds the deleting destructor `0x00268A00`, then `0x00113AB0`
and `0x00113AC0`, the slots every ModuleData table shares. Slot 2 returns the
literal "ModuleData", which with the tables places it on that class; retail does
not name the method.

Lead, not applied: the constructor, destructor and deleting destructor rowed as
RiderChangeContainModuleData belong to `SpecialPowerModuleData`. `ilt_oracle`
confirms these exactly and contradicts the Rider names:

| RVA | Name |
| --- | --- |
| `0x00268120` | `??0SpecialPowerModuleData@@QAE@XZ` |
| `0x00258730` | `??1SpecialPowerModuleData@@UAE@XZ` |
| `0x00268A00` | `??_GSpecialPowerModuleData@@UAEPAXI@Z` |

The rename waits on dir32_addresses.csv, which records `0x010B7858` as
`??_7RiderChangeContainModuleData@@6B@`. `retire` refuses because the real Rider
class is still spelled in game/, so the record needs an owner-approved correction.
