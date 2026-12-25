# 0x0018D460 is TurretAI::stopRotOrPitchSound

Established from BFME 1: the 32-byte body asks the audio event embedded at
receiver+0x20 whether it is playing and, if so, passes its handle at +0x2C to
TheAudio's remove-event slot. TurretAI keeps m_turretRotOrPitchSound at +0x20
(TurretAIOwnerAndMachine.cpp, startRotOrPitchSound at 0x0018D390), and the
matched TurretAI::updateTurretAI calls this body on itself in the branch
opposite startRotOrPitchSound. symbols.csv already pinned the name here.

Carried from Zero Hour: the method name and its private access.
The previous row name BfmeA1023::bfmeGo1023A was a conversion placeholder.
