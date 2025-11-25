// | ------------------------------------------------------------------------ |
// |	LTX Inc.
// |
// |	LTX Proprietary INFORMATION
// |
// |	Any use, reproduction, or transfer of this Source Code is strictly prohibited
// |    without the explicit written consent from LTX.
// |
// | Checker Name : PecFxChecker.cpp
// |
// | Software Module Name  : PecFxCommon.cpp	
// |	Called by:	 
// |
// | Software Modules Used :	
// |
// | Hardware Modules Used:		FX1 Pin Electronics Card (956-1008-00)
// |							
// |
// | Authors:	Craig Arnzen / Dave	Boudreau / Bojan Rip
// |
// | Description:	This module contains common functions for PEC FX checker.
// |
// | CURRENT VERSION:   2.5
// |
// | ----------------------------------------------------------------------------------- |
// | Revision History
// | 
// |	11/18/2004		Initial revision   C. Arnzen
// |     1/07/2005      Added SetPecOviRelays, SetPecOviVoltage, SetPecOviCurrent (RCE)
// |	 1/12/2005		Added Bojan's PEC Init  (RCE)
// |     1/20/2005      Modified init code (Bojan)
// |     2/13/2005      Modified init code (Bojan) to clear DCLs, etc.
// |     2/28/2005      Modified init code (Bojan) to turn on +5V_BP_SW on rev 01 FAB
// |     3/01/2005      Added SCLR reset code
// |     3/02/2005      Changed PELFCONF to _PELVCONF and PELVOFF to _PELVOFF to 
// |                    conform to new register naming
// |     3/04/2005      Modified CAL-DAC enable to turn on DOUT (Bojan)
// |     3/05/2005      Modified CAL-DAC enable for new BI Build (new CAL DAC is now default) (Bojan)
// |     3/08/2005      Clean-up (Bojan)
// |     3/16/2005      Setup system to use REFCLK board for 50MHz (10MHz reference off Backplane, default) (Bojan)
// |     3/18/2005      Added g_ccvStatus = CCV_PASSED; to beginning of test (bojan)
// |     3/18/2005      Added TraceMessagePecFx custom function (Bojan)
// |     3/21/2005      Added SetDacOffsetGain function and call from PecFx_Initialize
// |     3/22/2005      Changed gain to 0xE665 (=0.9000dec)
// | ----------------------------------------------------------------------------------- |


#include "StdAfx.h"
#include "TestExecApi.h"
#include "PecFx_Common.h"
#include "FX1/EVm_Iterator.h"  // #include for the iterator is in the Pecfx_common.h
//#include "rdbu/reg_diagnostic.h"  // #include for the iterator is in the Pecfx_common.h

//extern UINT g_slot;

//*
//*********************************************************************************************************
//***	Common Utilities / Function Definitions
//*********************************************************************************************************
//*


