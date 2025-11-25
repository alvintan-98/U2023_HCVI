#include "TestToolInterface.h"

TestToolInterface::TestToolInterface()
{
    std::string testerName = (getenv("LTX_TESTER") ? getenv("LTX_TESTER") : "");
    server = new LTXC::Uipc::RemoteServer(testerName, "UtlProgramServer");
    basicVarCom = new LTXC::Uipc::SVs::BasicVarCom(*server, "TestToolDebugSession");
}

TestToolInterface::~TestToolInterface()
{
    delete(basicVarCom);
    delete(server);
}


TestToolInterface& TestToolInterface::instance()
{
    static TestToolInterface * ptr = NULL;
    if(!ptr) ptr = new TestToolInterface();
    return *ptr;
}
