# SidesList::addMusicScriptReference (0x0019FF20)

Retail 0x0019FF20 is 693 bytes. `ilt_oracle` CONFIRMS `?addMusicScriptReference@SidesList@@QAEXXZ` (exact, p_false 9.8e-4). The name is BFME 2's (e2e999599, `Code/GameEngine/Source/GameLogic/Map/SidesListDataChunks.cpp`, matched there at 0x0032FD8E). The ILT verdict is the independent BFME 1 evidence for it. The bank's `?rva0019FF20@Rva001A0320Owner@@QAEXXZ` and the dump name are contradicted.

The body reads the audio settings through `TheAudio`: virtual slot 72, then the string at +0x74. The global keeps its recorded declaration, `?TheAudio@@3PAVAudioManager@@A`. The real AudioManager header has an incompatible virtual layout, so the slot read uses an address-named view, `Rva0019FF20AudioSlots`. It replaces the bank's private `class AudioManager`, whose layout was invented and is not BFME 1's class.
