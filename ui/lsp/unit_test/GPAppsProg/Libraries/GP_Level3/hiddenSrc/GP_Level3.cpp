#include "GP_Level3.h"

L3Struct::L3Struct():
myInt1(1), myInt2(2),
myFloat(1.3mV),
myDouble(1nV),
myLongInt(-199),
myShort(-3),
myUnsigned(18),
mySigned(-7),
myLongDouble(11223344),

myFloatS(9.99pF),
myFloatM(10mA),
myFloatM1D(6, 10.0),
myFloatM2D(1, 2, 3.0)
{}

void L3Struct::SomeL3StructFunc() {};
