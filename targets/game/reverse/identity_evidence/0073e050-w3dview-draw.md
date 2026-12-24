# W3DView::draw at 0x0073E050 and the 2D scene render at 0x00711A80

`?draw@W3DView@@UAEXXZ` is reached through ILT 0x0002BD5A from slot 12 of the
SubsystemInterface table 0x01121764 (subobject at +0xFC). The thunk order
confirms the name exactly.

The last call of the body, at +0x13FC, loads ECX from 0x012F805C
(`W3DDisplay::m_2DScene`), pushes the view's second camera (+0x10C of the view)
and calls ILT 0x0000870B, which jumps to 0x00711A80. The matching call for the
3D scene loads ECX from `W3DDisplay::m_3DScene`, pushes the first camera and
goes through ILT 0x0003CB23 to 0x007118F0. Zero Hour's W3DView::draw ends with
`W3DDisplay::m_2DScene->doRender( m_2DCamera )`, and both bodies sit in
W3DScene.cpp's address run. The thunk order confirms both names exactly
(p_false 1.24e-03 for the 2D scene and 3.91e-04 for the 3D scene).
`?run@Rva00711A80@@QAEXPAX@Z` was an address-derived placeholder.

pin-identity-override: ?doRender@RTS2DScene@@QAEXPAVCameraClass@@@Z 0x0000870B caller=0x0073E050 receiver is W3DDisplay::m_2DScene and the argument is the 2D camera; the thunk order confirms the name exactly
