"""Compare zlib 1.1.4 streams byte for byte and cross-check with host zlib."""
import random
import zlib

from retail_component import DATA, machines, word

API = ("_adler32", "_compress", "_compress2", "_uncompress", "_zlibVersion", "_zError")
SRC, DST, LENGTH = DATA, DATA + 0x4000, DATA + 0x8000


def transform(vm, name, data, capacity, *args):
    vm.write(SRC, data)
    vm.write(DST - 1, b"\xa5" * (capacity + 2))
    vm.write(LENGTH, word(capacity))
    status = vm.call(name, DST, LENGTH, SRC, len(data), *args)
    length = vm.uint(LENGTH)
    assert length <= capacity and not vm.live
    assert vm.read(DST - 1, 1) == vm.read(DST + capacity, 1) == b"\xa5"
    assert vm.read(SRC, len(data)) == data
    return status, length, vm.read(DST, capacity)


def test_zlib_retail():
    retail, linked = machines("zlib", API)
    for name, args in [("_zlibVersion", ())] + [("_zError", (i,)) for i in range(-6, 3)]:
        assert retail.string(retail.call(name, *args)) == linked.string(linked.call(name, *args))
    rng = random.Random(114)
    for data in (b"", b"\0", b"abc\0def" * 100, bytes(range(256)) * 3, rng.randbytes(5553)):
        for vm in (retail, linked):
            vm.write(SRC, data)
            assert vm.call("_adler32", 1, SRC, len(data)) == zlib.adler32(data)
        for level in (None, 0, 1, 9):
            args = ("_compress", data, len(data) + 128) if level is None else (
                "_compress2", data, len(data) + 128, level)
            expected = transform(retail, *args)
            assert transform(linked, *args) == expected
            status, length, output = expected
            assert status == 0 and zlib.decompress(output[:length]) == data
            decode = ("_uncompress", output[:length], len(data) + 1)
            expected = transform(retail, *decode)
            assert transform(linked, *decode) == expected
            assert expected[:2] == (0, len(data)) and expected[2][:len(data)] == data

    for args in (("_compress", b"data", 1), ("_compress2", b"data", 32, 10),
                 ("_uncompress", b"bad", 32), ("_uncompress", zlib.compress(b"data"), 2)):
        expected = transform(retail, *args)
        assert expected[0] & 0x80000000
        assert transform(linked, *args) == expected
