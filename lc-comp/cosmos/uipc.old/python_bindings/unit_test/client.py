import signal
signal.signal(signal.SIGINT, signal.SIG_DFL) # So we can Ctrl-C

import os
import sys

libDir = os.environ["CUSTOMER_DIR"] + "/lib64"
archName = os.environ["ARCH_NAME"]
sys.path.append(libDir)
sys.path.append(archName)

print(libDir)

import uipc
import pyalltypes

rs = uipc.RemoteServer("", "test")
allObj = pyalltypes.Demo.All(rs, "top")
serverObj = pyalltypes.UnitTest.Server(rs, "top")

c = pyalltypes.Demo.Color
m = pyalltypes.Demo.Map
os = pyalltypes.Demo.OuterStruct
ou = pyalltypes.Demo.OuterUnion
ist = pyalltypes.Demo.InnerStruct

print(allObj.echoBool(True))
print(allObj.echoChar(1))
print(allObj.echoByte(1))
print(allObj.echoShort(-1))
print(allObj.echoInt(-1))
print(allObj.echoLong(-1))
print(allObj.echoFloat(1.125))
print(allObj.echoDouble(1.125))
print(allObj.echoString("Hello"))
print(allObj.echoColor(c.Red))
print(allObj.echoMap(m(first=1, second="Hello")))
print(allObj.echoUshort(1))
print(allObj.echoUint(1))
print(allObj.echoUlong(1))
print(allObj.echoBoolArray([True, False]))
print(allObj.echoCharArray([1,2]))
print(allObj.echoByteArray([1,2]))
print(allObj.echoShortArray([-1, -2]))
print(allObj.echoIntArray([-1, -2]))
print(allObj.echoLongArray([-1, -2]))
print(allObj.echoFloatArray([1.125, 1.125]))
print(allObj.echoDoubleArray([1.125, 1.125]))
print(allObj.echoStringArray(["Hello", "World"]))
print(allObj.echoColorArray([c.Red, c.Green]))
print(allObj.echoMapArray([m(first=1, second="Hello"), m(first=2, second="World")]))
print(allObj.echoUshortArray([1,2]))
print(allObj.echoUintArray([1,2]))
print(allObj.echoUlongArray([1,2]))
print(allObj.echoIntArrayArray([[1,2],[3,4],[5,6]]))
print(allObj.echoColorArrayArray([[c.Red, c.Light_Blue], [c.Green, c.Red]]))
print(allObj.echoStructArray([os(nested=ist(ints=[1,2])), os(nested=ist(ints=[3,4]))]))
print(allObj.echoUnionArray([ou(), ou()]))

serverObj.shutdown()
