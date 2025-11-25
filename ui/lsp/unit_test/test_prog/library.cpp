#include "library.h"

int myfunc1()
{
    std::string str = "Hello, world";
    return 0;
}

namespace MyNamespace
{
    void MyClass::MyStruct::method(int32_t x)
    {

    }
    void MyClass::MyStruct::method(std::string const & str, double y)
    {
        
    }
}
