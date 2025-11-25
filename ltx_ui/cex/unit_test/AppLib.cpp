#include <Unison.h>
#include <unistd.h>

void TestFuncFatal(const BoolS exec)
{
    if (exec)
    {
        // ErrorTool shows 1 button: Reset
        ERR.ReportError(UTL::ERR_INTERNAL, "Fatal test", IntS(60), SITE_1, UTL_VOID);
    }
}


TMResultM MyTest(LimitStruct ls)
{
    return DLOG.ValueLS(IntM(1), ls);
}
