
// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include <iostream>
#include "LbSupport.h"
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
#include "hsioRegistry_vrf.hxx"
#include "HsioDcvLibrary.hxx"
#include "XS_Utilities.h"  //for XS_VerifyPinGroup
#include "HsioVerify.h"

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
    CCV_STATE NoLB_Function_Caller(DCV_CALL_FUNCION hsio_funcion)
    {
      // Skipping the check of the loadBoard until the loadBoard interface is supported for Phx.  
      if ((!tester->IsEmulating()) && (!isPhxTH()))
        {
            LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();
            if (lbType != LB_NONE)
                return CCV_NOT_RUN; // To run this testes no loadboard needed.
        }
      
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

    // will call FVLB2 loadbord needed test
    CCV_STATE FVLB2_Function_Caller(DCV_CALL_FUNCION hsio_funcion)
    {
		if (tester->IsEmulating())
        {
             return CCV_NOT_RUN;
        }
      // Skipping the check of the loadBoard until the loadBoard interface is supported for Phx.  
    if (!isPhxTH()){
	LB_TYPE lbType = DcvLoadboardInterface::GetLoadboardType();

        if (lbType == LB_NONE)
            return CCV_NOT_RUN; // Not to run this test if any loadboard is not installed

        if (lbType != LB_EX_FVLB2)
        {
            char buff[128];
            sprintf (buff," LB_EX_FVLB2 (974-1075) LoadBoard required.  Skipping the LoopBack Functional tests " );
            tester->DLogTestMessage(1, "\n#*#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
            tester->DLogTestMessage(1, buff);
            tester->DLogTestMessage(1, "#*#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*#*#*#*#*#*#*#*#**#*#*#*#*");
            //The LoadBoard detected is not correct .
			if ( getenv("BYPASS_LB_FVLB2_REQUEST") == NULL ) 
				DcvLoadboardInterface::AskForLoadboard(LB_EX_FVLB2);
        }
    }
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
		XS_VerifyPinGroup(pg);
		tr_write_int(BPEST, pg, 0x3000, 0 ) ; //override dut_site_on being off
        
        return hsio_funcion(intPgid);
    }
    
}

extern "C" TESTAPP_API CCV_STATE Lb_Init() 
{
    if (tester->IsEmulating())
    {
        return CCV_NOT_RUN;
    }

    DcvLoadboardInterface::Initialize();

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
    dcv_load_hsio_cal (FALSE); //true gets default cal
    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_Cleanup() 
{
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    dvrMgr->GetDriver("hsio")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);

    return CCV_PASSED;
}

extern "C" TESTAPP_API CCV_STATE HSIO_AdcTransfer() 
{
    return NoLB_Function_Caller(HSIO_AdcTransfer_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_Levels() 
{
    return NoLB_Function_Caller(HSIO_Levels_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_Ppmu_NoLB() 
{
    return NoLB_Function_Caller(HSIO_Ppmu_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_FunctionalLB_NoLB() 
{
    //Special params will be read from xml that will say
    // it is RlyLeakage test
    return NoLB_Function_Caller(HSIO_FunctionalLB_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_LVDSBusEyeVerify() 
{
    return NoLB_Function_Caller(HSIO_LVDSBusEyeVerify_Test);
}


CCV_STATE HSIO_BIBBFaultAlarm_Vrf(int intPgid)
{
    return HSIO_BIBBFaultAlarm_Test (intPgid, localHsioRegistry_vrf);
}

extern "C" TESTAPP_API CCV_STATE HSIO_BIBBFaultAlarm() 
{
    return NoLB_Function_Caller(HSIO_BIBBFaultAlarm_Vrf);
}

// now FVLB2 test's

// This test will be called from inhouse flaw
extern "C" TESTAPP_API CCV_STATE HSIO_BIBBFaultAlarm_FVLB2() 
{
    return FVLB2_Function_Caller(HSIO_BIBBFaultAlarm_Vrf);
}

extern "C" TESTAPP_API CCV_STATE HSIO_FunctionalLB_FVLB2() 
{
    //Special params will be read from xml.
    return FVLB2_Function_Caller(HSIO_FunctionalLB_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_MiscLoopBack() 
{
    //Special params will be read from xml.
    return FVLB2_Function_Caller(HSIO_MiscLoopBack_Test);
}

extern "C" TESTAPP_API CCV_STATE HSIO_Ppmu_FVLB2() 
{
    //Special params will be read from xml that will say
    // it is PpmuCornerVerify test
    return FVLB2_Function_Caller(HSIO_Ppmu_Test);
}

//This test is calling from in InHouse flow to ask FVLB2 Loadboard
extern "C" TESTAPP_API CCV_STATE FVLB2_Lb_Demand() 
{
    DcvLoadboardInterface::Initialize();
    DcvLoadboardInterface::AskForLoadboard(LB_EX_FVLB2);
    return CCV_PASSED;
}
