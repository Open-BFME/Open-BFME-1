// cl: /DNDEBUG /DWIN32 /MD /D_STLP_USE_STATIC_LIB /EHsc-
// stlport
// ScriptEngine::adjustToppleDirection(Object *, Coord3D *), retail 0x0034DC50,
// 198 bytes.

#define _STLP_NO_EXCEPTIONS 1
#include "../../../Include/Common/ScalarTypes.h"




struct Coord3D
{
	Real x;
	Real y;
	Real z;

	void normalize(void) throw();
};

struct BfmeAsciiStringData
{
	Int m_refCount;
	UnsignedShort m_len;
	UnsignedShort m_numCharsAllocated;
};

template <class T> class StringBase
{
	friend class AsciiString;

	private:
	StringBase(const StringBase &);
	~StringBase();
	void releaseBuffer();
public:
	int compare(const StringBase<T> &other) const throw();	// 0x0005FEB0 (ILT 0x000220C5)
};

class AsciiString
{
public:
	AsciiString(const AsciiString &that)
	{
		((StringBase<char> *)this)->StringBase<char>::StringBase(
			*(const StringBase<char> *)&that);
	}
	~AsciiString()
	{
		((StringBase<char> *)this)->releaseBuffer();
	}

	Int compare(const AsciiString &right) const throw()	// retail calls StringBase<char>::compare (0x0005FEB0)
	{
		return reinterpret_cast<const StringBase<char> *>(this)->compare(*reinterpret_cast<const StringBase<char> *>(&right));
	}

public:
	BfmeAsciiStringData *m_data;
};


class Object
{
public:
	const AsciiString &getName(void) const
	{
		return m_name;
	}

	char m_pad000[0x38];
	Coord3D m_position;
	char m_pad044[0x40];
	AsciiString m_name;
};

struct ToppleDirectionNode
{
	ToppleDirectionNode *next;
	ToppleDirectionNode *previous;
	AsciiString objectName;
	Coord3D direction;
};

class ScriptEngine
{
public:
	virtual void adjustToppleDirection(Object *object, Coord3D *direction);

private:
	char m_slice_pad[0x175F0];
	ToppleDirectionNode *m_toppleDirections;
};

// ?adjustToppleDirection@ScriptEngine@@UAEXPAVObject@@PAUCoord3D@@@Z
void ScriptEngine::adjustToppleDirection(Object *object, Coord3D *direction)
{
	ScriptEngine *engine = this;
	AsciiString objectName = object->getName();
	if ((objectName.m_data == 0 || objectName.m_data->m_len == 0) || !direction) {
		return;
	}

	ToppleDirectionNode *head = engine->m_toppleDirections;
	ToppleDirectionNode *it = head->next;
	while (it != head) {
		if (it->objectName.compare(objectName) == 0) {
			*direction = it->direction;
			direction->x -= object->m_position.x;
			direction->y -= object->m_position.y;
			direction->z -= object->m_position.z;
			direction->normalize();
			return;
		}
		it = it->next;
	}
}