void PecFx_Initialize() 
{
////----------------------------INITIALIZATION START------------------------------
	g_ccvStatus = CCV_PASSED;
    char buff[1024];
    MsdChannelIterator		i(allSelectedPins);

    // ------------------BOJAN MODIFIED ON 2/28/2005 for rev 01 FAB support. 
    // All Power and Clocks ON
	fx1->WriteInt32Register(PEPWRCNTL,allSelectedPins,0xfff);
	
    //  Wait 1000ms after power on to continue
    WaitmSec(1000);

    // SCLR reset
    fx1->WriteInt32Register(RESET,0x2);
    
    // PU reset
    //fx1->WriteInt32Register(RESET,0x4);

    //  Wait 100ms after power on to continue
    WaitmSec(100);
    
    // Power LED on (GREEN left top edge of board), turn off ERR, STA LEDs and debug LEDs on BI FPGA
	fx1->WriteInt32Register(TESTLED,allSelectedPins,0x2BA);
    sprintf(buff,"PEC_FX Init - All Switched Power ON");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
        
    // Configure BI FPGA to use the new CAL-DAC and enable DOUT - must be done before any DAC access
    // Writing 0x36000 is for old DAC as of 03-04-2005 BI build
    fx1->WriteInt32Register(_PELVCONF,allSelectedPins,0x26000);

    
    // --------------------------------------Set up REFCLK 50Mhz------------------------------
    
    // Set up for REFCLK to provide 50MHz clock - 10MHz reference clock from Backplane (default)
    fx1->InitClocks();
    sprintf(buff,"PEC_FX Init - Set up REFCLK board to provide 50MHz to PEC - 10MHz reference from Backplane");
    TraceMessage(buff,MESSAGE_TYPE_INFO);

    // Use external 50MHz clock reference on TMBD (not REFCLK)
    //fx1->WriteInt32Register(TMMUXSEL,allSelectedPins,0xFFFFFEEC);

    // --------------------------------- BOJAN SET DAC OFFSET, CLEAR DCLs, Set PLL Band
    i.Start();
	// Set ALLPIN Mode 
	fx1->WriteInt32Register(CBALL,0x3);
	//Set DAC Offsets
	fx1->WriteInt32Register(_PELVOFF  ,i.Pin(),0x4000);
    sprintf(buff,"PEC_FX Init - Set Levels DACs Offsets");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Clear DCLs
    fx1->WriteInt32Register(DCLCR ,i.Pin(),0x54A);
    sprintf(buff,"PEC_FX Init - DCLs Cleared");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Set Patgen PLL Band to 10
    fx1->WriteInt32Register(VXAMSU, i.Pin(), 0xC001000A); // sub reg 64
	sprintf(buff,"PEC_FX Init - Patgen PLL Band Set");
    TraceMessage(buff,MESSAGE_TYPE_INFO);
    // Reset ALLPIN Mode 
	i.Start();	
	fx1->WriteInt32Register(CBALL ,i.Pin(),0x2);
  
    // Set cal-DAC Offset=0.5V and Gain=0.9 for all pins (per level)
    // Syntax: SetDacOffsetGain(int32 offset, int32 gain)
    SetDacOffsetGain(0xCCC, 0xE665);
    //SetDacOffsetGain(0xCCC, 0xE781);

    ////----------------------------INITIALIZATION END---------------------------
}

void SetDacOffsetGain(int32 offset, int32 gain)
{
// This function sets gains and offsets for all cal-DACs on board

    char buff[1024];
    MsdChannelIterator i(allSelectedPins);  // needed for pin lists

    sprintf(buff,"Setting GAIN=0x%x and OFFSET=0x%x for all DACs (per level)",gain,offset);
    TraceMessagePecFx(buff);
    
    i.Start();
	// Set ALLPIN Mode 
	fx1->WriteInt32Register(CBALL,0x3);

    // Set all offsets to 0.5V
    fx1->WriteInt32Register(PEDVHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEDVLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEVTRMOF,i.Pin(),offset);
    fx1->WriteInt32Register(PECVHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PECVLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PETCHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PETCLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEISRCOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEISNKOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEVREFOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFVOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOA,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOB,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOC,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOD,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPMUFIOE,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPCHOF,i.Pin(),offset);
    fx1->WriteInt32Register(PEPPCLOF,i.Pin(),offset);
    fx1->WriteInt32Register(PMUMAXOV,i.Pin(),offset);
    fx1->WriteInt32Register(PMUMINOV,i.Pin(),offset);
  

    // Set all Gains to 0.90
    fx1->WriteInt32Register(PEDVHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEDVLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEVTRMGN,i.Pin(),gain);
    fx1->WriteInt32Register(PECVHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PECVLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PETCHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PETCLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEISRCGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEISNKGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEVREFGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFVGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGA,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGB,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGC,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGD,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPMUFIGE,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPCHGN,i.Pin(),gain);
    fx1->WriteInt32Register(PEPPCLGN,i.Pin(),gain);
    fx1->WriteInt32Register(PMUMAXGV,i.Pin(),gain);
    fx1->WriteInt32Register(PMUMINGV,i.Pin(),gain);

    // Reset ALLPIN Mode 
	i.Start();	
	fx1->WriteInt32Register(CBALL ,i.Pin(),0x2);
}


