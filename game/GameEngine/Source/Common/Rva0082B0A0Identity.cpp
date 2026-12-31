// cl: /Od /Ob0 /DNDEBUG /DWIN32 /D_WINDOWS /MD /EHsc

class Rva0082B0A0Identity
{
public:
    Rva0082B0A0Identity *self();
    void touch();
};

class Rva0082B0E0Identity
{
public:
    Rva0082B0E0Identity *self();
    void touch();
};

class Rva0082B140Helpers
{
public:
    int firstValue(int value);
    int secondValue(int value);
    int maximumIndex();
    int alternateMaximumIndex();
    void ignoreValue(int value);
    int upperWord();
    bool wordsEqual();

private:
    int m_lowerWord;
    int m_upperWord;
};

void Rva0082B140Helpers::ignoreValue(int)
{
}

class Rva0082B1D0PointerRange
{
public:
    int *firstPointer();
    int *alternateFirstPointer();
    int *lastElement();
    int *alternateLastElement();
    int *elementAt(int index);
    int *alternateElementAt(int index);

private:
    int *m_first;
    int *m_end;
};

class Rva0082B060Identity
{
public:
    Rva0082B060Identity *self();
    void touch();
};

class Rva0082B000Helpers
{
public:
    int firstValue(int value);
};

class Rva0082BFC0Identity
{
public:
    Rva0082BFC0Identity *self();
};

class Rva0082B010Fail
{
public:
	int fail();
};
