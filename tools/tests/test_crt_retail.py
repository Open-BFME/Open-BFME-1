"""Differential checks for the static CRT runtime-check API, without WinMain."""
from retail_component import DATA, machines

GET_CALLBACK = "?_RTC_GetErrorFunc@@YAP6AHHPBDH00ZZPBX@Z"
API = (GET_CALLBACK, "__RTC_SetErrorFunc", "__RTC_NumErrors",
       "__RTC_GetErrDesc", "__RTC_SetErrorType")


def observe(vm):
    count = vm.call("__RTC_NumErrors")
    assert count == 4
    descriptions = []
    levels = []
    for index in (-1, *range(count), count, 0x7fffffff):
        address = vm.call("__RTC_GetErrDesc", index)
        descriptions.append(vm.string(address) if address else None)
        levels.append(vm.call("__RTC_SetErrorType", index, 10 + index))
    # Read back in reverse order to detect accidentally shared slots.
    previous = [vm.call("__RTC_SetErrorType", i, levels[i + 1]) for i in reversed(range(count))]
    callbacks = [vm.call(GET_CALLBACK, 0)]
    for pointer in (DATA, DATA + 16, 0):
        callbacks.append(vm.call("__RTC_SetErrorFunc", pointer))
        callbacks.append(vm.call(GET_CALLBACK, 0))
    return descriptions, levels, previous, callbacks


def test_crt_retail():
    retail, linked = machines("crt", API)
    expected = observe(retail)
    assert observe(linked) == expected
    descriptions, levels, previous, callbacks = expected
    assert descriptions[0] is descriptions[-1] is descriptions[-2] is None
    assert len(set(descriptions[1:5])) == 4 and all(descriptions[1:5])
    assert levels[0] == levels[-1] == levels[-2] == 0xffffffff
    assert previous == [13, 12, 11, 10]
    assert callbacks == [0, 0, DATA, DATA, DATA + 16, DATA + 16, 0]
