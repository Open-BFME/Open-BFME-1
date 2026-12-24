# 0x006B9500: false file pair of the deleted draft

The body of `AudioManager::rva006B9500` is in
`game/GameEngineDevice/Source/MilesAudioDevice/Rva006B9320RequestDispatch.cpp`,
next to `process006B9320`, which it calls. Its draft `attempts/0x006b9500.cpp`
is deleted in the same commit.

When the commits of this set are compared as one range, git pairs that draft with
`PathfinderFindAttackPath.cpp` (0x003F4190), a new file that has nothing to do with
audio. The name check then reads thirteen identifiers as renamed. None was:

- `AudioTimeMap`, `AudioVolumeList`, `PendingRequestNode`, `PendingRequestIterator`
  and `PendingMapIterator` with their members `m_node`, `m_next`, `m_head`, `m_end`
  and `m_key` were the draft's own stand-ins for the containers. The matched body
  uses `_STL::list`, `_STL::map` and `_STL::set` instead.
- `isOn`, `slot44` and `slot45` are still spelled that way in
  `Rva006B9320RequestDispatch.cpp`.
