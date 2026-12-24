# 0x00925D10 and 0x00925860: two mesh deformers, two files

The matched bodies come from two different attempts:

- `attempts/0x00925d10.cpp` became `MeshGeometryDeformedVertices.cpp`. It names the unread bytes `m_pad0`, `m_pad1` and `m_pad2`, as the attempt did.
- `attempts/0x00925860.cpp` became `MeshGeometryDeformedPositions.cpp`. It names them `pad_00`, `pad_2c` and `pad_38`, as the attempt did.

The two functions are near twins, so over the whole range git pairs the second attempt with the first file. No name was changed: the names in the pairs belong to different files and only label bytes that neither body reads.
