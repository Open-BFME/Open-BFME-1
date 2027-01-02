"""Exercise the actual Nox memory wrappers and LZH-Light decoder in both images."""
import random

from retail_component import DATA, diffexec, machines, uc, word

BOUND = "?LZHLCompressorCalcMaxBuf@@YAII@Z"
PACK = "?CompressMemory@@YA_NPAXH0AAH@Z"
UNPACK = "?DecompressMemory@@YA_NPAXH0AAH@Z"
CREATE = "?LZHLCreateDecompressor@@YAPAXXZ"
DECODE = "?LZHLDecompress@@YAHPAXPAEPAIPBE2@Z"
DESTROY = "?LZHLDestroyDecompressor@@YAXPAX@Z"
SRC, DST, LENGTH = DATA, DATA + 0x4000, DATA + 0x8000


def memory(vm, name, data, capacity):
    vm.write(SRC, data)
    vm.write(DST - 1, b"\xcc" * (capacity + 2))
    vm.write(LENGTH, word(capacity))
    ok = vm.call(name, SRC, len(data), DST, LENGTH) & 255
    length = vm.uint(LENGTH)
    assert length <= capacity and not vm.live
    assert vm.read(DST - 1, 1) == vm.read(DST + capacity, 1) == b"\xcc"
    assert vm.read(SRC, len(data)) == data
    return ok, length, vm.read(DST, capacity)


def decode(vm, stream, size):
    handle = vm.call(CREATE)
    vm.write(SRC, stream)
    vm.write(DST, b"\xcc" * (size + 16))
    vm.write(LENGTH, word(size + 16) + word(len(stream)))
    status = vm.call(DECODE, handle, DST, LENGTH, SRC, LENGTH + 4)
    vm.call(DESTROY, handle)
    assert not vm.live
    return status, vm.uint(LENGTH), vm.uint(LENGTH + 4), vm.read(DST, size + 16)


def test_lzhl_retail():
    # Match the native harness. Only the two runtime allocator slots from
    # symbols.csv are supplied here. Both images run their own new/delete.
    slots = {"___gameMemAllocPtr": 0x0130e9b4, "___gameMemFreePtr": 0x0130e9ac}
    retail, linked = machines("lzhl", (BOUND, PACK, UNPACK, CREATE, DECODE, DESTROY),
                              driver_data=slots)
    for vm in (retail, linked):
        # Constructors install a temporary x86 SEH frame at FS:[0].
        vm.mu.mem_map(0, 4096, uc.UC_PROT_READ | uc.UC_PROT_WRITE)
        vm.write(0, word(-1))
        for i, (slot, operation) in enumerate(zip(slots, ("malloc", "free"))):
            stub = diffexec.PHANTOM + 16 * i
            vm.services[stub] = "msvcr71.dll!" + operation
            vm.write(vm.entries[slot], word(stub))

    for name in (PACK, UNPACK):
        expected = memory(retail, name, b"abc", 32)
        assert memory(linked, name, b"abc", 32) == expected == (0, 32, b"\xcc" * 32)

    for data in (b"abcd", b"\0" * 256, b"abc" * 100, bytes(range(256)) * 2,
                 random.Random(1999).randbytes(513)):
        capacity = retail.call(BOUND, len(data))
        assert linked.call(BOUND, len(data)) == capacity
        expected = memory(retail, PACK, data, capacity)
        assert memory(linked, PACK, data, capacity) == expected
        ok, length, packed = expected
        assert ok and length >= 4
        stream = packed[:length]
        expected = memory(retail, UNPACK, stream, len(data))
        assert memory(linked, UNPACK, stream, len(data)) == expected == (1, len(data), data)

        # A buffered end symbol can leave the decoder returning false even
        # after writing all the data. Check both remaining counts as well.
        for suffix in (b"", b"\0"):
            expected = decode(retail, stream + suffix, len(data))
            assert decode(linked, stream + suffix, len(data)) == expected
            assert expected[-1] == data + b"\xcc" * 16
        assert retail.uint(0) == linked.uint(0) == 0xffffffff
