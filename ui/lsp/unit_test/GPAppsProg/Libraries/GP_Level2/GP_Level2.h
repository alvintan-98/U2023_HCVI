#include "GP_Level3.h"

class L2SubClass {
public:
    L2SubClass();
    ~L2SubClass();

    L3Struct Level3Struct;
    mutable int mutint;
    
    void SomeL2Func();
};
