# 0 "testFiles/symbolCollision1.cpp"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/usr/include/stdc-predef.h" 1 3 4
# 0 "<command-line>" 2
# 1 "testFiles/symbolCollision1.cpp"
class SymbolCollisionTest1
{
    public:
        static void SymbolCollision();
};

void SymbolCollisionTest1::SymbolCollision() {}

static const char * __attribute__((used)) UTL_UnisonVersion = "UTL_UnisonVersion 2023.6";



// Function pointers
// 223
auto MID_UFP_SymbolCollision_14514397066431101373_5396674196722580111 __attribute__((unused)) = static_cast<void(*)() >(&SymbolCollisionTest1::SymbolCollision);



