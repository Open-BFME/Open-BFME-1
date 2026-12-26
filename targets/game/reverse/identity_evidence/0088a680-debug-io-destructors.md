# `0x0088A680` is `Debug`'s deleting destructor

Five classes shared `0x0088A680` as their scalar deleting destructor and
`0x00889620` as their destructor. Retail gives each class its own.

- `0x0088A680` calls `0x00889620`, the matched `Debug::~Debug`. Its only vtable
  slot is 16 of `??_7Debug@@6B@` (`0x01133058`).
- Each table below is the one its class's matched constructor stores. Slot 0 is
  the deleting destructor, which calls the destructor. The last slot is `Delete`.

| Class | Table | Deleting destructor | Destructor | `Delete` |
|---|---|---|---|---|
| `DebugCmdInterface` | `0x01133034` | `0x00889250` | | |
| `DebugCmdInterfaceDebug` | `0x01133100` | `0x0088A6B0` | `0x0088A6E0` | `0x008895D0` |
| `DebugIOCon` | `0x01135C9C` | `0x00891510` | `0x00890F10` | `0x008912F0` |
| `DebugIOFlat` | `0x0113517C` | `0x00890E30` | `0x00890780` | `0x00890480` |
| `DebugIONet` | `0x0113507C` | `0x0088FE80` | `0x0088FB30` | `0x0088FE60` |
| `DebugIOOds` | `0x01135060` | `0x0088FA70` | `0x0088FAA0` | `0x0088F970` |

`debug_io_net.cpp` and `debug_io_ods.cpp` emit the two 87 and 55 byte
destructors exactly under `/EHa`, which `debug_io_flat.cpp` already uses.