void TraceMessagePecFx (const char* buff)
{
    // Global function to enable trace messages based on the traceOn mode variable

    BOOL traceOn = TRUE;
    

    // Get Mode Variable TRACE_ON (traceOn in testscape)
    if (tester->ModeVarExists(TRACE_ON))
    {    
        traceOn = tester->GetModeVarInt (TRACE_ON);
    }
    
    // Print trace log if variable is true
    if (traceOn)
    {
        TraceMessage(buff);
    }
        
}
void SetPecOviRelays (VI_RELAY_COMMAND command, VI_RELAY_SET set)
{
UINT                    ovi_slot;
UINT                    previous_ovi_slot;
UINT                    next_ovi_slot;
UINT                    pec_slot;

MsdChannelIterator		i(allSelectedPins);

        previous_ovi_slot = 0; // init
        for (i.Start(); !i.Done(); i.Next()) // iterate through all the channels
        {
            pec_slot = fx1->GetSlotForPin (i.Pin());
            ovi_slot = OviSlotForCageSlot (pec_slot);
            next_ovi_slot = ovi_slot; // find the first PEC domain OVI
            if ( next_ovi_slot != previous_ovi_slot)
            {
                ovi->SetRelays (next_ovi_slot, 1, command, set); // set the OVI relays
                previous_ovi_slot = next_ovi_slot;  // ensures only once per slot 2 OVI
            }
        }
}

void SetPecOviVoltage (double forceVoltage, double iClampHi, double iClampLo, VI_RANGES clampRange , VI_RANGES range, bool gateon)
{
UINT                    ovi_slot;
UINT                    previous_ovi_slot;
UINT                    next_ovi_slot;
UINT                    pec_slot;

MsdChannelIterator		i(allSelectedPins);

        previous_ovi_slot = 0; // init
        for (i.Start(); !i.Done(); i.Next()) // iterate through all the channels
        {
            pec_slot = fx1->GetSlotForPin (i.Pin());
            ovi_slot = OviSlotForCageSlot (pec_slot);
            next_ovi_slot = ovi_slot; // find the first "PEC-domain" OVI
            if ( next_ovi_slot != previous_ovi_slot)
            {
                ovi->SetVoltage (next_ovi_slot, 1, forceVoltage,  iClampHi, iClampLo, clampRange, range);
                if (gateon) ovi->GateOn(next_ovi_slot); else ovi->GateOff(next_ovi_slot);
                previous_ovi_slot = next_ovi_slot;  // ensures only once per slot 2 OVI
            }
        }
        WaitmSec(1);

}


void SetPecOviCurrent (double forceCurrent, double vClampHi, double vClampLo, VI_RANGES clampRange , VI_RANGES range, bool gateon)
{
UINT                    ovi_slot;
UINT                    previous_ovi_slot;
UINT                    next_ovi_slot;
UINT                    pec_slot;

MsdChannelIterator		i(allSelectedPins);

        previous_ovi_slot = 0; // init
        for (i.Start(); !i.Done(); i.Next()) // iterate through all the channels
        {
            pec_slot = fx1->GetSlotForPin (i.Pin());
            ovi_slot = OviSlotForCageSlot (pec_slot);
            next_ovi_slot = ovi_slot; // find the first "PEC-domain" OVI
            if ( next_ovi_slot != previous_ovi_slot)
            {              
                ovi->SetCurrent (next_ovi_slot, 1, forceCurrent,  vClampHi, vClampLo, clampRange, range);
                if (gateon) 
                    ovi->GateOn (next_ovi_slot); 
                else 
                    ovi->GateOff(next_ovi_slot);
                previous_ovi_slot=next_ovi_slot;  // ensures only once per slot 2 OVI
            }
        }
        WaitmSec(1);

}


