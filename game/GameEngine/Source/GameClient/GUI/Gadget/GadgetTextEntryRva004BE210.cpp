// cl: /DNDEBUG /MD /EHsc
// Retail 0x004BE210, 242 bytes: move a text entry gadget's cursor and scroll the
// text so that the cursor and a few characters around it stay visible. The ILT
// order contradicts the plain name GadgetTextEntrySetCursorPosition, so the name
// carries the address.
// The DisplayString vtable offsets below are the retail slots used by this body.
typedef unsigned char Byte;
typedef unsigned int UnsignedInt;
typedef int Int;
class GameWindow
{
public:
    void *winGetUserData();
    int winGetSize(Int *width, Int *height);
};
class DisplayString
{
public:
    virtual void slot00();                 // +0x00
    virtual void setText();                // +0x04
    virtual void *getText();               // +0x08
    virtual Int getTextLength();            // +0x0c
    virtual void slot10();
    virtual void slot14();
    virtual void slot18();
    virtual void slot1c();
    virtual void slot20();
    virtual void slot24();
    virtual void slot28();
    virtual void slot2c();
    virtual void slot30();
    virtual void slot34();
    virtual void slot38();
    virtual void slot3c();
    virtual Int getWidth(Int charPos);      // +0x40
};
struct BfmeEntryDataForCursor
{
    DisplayString *text;                    // +0x00
    void *secretTextDisplay;                // +0x04
    void *constructText;                    // +0x08
    UnsignedInt flags;                      // +0x0c
    short maxTextLen;                       // +0x10
    Byte receivedUnichar;                   // +0x12
    Byte drawTextFromStart;                 // +0x13
    Byte padding14[8];
    unsigned short charPos;                 // +0x1c
    unsigned short conCharPos;              // +0x1e
    Byte padding20[4];
    UnsignedInt visibleStart;               // +0x24
};

// Width of the text between the first visible character and the cursor.
static inline Int visibleWidth(DisplayString *const &text, const BfmeEntryDataForCursor &entry)
{
    return text->getWidth(entry.charPos) - text->getWidth((Int)entry.visibleStart);
}

void __cdecl GadgetTextEntrySetCursorPositionRva004BE210(GameWindow *window, UnsignedInt position)
{
    BfmeEntryDataForCursor *entry =
        (BfmeEntryDataForCursor *)window->winGetUserData();
    unsigned short cursor = (unsigned short)position;
    entry->charPos = cursor;

    // Retail compares the zero-extended cursor against the unsigned start.
    if ((UnsignedInt)cursor < entry->visibleStart) {
        entry->visibleStart = cursor < 5 ? 0 : (UnsignedInt)(cursor - 5);
        return;
    }

    // The consumed cursor parameter becomes the signed width scratch slot.
    Int &width = reinterpret_cast<Int &>(position);
    Int height;
    window->winGetSize(&width, &height);
    if (width > 8)
        width -= 8;

    if (visibleWidth(entry->text, *entry) <= width)
        return;

    Int length = entry->text->getTextLength();
    Int cursorPlusFive = (Int)entry->charPos + 5;
    const Int &measurementEnd = cursorPlusFive < length ? cursorPlusFive : length;
    Int endWidth = entry->text->getWidth(measurementEnd);
    while (endWidth - entry->text->getWidth((Int)entry->visibleStart) > width) {
        ++entry->visibleStart;
    }
}
