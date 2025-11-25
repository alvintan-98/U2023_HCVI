
// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include <iostream>
#include "LbSupport.h"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "hsioRegistry_cal.hxx"
#include "HsioDcvLibrary.hxx"
#include "XS_Utilities.h"  //for XS_VerifyPinGroup
#include "HsioCal.h"

#include "dev/UTLDriver.h"

using namespace std;

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace 
{
    typedef CCV_STATE (*DCV_CALL_FUNCION)(int);

    // will call not loadbord needed test
    CCV_STATE NoLB_Test_Function_Caller(DCV_CALL_FUNCION hsio_funcion)
    {
        //DiagSupportLib can't have any enVision/UTL code in it so 
        //GetTaskTestPins returns an int. Here we need to cast the returned
        //int back into a Pgid
        int intPgid = DiagSupportLib::GetTaskTestPins() ;

        if ( intPgid == -1 )
        {
            cout << "DiagSupportLib::GetTaskTestPins() returns a -1 " << endl ;
            return CCV_NOT_RUN;
        }

		EV_Pgid pg ;
		pg = ( EV_Pgid ) intPgid ;
		XS_N_EVe_VerifyPinGroup(pg);
		tr_write_int(BPEST, pg, 0x3000, 0 ) ; //override dut_site_on being off

        return hsio_funcion(intPgid);
    }
}

// There are some Mandatory tasks that does not datalog anything, no status 
// gets stored in the PDB, and therefore SMC+ cannot calculate time since 
// last calibration, so SMC+ treats this instrument (or just this task) as
// "never calibrated," and displays the cal expired icon.
// The solution is to silently datalog a pass. 
void dlogPassing(void)
{
    // Get Slot of the board being tested
    std::vector<int> vSlot;
    DiagSupportLib::GetTargetLocation(vSlot);
    //Slot loop to set dlog pass
    for (unsigned int i = 0; i < vSlot.size(); ++ i) 
    {
        int slot = vSlot[i];
        DCV::GenericDlog::DLogPassMessage(slot,0,0,"",""); 
    }
}

extern "C" TESTAPP_API CCV_STATE Lb_Installed() 
{
    dlogPassing();
    if (tester->IsEmulating())
    {
        return CCV_NOT_RUN; // no loadBoard
    }

    DcvLoadboardInterface::Initialize();
    bool lb_presence = DcvLoadboardInterface::AskForLoadboard(LB_NONE);
    return lb_presence ? CCV_PASSED : CCV_FAILED;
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
    dcv_load_hsio_cal (TRUE); //true gets default cal
    dlogPassing();

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_Cleanup() 
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    dvrMgr->GetDriver("hsio")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    dlogPassing();

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_CalStruct() 
{
    return NoLB_Test_Function_Caller(HSIO_CalStruct_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_AdcTransfer() 
{
    return NoLB_Test_Function_Caller(HSIO_AdcTransfer_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_Ppmu() 
{
    return NoLB_Test_Function_Caller(HSIO_Ppmu_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_Levels() 
{
    return NoLB_Test_Function_Caller(HSIO_Levels_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_LVDSBusEyeCal() 
{
    return NoLB_Test_Function_Caller(HSIO_LVDSBusEyeCal_Test);
}

CCV_STATE HSIO_BIBBFaultAlarm_Cal(int intPgid)
{
    return HSIO_BIBBFaultAlarm_Test (intPgid, localHsioRegistry_cal);
}

extern "C" TESTAPP_API CCV_STATE HSIO_BIBBFaultAlarm() 
{
    return NoLB_Test_Function_Caller(HSIO_BIBBFaultAlarm_Cal);
}
