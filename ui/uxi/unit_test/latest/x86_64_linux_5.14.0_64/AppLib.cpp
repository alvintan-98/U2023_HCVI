#include <Unison.h>
#include <unistd.h>

void SetAdapterBoard(const StringS board)
{
    Adapterboard AdapterObject = Adapterboard::Find(board);
    if (AdapterObject.Valid()) {
        TestProg.SetActiveAdapterboard(AdapterObject);
    }
    RunTime.RegisterBreakpoint("MyBreak");
}
void ThrowFatalError()
{
    ERR.ReportError(UTL::ERR_INTERNAL, "Fatal test", IntS(60), SITE_1, UTL_VOID);
}

void BreakHere()
{
    RunTime.Breakpoint("MyBreak", "My Breakpoint");
}