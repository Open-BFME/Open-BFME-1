#ifndef RVA008D2130_LIST_H
#define RVA008D2130_LIST_H

class BfmeThingBE;
class Rva0089C860State;

// Embedded at +0x24 of the sprite counter. The merge reads the state
// pointer, and the frame replay code writes the following frame index.
struct Rva008D2130List
{
	BfmeThingBE *getState008BD690();
	void setState008BD6A0(BfmeThingBE *state);
	void rva008BDE60(BfmeThingBE *incoming, Rva0089C860State *temporary, Rva0089C860State *names);

	BfmeThingBE *m_state;
	int m_04;
};

#endif
