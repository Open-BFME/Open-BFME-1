# Eight functions take or return AsciiString

Their names carried BFMERetailAsciiString, a private copy of the string class that some files declare.
Retail exports the class itself: StringBase<char>'s constructors and releaseBuffer (exports.csv,
0x00888BC0, 0x00887B60, 0x00887940) are the bodies these functions call for that type, and AsciiString
derives from it without data of its own. Each function compiles to the same bytes with WWLib's
AsciiString. Only the type in the encoded name changes; what the functions are called does not.

- 0x0046F6F0: old name `?Rva0046F6F0SlashToDot@@YA?AVBFMERetailAsciiString@@PAX@Z`, new name `?Rva0046F6F0SlashToDot@@YA?AVAsciiString@@PAX@Z`
- 0x0046F800: old name `?bfmeDoBSD@@YA?AVBFMERetailAsciiString@@PAX@Z`, new name `?bfmeDoBSD@@YA?AVAsciiString@@PAX@Z`
- 0x00215270: old name `?bfmeGetBUE@BfmeThingBUE@@QAE?AVBFMERetailAsciiString@@XZ`, new name `?bfmeGetBUE@BfmeThingBUE@@QAE?AVAsciiString@@XZ`
- 0x006CCD30: old name `?bfmeSendCS@BfmeHostCS@@QAEXPAXVBFMERetailAsciiString@@0@Z`, new name `?bfmeSendCS@BfmeHostCS@@QAEXPAXVAsciiString@@0@Z`
- 0x005CB590: old name `?bfmeStopCW@ParticleSystemManager@@QAEXABVBFMERetailAsciiString@@@Z`, new name `?bfmeStopCW@ParticleSystemManager@@QAEXABVAsciiString@@@Z`
- 0x006F9C50: old name `?bfmeWriteCS@BfmeSinkCS@@QAEXPAXABVBFMERetailAsciiString@@0@Z`, new name `?bfmeWriteCS@BfmeSinkCS@@QAEXPAXABVAsciiString@@0@Z`
- 0x0076EB50: old name `?method@Rva0076EB50@@QAE?AVBFMERetailAsciiString@@H@Z`, new name `?method@Rva0076EB50@@QAE?AVAsciiString@@H@Z`
- 0x0069D240: old name `?rva0069D240RoomTypeName@MilesAudioManager@@QBE?AVBFMERetailAsciiString@@XZ`, new name `?rva0069D240RoomTypeName@MilesAudioManager@@QBE?AVAsciiString@@XZ`

## Callback registration calls the matched rows by their names

WindowManagerRegisterAptCallbacks0046FD40.cpp and AptPalantirResourceImageSlotConstructor.cpp called three
WindowManager members under invented names, bound by /alternatename. tools/ilt_oracle.py contradicts
them at the thunks they call:

- 0x00023083 -> 0x0046DA70: registerAptCallback(BannerAptCallbackHolder); the matched row is bindShown(Rva0050F8B0FunctorHolder)
- 0x00026328 -> 0x0046DE20: registerPalantirCallback(PalantirCallbackHolder); the matched row is registerAptCallback(AptMapPreviewFunctorHolder)
- 0x0003A0BC -> 0x0046DBC0: registerPalantirPlayerSide(PalantirPlayerSideHolder); the matched row is bindShownWithArg(Rva0050F920FunctorHolder)

The files now use the rows' names and holder types. The holders' own EA names are not known.
