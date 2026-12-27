// init, reset and update of the subsystem GameEngine::init registers as
// TheSplineService: slots 1, 4 and 5 of vtable 0x01075AD8. Each is one `ret`.
class Rva0006B140TailDtor
{
public:
	virtual void init();
	virtual void reset();
	virtual void update();
};

void Rva0006B140TailDtor::init() {}
void Rva0006B140TailDtor::reset() {}
void Rva0006B140TailDtor::update() {}
