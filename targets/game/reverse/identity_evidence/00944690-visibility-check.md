# 0x00944690 is SimpleSceneClass::Visibility_Check

Old name: `?method@Rva00944690Scene@@UAEXPAVCameraClass@@@Z` (address-derived).
New name: `?Visibility_Check@SimpleSceneClass@@UAEXPAVCameraClass@@@Z`.

- `009446f0.md` proves the boundary (552 bytes) and that the function is slot 27 (+0x6C) of
  vftable 0x0113CF48, which the matched SimpleSceneClass constructor (0x00944940) installs.
  So the receiver class is SimpleSceneClass.
- The matched `SimpleSceneClass::Customized_Render` calls slot +0x6C with `&rinfo.Camera` before
  it draws the objects, exactly where upstream calls `Visibility_Check(&rinfo.Camera)`.
- The body takes one CameraClass pointer, tests `Is_Force_Visible` and the bounding sphere against
  the camera's frustum and sets the visibility of each object, as upstream's method does.
