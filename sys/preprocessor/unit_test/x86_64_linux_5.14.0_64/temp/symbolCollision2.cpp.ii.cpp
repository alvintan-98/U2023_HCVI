# 0 "testFiles/symbolCollision2.cpp"
# 0 "<built-in>"
# 0 "<command-line>"
# 1 "/usr/include/stdc-predef.h" 1 3 4
# 0 "<command-line>" 2
# 1 "testFiles/symbolCollision2.cpp"
class SymbolCollisionTest2
{
    public:
        static void SymbolCollision();
};

void SymbolCollisionTest2::SymbolCollision() {}

static const char * __attribute__((used)) UTL_UnisonVersion = "UTL_UnisonVersion 2023.6";



// Function pointers
// 223
auto MID_UFP_SymbolCollision_1936159260224078893_9823444732669700445 __attribute__((unused)) = static_cast<void(*)() >(&SymbolCollisionTest2::SymbolCollision);



