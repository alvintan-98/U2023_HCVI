#include <MtStack.h>
#include <BIFGroupSupport.h>
#include "UnisonInclude.h"
#include "vector"
#include "UTLErrorHandlerSA.hxx"
#include "UnisonErrors.h"

void ExecuteTaskThread::operator()(UTL_MT_StackS & stack)
{
    std::pair<bool,UTL::ArrayOfBasicVar *> & result = _sites[stack.GetSite()];
    ProtectThreadAPIContext _ctx;
    result.first = _task (_instance, *result.second);
}


void ProduceProtectThreadError()
{
     UTL_ReportError( UTL_ERR_INVALID_CONTEXT,
                      "Attempt to make an invalid call inside a multisite BIF.",
                      NULL, __FILE__, __LINE__ );
}
