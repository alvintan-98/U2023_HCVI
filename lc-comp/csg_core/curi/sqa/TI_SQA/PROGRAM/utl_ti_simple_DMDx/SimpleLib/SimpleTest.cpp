#include <Unison.h>
#include <iomanip>

TMResultM SimpleTest()
{
    IntS jim(5);
    RunTime.Breakpoint("SomeBreak","Some message");
    usleep(500000);
    return TM_PASS;
}

TMResultM SimpleTest2()
{
    return TM_PASS;
}



