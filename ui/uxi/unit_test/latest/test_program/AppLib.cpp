#include <Unison.h>
#include <unistd.h>

void TestFuncErrors(const StringS par)
{
    std::cout << "TestFuncErrors" << std::endl;
    ERR.ReportError(UTL::ERR_GENERIC_ADVISORY, "Advisory test", IntS(10), SITE_1, UTL_VOID);
    
    ERR.ReportError(UTL::ERR_GENERIC_WARNING, "Warning test", IntS(20), SITE_1, UTL_VOID);

    // ErrorTool shows 5 buttons: Yes, No, Yes To All, No To All, Reset
    ERR.ReportError(UTL::ERR_GENERIC_YES_NO_DIALOG, "YesNo test", IntS(30), SITE_1, UTL_VOID);

    // ErrorTool shows 1 button: Acknowledge
    ERR.ReportError(UTL::ERR_GENERIC_OK_DIALOG, "OK test", IntS(40), SITE_1, UTL_VOID);

    ERR.ReportError(UTL::ERR_GENERIC_CRITICAL, "Critical test", IntS(50), SITE_1, UTL_VOID);
    
}

void TestFuncFatal(const StringS par)
{
    std::cout << "TestFuncFatal" << std::endl;

    // ErrorTool shows 1 button: Reset
    ERR.ReportError(UTL::ERR_INTERNAL, "Fatal test", IntS(60), SITE_1, UTL_VOID);
}