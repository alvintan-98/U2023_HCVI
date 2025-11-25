#pragma once
#include <string>

int myfunc1();

namespace MyNamespace
{
    class MyClass
    {
    public:
        struct MyStruct
        {
            void        method(int32_t x);
            void        method(std::string const & str, double y);
            std::string member1;
            int         member2;
        };
    };
}
