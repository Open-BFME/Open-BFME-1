# 0x00065C80 is not the C runtime's fprintf

`GetGameLogicRandomValue`, `GetGameLogicRandomValueReal`
(`game/GameEngine/Source/Common/System/random_value.cpp`) and
`Object::getWorldspaceBestContactPoint`
(`game/GameEngine/Source/GameLogic/Object/Object_getWorldspaceBestContactPoint.cpp`)
declared the callee of their desync log lines as `fprintf` and passed
`TheCRCParameterCheck` as the stream.

- Retail's call displacements in these matched bodies resolve to 0x00065C80.
- The matched body at 0x00065C80 is `bfmeRetailCritterDesyncLog`
  (`game/GameEngine/Source/Common/CRCParameterCheckLog.cpp`). It formats into a
  1000 byte buffer with `_vsnprintf` and appends the text to the string vector of
  the `CRCParameterCheck` object it is given. It never touches a `FILE`.
- Linked as `_fprintf`, the calls would bind to the C runtime, which would read a
  `CRCParameterCheck` as a `FILE`.
