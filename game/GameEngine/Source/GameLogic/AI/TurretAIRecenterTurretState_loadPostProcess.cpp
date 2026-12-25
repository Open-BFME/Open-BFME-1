// cl: /DNDEBUG /MD /EHsc
// TurretAIRecenterTurretState::loadPostProcess, retail 0x0018DAC0: slot 1 of TurretAIRecenterTurretState's vftable
// 0x0109bdc0, BFME's Snapshot loadPostProcess slot. The retail body is a lone
// ret; Zero Hour declares the method protected.
class TurretAIRecenterTurretState
{
	friend void forceTurretAIRecenterTurretStateLoadPostProcess(TurretAIRecenterTurretState *object);
protected:
	virtual void loadPostProcess(void);
};

// ?loadPostProcess@TurretAIRecenterTurretState@@MAEXXZ
// Select-any COMDAT: a strong definition would collide in the link with the
// inline copy in TurretAI.cpp.
inline __declspec(noinline) void TurretAIRecenterTurretState::loadPostProcess(void)
{
}  // end loadPostProcess

// ?forceTurretAIRecenterTurretStateLoadPostProcess@@YAXPAVTurretAIRecenterTurretState@@@Z absent-from-retail
void forceTurretAIRecenterTurretStateLoadPostProcess(TurretAIRecenterTurretState *object)
{
	object->TurretAIRecenterTurretState::loadPostProcess();
}
