# LAN game options gadgets, 0x012F3C00

`LanGameGadgetState` was a stand-in struct laid over the unit's separate gadget
variables. `DeinitLanGameGadgets` (0x004CB010) clears, in this order, the words
at +0x00 +0x10 +0x0C +0x08 +0x04 +0x20, LANAPI's window pointer, then
+0x14 +0x18 +0x1C and the six arrays. That is Zero Hour's order: parent, emote,
select map, start, back, chat list box, chat entry, map display, map window.
Data rows already name buttonStart (0x012F3C08), buttonSelectMap (0x012F3C0C),
windowMap (0x012F3C1C), listboxChatWindowLanGame (0x012F3C20) and
comboBoxPlayer (0x012F3C24) there. With those variables the body compiles to
retail's 301 bytes, so the struct is gone and no type replaces it.
