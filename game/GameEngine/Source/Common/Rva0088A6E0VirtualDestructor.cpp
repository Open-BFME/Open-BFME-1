// cl: /DNDEBUG /MD /EHa /Oy-

// The table retail stores at 0x01133034 has three slots: the scalar deleting
// destructor 0x00889250 (Rva00889250Deleting) and two _purecall entries.
// y: the shared scalar deleting destructor keeps retail's frameless 31 bytes.
#pragma optimize("y", on)
class Rva00889250Deleting
{
public:
    virtual ~Rva00889250Deleting(void) {}
    Rva00889250Deleting(void) throw() {}
    virtual void anchor04(void) = 0;
    virtual void Delete(void) = 0;
};
#pragma optimize("", on)

class Rva0088A6E0Virtual : public Rva00889250Deleting
{
public:
    explicit Rva0088A6E0Virtual(void) throw() {}
    virtual void anchor04(void) {}
    virtual void Delete(void) { this->~Rva0088A6E0Virtual(); }
};

Rva00889250Deleting *Rva0088A6E0Create(void)
{
    return new Rva0088A6E0Virtual();
}
