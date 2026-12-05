import ctypes

_testLib = ctypes.CDLL('./Kalman/test.so')

class foo(ctypes.Structure):
    _fields_=[
        ('c', ctypes.c_int)
    ]

foo_ = foo()

_testLib.add.argtypes = (ctypes.c_int, ctypes.c_int, ctypes.POINTER(foo))

def test():
    _testLib.add(1,2, ctypes.byref(foo_))
    print("1 + 2 = ", foo_.c)


if __name__ == "__main__":
    test()