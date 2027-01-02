"""Compare Lua 4 stack, table and BFME-specific value semantics with retail."""
import struct

from retail_component import DATA, X, machines

API = ("_lua_open", "_lua_close", "_lua_dobuffer", "_lua_gettop", "_lua_settop", "_lua_type",
       "_lua_pushnumber", "_lua_pushnil", "_lua_pushboolean", "_lua_pushlstring",
       "_lua_tonumber", "_lua_tostring", "_lua_strlen", "_lua_pushvalue",
       "_lua_equal", "_lua_insert", "_lua_remove", "_lua_lessthan",
       "_Rva00990210Lookup", "_bfmeGoUPC", "_lua_rawgeti", "_lua_rawseti")


def observe(vm):
    state = vm.call("_lua_open", 64)
    assert state

    def call(op, *args):
        return vm.call("_lua_" + op, state, *args)

    def tags():
        return [call("type", i + 1) for i in range(call("gettop"))]

    assert call("gettop") == 0
    call("pushnil")
    call("pushboolean", 0)
    call("pushboolean", 1)
    for value in (-3.5, 0.0, 9.25):
        call("pushnumber", *struct.unpack("<II", struct.pack("<d", value)))
    assert tags() == [1, 6, 6, 2, 2, 2]
    assert [vm.call("_Rva00990210Lookup", state, i) for i in range(1, 7)] == [0, 0, 1, 1, 1, 1]
    results = [call("equal", 2, 3), call("lessthan", 4, -1), call("type", 7)]
    call("pushvalue", -1)
    call("insert", 1)
    results.append(call("equal", 1, -1))
    call("remove", -1)
    assert tags() == [2, 1, 6, 6, 2, 2]
    call("tonumber", 1)
    top = (vm.mu.reg_read(X.UC_X86_REG_FPSW) >> 11) & 7
    results.append(vm.mu.reg_read(X.UC_X86_REG_FP0 + top))

    call("settop", 0)
    vm.call("_bfmeGoUPC", state, 0)
    strings = (b"", b"embedded\0zero", bytes(range(256)), b"a" * 511)
    for key, value in enumerate(strings):
        vm.write(DATA, value + b"\0")
        call("pushlstring", DATA, len(value))
        call("rawseti", 1, key)
    assert tags() == [4]
    for key, value in enumerate(strings):
        call("rawgeti", 1, key)
        size = call("strlen", -1)
        got = vm.read(call("tostring", -1), size + 1)
        assert got == value + b"\0"
        results.append(got)
    call("rawgeti", 1, 99)
    assert tags() == [4, 3, 3, 3, 3, 1]
    # Execute a self-contained chunk without opening the game script library.
    call("settop", 0)
    chunk = b'local t = { key = "retail" } return t.key .. "-lua", nil'
    vm.write(DATA, chunk + b"\0")
    vm.write(DATA + 512, b"=component\0")
    assert call("dobuffer", DATA, len(chunk), DATA + 512) == 0
    assert tags() == [3, 1]
    assert vm.string(call("tostring", 1)) == b"retail-lua"
    call("close")
    assert not vm.live
    return results


def test_lua_retail():
    retail, linked = machines("lua", API)
    expected = observe(retail)
    assert observe(linked) == expected
    assert expected[1:4] == [1, 0xffffffff, 1]
    assert expected[4] == (0x9400000000000000, 0x4002)  # 9.25 in x87 extended precision
