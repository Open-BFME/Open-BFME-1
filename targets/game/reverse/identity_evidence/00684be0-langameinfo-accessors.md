# LANGameInfo accessors, Script::setActive and Display::setWindowed

Six names sat on bodies that write or read another class's field.
`ilt_oracle.py check` answers CONFIRMED for each address below and CONTRADICTED
for the name it had.

| Address | Name | Field | Held before |
|---|---|---|---|
| `0x00684BE0` | `LANGameInfo::getLastHeard` | `+0x39C` | `GameSpyStagingRoom::getIniCRC` |
| `0x00684BF0` | `LANGameInfo::setLastHeard` | `+0x39C` | `GameSpyStagingRoom::setIniCRC` |
| `0x00684C00` | `LANGameInfo::getNext` | `+0x398` | `GameSpyStagingRoom::getExeCRC` |
| `0x00684C10` | `LANGameInfo::setNext` | `+0x398` | `GameSpyStagingRoom::setExeCRC` |
| `0x00336610` | `Script::setActive` | `+0x14` | `Display::setWindowed` |
| `0x0040F560` | `Display::setWindowed` | `+0x14` | a `dup_` row |

- The matched `LANGameInfo` constructor puts `m_next` at `+0x398` and
  `m_lastHeard` at `+0x39C`. The four bodies are in the order LANGameInfo.h
  declares them, next to the matched `getPlayerLastHeard` at `0x00684C60`.
- The matched `ScriptEngine::update` unit stores the active flag at `+0x14`.
- The four CRC accessors have no known retail address. They stay header inlines.

The old addresses `0x0020CC10`, `0x0020CC20`, `0x00232090`, `0x0025E790`,
`0x003A3CB0` and `0x0060D2B0` touch `+0x364`, `+0x360` and `+0x1C`. Only the
Zero Hour layout put those names there. Retail does not name them, so they are
address-named.
