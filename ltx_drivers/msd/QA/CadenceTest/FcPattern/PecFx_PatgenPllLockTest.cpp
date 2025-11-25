// | ------------------------------------------------------------------------ |
// |    Copyright (c) 2005 LTX Corporation.
// |    All Rights Reserved
// |
// | Checker Name : PecFxChecker
// |
// | Software Module Name: PecFx_PatgenPllLockTest.cpp   
// |    Called by:           PecFxChecker.cpp
// |
// | Software Modules Used: 
// |
// | Hardware Modules Used:     FX1 PEC-FX (956-1008-00)
// |                            
// |
// | Authors:   Bojan Rip
// |
// | Description:   This module sets Patgen CH PLL band to 10 dec and reads back PLL lock.
// |
// |                
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 
// |    02/16/2004      Initial revision                  Bojan Rip
// |
// | ------------------------------------------------------------------------ |

// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "PecFx_Common.h"

#ifdef WIN32
#    include "rdbu/reg_diagnostic.h" 
#endif

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void PecFx_PatgenPllLockTest() 
{ 
    char buff[1024];
	bool pass=true;
	int32 addr = 0;
	const EXPECTED_PLL_LOCK_VALUE = 0x4000050A;
    int value=0;
	ev_multi_int32 pin_mem_data;
    const int MAX_ERROR_COUNT=10; //maximum number of errors per sub test before test is stopped
    int error_count=0;

    MsdChannelIterator i(allSelectedPins);  // needed for pin lists
	
    sprintf(buff,"Pec_Fx Patgen PLL Lock Test START");
    TraceMessage(buff);
    
    //Sets PLL band to 10dec for all channel Patgens
    for (i.Start(); !i.Done(); i.Next())
    {   
        int32 channel_no = i.Pin().GetTCNum();
        if ((channel_no % 4)!=0)
            continue; //exit if not on a pin mod 4 channel since format 4 register
	    
        //Write PLL Band to 10
        fx1->WriteInt32Register(VXAMSU, i.Pin(), 0xC001000A); // sub reg 64

	    //Read Back Pll Lock
        pin_mem_data = fx1->ReadInt32Register(VXAMSU,i.Pin());

	    if (pin_mem_data[1] != EXPECTED_PLL_LOCK_VALUE)
            {
			    pass=false;
                sprintf(buff,"Patgen PLL lock ERROR pin %d = %x, expected %x", i.Pin().GetTCNum(),pin_mem_data[1], EXPECTED_PLL_LOCK_VALUE);
                TraceMessage(buff);
            }
    
    }
    	
	//WRITE OUT DLOG
    int a=0;
    if (pass==false)
    {
	    a=0;
        tester->SetFailed();
	    sprintf (buff, "PecFx_PatgenPllLockTest FAILED");
        tester->DLog(AUTONUM, buff, a, U_INT);
    }
    else
    {
        a=1;
        sprintf (buff, "PecFx_PatgenPllLockTest PASSED");
        tester->DLog(AUTONUM, buff, a, U_INT);
    }

	
    sprintf(buff,"Pec_Fx Patgen PLL Lock Test DONE");
    TraceMessage(buff);
    pass=true;
}