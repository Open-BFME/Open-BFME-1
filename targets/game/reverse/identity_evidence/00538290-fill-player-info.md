# 0x00538290 is AptOnlineCustomMatch::FillPlayerInfo, not copyCustomMatchListRow

Old name: `?copyCustomMatchListRow@@YGXPBUCustomMatchListSource@@PAUCustomMatchListRow@@@Z`
New name: `?FillPlayerInfo@AptOnlineCustomMatch@@AAEXPBVPeerResponse@@PAVPlayerInfo@@@Z`

The old name was a guess from the body alone.

- Retail's thunk table (`tools/ilt_oracle.py check`) contradicts the old name at
  0x00538290 and confirms the new one.
- `ea_evidence.csv` places 0x00538290 in EA's AptOnlineCustomMatch.cpp.
- Zero Hour's WOLLobbyMenu.cpp and WOLGameSetupMenu.cpp each have a static
  `fillPlayerInfo(const PeerResponse *resp, PlayerInfo *info)` that copies the
  same fields: nick, profileID, flags, wins, losses, locale, rankPoints, side and
  preorder. The body here reads them at their PeerResponse offsets.
- All six calls in AptOnlineCustomMatch::ProcessGameSpyResponses (0x00541480) go
  through ILT 0x00013507, load ECX with the screen and pass the response and a
  local PlayerInfo, which then goes to GameSpyInfo's updatePlayerInfo. Those are
  the player join, info, flags and leave cases of Zero Hour's switch.
