// cl: /DNDEBUG /MD /EHsc

class Module { public: virtual ~Module(); private: unsigned int m_storage[2]; };
class BehaviorModuleInterface { public: virtual void anchor(); };
extern "C" const void *__identifier("??_7BehaviorModule@@6BModule@@@")[];
extern "C" const void *__identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@")[];
class __declspec(novtable) BehaviorModuleView : public Module, public BehaviorModuleInterface
{
public:
	virtual ~BehaviorModuleView()
	{
		*(const void ***)this = __identifier("??_7BehaviorModule@@6BModule@@@");
		*(const void ***)((unsigned char *)this + sizeof(Module)) = __identifier("??_7BehaviorModule@@6BBehaviorModuleInterface@@@");
	}
};
class RunOffMapBehaviorInterface { public: virtual void anchor(); };
class RunOffMapBehavior : public BehaviorModuleView, public RunOffMapBehaviorInterface
{
public:
	static void forceDestructorEmission();
protected:
	virtual ~RunOffMapBehavior();
};

RunOffMapBehavior::~RunOffMapBehavior() {}

// ?forceDestructorEmission@RunOffMapBehavior@@SAXXZ absent-from-retail
void RunOffMapBehavior::forceDestructorEmission()
{
	// A local instance makes MSVC emit the protected scalar-deleting destructor.
	RunOffMapBehavior value;
}
