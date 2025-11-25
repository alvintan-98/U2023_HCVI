#include "CscDmd.h"
#include "CSCTstExecIMAEcho.h"
#include "CSCTstExecReloadFixtureCal.h"
#include "CSCTstExecUtLog.h"

class CSCRegisterImaCmd
{
public:
    CSCRegisterImaCmd();
    ~CSCRegisterImaCmd(){};
};

static CSCRegisterImaCmd theInstance;

CSCRegisterImaCmd::CSCRegisterImaCmd()
{
    //create and register all new IMA commands here
    cscExec->Cmd()->create(new CSCTstExecIMAEcho);
    cscExec->Cmd()->create(new CSCTstExecReloadFixtureCal);
    cscExec->Cmd()->create(new CSCTstExecUtLog);
}

int user_command()
{
    return 0;
}
