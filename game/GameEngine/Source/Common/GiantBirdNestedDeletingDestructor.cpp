// cl: /DNDEBUG /MD /EHsc
// Scalar wrapper 0x002C2400 calls GiantBirdNested::~GiantBirdNested through ILT 0x000357A6.

// Declared only: GiantBirdAIUpdateDestructorThunk.cpp defines these slots.
class __declspec(novtable) GiantBirdNestedBase
{
public:
	virtual ~GiantBirdNestedBase();
	virtual void table4Slot01() = 0;
	virtual void table4Slot02() = 0;
};

class GiantBirdNested : public GiantBirdNestedBase
{
public:
	virtual ~GiantBirdNested();
	virtual void table4Slot01();
	virtual void table4Slot02();
	virtual void table4Slot03();
	virtual void table4Slot04();
	virtual void table4Slot05();
	virtual void table4Slot06();
};

void Force_GiantBirdNested_Deleting_Destructor()
{
	GiantBirdNested value;
}
