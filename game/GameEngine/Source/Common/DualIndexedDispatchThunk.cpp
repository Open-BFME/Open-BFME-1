// PeerThreadClass::s_keys and s_values, eight entries each, defined in
// PeerThread.cpp.  The two-value form starts at the seventh entry.
extern "C" int __identifier("?s_keys@PeerThreadClass@@0PAPBDA")[8];
extern "C" int __identifier("?s_values@PeerThreadClass@@0PAPBDA")[8];
#define PEER_KEYS __identifier("?s_keys@PeerThreadClass@@0PAPBDA")
#define PEER_VALUES __identifier("?s_values@PeerThreadClass@@0PAPBDA")

extern void __cdecl dispatchIndexedValue(
    void *target,
    int index,
    void *value,
    int count,
    int *first,
    int *second);

struct DualIndexedDispatchThunk
{
    unsigned char padding[0x54];
    void *value;

    void dispatch(void *target);
    void dispatchSix(void *target);
};

// ?d_00643c10@@YAXXZ
void DualIndexedDispatchThunk::dispatch(void *target)
{
    dispatchIndexedValue(target, 1, value, 2, &PEER_KEYS[6], &PEER_VALUES[6]);
    dispatchIndexedValue(target, 2, value, 2, &PEER_KEYS[6], &PEER_VALUES[6]);
}

// ?d_00643bc0@@YAXXZ
void DualIndexedDispatchThunk::dispatchSix(void *target)
{
    dispatchIndexedValue(target, 1, value, 6, &PEER_KEYS[0], &PEER_VALUES[0]);
    dispatchIndexedValue(target, 2, value, 6, &PEER_KEYS[0], &PEER_VALUES[0]);
}
