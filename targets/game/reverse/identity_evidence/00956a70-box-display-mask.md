# 0x00956A70: `BoxRenderObjClass::Set_Box_Display_Mask(int)`

`Rva00956A70::store` was an address name for a 10-byte setter.

- It writes its argument to 0x0134B20C. `dir32_addresses.csv` already gives that
  address to `BoxRenderObjClass::DisplayMask`, and boxrobj.cpp defines both the
  member and a setter for it with these exact bytes.
- 0x008FD350 is `E9 1B 97 05 00`, a jump to 0x00956A70, between WW3D's own small
  functions. ww3d.cpp defines `WW3D::Set_Collision_Box_Display_Mask(int)` as a
  single call to `BoxRenderObjClass::Set_Box_Display_Mask`.
- `W3DDisplay::init` (0x006ED5B0) calls 0x008FD350 with 0 straight after
  `WW3D::Set_Prelit_Mode`. Zero Hour's `W3DDisplay::init` makes the same two calls
  in that order: `Set_Prelit_Mode`, then `Set_Collision_Box_Display_Mask(0x00)`.
