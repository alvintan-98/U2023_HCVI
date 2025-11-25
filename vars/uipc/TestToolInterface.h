#include "uipc/SVs.h"

struct TestToolInterface
{
    TestToolInterface();
    ~TestToolInterface();
    static TestToolInterface& instance();

    LTXC::Uipc::RemoteServer *server;
    LTXC::Uipc::SVs::BasicVarCom *basicVarCom;
};

