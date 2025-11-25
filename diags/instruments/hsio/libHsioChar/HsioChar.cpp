
// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include <iostream>
#include "LbSupport.h"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "stdio.h"
#include "Pgid.hxx"
#include "XS_Utilities.h"  //for XS_VerifyPinGroup
#include "rtts_stubs.h"

#include "dev/UTLDriver.h"

using namespace std;

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

CCV_STATE HSIO_ACFunc_Common_Test(const string & testType);

extern "C" TESTAPP_API CCV_STATE Lb_Installed() 
{
    if (tester->IsEmulating())
    {
        return CCV_NOT_RUN;
    }

    DcvLoadboardInterface::Initialize();
    DcvLoadboardInterface::AskForLoadboard(LB_EX_FVLB2);

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_Init() 
{
    int intPgid = DiagSupportLib::GetTaskTestPins() ;
    if ( intPgid != -1 )
    {
        EV_Pgid pg ;
        pg = ( EV_Pgid ) intPgid ;
        XS_VerifyPinGroup(pg);
        tr_write_int (BVSFTP, pg, 0x0, 0); // 0 volt for vshipt p
        tr_write_int (BVSFTN, pg, 0x0, 0); // 0 volt for vshipt n

    }

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    dvrMgr->GetDriver("hsio")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_Cleanup() 
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    dvrMgr->GetDriver("hsio")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_ACFunc_Basic() 
{
    return HSIO_ACFunc_Common_Test("basic");
}

extern "C" TESTAPP_API CCV_STATE HSIO_Char_Transmitter() 
{
    return HSIO_ACFunc_Common_Test("transmitter");
}

extern "C" TESTAPP_API CCV_STATE HSIO_AC_Receiver() 
{
    return HSIO_ACFunc_Common_Test("receiver");
}
