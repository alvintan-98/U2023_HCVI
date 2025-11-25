#include <iostream>
extern "C" void staticFuncForUnitTest();

void func()
{
    staticFuncForUnitTest();
}
