# Method name of the quad draw at RVA 0x005F5570

The body is slot 4 of vtable 0x01111E2C, which the matched QuadDrawModule
factory installs, so the class is FXParticleSystem::QuadDrawModule. The attempt
file called the method `slot4`, after its position in that vtable. No retail
string or caller gives a name, and the thunk table (tools/ilt_oracle.py) rejects
the plain guess `render`. The converted file therefore keeps the address in the
method name, as the other modules of this namespace do
(for example `Rva005FA450Draw` in PointEmissionDraw.cpp).
