// Retail 0x006EE520 publishes the manager's wide text to the word-wrap sink.
// cl: /DNDEBUG /MD /EHsc /O2 /Ob2

// stlport
#include "../../../Libraries/Source/VideoPlayer/SubTitle.h"

inline UnicodeString::~UnicodeString()
{
    ((StringBase<unsigned short> *)this)->releaseBuffer();
}

class Rva00435A40Sink
{
public:
	void publish(const StringBase<unsigned short> &text, unsigned int color);
};

class SubtitleSink : public Rva00435A40Sink
{
};

class Rva006EE520
{
public:
	void update(int frame);

private:
	char m_pad00[0x184];
	SubTitleManager *m_manager;
	SubtitleSink *m_sink;
};

void Rva006EE520::update(int frame)
{
	Rva006EE520 *self = this;
	SubTitleManager *manager = self->m_manager;
	if (!manager || !self->m_sink)
		return;

	unsigned int color;
	const int count = (int)manager->m_entries.size();
	for (int i = 0; i < count; ++i)
	{
		int startFrame = self->m_manager->GetStartFrame(i);
		if (self->m_manager->HasBeenDisplayed(i) || frame < startFrame)
			continue;

		self->m_sink->publish((const StringBase<unsigned short> &)self->m_manager->GetText(i),
			self->m_manager->GetColor(i));
		self->m_manager->SetDisplayedStats(i);
	}
}