extern "C" TESTAPP_API bool Sliding1TestBigReg (unsigned short bigAddress, unsigned short mask16)
 {
    // |	Note: A sliding 1 thru a field of 0's test is performed as follows:
    // |	For (write_data = 1; write_data <= last bit position; write_data shift to left 1 bit)
    // |        {			
    // |            Mask off bits you can't write
    // |			Write register with write data masked
    // |			Read register and mask off bits you couldn't write
    // |			if (read register data masked != write register data masked) 
    // |			report error
    // |		} 
     
    bool			testFailed = false;
    char			statusBuff[128], 
                    testNameBuff[128],
                    expectedBuff[128];
    unsigned short  regWrite16, 
				    regRead16, 
				    regWriteMask16, 
				    regReadMask16;
   // ??
	int				g_slot = 0;

    sprintf (testNameBuff,"    ...BigSliding 1");
    tester->DLog(AUTONUM, testNameBuff);
    for (regWrite16 = 0x0001; regWrite16 != 0x0000; (regWrite16 = regWrite16 << 1)) {
		regWriteMask16 = (regWrite16 & mask16);
      
        tmbdfx->WriteRegister(g_slot, bigAddress, regWriteMask16);  //big address write

        tmbdfx->ReadRegister(g_slot, bigAddress , &regRead16); //big address read

        regReadMask16	= regRead16 & mask16;
		if (regReadMask16 != regWriteMask16) {
			testFailed = true;
            tester->SetFailed();
            if (tester->GetModeVarBool(VERBOSE_MODE))   {
				sprintf (statusBuff,"    Register ADDRESS = 0x%.4X FAILED", bigAddress);
                tester->DLog(AUTONUM, statusBuff);
                sprintf (expectedBuff,"        Reg Expected = 0x%.4X Reg Read = 0x%.4X", regWriteMask16, regReadMask16);
                tester->DLog(AUTONUM, expectedBuff);
            }
		} // if regReadMask
    } // for regWrite
    
    tmbdfx->WriteRegister(g_slot, bigAddress, 0x0000);  //reset register to all zeros

	return !testFailed;
 } // for Sliding1TestBigReg







extern "C" TESTAPP_API bool Sliding1TestHugeReg (reg_names regName, const EV_Pgid& channel, int32 mask32)
 {
    // |	Note: A sliding 1 thru a field of 0's test is performed as follows:
    // |	For (write_data = 1; write_data <= last bit position; write_data shift to left 1 bit)
    // |        {			
    // |            Mask off bits you can't write
    // |			Write register with write data masked
    // |			Read register and mask off bits you couldn't write
    // |			if (read register data masked != write register data masked) 
    // |			report error
    // |		} 
    bool            testFailed 		= false;
    char	        expectedBuff[128];
    int32           regWrite32, 
				    regRead32, 
				    regWriteMask32, 
				    regReadMask32;
    ev_multi_int32  multiRead32;

    for (regWrite32 = 0x00000001; regWrite32 != 0x00000000; (regWrite32 = regWrite32 << 1)) 
	{
		regWriteMask32 = (regWrite32 & mask32);
      
        fx1->WriteInt32Register(regName, channel, regWriteMask32); //huge address write.
        multiRead32 = fx1->ReadInt32Register(regName, channel);  //huge address read.
       
        regRead32 = multiRead32[1];
        regReadMask32	= regRead32 & mask32;
		if (regReadMask32 != regWriteMask32) 
		{
			testFailed = true;
			tester->SetFailed();
            if (tester->GetModeVarBool(VERBOSE_MODE))   {
			   // sprintf (buff,"    Register ADDRESS = 0x%.8X FAILED", address); //NEED ADDRESS!!!
                // DLog Statement
                sprintf (expectedBuff,"        Reg Expected = 0x%.8X Reg Read = 0x%.8X", regWriteMask32, regReadMask32);
                tester->DLog(AUTONUM, expectedBuff);
            }
		} // regReadMask32
	} // for regWrite32

    fx1->WriteInt32Register(regName, channel, 0x00000000); //reset register to all zeros

	return testFailed; 
 } // for sliding1_test_hugereg
       
