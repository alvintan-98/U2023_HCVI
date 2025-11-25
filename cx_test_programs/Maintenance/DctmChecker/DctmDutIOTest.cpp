//******************************************************************************
//
//  Module : DctmDutIOTest.cpp
//  Purpose: Source file for Dctm DutIoTest, used in both dctm_ck and connect_ck
//  Notes:
//    1) Created as .../sshah_UILB_124021/0, copied code from file:
//       /vobs/src/diags/x_series/dctm/test_methods/dctm_ck_Paths.cxx
//
//******************************************************************************

#ifdef    WIN32
#include "StdAfx.h"
#endif /* WIN32 */

#include "genericDlog.h"
#include "stdlib.h"
#include "EV_StrBase.hxx"
#include "string_typedefs.hxx"
#include "dmm/diag/DMMDiag.h"
#include "DctmDutIOTest.h"
#include "Maintenance/DutSiteCommon/DvmChannelCard.h"
#include "DcvPmu.h"

//DCTMx SmartMatrix support
#include "testerbus/resource/ResourceMemory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"

#include "config/phx_dctm/DCTM_MatrixDefines.h"
#include "XDB/Phoenix/derived/registers/DCTM.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"              // for Phx_digitalUtils

using namespace LTXC;
using namespace UTL;

//finger board support
#include "PhxXAdapterUtils.h"

static const int METER_BOX_GPIB_ADDR = 24;

using UTL::SYSTEMDIAG;
using UTL::DMM;
using UTL::DMMDIAG;
static int g_SlotNum;
static int g_ChanNum;
extern bool g_sysPhx;

const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };


/*
bool Dctmck_DutIO_Present_HP3458A(UINT SLOT);
bool Dctmck_DutIO_Present_DUT_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
bool Dctmck_DutIO_Present_DCTM_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent);
bool Dctmck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);

extern bool DCTMXck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB);
extern bool DelayValidation(int SLOT);
extern bool BusyValidation(int SLOT);
extern bool ErrorValidation(int SLOT);
extern bool IsDvmChannelCardInstalled();
*/

//---------------------------------------------------------------------------------------------------------------------
// Method: 			Dctmck_DutIO_Present_HP3458A
// Description:		This test checks that the HP 3458A DVM is present and functioning.
// Preconditions:	
// Inputs:			DCTM slot number
// Postconditions:	
// Return:			True    - successful
//                  False   - HP3458A fails to initialize properly
// Notes:           1. Identifies the system DMM and fails if it is not the HP3458A
//                  2. Initializes the HP3458A DMM and fails if it is not responding.
//                  3. Identifies the HP3458A rear terminal connection mode and fails if the Terminals button is not pressed IN.
//                  4. Resets the HP3458A to the default measurement mode.
//                  Used by Dctm_connect_ck() and dctm_ck::DCPresent_HP3458A() in dctm_ck.cxx
//---------------------------------------------------------------------------------------------------------------------
bool Dctmck_DutIO_Present_HP3458A(UINT SLOT)
{
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
	char outStr[128];

	g_SlotNum = SLOT;
	g_ChanNum = 0;

    //StiMeterMan* pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);

	tester->DLogTestSubtitle("DCPresent_HP3458A Test");
					UTL::PinM  dmmPin = PinML("ALL_DMM3458A")[0];
					DMMDIAG.WriteString(dmmPin, "AZERO OFF");

	if ( !tester->IsEmulating())
	{
		// Init the box and check for rear terminal connections
		if(dmmPin.Valid())
		{
			tester->DLogTestMessage(0, "\tSystem DVM: HP3458A initialized successfully.");
			DMM.Initialize(dmmPin);
			if( DMMDIAG.UsingRearTerminals(dmmPin, false))
			{
				//pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100,true, 1.0, 8 ); // 10V range, doreset,NPLC, display digits
				//pMeterManDriver->WaitmSec( 10 ); // mseconds

				tester->DLogTestMessage(0, "\tSystem DVM: HP3458A is configured for rear terminal input.");
				tester->DLogTestMessage(0, "\tDUT Site: Power is on.");
				rtnBool = true;
			}
			else
			{
				snprintf (outStr, sizeof(outStr), "\tSystem DVM: HP3458A is not configured for rear terminal input. Push in the DVM's 'Terminals' button and rerun.");
				tester->DLogFailMessage(g_SlotNum, 0, AUTONUM, NULL, outStr);
				rtnBool = false;
			}

		}
		else
		{
			snprintf (outStr, sizeof(outStr), "\tSystem DVM: Failed to initialize - \n\tConnect or fix the HP3458A System DVM and rerun.");
			tester->DLogFailMessage(g_SlotNum, 0, AUTONUM, NULL, outStr);
			rtnBool = false;
		}
	}
	else
	{
		// Indicate passing when tester is simulated.
		tester->DLogTestMessage(0, "\tSystem DVM: HP3458A simulated and initialized successfully.");
		tester->DLogTestMessage(0, "\tSystem DVM: HP3458A simulated and is configured for rear terminal input.");
		tester->DLogTestMessage(0, "\tDUT Site Power: Simulated and is on.");
		rtnBool = true;
	}

    rtnBool &= tester->DLog(AUTONUM, "DS_HPOK Test", rtnBool, 1, 1, U_NULL, "HP3458A Present", g_SlotNum, g_ChanNum); // spr123814, Sshah.

	return( rtnBool );
} // dctm_ck::DCPresent_HP3458A() 


//---------------------------------------------------------------------------------------------------------------------
// Method: 			Dctmck_DutIO_Present_DUT_MeterCable
// Description:		This test checks the meter cable connection betweem HP3458A and DUT.
// Preconditions:	
// Inputs:			DCTM slot number, Loadboard type
// Postconditions:	
// Return:			True    - successful
//                  False   - failure
// Notes:           Performs 4 wire resistance measurement out to loadboard which checks force hi, sense hi, force lo, and sense lo.
//                  Checks HP3458A for input trigger on TRIG EXT looped back through loadboard from a single trigger to EXTOUT
//                  Used by Dctm_connect_ck() and dctm_ck::DCPresent_MeterCable() in dctm_ck.cxx
//---------------------------------------------------------------------------------------------------------------------
bool Dctmck_DutIO_Present_DUT_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent)
{
	bool rtnBool = true;  // AND the dlogBool result with this for each parameter
	double meas = 0.0;                                 // measured voltage
    char outStr[512];
    STISTATUS stiStatus;

	g_SlotNum = SLOT;
	g_ChanNum = 0;


    DvmChcd      dvmChcd;
    StiMeterMan* pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
    StiGpib*     pGpib           = (StiGpib*) GetIDriverPointer(BOX_GPIB);

	tester->DLogTestSubtitle("Present_DUT_MeterCable Test");

    // if DVM channel card exists, initialize to connect DVM DB25 Force, Sense, IMeas, Guard, EXT Out, and EXT Trg  to DUT
    stiStatus = dvmChcd.BoardInit();
    if(stiStatus==STISTATUS_OK)
    {
        UINT dvmChcdSlot = dvmChcd.GetBoardSlotNum();
        bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(dvmChcdSlot);
        if (!lbOK) {
          tester->DLogTestMessage(1, "\tLoadboard: Not Compatible - Skipping Dctm DutIO DUT_MeterCable Test.");
          return Skipped_result;
        }

        bool isChickletOK = DcvLoadboardInterface::IsChickletCompatible(dvmChcdSlot);
        if ( !isChickletOK) {
          tester->DLogFailMessage(g_SlotNum,0,0, "Chicklet Compatibility", "Failed");
          return Fail_result;
        }

        dvmChcd.SetDefault();
        StiIDriver::WaitmSec (10);
    }
    else if( stiStatus==STISTATUS_ERROR)
    {
        tester->DLogFailMessage(g_SlotNum,0,0, "1302 Channel Card Initialize Error", "Failed");
        return Fail_result;
    }

    //------------------------------------------------------------------------------------------------------------------------------------
    // DCTM Begin: Meter Cable to Loadboard connection check
    //------------------------------------------------------------------------------------------------------------------------------------


    // If UILBII check 3458 SIO to shorting block
    if(currentLB == LB_EX_UILBII || dvmChcd.IsInitialized()) {
        if ( !tester->IsEmulating()) {
            // Reset HP3458A
            pMeterManDriver->FindDevice( METER_BOX_GPIB_ADDR );
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100, true, 1.0, 8 ); // 100mV range, do reset, NPLC, display digits
            pMeterManDriver->WaitmSec( 10 ); // mseconds

            // Set up to measure 4 wire resistance
            pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "OHMF 10");
            pMeterManDriver->WaitmSec( 10 ); // mseconds

            // Measure Resistance
            meas = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);

            // check and log result
            rtnBool &= tester->DLog(AUTONUM, "HP3458A Cable Test", meas, -0.25, 0.25, U_Ohms, "4 Wire Resistance Measurement", g_SlotNum, g_ChanNum);

            // Set up HP3458 for input trigger on TRIG EXT looped back through loadboard from a single trigger to EXTOUT
            pGpib->SetTimeOut(METER_BOX_GPIB_ADDR, 1.0); // default is 10 seconds
            pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "TRIG EXT; TBUFF ON; EXTOUT ONCE, POS");
            pMeterManDriver->WaitmSec( 10 ); // mseconds

            // Measure Voltage

            char meterStr[80];
            pMeterManDriver->Read( METER_BOX_GPIB_ADDR, meterStr, 78);
            sscanf(meterStr, "%lf", &meas);

            // check TimeOutFlagState
            if( pGpib->TimeOutFlagState(METER_BOX_GPIB_ADDR) )
            {
                meas = 1.0e37;  // set to overrange value to flag failure 
            }

            if( dvmChcd.IsInitialized() )
            {
                snprintf( outStr, sizeof(outStr), "Ext OUT to Ext TRG, 4 Wire Resistance Measurement, DVM Channel Card K17, K14, K15, & K13 CLOSED");
            }
            else
            {
                snprintf( outStr, sizeof(outStr), "Ext OUT to Ext TRG, 4 Wire Resistance Measurement, UILBII shorting block");
            }

            // check and log result
            rtnBool &= tester->DLog(AUTONUM, "HP3458A EXT Cable Test", meas, -0.25, 0.25, U_Ohms, outStr, g_SlotNum, g_ChanNum);

            // Set up for DC measure  
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100, true, 1.0, 8 ); // 100mV range, no reset, NPLC, display digits
            pMeterManDriver->WaitmSec( 10 ); // mseconds

        } // end if(IsTesterSimulated)
        else {
            // Indicate passing when tester is simulated.
            tester->DLogTestMessage(0, "\tSystem DVM: HP3458A initialized successfully.");
            tester->DLogTestMessage(0, "\tSystem DVM: HP3458A is configured for rear terminal input.");
            rtnBool = true;
        }
    } // end if(currentLB == LB_EX_UILBII)
    
	return( rtnBool );
} // dctm_ck::DCPresent_MeterCable() 

//---------------------------------------------------------------------------------------------------------------------
// Method: 			Dctmck_DutIO_Present_DCTM_MeterCable
// Description:		This test checks the meter cable connection betweem HP3458A and DCTM board.
// Preconditions:	
// Inputs:			DCTM slot number, Loadboard type
// Postconditions:	
// Return:			True    - successful
//                  False   - failure
// Notes:           The test is always performed when: 
//                  - there is no UILBII or Foreign loadboard present
//                  - there is a channel card present
//                  Used by Dctm_connect_ck() and dctm_ck::DCPresent_MeterCable() in dctm_ck.cxx
//---------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
// Dctmck_DutIO_Present_DCTM_MeterCable
// - Test for presence of DCTM to HP3458A meter cable
// - Used by Dctm_connect_ck() and dctm_ck::DCPresent_MeterCable() in dctm_ck.cxx
//-------------------------------------------------------------------------------
bool Dctmck_DutIO_Present_DCTM_MeterCable(UINT SLOT, LB_TYPE currentLB, bool isLBPresent)
{
	bool rtnBool = true;  // AND the dlogBool result with this for each parameter
	double meas = 0.0;                                 // measured voltage
    //STISTATUS stiStatus;

	UTL::PinM  Dmm_Pin(PinML("ALL_DMM3458A")[0]);
	g_SlotNum = SLOT;
	g_ChanNum = 0;

	EV_String breakString = "";

    DvmChcd      dvmChcd;
  //  StiMeterMan* pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
    Dctm*        pDctmDriver     = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
	unsigned int thctl_slot = (g_SlotNum < 32) ? 30 : 62;

	// Connections for connecting the HP3458A Hi and Lo to DC Source Differential Outputs
	static unsigned long long dctmSrcTestRelays = 
	DCTM_CONN_RELAY_DSDZ_GND     |
	DCTM_CONN_RELAY_DSHF_DSHS    |
	DCTM_CONN_RELAY_DSLF_DSLS    |
	DCTM_CONN_RELAY_HPMH_DSHS    |
	DCTM_CONN_RELAY_HPML_DSLS    |
	DCTM_CONN_RELAY_BRD_CAL_HPMH |
	DCTM_CONN_RELAY_BRD_CAL_HPML |
	DCTM_CONN_RELAY_BRD_3458A_FH |
	DCTM_CONN_RELAY_BRD_3458A_FL;

	// Connections for connecting the HP3458A Hi and Lo to GND on DCTM board
	static unsigned long long dctmHPZeroRelays = 
	DCTM_CONN_RELAY_DMHD_DMHP     |
	DCTM_CONN_RELAY_DMHP_DMLP     |
	DCTM_CONN_RELAY_DMLD_DMLP     |
	DCTM_CONN_RELAY_DMLP_GND      |
	DCTM_CONN_RELAY_HPMH_DMHD     |
	DCTM_CONN_RELAY_HPML_DMLD     |
	DCTM_CONN_RELAY_BRD_CAL_HPMH  |
	DCTM_CONN_RELAY_BRD_CAL_HPML  |
	DCTM_CONN_RELAY_BRD_3458A_FH  |
	DCTM_CONN_RELAY_BRD_3458A_FL;

	tester->DLogTestSubtitle("Present_DCTM_MeterCable Test");

    // if loadboard exists
    if ( currentLB!=LB_NONE || isLBPresent)
    {
        // if DVM channel card exists initialiaze 
       // stiStatus = dvmChcd.BoardInit();
        //if(stiStatus==STISTATUS_OK)
        //{
            // Check for 3458A SIO shorting block presence
         //   dvmChcd.DisconnectAll();
           // StiIDriver::WaitmSec (10);

			g_pmu->init(g_SlotNum);
            //pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100, true, 1.0, 8 ); // 100mV range, do reset, NPLC, display digits
			DMM.Initialize(Dmm_Pin);

			DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
			DMMDIAG.SetMeasureRange(Dmm_Pin, 0.100);
			DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, 1.0);
			//Set NDIG
			char cmdStr[1024];
			sprintf(cmdStr, "NDIG %d;", 8);
			DMMDIAG.WriteString(Dmm_Pin, cmdStr);

			//pMeterManDriver->WaitmSec( 10 ); // mseconds
        	StiIDriver::WaitmSec(10);

            // Set up to measure 2 wire resistance
            //pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "OHM 1000");
			DMMDIAG.WriteString(Dmm_Pin, "OHM 1000");
            //pMeterManDriver->WaitmSec( 10 ); // mseconds
        	StiIDriver::WaitmSec(10);

            // Measure Resistance
            //meas = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
			meas = DMMDIAG.Measure(Dmm_Pin,0);
            // test for 3458 SIO
            if ( meas > -1000.0 && meas < 1000.0) 
            {
                tester->DLogTestMessage(0, "\t3458 SIO Present - Remove or place in down position - Skipping DCTM meter cable test");
				DMM.Initialize(Dmm_Pin);

				DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
				DMMDIAG.SetMeasureRange(Dmm_Pin, 0.100);
				DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, 1.0);
				//Set NDIG
				char cmdStr[1024];
				sprintf(cmdStr, "NDIG %d;", 8);
				DMMDIAG.WriteString(Dmm_Pin, cmdStr);
       //pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100, true, 1.0, 8 ); // 100mV range, do reset, NPLC, display digits
                //pMeterManDriver->WaitmSec( 10 ); // mseconds
        		StiIDriver::WaitmSec(10);
                return Skipped_result;
            }
       // }
       // else
        //{
            if ((currentLB == LB_EX_UILBII) || (currentLB == LB_FOREIGN))
            {
                // Do not perform 3458A meter cable tests if present.
                tester->DLogTestMessage(0, "\tLoadboard: UILBII or Foreign loadboard - Skipping meter cable test");
                return( rtnBool );
            }
        //}
    } // if loadboard exists

    //------------------------------------------------------------------------------------------------------------------------------------
    // DCTM Begin: Meter Cable to DCTM board connection check
    //------------------------------------------------------------------------------------------------------------------------------------
	if(g_sysPhx)
		PhxXAdapterUtils::controlDVMRelays(g_SlotNum,
				true,//force_hi,
				false,//sense_hi,
				true,//force_low,
				false,//sense_low,
				false);


    // Place the Board in the Init Condition and remove all AC and DC connections
    pDctmDriver->SetDefault( g_SlotNum);
    pDctmDriver->WaitmSec(5);

    // Perform the tests
    pDctmDriver->SetDCSrcDiffMode( g_SlotNum, 1, DCTM_DSRC_DIFF_MODE_FULL);
    pDctmDriver->SetDCSrcRange( g_SlotNum, 1, 11.0); 
    pDctmDriver->SetDCSrcOutput( g_SlotNum, 1, 1.0);
    pDctmDriver->SetDCSrcOffset( g_SlotNum, 1, 0.0);
    // Close HP to Src relays
	if (!g_sysPhx) {
		pDctmDriver->ConnectDC( g_SlotNum, 1, dctmSrcTestRelays);
	} else {
		pDctmDriver->ConnectDC(g_SlotNum,1,dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
		PhxXAdapterUtils::controlXAdapterCalRelays(g_SlotNum,
				false, // force_hi
				true, // sense_hi
				false, // force_low
				true, // sense_low
				false // guard_hi
				);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
	}


    StiIDriver::WaitmSec(10);

    if (!tester->IsEmulating())
    {
       // pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 10.0 ,true, 1.0, 8 ); // 10V range, doreset,NPLC, display digits
		DMM.Initialize(Dmm_Pin);
		DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
		DMMDIAG.SetMeasureRange(Dmm_Pin, 10);
		DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, 1.0);
		//Set NDIG
		char cmdStr[1024];
		sprintf(cmdStr, "NDIG %d;", 8);
		DMMDIAG.WriteString(Dmm_Pin, cmdStr);
	}
    else
    {
        // Indicate passing when tester is simulated.
        tester->DLogTestMessage(0, "\tSystem DVM: HP3458A simulated and initialized successfully.");
        tester->DLogTestMessage(0, "\tSystem DVM: HP3458A simulated and is configured for rear terminal input.");
        tester->DLogTestMessage(0, "\tDUT Site Power: Simulated and is on.");
        rtnBool = true;
    }
    StiIDriver::WaitmSec (10);

    // Measure DC Source  Voltage
    //meas = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
	meas = DMMDIAG.Measure(Dmm_Pin,0);

    rtnBool &= tester->DLog(AUTONUM, "HP cable connected to DCTM DCSrc Ch1 measument Test", meas, 1.9, 2.1, U_V, "", g_SlotNum, g_ChanNum);
	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSDZ_GND, DSHF_DSHS, DSLF_DSLS, HPMH_DSHS, HPML_DSLS, BRD_CAL_HPMH, BRD_CAL_HPML.\n");
	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the DMM.\n");
	breakString.concatSprintf("DMM3458 should measure 2V.\n");

	//DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    // Set source output back to 0.0V
    pDctmDriver->SetDCSrcOutput( g_SlotNum, 1, 0.0);

    // Open HP to Src relays
	if (!g_sysPhx) {
		pDctmDriver->DisconnectDC( g_SlotNum, 1, dctmSrcTestRelays);
	} else {
		pDctmDriver->DisconnectDC(g_SlotNum,1,dctmSrcTestRelays & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
		PhxXAdapterUtils::controlXAdapterCalRelays(g_SlotNum,
				false, // force_hi
				false, // sense_hi
				false, // force_low
				false, // sense_low
				false // guard_hi
				);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
	}

    StiIDriver::WaitmSec (1);
    // Close HP to GND relays
	if (!g_sysPhx) {
		pDctmDriver->ConnectDC( g_SlotNum, 1, dctmHPZeroRelays);
	} else {
		pDctmDriver->ConnectDC(g_SlotNum,1,dctmHPZeroRelays & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
		PhxXAdapterUtils::controlXAdapterCalRelays(g_SlotNum,
				false, // force_hi
				true, // sense_hi
				false, // force_low
				true, // sense_low
				false // guard_hi
				);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
	}


    StiIDriver::WaitmSec (10);

    // Set HP3458A to 100 mV range
   // pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100,false, 1.0, 8 ); // 100mV range, doreset,NPLC, display digits
	DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
	DMMDIAG.SetMeasureRange(Dmm_Pin, 0.100);
	DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, 1.0);
	//Set NDIG
	char cmdStr[1024];
	sprintf(cmdStr, "NDIG %d;", 8);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);

 StiIDriver::WaitmSec (10);


    // Measure DC Source  Voltage
    int n;
    meas = 0.0;
    for(n=1; n <= 3; n++)
    {
        meas += DMMDIAG.Measure(Dmm_Pin,0);//pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
        StiIDriver::WaitmSec (10);
    }
    meas /= n;

    rtnBool &= tester->DLog(AUTONUM, "HP cable offset to gnd measument Test", meas, -20e-6, 20e-6, U_V, "", g_SlotNum, g_ChanNum);
	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DMHD_DMHP, DMHP_DMLP, DMLD_DMLP, DMLP_GND, HPMH_DMHD, HPML_DMLD, BRD_CAL_HPMH, BRD_CAL_HPML.\n");
	breakString.concatSprintf("The DC source then forces 0V to the DMM.\n");
	breakString.concatSprintf("DMM3458 should measure 0V.\n");

	//DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    // Open HP to GND relays
	if (!g_sysPhx) {
		pDctmDriver->DisconnectDC( g_SlotNum, 1, dctmHPZeroRelays);
	} else {
		pDctmDriver->DisconnectDC(g_SlotNum,1,dctmHPZeroRelays & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
		PhxXAdapterUtils::controlXAdapterCalRelays(g_SlotNum,
				false, // force_hi
				false, // sense_hi
				false, // force_low
				false, // sense_low
				false // guard_hi
				);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
	}

    // If channel card is initialized set to default
   // if( dvmChcd.IsInitialized() )
   // {
   //     dvmChcd.SetDefault();
   //     StiIDriver::WaitmSec (10);
   // }
	if(g_sysPhx)
		PhxXAdapterUtils::controlDVMRelays(g_SlotNum,
				false,//force_hi,
				false,//sense_hi,
				false,//force_low,
				false,//sense_low,
				false);

	g_pmu->init(g_SlotNum);

	return( rtnBool );
} // dctm_ck::DCPresent_MeterCable() 

//---------------------------------------------------------------------
// Dctm_ck::Paths_DUTIO() from dctm_ck_Paths.cxx
//---------------------------------------------------------------------
bool Dctmck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB)
{
  bool rtnBool = true;
  unsigned long long dctm_relays;
  unsigned long long actm_relays = 0;
  unsigned char chicklet_data;
  double meter_voltage;
  unsigned int	actm_present;
  bool status;

  g_SlotNum = SLOT;
  g_ChanNum = CHAN;
  UINT chicklet_slot  = instrumentSlotToLbSlot(g_SlotNum);
//  UINT OviSlot = OviSlotForCageSlot(g_SlotNum);
//  UINT SbaSlot = SbaSlotForCageSlot(g_SlotNum);

  Chicklet dctm_chicklet1(chicklet_slot);

  // Get pointer to instrument drivers
//  StiSba*      pSbaDriver      = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
//  StiVi*       pOviDriver      = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  Dctm*        pDctmDriver     = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

  if ( pDctmDriver == NULL )
  {
	  tester->DLogFailMessage(g_SlotNum, g_ChanNum, AUTONUM,
	  	"Internal Software Error", "Could not get pointer to Instrument Driver");
	  rtnBool = false;
	  return rtnBool;
  }

  tester->DLogTestSubtitle("Paths_DUTIO Test");

  bool lbOK = DcvLoadboardInterface::IsInstrumentCompatible(g_SlotNum);
  if (!lbOK) {
    tester->DLogTestMessage(1, "\tLoadboard: Not Compatible - Skipping Dctm DUT IO Test.");
    return Skipped_result;
  }

  bool isChickletOK = DcvLoadboardInterface::IsChickletCompatible(g_SlotNum);
  if ( !isChickletOK) {
    tester->DLogFailMessage(g_SlotNum,0,0, "Chicklet Compatibility", "Failed");
    return Fail_result;
  }

  // find out if an ACTM is present

  pDctmDriver ->GetStatus(g_SlotNum, DCTM_BRD_FLAG_DC_AC_PRESENT, &status);

  if (status == 1)
  {
    actm_present = 1;
    tester->DLogTestMessage(0, "\tAC Riderboard: Is Present.");
  }
  else
  {
    actm_present = 0;
    tester->DLogTestMessage(0, "\tAC Riderboard: Is Not Present.");
  }

  bool isUILB = DcvLoadboardInterface::IsChickletStyle();
  if( isUILB )
  {
   // DCTM chicklet part number was already checked by IsChickletCompatible(slot)
   // but we need to check for the checker dctm_ck::Paths_DUTIO().
   // Note that LB_DCTM_HVLB and LB_DCTM_HCLB do not use a chicklet and so they should run.

   rtnBool &= isChickletOK;

    // OVI is hardwired to all chicklets on all UILB's via normal ovi->Connect()
    // Turn chicklet DC and LED on
    unsigned char pca9501_chicklet_bits = static_cast<unsigned char>(~(CHICKLET_LED_ON | DC_ENB));
    dctm_chicklet1.WritePort(pca9501_chicklet_bits);





    // set up the DCTM to test the backplane IO 
    // test #1 - local sense operational mode

    pDctmDriver -> SetDCSrcCoarseDAC(g_SlotNum, g_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1);
    pDctmDriver -> SetDCSrcFineBuck(g_SlotNum, g_ChanNum, DCTM_DSRC_FINE_BUCK_OFF);
    pDctmDriver -> SetDCSrcDiffMode(g_SlotNum, g_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
    pDctmDriver -> SetDCSrcRange(g_SlotNum, g_ChanNum, 2.75);
    pDctmDriver -> SetDCMsrRange(g_SlotNum, g_ChanNum, 11.0);
    pDctmDriver -> SetDCSrcOffset(g_SlotNum, g_ChanNum, 0.0);

    // source relays set up for local sense

    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSDZ_GND);  
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF);
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);

    // set meter relays for 2 wire meter

    dctm_relays = (DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND);  
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);  
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMLD_DMLP);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);

    // set the source to 1.0 V and measure with DCTM meter

    pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    StiIDriver::WaitmSec(1);
    pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_HI_LO, &meter_voltage);

    // check and log result
    rtnBool &= tester->DLog(AUTONUM, "DUTIO_DC_BPLS Test", meter_voltage, 0.365, 0.429, U_V, " DUTIO DSHS_BHS and DSLS_BLS Open", g_SlotNum, g_ChanNum);
    pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    StiIDriver::WaitmSec(1);






    // test #2 - remote sense operational mode
    // set source relays for remote sense

    dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);

    // set the source to 1.0 V and measure with DCTM meter

    pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    StiIDriver::WaitmSec(1);
    pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_HI_LO, &meter_voltage);

    // check and log result
    rtnBool &= tester->DLog(AUTONUM, "DUTIO_DC_BPRS Test", meter_voltage, 0.633, 0.700, U_V, " DUTIO DSHS_BHS and DSLS_BLS Closed", g_SlotNum, g_ChanNum);
    pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    StiIDriver::WaitmSec(1);

    // set source relays to initial state

    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSDZ_GND);
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);

    // disconnect meter relays and short the meter

    dctm_relays = (DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP |
                 DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND);  
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);  
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);









    // test #3 - DZ functionality test

    if (g_ChanNum == 1)
        pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ1_ENB);

    else if (g_ChanNum == 2)
        pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ2_ENB);

    else if (g_ChanNum == 3)
        pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ3_ENB);

    else if (g_ChanNum == 4)
        pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ4_ENB);
    // Intialize for the board being tested

    g_pmu->init(g_SlotNum);    
    int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
    int pmu_num_chans = g_pmu->get_pmu_info()->num_channels;
    pDctmDriver->BoardInit(g_SlotNum);
    pDctmDriver->WaitmSec(25);

    if (pmu_num_chans > 1)
    {
    }

    dctm_chicklet1.WritePort(pca9501_chicklet_bits);

    bool dctm_debug = false;
    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);

    dctm_relays = (DCTM_DC_CONN_RELAY_DSDZ_BDZ | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_BRD_HPML_GND |
                 DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DMHD_DMHP |
                 DCTM_DC_CONN_RELAY_DMHD_DMLD);
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);

    dctm_relays = (DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DSDZ_GND);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);

    StiIDriver::WaitmSec(25);

    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);


    // set up OVI channel 1 to drive DZ via the chicklet with 2 mA into 100 ohms and measure 0.2 V at DMHD

    g_pmu->connect_force(g_SlotNum, pmu_chan);  // LOCAL  // do we need g_pmu->close_relay_analog_bus_hi(g_SlotNum, pmu_chan, 1);  ?????
    g_pmu->close_relay_analog_bus_hi(g_SlotNum, pmu_chan, 1); 

    g_pmu->close_local_ground_sense(g_SlotNum);
    StiIDriver::WaitmSec(25);

    g_pmu->gate_off(g_SlotNum, pmu_chan);
    g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.002, 0.005, DcvPmu::ForceCurrent);
    g_pmu->gate_on(g_SlotNum, pmu_chan);
    StiIDriver::WaitmSec(10);

    pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_LO, &meter_voltage);

    //debug
    if (dctm_debug) 
    {
        double pmuV = 0.0;
        g_pmu->set_measure_mode_voltage(g_SlotNum, pmu_chan, 16.0);
        g_pmu->measure(g_SlotNum, pmu_chan, &pmuV);
        printf("pmuV=%f\n", pmuV);
    }


    // check and log result
    rtnBool &= tester->DLog(AUTONUM, "DUTIO_DC_BPDZ Test", meter_voltage, -0.220, -0.175, U_V, " DUTIO DSDZ_BDZ Closed, DSDZ_GND Open", g_SlotNum, g_ChanNum);

    //pOviDriver -> SetCurrent(OviSlot, OVI_CHAN1, 0.0, 1.0, -1.0);
    g_pmu->gate_off(g_SlotNum, pmu_chan);
    g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 0.005, DcvPmu::ForceCurrent);
    //pOviDriver -> GateOff(OviSlot, OVI_CHAN1);
    g_pmu->gate_on(g_SlotNum, pmu_chan);
    StiIDriver::WaitmSec(1);








    // test #4

    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);

    // set up OVI channel 1 to drive DZ with 200 mA and measure at OVI

    dctm_relays = DCTM_DC_CONN_RELAY_DSDZ_BDZ;
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = DCTM_DC_CONN_RELAY_DSDZ_GND;
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);

    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

    g_pmu->gate_off(g_SlotNum, pmu_chan);
    g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.002, 0.005, DcvPmu::ForceCurrent);
    g_pmu->gate_on(g_SlotNum, pmu_chan);
    StiIDriver::WaitmSec(1);
    pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_LO, &meter_voltage);

    // check and log result
    rtnBool &= tester->DLog(AUTONUM, "DUTIO_DC_BPDZ Test", meter_voltage, -0.010, 0.010, U_V, " DUTIO DSDZ_BDZ Open, DSDZ_GND Closed", g_SlotNum, g_ChanNum);
    g_pmu->gate_off(g_SlotNum, pmu_chan);
    g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 0.005, DcvPmu::ForceCurrent);
    g_pmu->gate_on(g_SlotNum, pmu_chan);
    StiIDriver::WaitmSec(1);

    // disconnect the DCTM 

    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);

    dctm_relays = (DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP);
    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    dctm_relays = (DCTM_DC_CONN_RELAY_BRD_HPML_GND | DCTM_DC_CONN_RELAY_BRD_CAL_HPML |
                 DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DMHD_DMLD);
    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    StiIDriver::WaitmSec(25);

    if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);


    if (actm_present == 1)
    {
        // set up the ACTM to test the backplane IO 
        // test #5 - AC source and meter connectivity test

		pca9501_chicklet_bits = static_cast<unsigned char>(~(CHICKLET_LED_ON | DC_ENB));
        dctm_chicklet1.WritePort(pca9501_chicklet_bits);

        pDctmDriver -> SetACSrcFundamental( g_SlotNum, g_ChanNum, 1000.0, 0.0, 0.0, 1.0); 
        pDctmDriver -> SetACMsrCapture( g_SlotNum, g_ChanNum, 1);
        pDctmDriver -> SetACSrcOffset( g_SlotNum, g_ChanNum, 0.0);

        // 2 wire meter mode

        dctm_relays = (DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_FL_NL);  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // source relay connections

        dctm_relays = (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT);  
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // meter relay connections

        dctm_relays = (DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_ML_DUT);  
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // DUT relay connections to the chicklet

        dctm_relays = (DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB | DCTM_AC_CONN_MH_MHB | DCTM_AC_CONN_ML_MLB);  
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // unground meter inputs

        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, (DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX));
        StiIDriver::WaitmSec(25);

        // set the AC source to 2.0 VDC and measure with ACTM meter

        pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_BPSCMC Test", meter_voltage, 0.350, 0.450, U_V, " FH_FHB, FL_FLB, MH_MHB, ML_MLB Relays CLOSED", g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);

        // test #6, disconnect the FH_FHB relay

        dctm_relays = DCTM_AC_CONN_FH_FHB;  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // set the AC source to 2.0 VDC and measure with ACTM meter

        pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_BPSHDMC Test", meter_voltage, -0.05, 0.05, U_V, "FL_FLB, MH_MHB, ML_MLB Relays CLOSED, FH_FHB Relay OPEN", g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);

        // test #7, connect the FH_FHB relay, disconnect the FL_FLB relay

        dctm_relays = DCTM_AC_CONN_FH_FHB;  
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        dctm_relays = DCTM_AC_CONN_FL_FLB;  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // set the AC source to 2.0 VDC and measure with ACTM meter

        pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_BPSLDMC Test", meter_voltage, -0.05, 0.05, U_V, " FH_FHB, MH_MHB, ML_MLB Relays CLOSED, FL_FLB Relay OPEN", g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);

        // ground meter inputs

        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, (DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MUX_GND));
        StiIDriver::WaitmSec(25);

        // disconnect DUT relays

        dctm_relays = (DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB | DCTM_AC_CONN_MH_MHB | DCTM_AC_CONN_ML_MLB);  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // disconnect AC source relays

        dctm_relays = (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT);  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);

        // disconnect AC meter relays

        dctm_relays = (DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_ML_DUT);  
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(25);









        // test #8 - AC DZ functionality test via MUX 
        // drive DZ 5mAx100=500mV

        // Return the Board to the Init Condition and remove all AC and DC connections
        pDctmDriver->BoardInit(g_SlotNum); //pDctmDriver->SetDefault( g_SlotNum);
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_RELAY_ML_AB13 | DCTM_AC_RELAY_MH_AB24 |DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MH_MHB| DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_FL_NL );
        pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSDZ_GND);
        pDctmDriver->WaitmSec(5);

        if (g_ChanNum == 1)
          pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ1_ENB);

        else if (g_ChanNum == 2)
          pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ2_ENB);

        else if (g_ChanNum == 3)
          pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ3_ENB);

        else if (g_ChanNum == 4)
          pca9501_chicklet_bits = ~(CHICKLET_LED_ON | DZ4_ENB);

        dctm_chicklet1.WritePort(pca9501_chicklet_bits);

        // test DZ to AC Meter        
        // set AC source offset DAC to 0 volts
        pDctmDriver -> SetACSrcFundamental(g_SlotNum, g_ChanNum, 0.0, 0.0, 0.0, 0.0);
        pDctmDriver -> SetACSrcOffset(g_SlotNum, g_ChanNum, 0.0);
        pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);

if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);

        // Connect Meter Low to gnd and Meter Hi to DZ via Mux
        actm_relays = (
                       DCTM_AC_CONN_MH_BTSTRP | DCTM_AC_CONN_ML_BTSTRP | 
                       DCTM_AC_CONN_MH_DIRECT | DCTM_AC_CONN_ML_DIRECT |
                       DCTM_AC_CONN_MUX_DZ | DCTM_AC_CONN_MH_MUX | 
                       DCTM_AC_CONN_ML_MLB | DCTM_AC_CONN_ML_DUT | DCTM_AC_CONN_DZ_DZB
                      );  
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, actm_relays);

        dctm_relays = (DCTM_DC_CONN_RELAY_AB_BML | DCTM_DC_CONN_RELAY_BRD_AB1_AB2 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4 | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND );
        pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);

if (dctm_debug) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

        g_pmu->connect_force(g_SlotNum, pmu_chan);  // LOCAL
        g_pmu->close_relay_analog_bus_hi(g_SlotNum, pmu_chan, 1);
        StiIDriver::WaitmSec(25);

        g_pmu->gate_off(g_SlotNum, pmu_chan);
        g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.005, 0.005, DcvPmu::ForceCurrent);
        g_pmu->gate_on(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);

        // measure DZ via AC Meter
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        //debug
        if (dctm_debug) 
        {
            double pmuV = 0.0;
            g_pmu->set_measure_mode_voltage(g_SlotNum, pmu_chan, 16.0);
            g_pmu->measure(g_SlotNum, pmu_chan, &pmuV);
            printf("pmuV=%f\n", pmuV);
        }

        // check and log result
        rtnBool &= tester->DLog( AUTONUM, "DUTIO_AC_DZ_HI    Test", meter_voltage, 0.400, 0.600, U_V, " MUX_DZ, MH_MUX Driven High", g_SlotNum, g_ChanNum);


        // test #9 
        // drive DZ 0mAx100=0V

        g_pmu->gate_off(g_SlotNum, pmu_chan);
        g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 0.005, DcvPmu::ForceCurrent);
        g_pmu->gate_on(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);

        // measure DZ via AC Meter
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        //debug
        if (dctm_debug) 
        {
            double pmuV = 0.0;
            g_pmu->set_measure_mode_voltage(g_SlotNum, pmu_chan, 16.0);
            g_pmu->measure(g_SlotNum, pmu_chan, &pmuV);
            printf("pmuV=%f\n", pmuV);
        }

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_DZ_LO    Test", meter_voltage, -0.1, 0.1, U_V, " MUX_DZ, MH_MUX Driven Low", g_SlotNum, g_ChanNum);









        // test #10 - AC DZ functionality test via Source CM Output to MUX 
        // drive DZ 5mAx100=500mV

        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MUX_DZ);
        pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MUX_CM);
        StiIDriver::WaitmSec(1);

        g_pmu->gate_off(g_SlotNum, pmu_chan);
        g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.005, 0.005, DcvPmu::ForceCurrent);
        g_pmu->gate_on(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);

        // measure DZ via AC Meter
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        //debug
        if (dctm_debug) 
        {
            double pmuV = 0.0;
            g_pmu->set_measure_mode_voltage(g_SlotNum, pmu_chan, 16.0);
            g_pmu->measure(g_SlotNum, pmu_chan, &pmuV);
            printf("pmuV=%f\n", pmuV);
        }

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_DZ_CM_HI Test", meter_voltage, 0.400, 0.600, U_V, " MUX_CM, MH_MUX Driven High", g_SlotNum, g_ChanNum);
        g_pmu->gate_off(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);







        // test #11 - AC DZ functionality test via Source CM Output to MUX 
        // drive DZ 0mAx100=0mV

        g_pmu->gate_off(g_SlotNum, pmu_chan);
        g_pmu->force(g_SlotNum, pmu_chan, 1.0, 1.0, 0.0, 0.005, DcvPmu::ForceCurrent);
        g_pmu->gate_on(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);

        // measure DZ via AC Meter
        pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);
        pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

        //debug
        if (dctm_debug) 
        {
            double pmuV = 0.0;
            g_pmu->set_measure_mode_voltage(g_SlotNum, pmu_chan, 16.0);
            g_pmu->measure(g_SlotNum, pmu_chan, &pmuV);
            printf("pmuV=%f\n", pmuV);
        }

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_AC_DZ_CM_LO Test", meter_voltage, -0.1, 0.1, U_V, " MUX_CM, MH_MUX Driven Low", g_SlotNum, g_ChanNum);
        g_pmu->gate_off(g_SlotNum, pmu_chan);
        StiIDriver::WaitmSec(1);





        pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
        pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, (actm_relays | DCTM_AC_CONN_MUX_CM)  );
        pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSDZ_GND);
        pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
        pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
        StiIDriver::WaitmSec(1);

    }

    // test #12, 13, 14 & 15 
    // check TP1 and TP2, Note this was moved here due to the DLog AUTONUM mixing the test IDs with other channels

    if (g_ChanNum == 1)
    {
        g_ChanNum = 0;
        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP1_DRIVE_1);
        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP2_DRIVE_0);
        dctm_chicklet1.ReadPort(&chicklet_data);

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_TP1_HI Test", ((chicklet_data >> 5) & 1), 1, 1, U_NULL, " DUTIO TP1 Driven High", g_SlotNum, g_ChanNum);
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_TP2_LO Test", ((chicklet_data >> 6) & 1), 0, 0, U_NULL, " DUTIO TP2 Driven Low", g_SlotNum, g_ChanNum);

        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP1_DRIVE_0);
        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP2_DRIVE_1);
        dctm_chicklet1.ReadPort(&chicklet_data);

        // check and log result
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_TP1_LO Test", ((chicklet_data >> 5) & 1), 0, 0, U_NULL, " DUTIO TP1 Driven Low", g_SlotNum, g_ChanNum);
        rtnBool &= tester->DLog(AUTONUM, "DUTIO_TP2_HI Test", ((chicklet_data >> 6) & 1), 1, 1, U_NULL, " DUTIO TP2 Driven High", g_SlotNum, g_ChanNum);

        // clear TP1 and TP2

        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP1_DRIVE_0);
        pDctmDriver -> WriteRegister(g_SlotNum, (unsigned short) HYDRA_TP_CNTL_REG, (unsigned short) TP2_DRIVE_0);
        g_ChanNum = 1;
    }


    g_pmu->disconnect_force(g_SlotNum, pmu_chan);
    g_pmu->open_local_ground_sense(g_SlotNum);
    StiIDriver::WaitmSec(25);

    dctm_chicklet1.WritePort(0xff);

  } // if(isChickletStyle)

  if (currentLB == LB_DCTM_HVLB || currentLB == LB_DCTM_HCLB)
  {
	// test the BP connections in remote sense mode using the HVLB
	// set up source and meter
	
	pDctmDriver -> SetDCSrcCoarseDAC(g_SlotNum, g_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1);
	pDctmDriver -> SetDCSrcFineBuck(g_SlotNum, g_ChanNum, DCTM_DSRC_FINE_BUCK_OFF);
	pDctmDriver -> SetDCSrcDiffMode(g_SlotNum, g_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
	pDctmDriver -> SetDCSrcRange(g_SlotNum, g_ChanNum, 2.75);
	pDctmDriver -> SetDCMsrRange(g_SlotNum, g_ChanNum, 11.0);
	pDctmDriver -> SetDCSrcOffset(g_SlotNum, g_ChanNum, 0.0);
	
	// set source relays for remote sense
	
	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_DSHS_BHS |
				 DCTM_DC_CONN_RELAY_DSLS_BLS | DCTM_DC_CONN_RELAY_DSDZ_GND);
	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS);
	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	StiIDriver::WaitmSec(25);
	
	// set meter relays for 2 wire meter
	
	dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);  
	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	dctm_relays = (DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMLD_DMLP);
	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	dctm_relays = (DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND);  
	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	StiIDriver::WaitmSec(25);
	
	// set the source to 2.5 volts, measure with meter and compare for 5.0 volts +/- 10%
	
	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 2.5);
	StiIDriver::WaitmSec(1);
	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_HI_LO, &meter_voltage);

    // check and log result
    rtnBool &= tester->DLog(AUTONUM, "DUTIO_BPRS Test", meter_voltage, 4.5, 5.5, U_V, " DUTIO DSHS_BHS and DSLS_BLS Closed", g_SlotNum, g_ChanNum);
	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	StiIDriver::WaitmSec(1);
	
	// set source relays to initial state
	
	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF | DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSDZ_GND);
	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	StiIDriver::WaitmSec(25);
	
	// disconnect meter relays and short the meter
	
	dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);  
	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	dctm_relays = (DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND);  
	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	StiIDriver::WaitmSec(25);
  }

  // Return the Board to the Init Condition and remove all AC and DC connections
  pDctmDriver->SetDefault( g_SlotNum);
  pDctmDriver->WaitmSec(5);

 return( rtnBool );
} // dctm_ck::Paths_DUTIO() 


bool CheckGPIOState(int InsSlot, const char* comment, int limit)
{
	bool rtnBool = true;
	unsigned int data;
	using namespace PHX_DCTM::SEG1::CPIX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &cpiReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &cpiRegBus(instr->getRegisterBusByIndex(1)); //SEG1
	cpiReg.setRegisterBus(cpiRegBus);

	data = cpiReg.read(GPIO);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "GPIO register state", data, limit, limit, U_HEX16, comment, InsSlot, 0);

	return rtnBool;
}

bool DelayValidation(int InsSlot)
{
	tester->DLogTestSubtitle("DCTMx: Verification of Delay trace from SMUX to CPIx");

	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_DCTM::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_DELAY;
	mtxReg.write(WAIT, 0x1fff);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Delay", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Delay", 0x800); //GPIO3

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}


bool BusyValidation(int InsSlot)
{
	tester->DLogTestSubtitle("DCTMx: Verification of Busy trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_DCTM::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_BUSY;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.write(RLY, 0x00aa);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Busy", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Busy", 0x80); //GPIO2

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}


bool ErrorValidation(int InsSlot)
{
	tester->DLogTestSubtitle("DCTMx: Verification of Error trace from SMUX to CPIx");
	bool rtnBool = true;
	unsigned int data;
	int limit = 0;
	using namespace PHX_DCTM::SPIBUS::SMTX;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register  &mtxReg(hwc.getRegister());
	Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(InsSlot);
	Core::RegisterBus &mtxRegBus(instr->getRegisterBusByIndex(4)); //SPIBUS
	mtxReg.setRegisterBus(mtxRegBus);

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	data = mtxReg.read(STATUS);
	data &= (STATUS_DELAY | STATUS_BUSY | STATUS_ERROR);
	rtnBool &= tester->DLog(AUTONUM, "STATUS State", data, limit, limit, U_HEX16, "Status clear, status should be clean (0)", InsSlot, 0);

	limit = STATUS_ERROR;
	mtxReg.write(WAIT, 0x1fff);
	mtxReg.read(RLY);

	data = mtxReg.read(STATUS);
	data &= limit;
	rtnBool &= tester->DLog(AUTONUM, "STATUS register state", data, limit, limit, U_HEX16, " Error", InsSlot, 0);

	rtnBool &= CheckGPIOState(InsSlot, " Error", 0x8); //GPIO1

	mtxReg.write(DVAL_P, 0xc000); //reset Fifo
	mtxReg.write(STATUS, 0xc0);   //Clear error

	return rtnBool;
}

//---------------------------------------------------------------------
// Connect SmartMatrix force and measure relays
//---------------------------------------------------------------------
void DCTMX_SM_Connect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.  
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		// Program relay data directly from the given adapterboard ChannelID reference.
		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		reg.write(PHX_DCTM::SPIBUS::SMTX::RLY,rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

//---------------------------------------------------------------------
// Disconnect SmartMatrix force and measure relays
//---------------------------------------------------------------------
void DCTMX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr){
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
		int rlyData (Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(mtxRItem);
		reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

//---------------------------------------------------------------------
// Connect SmartMatrix sense relays
// Sense resources will be calculated via force resources
// The argument sm_rsrcs always should be DC Force resource
//---------------------------------------------------------------------
void DCTMX_SM_Connect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.  
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		// Program sense relay data directly from the given adapterboard ChannelID reference.
		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs));
		int rlyData (Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(snsRItem);
		reg.write(PHX_DCTM::SPIBUS::SMTX::RLY,rlyData);
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

//---------------------------------------------------------------------
// Disconnect SmartMatrix sense relays
//---------------------------------------------------------------------
void DCTMX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr){
		int insRelId(rItr.getInstrRelativeId());
		int mtxHwId(Phoenix::DCTM_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

		const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::DCTM_MatrixDefines::FSRsrcOffs));
		int rlyData (Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
		reg.setResource(snsRItem);
		reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
		rlyData &= 0xff00; //to open the relay
		reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, rlyData);
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

//---------------------------------------------------------------------
// Connect SmartMatrix DZ relays
// DZ resources will be calculated via DC force resources
// The argument sm_rsrcs always should be DC Force resource
//---------------------------------------------------------------------
void DCTMX_SM_Connect_DZ(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.  
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	bool hasDz(false);
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr) {
		int insRelId(rItr.getInstrRelativeId());
		int dzRelId(Phoenix::DCTM_MatrixDefines::calcDzId(insRelId));
		if (dzRelId >= 0) {
			// Program DZ relay data directly from the given adapterboard ChannelID reference.
			const Core::ResourceItem &dzRItem(rMgr.getResourceItem(rItr.getInstrInfo().getBaseRsrc() + dzRelId));
			int rlyData(Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
			reg.setResource(dzRItem);
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY,rlyData);
			hasDz = true;
		}
	}
	if (hasDz) { // Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
		Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
		tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
		hwc.usDelay() |= tag.get();
		hwc.usDelay().wait();
	}
}

//---------------------------------------------------------------------
// Disconnect SmartMatrix DZ relays
//---------------------------------------------------------------------
void DCTMX_SM_Disconnect_DZ(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	bool hasDz(false);
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr){
		int insRelId(rItr.getInstrRelativeId());
		int dzRelId(Phoenix::DCTM_MatrixDefines::calcDzId(insRelId));
		if (dzRelId >= 0)
		{
			const Core::ResourceItem &dzRItem(rMgr.getResourceItem(rItr.getInstrInfo().getBaseRsrc() + dzRelId));
			int rlyData(Phoenix::DCTM_MatrixDefines::calcRlyData(insRelId));
			reg.setResource(dzRItem);
			reg.write(PHX_DCTM::SPIBUS::SMTX::WAIT, 500); // Post 500e-6 delay into SmartMatrix fifo.
			rlyData &= 0xff00; //to open the relay
			reg.write(PHX_DCTM::SPIBUS::SMTX::RLY, rlyData);
			hasDz = true;
		}
	}
	if (hasDz) { // Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
		Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
		tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
		hwc.usDelay() |= tag.get();
		hwc.usDelay().wait();
	}
}

//---------------------------------------------------------------------
// DctmX_ck::Paths_DUTIO() test
//---------------------------------------------------------------------
bool DCTMXck_DutIO_Paths_Test(UINT SLOT, UINT CHAN, LB_TYPE currentLB)
{
	bool rtnBool = true;
	unsigned long long dctm_relays;
	unsigned long long actm_relays = 0;
	double meter_voltage;
	unsigned int actm_present;
	bool status;
	char comment[512];
	EV_String breakString = "";

	g_SlotNum = SLOT;
	g_ChanNum = CHAN;

	// Get pointer to instrument drivers
	Dctm* pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);

	if (pDctmDriver == NULL)
	{
		tester->DLogFailMessage(g_SlotNum, g_ChanNum, AUTONUM,
				"Internal Software Error", "Could not get pointer to Instrument Driver");
		rtnBool = false;
		return rtnBool;
	}

	tester->DLogTestSubtitle("DCTMx Paths_DUTIO Test");

	if (!isFingerBoardOK(SLOT, "LTXC_PHX_FINGER_DCTMX"))
	{
//		tester->DLogTestMessage(1,  "  Skipping DCTMx DUT IO Test");
		tester->DLogFailMessage(SLOT,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	// find out if an ACTM is present
	pDctmDriver->GetStatus(g_SlotNum, DCTM_BRD_FLAG_DC_AC_PRESENT, &status);

	if (status == 1)
	{
		actm_present = 1;
		tester->DLogTestMessage(0, "\tAC Riderboard: Is Present.");
	}
	else
	{
		actm_present = 0;
		tester->DLogTestMessage(0, "\tAC Riderboard: Is Not Present.");
	}

		std::ostringstream sName;
		sName << "Slot" << g_SlotNum << "." ;
		string slotName = sName.str();
		////Test-1.1 DC High Force and Low Force Relay Closed Tests////
	    pDctmDriver -> SetDCSrcCoarseDAC(g_SlotNum, g_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1);
	    pDctmDriver -> SetDCSrcFineBuck(g_SlotNum, g_ChanNum, DCTM_DSRC_FINE_BUCK_OFF);
	    pDctmDriver -> SetDCSrcDiffMode(g_SlotNum, g_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
	    pDctmDriver -> SetDCSrcRange(g_SlotNum, g_ChanNum, 2.75);
	    pDctmDriver -> SetDCMsrRange(g_SlotNum, g_ChanNum, 11.0);
	    pDctmDriver -> SetDCSrcOffset(g_SlotNum, g_ChanNum, 0.0);

	    // source relays set up for local sense
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSDZ_GND);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    StiIDriver::WaitmSec(25);

	    // set meter relays for 2 wire meter
	    dctm_relays = (DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_DSDZ_GND);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_DMHD_DMHP | DCTM_DC_CONN_RELAY_DMLD_DMLP);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    StiIDriver::WaitmSec(25);

	    std::ostringstream sm_dc_mh;
	    sm_dc_mh << slotName << "DCTMDC_" << g_ChanNum << "_A_MH" ;
	    std::ostringstream sm_dc_ml;
	    sm_dc_ml << slotName << "DCTMDC_" << g_ChanNum << "_A_ML" ;

    	const Core::Resource sm_dc_mh_rsrc(sm_dc_mh.str());
    	Core::Resource meas_rsrc(sm_dc_mh_rsrc);
    	const Core::Resource sm_dc_ml_rsrc(sm_dc_ml.str());
    	meas_rsrc += sm_dc_ml_rsrc;

    	//close SmartMatrix measure High and Low relays
    	DCTMX_SM_Connect(meas_rsrc);
    	StiIDriver::WaitmSec(5);

	    for (int test_num = 0; test_num < 5; ++test_num)
	    {
		    std::ostringstream sm_dc_hf;
		    sm_dc_hf << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_HF" ;
		    std::ostringstream sm_dc_lf;
		    sm_dc_lf << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_LF" ;

	    	const Core::Resource sm_dc_hf_rsrc(sm_dc_hf.str());
	    	Core::Resource rsrc(sm_dc_hf_rsrc);
	    	const Core::Resource sm_dc_lf_rsrc(sm_dc_lf.str());
	    	rsrc += sm_dc_lf_rsrc;

	    	//close SmartMatrix High force and Low force relays
	    	DCTMX_SM_Connect(rsrc);
	    	StiIDriver::WaitmSec(5);

	    	// set the source to 1.0 V and measure with DC meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	sprintf(comment," Closed relays: DC High Force %s and DC Low Force %s", sm_port_names[test_num], sm_port_names[test_num]);
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_HFLF_Closed Test", meter_voltage, 0.365, 0.429, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSLF_BLF, DSHF_BHF.\n");
            	breakString.concatSprintf("DC Meter closed relays: BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A), DML(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 400mV.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);

	    	//open SmartMatrix High force and Low force relays
	    	DCTMX_SM_Disconnect(rsrc);
	    	StiIDriver::WaitmSec(5);
	    }
	    ////////////////////////////////////////////////////////////////////////////////////////////////////////

	    ////Test-1.2 DC High Force and Low Force Relay Open Tests////
		std::ostringstream sm_dc_hf_a;
		sm_dc_hf_a << slotName << "DCTMDC_" << g_ChanNum << "_A_HF" ;
		const Core::Resource sm_dc_hf_a_rsrc(sm_dc_hf_a.str());

		std::ostringstream sm_dc_hf_b;
		sm_dc_hf_b << slotName << "DCTMDC_" << g_ChanNum << "_B_HF" ;
		const Core::Resource sm_dc_hf_b_rsrc(sm_dc_hf_b.str());
		Core::Resource rsrc_test3(sm_dc_hf_b_rsrc);

		std::ostringstream sm_dc_hf_c;
		sm_dc_hf_c << slotName << "DCTMDC_" << g_ChanNum << "_C_HF" ;
		const Core::Resource sm_dc_hf_c_rsrc(sm_dc_hf_c.str());
		rsrc_test3 += sm_dc_hf_c_rsrc;

		std::ostringstream sm_dc_hf_d;
		sm_dc_hf_d << slotName << "DCTMDC_" << g_ChanNum << "_D_HF" ;
		const Core::Resource sm_dc_hf_d_rsrc(sm_dc_hf_d.str());
		rsrc_test3 += sm_dc_hf_d_rsrc;

		std::ostringstream sm_dc_hf_alta;
		sm_dc_hf_alta << slotName << "DCTMDC_" << g_ChanNum << "_AltA_HF" ;
		const Core::Resource sm_dc_hf_alta_rsrc(sm_dc_hf_alta.str());
		rsrc_test3 += sm_dc_hf_alta_rsrc;

		std::ostringstream sm_dc_lf_a;
		sm_dc_lf_a << slotName << "DCTMDC_" << g_ChanNum << "_A_LF" ;
		const Core::Resource sm_dc_lf_a_rsrc(sm_dc_lf_a.str());
		rsrc_test3 += sm_dc_lf_a_rsrc;

		std::ostringstream sm_dc_lf_b;
		sm_dc_lf_b << slotName << "DCTMDC_" << g_ChanNum << "_B_LF" ;
		const Core::Resource sm_dc_lf_b_rsrc(sm_dc_lf_b.str());
		Core::Resource rsrc_test4(sm_dc_lf_b_rsrc);

		std::ostringstream sm_dc_lf_c;
		sm_dc_lf_c << slotName << "DCTMDC_" << g_ChanNum << "_C_LF" ;
		const Core::Resource sm_dc_lf_c_rsrc(sm_dc_lf_c.str());
		rsrc_test4 += sm_dc_lf_c_rsrc;

		std::ostringstream sm_dc_lf_d;
		sm_dc_lf_d << slotName << "DCTMDC_" << g_ChanNum << "_D_LF" ;
		const Core::Resource sm_dc_lf_d_rsrc(sm_dc_lf_d.str());
		rsrc_test4 += sm_dc_lf_d_rsrc;

		std::ostringstream sm_dc_lf_alta;
		sm_dc_lf_alta << slotName << "DCTMDC_" << g_ChanNum << "_AltA_LF" ;
		const Core::Resource sm_dc_lf_alta_rsrc(sm_dc_lf_alta.str());
		rsrc_test4 += sm_dc_lf_alta_rsrc;

	    for (int test_num = 0; test_num < 4; ++test_num)
	    {
	    	if (test_num == 0)
	    	{
	    		sprintf(comment," Open relays: DC High Force A,B,C,D,AltA and DC Low Force B,C,D,AltA");

		    	//close SmartMatrix Low force relay A
		    	DCTMX_SM_Connect(sm_dc_lf_a_rsrc);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else if (test_num == 1)
	    	{
	    		sprintf(comment," Open relays: DC High Force B,C,D,AltA and DC Low Force A,B,C,D,AltA");

		    	//open SmartMatrix Low force relay A(closed previously)
		    	DCTMX_SM_Disconnect(sm_dc_lf_a_rsrc);
		    	StiIDriver::WaitmSec(5);

		    	//close SmartMatrix High force relay A
		    	DCTMX_SM_Connect(sm_dc_hf_a_rsrc);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else if (test_num == 2)
	    	{
	    		sprintf(comment," Open relays: DC Low Force B,C,D,AltA and DSHF_BHF");

	    		pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHF_BHF);

		    	//close SmartMatrix High force relays B,C,D,AltA and Low Force A
		    	DCTMX_SM_Connect(rsrc_test3);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else
	    	{
	    		sprintf(comment," Open relays: DC High Force B,C,D,AltA and DSLF_BLF");

	    		pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHF_BHF);
	    		pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSLF_BLF);

		    	//open SmartMatrix High force relays B,C,D,AltA(closed previously)
	    		rsrc_test3 -= sm_dc_lf_a_rsrc;
		    	DCTMX_SM_Disconnect(rsrc_test3);
		    	StiIDriver::WaitmSec(5);

		    	//close SmartMatrix Low force relays B,C,D,AltA
		    	DCTMX_SM_Connect(rsrc_test4);
		    	StiIDriver::WaitmSec(5);
	    	}

	    	// set the source to 1.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_HFLF_Open Test", meter_voltage, -0.1, 0.1, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND.\n");
            	breakString.concatSprintf("DC Meter closed relays: BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A), DML(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 0V.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);
	    }

    	//open SmartMatrix Low force relays A,B,C,D,AltA and High force A(closed previously)
		rsrc_test4 += sm_dc_hf_a_rsrc;
		rsrc_test4 += sm_dc_lf_a_rsrc;
    	DCTMX_SM_Disconnect(rsrc_test4);
    	StiIDriver::WaitmSec(5);

    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHF_BHF);
	    ////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-2.1 DC High Sense and Low Sense Relay Closed Tests////
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);

	    for (int test_num = 0; test_num < 5; ++test_num)
	    {
		    std::ostringstream sm_dc_hf;
		    sm_dc_hf << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_HF" ;
		    std::ostringstream sm_dc_lf;
		    sm_dc_lf << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_LF" ;

	    	const Core::Resource sm_dc_hf_rsrc(sm_dc_hf.str());
	    	Core::Resource rsrc(sm_dc_hf_rsrc);
	    	const Core::Resource sm_dc_lf_rsrc(sm_dc_lf.str());
	    	rsrc += sm_dc_lf_rsrc;

	    	//close SmartMatrix High sense and Low sense relays(sense resources will be calculated via force resources)
	    	DCTMX_SM_Connect_Sense(rsrc);
	    	StiIDriver::WaitmSec(5);

	    	// set the source to 1.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	sprintf(comment," Closed relays: DC High Sense %s and DC Low Sense %s", sm_port_names[test_num], sm_port_names[test_num]);
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_HSLS_Closed Test", meter_voltage, 0.59, 0.69, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSLS_BLS, DSHS_BHS.\n");
            	breakString.concatSprintf("DC Meter closed relays: BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A), DML(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 641mV.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);

	    	//open SmartMatrix High sense and Low sense relays
	    	DCTMX_SM_Disconnect_Sense(rsrc);
	    	StiIDriver::WaitmSec(5);
	    }
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-2.2 DC High Sense and Low Sense Relay Open Tests////
	    for (int test_num = 0; test_num < 4; ++test_num)
	    {
	    	if (test_num == 0)
	    	{
	    		sprintf(comment," Open relays: DC High Sense A,B,C,D,AltA and DC Low Sense B,C,D,AltA");

		    	//close SmartMatrix Low sense relay A
		    	DCTMX_SM_Connect_Sense(sm_dc_lf_a_rsrc);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else if (test_num == 1)
	    	{
	    		sprintf(comment," Open relays: DC High Sense B,C,D,AltA and DC Low Sense A,B,C,D,AltA");

		    	//open SmartMatrix Low sense relay A(closed previously)
		    	DCTMX_SM_Disconnect_Sense(sm_dc_lf_a_rsrc);
		    	StiIDriver::WaitmSec(5);

		    	//close SmartMatrix High sense relay A
		    	DCTMX_SM_Connect_Sense(sm_dc_hf_a_rsrc);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else if (test_num == 2)
	    	{
	    		sprintf(comment," Open relays: DC Low Sense B,C,D,AltA and DSHS_BHS");

	    		pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHS_BHS);

		    	//close SmartMatrix High sense relays B,C,D,AltA and Low sense A
	    		rsrc_test3 += sm_dc_lf_a_rsrc;
		    	DCTMX_SM_Connect_Sense(rsrc_test3);
		    	StiIDriver::WaitmSec(5);
	    	}
	    	else
	    	{
	    		sprintf(comment," Open relays: DC High Sense B,C,D,AltA and DSLS_BLS");

	    		pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHS_BHS);
	    		pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSLS_BLS);

		    	//open SmartMatrix High sense relays B,C,D,AltA(closed previously)
	    		rsrc_test3 -= sm_dc_lf_a_rsrc;
		    	DCTMX_SM_Disconnect_Sense(rsrc_test3);
		    	StiIDriver::WaitmSec(5);

		    	//close SmartMatrix Low sense relays B,C,D,AltA
				rsrc_test4 -= sm_dc_hf_a_rsrc;
				rsrc_test4 -= sm_dc_lf_a_rsrc;
		    	DCTMX_SM_Connect_Sense(rsrc_test4);
		    	StiIDriver::WaitmSec(5);
	    	}

	    	// set the source to 1.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_HSLS_Open Test", meter_voltage, -0.1, 0.1, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND.\n");
            	breakString.concatSprintf("DC Meter closed relays: BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A), DML(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 0V.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);
	    }

    	//open SmartMatrix Low sense relays A,B,C,D,AltA and High sense A(closed previously)
		rsrc_test4 += sm_dc_hf_a_rsrc;
		rsrc_test4 += sm_dc_lf_a_rsrc;
    	DCTMX_SM_Disconnect_Sense(rsrc_test4);
    	StiIDriver::WaitmSec(5);

    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHS_BHS);
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-3.1 DC Measure High Switch Closed Tests////
	    dctm_relays = (DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPMH_DMHD);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSLF_BLF);

    	//close SmartMatrix Low force A relays
    	DCTMX_SM_Connect(sm_dc_lf_a_rsrc);
    	StiIDriver::WaitmSec(5);

    	Core::Resource mh_rsrc; //will be used later in Open tests
    	for (int test_num = 0; test_num < 5; ++test_num)
    	{
		    std::ostringstream sm_dc_mh;
		    sm_dc_mh << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_MH" ;
	    	const Core::Resource sm_dc_mh_rsrc(sm_dc_mh.str());
	    	mh_rsrc += sm_dc_mh_rsrc;

	    	//close SmartMatrix measure high relay
	    	DCTMX_SM_Connect(sm_dc_mh_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	// set the source to 1.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	sprintf(comment," Closed relay: DC Measure High %s", sm_port_names[test_num]);
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_MH_Closed Test", meter_voltage, 0.63, 0.73, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSLF_BLF, DFL(A).\n");
            	breakString.concatSprintf("DC Meter closed relays: HPMH_DSHS, HPMH_DMHD, BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DML(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 679mV.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);

	    	//open SmartMatrix measure high relay
	    	DCTMX_SM_Disconnect(sm_dc_mh_rsrc);
	    	StiIDriver::WaitmSec(5);
    	}
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-3.2 DC Measure High Switch Open Tests////
    	//first test
    	// set the source to 1.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relays: DC Measure High A,B,C,D,AltA");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_MH_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSLF_BLF, DFL(A).\n");
	breakString.concatSprintf("DC Meter closed relays: HPMH_DSHS, HPMH_DMHD, BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DML(A).\n");
	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 2V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//second test
    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_BMH_DMHD);

    	//close SmartMatrix measure high relays
    	DCTMX_SM_Connect(mh_rsrc);
    	StiIDriver::WaitmSec(5);

    	// set the source to 1.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relay: BMH_DMHD");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_MH_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSLF_BLF, DFL(A).\n");
	breakString.concatSprintf("DC Meter closed relays: HPMH_DSHS, HPMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DML(A).\n");
	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 2V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//open SmartMatrix measure high relays
    	DCTMX_SM_Disconnect(mh_rsrc);
    	StiIDriver::WaitmSec(5);

    	//open SmartMatrix Low force A relays
    	DCTMX_SM_Disconnect(sm_dc_lf_a_rsrc);
    	StiIDriver::WaitmSec(5);

	    dctm_relays = (DCTM_DC_CONN_RELAY_HPMH_DSHS | DCTM_DC_CONN_RELAY_HPMH_DMHD);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-4.1 DC Measure Low Switch Closed Tests////
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSHF_BHF);
    	dctm_relays = (DCTM_DC_CONN_RELAY_HPML_DSLS | DCTM_DC_CONN_RELAY_HPML_DMLD);
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_BMH_DMHD);

    	//close SmartMatrix High force A relay
    	DCTMX_SM_Connect(sm_dc_hf_a_rsrc);
    	StiIDriver::WaitmSec(5);

    	//close SmartMatrix measure high A relay
    	DCTMX_SM_Connect(sm_dc_mh_rsrc);
    	StiIDriver::WaitmSec(5);

    	Core::Resource ml_rsrc; //will be used later in Open tests
    	for (int test_num = 0; test_num < 5; ++test_num)
    	{
		    std::ostringstream sm_dc_ml;
		    sm_dc_ml << slotName << "DCTMDC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_ML" ;
	    	const Core::Resource sm_dc_ml_rsrc(sm_dc_ml.str());
	    	ml_rsrc += sm_dc_ml_rsrc;

	    	//close SmartMatrix measure low relay
	    	DCTMX_SM_Connect(sm_dc_ml_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	// set the source to 1.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	sprintf(comment," Closed relay: DC Measure Low %s", sm_port_names[test_num]);
	    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_ML_Closed Test", meter_voltage, 0.63, 0.73, U_V, comment, g_SlotNum, g_ChanNum);

            	breakString = "";
            	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSHF_BHF, DFH(A).\n");
            	breakString.concatSprintf("DC Meter closed relays: HPML_DSLS, HPML_DMLD, BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A).\n");
            	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
            	breakString.concatSprintf("The DC meter should measure 679mV.\n");
            	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);

	    	//open SmartMatrix measure low relay
	    	DCTMX_SM_Disconnect(sm_dc_ml_rsrc);
	    	StiIDriver::WaitmSec(5);
    	}
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-4.2 DC Measure Low Switch Open Tests////
    	//first test
    	// set the source to 1.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relays: DC Measure Low A,B,C,D,AltA");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_ML_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSHF_BHF, DFH(A).\n");
	breakString.concatSprintf("DC Meter closed relays: HPML_DSLS, HPML_DMLD, BMH_DMHD, BML_DMLD, DMLP_GND, DMHP_DMLP, DMH(A).\n");
	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 2V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//second test
    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_BML_DMLD);

    	//close SmartMatrix measure low relays
    	DCTMX_SM_Connect(ml_rsrc);
    	StiIDriver::WaitmSec(5);

    	// set the source to 1.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 1.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relay: BML_DMLD");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DC_ML_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSDZ_GND, DSHF_BHF, DFH(A).\n");
	breakString.concatSprintf("DC Meter closed relays: HPML_DSLS, HPML_DMLD, BMH_DMHD, DMLP_GND, DMHP_DMLP, DMH(A).\n");
	breakString.concatSprintf("The DC source then forces 1V(full differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 2V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//open SmartMatrix measure low relays
    	DCTMX_SM_Disconnect(ml_rsrc);
    	StiIDriver::WaitmSec(5);

    	//open SmartMatrix High force A relay
    	DCTMX_SM_Disconnect(sm_dc_hf_a_rsrc);
    	StiIDriver::WaitmSec(5);

	    //open SmartMatrix measure High and Low relays
    	DCTMX_SM_Disconnect(meas_rsrc);
    	StiIDriver::WaitmSec(5);
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-5.1 DZ Relay Closed Tests////
    	pDctmDriver -> BoardInit(g_SlotNum);
    	pDctmDriver -> SetDefault( g_SlotNum);
    	pDctmDriver -> WaitmSec(5);

    	pDctmDriver -> SetDCSrcCoarseDAC(g_SlotNum, g_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1);
    	pDctmDriver -> SetDCSrcFineBuck(g_SlotNum, g_ChanNum, DCTM_DSRC_FINE_BUCK_OFF);
    	pDctmDriver -> SetDCSrcDiffMode(g_SlotNum, g_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
    	pDctmDriver -> SetDCSrcRange(g_SlotNum, g_ChanNum, 5.5);
    	pDctmDriver -> SetDCMsrRange(g_SlotNum, g_ChanNum, 11.0);
    	pDctmDriver -> SetDCSrcOffset(g_SlotNum, g_ChanNum, 0.0);

    	// source relays set up for local sense
    	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS);
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF);
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	StiIDriver::WaitmSec(25);
	
        dctm_relays = (DCTM_DC_CONN_RELAY_DSDZ_BDZ | DCTM_DC_CONN_RELAY_DMLP_GND | DCTM_DC_CONN_RELAY_BRD_HPML_GND |
                     DCTM_DC_CONN_RELAY_BRD_CAL_HPML | DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DMHD_DMHP |
                     DCTM_DC_CONN_RELAY_DMHD_DMLD);
        pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);

        dctm_relays = (DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP | DCTM_DC_CONN_RELAY_DSDZ_GND);
        pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(5);

    	//close SmartMatrix High force A relay
    	DCTMX_SM_Connect(sm_dc_hf_a_rsrc);
    	StiIDriver::WaitmSec(5);

    	//close SmartMatrix Low force A relay
    	DCTMX_SM_Connect(sm_dc_lf_a_rsrc);
    	StiIDriver::WaitmSec(5);

        Core::Resource dz_rsrc; //will be used later in Open tests
        for (int test_num = 0; test_num < 4; ++test_num)
        {
        	if (test_num == 0)
        	{
        		//close SmartMatrix DZ relay A
        		DCTMX_SM_Connect_DZ(sm_dc_hf_a_rsrc);
        		StiIDriver::WaitmSec(5);
        		dz_rsrc = sm_dc_hf_a_rsrc;
        	}
        	else if (test_num == 1)
        	{
        		//open SmartMatrix DZ relay A(closed previously)
        		DCTMX_SM_Disconnect_DZ(sm_dc_hf_a_rsrc);
        		StiIDriver::WaitmSec(5);

        		//close SmartMatrix DZ relay B
        		DCTMX_SM_Connect_DZ(sm_dc_hf_b_rsrc);
        		StiIDriver::WaitmSec(5);
        		dz_rsrc += sm_dc_hf_b_rsrc;
        	}
        	else if (test_num == 2)
        	{
        		//open SmartMatrix DZ relay B(closed previously)
        		DCTMX_SM_Disconnect_DZ(sm_dc_hf_b_rsrc);
        		StiIDriver::WaitmSec(5);

        		//close SmartMatrix DZ relay C
        		DCTMX_SM_Connect_DZ(sm_dc_hf_c_rsrc);
        		StiIDriver::WaitmSec(5);
        		dz_rsrc += sm_dc_hf_c_rsrc;
        	}
        	else
        	{
        		//open SmartMatrix DZ relay C(closed previously)
        		DCTMX_SM_Disconnect_DZ(sm_dc_hf_c_rsrc);
        		StiIDriver::WaitmSec(5);

        		//close SmartMatrix DZ relay D
        		DCTMX_SM_Connect_DZ(sm_dc_hf_d_rsrc);
        		StiIDriver::WaitmSec(5);
        		dz_rsrc += sm_dc_hf_d_rsrc;
        	}

	    	// set the source to 5.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 5.0);
	    	StiIDriver::WaitmSec(1);
	    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

	    	// check and log result
	    	sprintf(comment," Closed relays: DSDZ_BDZ and DC Ground %s", sm_port_names[test_num]);
	    	if (actm_present == 1)
	    		rtnBool &= tester->DLog(AUTONUM, "SM_DZ_Closed Test(with AC)", meter_voltage, 2.0, 4.0, U_V, comment, g_SlotNum, g_ChanNum);
	    	else
	    		rtnBool &= tester->DLog(AUTONUM, "SM_DZ_Closed Test(without AC)", meter_voltage, 2.0, 4.0, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
		breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSHF_BHF, DSLF_BLF, DFH(A), DFL(A), DSDZ_BDZ.\n");
		breakString.concatSprintf("DC Meter closed relays: BRD_HPML_GND, BRD_CAL_HPML, DMHD_DMHP, HPML_DMLD, DMHD_DMLD, DMLP_GND.\n");
		breakString.concatSprintf("The DC source then forces 5V(pseudo-differential mode) to the finger board.\n");
		breakString.concatSprintf("The DC meter should measure 2.5V with the ACTMx or 3.5V without ACTMx.\n");
		DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	StiIDriver::WaitmSec(1);
        }

    	//open SmartMatrix DZ relay D(closed previously)
    	DCTMX_SM_Disconnect_DZ(sm_dc_hf_d_rsrc);
    	StiIDriver::WaitmSec(5);
    	////////////////////////////////////////////////////////////////////////////////////////////////////////

    	////Test-5.2 DZ Relay Open Tests////
    	//first test
    	pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSDZ_GND);

    	// set the source to 5.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 5.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relays: DC Ground A,B,C,D");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DZ_Open Test", meter_voltage, -0.1, 0.1, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSHF_BHF, DSLF_BLF, DFH(A), DFL(A), DSDZ_GND, DSDZ_BDZ.\n");
	breakString.concatSprintf("DC Meter closed relays: BRD_HPML_GND, BRD_CAL_HPML, DMHD_DMHP, HPML_DMLD, DMHD_DMLD, DMLP_GND.\n");
	breakString.concatSprintf("The DC source then forces 5V(pseudo-differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 0V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//second test
    	pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSDZ_BDZ);

    	//close SmartMatrix DZ relays
    	DCTMX_SM_Connect_DZ(dz_rsrc);
    	StiIDriver::WaitmSec(5);

    	// set the source to 5.0 V and measure with DCTM meter
    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 5.0);
    	StiIDriver::WaitmSec(1);
    	pDctmDriver -> GetDCMsrValue(g_SlotNum, g_ChanNum, DCTM_DMSR_RESULT_MH_ML, &meter_voltage);

    	// check and log result
    	sprintf(comment," Open relay: DSDZ_BDZ");
    	rtnBool &= tester->DLog(AUTONUM, "SM_DZ_Open Test", meter_voltage, -0.1, 0.1, U_V, comment, g_SlotNum, g_ChanNum);

	breakString = "";
	breakString.concatSprintf("DC Source closed relays: DSHF_DSHS, DSLF_DSLS, DSHF_BHF, DSLF_BLF, DFH(A), DFL(A), DSDZ_GND.\n");
	breakString.concatSprintf("DC Meter closed relays: BRD_HPML_GND, BRD_CAL_HPML, DMHD_DMHP, HPML_DMLD, DMHD_DMLD, DMLP_GND.\n");
	breakString.concatSprintf("The DC source then forces 5V(pseudo-differential mode) to the finger board.\n");
	breakString.concatSprintf("The DC meter should measure 0V.\n");
	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
    	StiIDriver::WaitmSec(1);

    	//open SmartMatrix DZ relays
    	DCTMX_SM_Disconnect_DZ(dz_rsrc);
    	StiIDriver::WaitmSec(5);
    	////////////////////////////////////////////////////////////////////////////////////////////////////////
    	//open SmartMatrix High force A relay
    	DCTMX_SM_Disconnect(sm_dc_hf_a_rsrc);
    	StiIDriver::WaitmSec(5);

    	//open SmartMatrix Low force A relay
    	DCTMX_SM_Disconnect(sm_dc_lf_a_rsrc);
    	StiIDriver::WaitmSec(5);


        // disconnect the DCTM
        dctm_relays = (DCTM_DC_CONN_RELAY_DMLD_DMLP | DCTM_DC_CONN_RELAY_DMHP_DMLP);
        pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
        dctm_relays = (DCTM_DC_CONN_RELAY_BRD_HPML_GND | DCTM_DC_CONN_RELAY_BRD_CAL_HPML |
                     DCTM_DC_CONN_RELAY_HPML_DMLD | DCTM_DC_CONN_RELAY_DMHD_DMLD);
        pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF |
	    			DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
	    dctm_relays = (DCTM_DC_CONN_RELAY_BMH_DMHD | DCTM_DC_CONN_RELAY_BML_DMLD);
	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
        StiIDriver::WaitmSec(5);

    	if (actm_present == 1)
    	{

    		////Test-6.1 AC High Force and Low Force Relay Closed Tests////
            pDctmDriver -> SetACSrcFundamental( g_SlotNum, g_ChanNum, 1000.0, 0.0, 0.0, 1.0);
            pDctmDriver -> SetACMsrCapture( g_SlotNum, g_ChanNum, 1);
            pDctmDriver -> SetACSrcOffset( g_SlotNum, g_ChanNum, 0.0);

            // 2 wire meter mode
            dctm_relays = (DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_FL_NL);
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, dctm_relays);
            StiIDriver::WaitmSec(5);

            // source relay connections
            dctm_relays = (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FL_DUT);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
            StiIDriver::WaitmSec(5);

            // meter relay connections
            dctm_relays = (DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_ML_DUT);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
            StiIDriver::WaitmSec(5);

            // DUT relay connections
            dctm_relays = (DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB | DCTM_AC_CONN_MH_MHB | DCTM_AC_CONN_ML_MLB);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, dctm_relays);
            StiIDriver::WaitmSec(5);

            // unground meter inputs
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, (DCTM_AC_CONN_MH_MUX | DCTM_AC_CONN_ML_MUX));
            StiIDriver::WaitmSec(5);

    	    std::ostringstream sm_ac_mh;
    	    sm_ac_mh << slotName << "DCTMAC_" << g_ChanNum << "_A_MH" ;
    	    std::ostringstream sm_ac_ml;
    	    sm_ac_ml << slotName << "DCTMAC_" << g_ChanNum << "_A_ML" ;

        	const Core::Resource sm_ac_mh_rsrc(sm_ac_mh.str());
        	Core::Resource meas_ac_rsrc(sm_ac_mh_rsrc);
        	const Core::Resource sm_ac_ml_rsrc(sm_ac_ml.str());
        	meas_ac_rsrc += sm_ac_ml_rsrc;

        	//close SmartMatrix AC measure High and Low relays
        	DCTMX_SM_Connect(meas_ac_rsrc);
        	StiIDriver::WaitmSec(5);

    		Core::Resource sm_ac_hf_rsrcs; //will be used later in Open tests
    		Core::Resource sm_ac_lf_rsrcs; //will be used later in Open tests
    		for (int test_num = 0; test_num < 5; ++test_num)
        	{
    		    std::ostringstream sm_ac_hf;
    		    sm_ac_hf << slotName << "DCTMAC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_HF" ;
    		    std::ostringstream sm_ac_lf;
    		    sm_ac_lf << slotName << "DCTMAC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_LF" ;

    	    	const Core::Resource sm_ac_hf_rsrc(sm_ac_hf.str());
    	    	Core::Resource rsrc(sm_ac_hf_rsrc);
    	    	const Core::Resource sm_ac_lf_rsrc(sm_ac_lf.str());
    	    	rsrc += sm_ac_lf_rsrc;

    	    	//close SmartMatrix AC High force and Low force relays
    	    	DCTMX_SM_Connect(rsrc);
    	    	StiIDriver::WaitmSec(5);

    	    	sm_ac_hf_rsrcs += sm_ac_hf_rsrc; //for open tests
    	    	sm_ac_lf_rsrcs += sm_ac_lf_rsrc;

                // set the AC source to 2.0 VDC and measure with ACTM meter
                pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

                // check and log result
                sprintf(comment," Closed relays: AC High Force %s and AC Low Force %s", sm_port_names[test_num], sm_port_names[test_num]);
                rtnBool &= tester->DLog(AUTONUM, "SM_AC_HFLF_Closed Test", meter_voltage, 0.633, 0.7, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
		breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
		breakString.concatSprintf("AC Source closed relays: FH_FHB, FL_FLB, FH_DUT, FL_DUT.\n");
		breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AMH, AML, AMH(A), AML(A), MH_DUT, ML_DUT.\n");
		breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
		breakString.concatSprintf("The AC meter should measure 667mV.\n");
		DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

                pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
                pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);

    	    	//open SmartMatrix AC High force and Low force relays
    	    	DCTMX_SM_Disconnect(rsrc);
    	    	StiIDriver::WaitmSec(5);
        	}
    		////////////////////////////////////////////////////////////////////////////////////////////////////////

    		////Test-6.2 AC High Force and Low Force Relay Open Tests////
    		std::ostringstream sm_ac_hf_a;
    		sm_ac_hf_a << slotName << "DCTMAC_" << g_ChanNum << "_A_HF" ;
    		const Core::Resource sm_ac_hf_a_rsrc(sm_ac_hf_a.str());

    		std::ostringstream sm_ac_lf_a;
    		sm_ac_lf_a << slotName << "DCTMAC_" << g_ChanNum << "_A_LF" ;
    		const Core::Resource sm_ac_lf_a_rsrc(sm_ac_lf_a.str());

    		for (int test_num = 0; test_num < 6; ++test_num)
    		{
    			if (test_num == 0)
    			{
    				sprintf(comment," Open relays: AC High Force A,B,C,D,AltA and AC Low Force B,C,D,AltA");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FH_FHB, FL_FLB, FH_DUT, FL_DUT.\n");

    				//close SmartMatrix AC Low force relay A
    				DCTMX_SM_Connect(sm_ac_lf_a_rsrc);
    				StiIDriver::WaitmSec(5);
    			}
    			else if (test_num == 1)
    			{
    				sprintf(comment," Open relays: AC High Force B,C,D,AltA and AC Low Force A,B,C,D,AltA");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FH_FHB, FL_FLB, FH_DUT, FL_DUT.\n");

    				//open SmartMatrix AC Low force relay A(previously closed)
    				DCTMX_SM_Disconnect(sm_ac_lf_a_rsrc);
    				StiIDriver::WaitmSec(5);

    				//close SmartMatrix AC High force relay A
    				DCTMX_SM_Connect(sm_ac_hf_a_rsrc);
    				StiIDriver::WaitmSec(5);
    			}
    			else if (test_num == 2)
    			{
    				sprintf(comment," Open relays: AC High Force B,C,D,AltA, AC Low Force B,C,D,AltA and AC_CONN_FH_DUT");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FH_FHB, FL_FLB, FL_DUT.\n");

    				pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_DUT);
    				StiIDriver::WaitmSec(5);

    				//close SmartMatrix AC Low force relay A
    				DCTMX_SM_Connect(sm_ac_lf_a_rsrc);
    				StiIDriver::WaitmSec(5);
    			}
    			else if (test_num == 3)
    			{
    				sprintf(comment," Open relays: AC High Force B,C,D,AltA, AC Low Force B,C,D,AltA and AC_CONN_FL_DUT");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FH_FHB, FL_FLB, FH_DUT.\n");

    				pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_DUT);
    				StiIDriver::WaitmSec(5);
    				pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_DUT);
    				StiIDriver::WaitmSec(5);
    			}
    			else if (test_num == 4)
    			{
    				sprintf(comment," Open relays: AC Low Force B,C,D,AltA and AC_CONN_FH_FHB");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FL_FLB, FH_DUT, FL_DUT.\n");

    				pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_FHB);
    				StiIDriver::WaitmSec(5);
    				pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_DUT);
    				StiIDriver::WaitmSec(5);

    				//close SmartMatrix AC High force relays
    				sm_ac_hf_rsrcs -= sm_ac_hf_a_rsrc; //relay A is already closed
    				DCTMX_SM_Connect(sm_ac_hf_rsrcs);
    				StiIDriver::WaitmSec(5);
    			}
    			else
    			{
    				sprintf(comment," Open relays: AC High Force B,C,D,AltA and AC_CONN_FL_FLB");
    	        	breakString = "";
    	        	breakString.concatSprintf("DC Source closed relays: DSDZ_GND.\n");
    	        	breakString.concatSprintf("AC Source closed relays: FH_FHB, FH_DUT, FL_DUT.\n");

    				pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_FLB);
    				StiIDriver::WaitmSec(5);
    				pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_FHB);
    				StiIDriver::WaitmSec(5);

    				//open SmartMatrix AC High force relays B,C,D,AltA
    				DCTMX_SM_Disconnect(sm_ac_hf_rsrcs);
    				StiIDriver::WaitmSec(5);

    				//close SmartMatrix AC Low force relays
    				sm_ac_lf_rsrcs -= sm_ac_lf_a_rsrc; //relay A is already closed
    				DCTMX_SM_Connect(sm_ac_lf_rsrcs);
    				StiIDriver::WaitmSec(5);
    			}

    			// set the AC source to 2.0 VDC and measure with ACTM meter
    			pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
    			StiIDriver::WaitmSec(1);
    			pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
    			StiIDriver::WaitmSec(1);
    			pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

    			// check and log result
    			rtnBool &= tester->DLog(AUTONUM, "SM_AC_HFLF_Open Test", meter_voltage, -0.1, 0.1, U_V, comment, g_SlotNum, g_ChanNum);

    	        	breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AMH, AML, AMH(A), AML(A), MH_DUT, ML_DUT.\n");
    	        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
    	        	breakString.concatSprintf("The AC meter should measure 0V.\n");
    	        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

    			pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
    			pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
    			StiIDriver::WaitmSec(1);
    		}

			//open SmartMatrix AC Low force relays A,B,C,D,AltA and High force A
    		sm_ac_lf_rsrcs += sm_ac_lf_a_rsrc;
    		sm_ac_lf_rsrcs += sm_ac_hf_a_rsrc;
			DCTMX_SM_Disconnect(sm_ac_lf_rsrcs);
			StiIDriver::WaitmSec(5);
			pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_FHB);

        	//open SmartMatrix AC measure High and Low relays
        	DCTMX_SM_Disconnect(meas_ac_rsrc);
        	StiIDriver::WaitmSec(5);
    		////////////////////////////////////////////////////////////////////////////////////////////////////////

			////Test-7.1 AC Measure High Relay Closed Tests////
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_FLB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_AB13);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_AB13);
            StiIDriver::WaitmSec(5);

            //close SmartMatrix AC measure Low relay
            DCTMX_SM_Connect(sm_ac_ml_rsrc);
            StiIDriver::WaitmSec(5);

			//close SmartMatrix AC Low force relay A
			DCTMX_SM_Connect(sm_ac_lf_a_rsrc);
			StiIDriver::WaitmSec(5);

			Core::Resource sm_ac_mh_rsrcs; //will be used later in Open tests
			for (int test_num = 0; test_num < 6; ++test_num)
			{
    		    std::ostringstream sm_acmh;
    		    sm_acmh << slotName << "DCTMAC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_MH" ;

    	    	const Core::Resource sm_acmh_rsrc(sm_acmh.str());
    	    	sm_ac_mh_rsrcs += sm_acmh_rsrc;

    	    	//close SmartMatrix AC measure high relay
    	    	DCTMX_SM_Connect(sm_acmh_rsrc);
    	    	StiIDriver::WaitmSec(5);

                // set the AC source to 2.0 VDC and measure with ACTM meter
                pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

                // check and log result
                sprintf(comment," Closed relay: AC Measure High %s", sm_port_names[test_num]);
                rtnBool &= tester->DLog(AUTONUM, "SM_AC_MH_Closed Test", meter_voltage, 0.95, 1.05, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
		breakString.concatSprintf("AC Source closed relays: FL_FLB, AFL(A), FH_DUT, FL_DUT, FH_AB13.\n");
		breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AML, AML(A), MH_DUT, ML_DUT, MH_AB13.\n");
		breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
		breakString.concatSprintf("The AC meter should measure 1V.\n");
		DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

                pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
                pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);

    	    	//open SmartMatrix AC measure high relay
    	    	DCTMX_SM_Disconnect(sm_acmh_rsrc);
    	    	StiIDriver::WaitmSec(5);
			}
			////////////////////////////////////////////////////////////////////////////////////////////////////////

			////Test-7.2 AC Measure High Relay Open Tests////
			//first test
            // set the AC source to 2.0 VDC and measure with ACTM meter
            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

            // check and log result
            sprintf(comment," Open relays: AC Measure High A,B,C,D,AltA,AltB");
            rtnBool &= tester->DLog(AUTONUM, "SM_AC_MH_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
        	breakString.concatSprintf("AC Source closed relays: FL_FLB, AFL(A), FH_DUT, FL_DUT, FH_AB13.\n");
        	breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AML, AML(A), MH_DUT, ML_DUT, MH_AB13.\n");
        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 2V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

            pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
            pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);

            //second test
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_MHB);
            StiIDriver::WaitmSec(5);

	    	//close SmartMatrix AC all measure high relay
	    	DCTMX_SM_Connect(sm_ac_mh_rsrcs);
	    	StiIDriver::WaitmSec(5);

            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

            // check and log result
            sprintf(comment," Open relay: AC MH_MHB");
            rtnBool &= tester->DLog(AUTONUM, "SM_AC_MH_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
        	breakString.concatSprintf("AC Source closed relays: FL_FLB, AFL(A), FH_DUT, FL_DUT, FH_AB13.\n");
        	breakString.concatSprintf("AC Meter closed relays: ML_MLB, AML, AML(A), MH_DUT, ML_DUT, MH_AB13.\n");
        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 2V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

            pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
            pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);

	    	//open SmartMatrix AC all measure high relay
	    	DCTMX_SM_Disconnect(sm_ac_mh_rsrcs);
	    	StiIDriver::WaitmSec(5);

            //open SmartMatrix AC measure Low relay
            DCTMX_SM_Disconnect(sm_ac_ml_rsrc);
            StiIDriver::WaitmSec(5);

			//open SmartMatrix AC Low force relay A
			DCTMX_SM_Disconnect(sm_ac_lf_a_rsrc);
			StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_FLB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_AB13);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_AB13);
            StiIDriver::WaitmSec(5);
			////////////////////////////////////////////////////////////////////////////////////////////////////////

			////Test-8.1 AC Measure Low Relay Closed Tests////
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_FHB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_MHB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_AB24);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_ML_AB24);
            StiIDriver::WaitmSec(5);

            //close SmartMatrix AC measure High relay
            DCTMX_SM_Connect(sm_ac_mh_rsrc);
            StiIDriver::WaitmSec(5);

			//close SmartMatrix AC High force relay A
			DCTMX_SM_Connect(sm_ac_hf_a_rsrc);
			StiIDriver::WaitmSec(5);

			Core::Resource sm_ac_ml_rsrcs; //will be used later in Open tests
			for (int test_num = 0; test_num < 6; ++test_num)
			{
    		    std::ostringstream sm_acml;
    		    sm_acml << slotName << "DCTMAC_" << g_ChanNum << "_" << sm_port_names[test_num] << "_ML" ;

    	    	const Core::Resource sm_acml_rsrc(sm_acml.str());
    	    	sm_ac_ml_rsrcs += sm_acml_rsrc;

    	    	//close SmartMatrix AC measure low relay
    	    	DCTMX_SM_Connect(sm_acml_rsrc);
    	    	StiIDriver::WaitmSec(5);

                // set the AC source to 2.0 VDC and measure with ACTM meter
                pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);
                pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

                // check and log result
                sprintf(comment," Closed relay: AC Measure Low %s", sm_port_names[test_num]);
                rtnBool &= tester->DLog(AUTONUM, "SM_AC_ML_Closed Test", meter_voltage, 0.95, 1.05, U_V, comment, g_SlotNum, g_ChanNum);

        	breakString = "";
        	breakString.concatSprintf("AC Source closed relays: FH_FHB, AFH(A), FH_DUT, FL_DUT, FL_AB24.\n");
        	breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AMH, AMH(A), MH_DUT, ML_DUT, ML_AB24.\n");
        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 1V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

                pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
                pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
                StiIDriver::WaitmSec(1);

    	    	//open SmartMatrix AC measure high relay
    	    	DCTMX_SM_Disconnect(sm_acml_rsrc);
    	    	StiIDriver::WaitmSec(5);
			}
			////////////////////////////////////////////////////////////////////////////////////////////////////////

			////Test-8.2 AC Measure Low Relay Open Tests////
			//first test
            // set the AC source to 2.0 VDC and measure with ACTM meter
            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

            // check and log result
            sprintf(comment," Open relays: AC Measure Low A,B,C,D,AltA,AltB");
            rtnBool &= tester->DLog(AUTONUM, "SM_AC_ML_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
        	breakString.concatSprintf("AC Source closed relays: FH_FHB, AFH(A), FH_DUT, FL_DUT, FL_AB24.\n");
        	breakString.concatSprintf("AC Meter closed relays: ML_MLB, MH_MHB, AMH, AMH(A), MH_DUT, ML_DUT, ML_AB24.\n");
        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 2V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

            pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
            pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);

            //second test
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_ML_MLB);
            StiIDriver::WaitmSec(5);

	    	//close SmartMatrix AC all measure low relay
	    	DCTMX_SM_Connect(sm_ac_ml_rsrcs);
	    	StiIDriver::WaitmSec(5);

            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

            // check and log result
            sprintf(comment," Open relay: AC ML_MLB");
            rtnBool &= tester->DLog(AUTONUM, "SM_AC_ML_Open Test", meter_voltage, 1.8, 2.2, U_V, comment, g_SlotNum, g_ChanNum);

		breakString = "";
        	breakString.concatSprintf("AC Source closed relays: FH_FHB, AFH(A), FH_DUT, FL_DUT, FL_AB24.\n");
        	breakString.concatSprintf("AC Meter closed relays: MH_MHB, AMH, AMH(A), MH_DUT, ML_DUT, ML_AB24.\n");
        	breakString.concatSprintf("The AC source then forces 1V(full differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 2V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

            pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
            pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);

	    	//open SmartMatrix AC all measure low relay
	    	DCTMX_SM_Disconnect(sm_ac_ml_rsrcs);
	    	StiIDriver::WaitmSec(5);

            //open SmartMatrix AC measure high relay
            DCTMX_SM_Disconnect(sm_ac_mh_rsrc);
            StiIDriver::WaitmSec(5);

			//open SmartMatrix AC High force relay A
			DCTMX_SM_Disconnect(sm_ac_hf_a_rsrc);
			StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_MHB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_FHB);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FL_AB24);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_ML_AB24);
            StiIDriver::WaitmSec(5);
			////////////////////////////////////////////////////////////////////////////////////////////////////////

            ////Test-9.1 DUTIO DZ through AC Source Test////
            // Return the Board to the Init Condition and remove all AC and DC connections
            pDctmDriver -> BoardInit(g_SlotNum);
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_RELAY_ML_AB13 | DCTM_AC_RELAY_MH_AB24 |DCTM_AC_CONN_ML_MUX | DCTM_AC_CONN_MH_MHB| DCTM_AC_CONN_FH_NH | DCTM_AC_CONN_FL_NL );
            pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, DCTM_DC_CONN_RELAY_DSDZ_GND);
            pDctmDriver->WaitmSec(5);

        	pDctmDriver -> SetDCSrcCoarseDAC(g_SlotNum, g_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1);
        	pDctmDriver -> SetDCSrcFineBuck(g_SlotNum, g_ChanNum, DCTM_DSRC_FINE_BUCK_OFF);
        	pDctmDriver -> SetDCSrcDiffMode(g_SlotNum, g_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
        	pDctmDriver -> SetDCSrcRange(g_SlotNum, g_ChanNum, 5.5);
        	pDctmDriver -> SetDCMsrRange(g_SlotNum, g_ChanNum, 11.0);
        	pDctmDriver -> SetDCSrcOffset(g_SlotNum, g_ChanNum, 0.0);

            // set AC source offset DAC to 0 volts
            pDctmDriver -> SetACSrcFundamental(g_SlotNum, g_ChanNum, 0.0, 0.0, 0.0, 0.0);
            pDctmDriver -> SetACSrcOffset(g_SlotNum, g_ChanNum, 0.0);
            pDctmDriver -> SetACMsrCapture( g_SlotNum, g_ChanNum, 1);
            StiIDriver::WaitmSec(1);

            // DC connections
            dctm_relays = (DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_HPML_GND);
            pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);

    	    //source relays set up for local sense
    	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_DSHS | DCTM_DC_CONN_RELAY_DSLF_DSLS | DCTM_DC_CONN_RELAY_DSDZ_BDZ);
    	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHF_BHF | DCTM_DC_CONN_RELAY_DSLF_BLF);
    	    pDctmDriver -> ConnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	    dctm_relays = (DCTM_DC_CONN_RELAY_DSHS_BHS | DCTM_DC_CONN_RELAY_DSLS_BLS);
    	    pDctmDriver -> DisconnectDC(g_SlotNum, g_ChanNum, dctm_relays);
    	    StiIDriver::WaitmSec(5);

	    	//close SmartMatrix DC High force relay A
	    	DCTMX_SM_Connect(sm_dc_hf_a_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	//close SmartMatrix DC Low force relay A
	    	DCTMX_SM_Connect(sm_dc_lf_a_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	//close SmartMatrix DZ relay A
	    	DCTMX_SM_Connect_DZ(sm_dc_hf_a_rsrc);
	    	StiIDriver::WaitmSec(5);

    	    // AC connections
	    	pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_MUX);

            actm_relays = (DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB4);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, actm_relays);

            actm_relays = (DCTM_AC_CONN_MH_DUT | DCTM_AC_CONN_ML_DUT);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, actm_relays);

            actm_relays = (DCTM_AC_CONN_MH_AB13 | DCTM_AC_CONN_ML_AB24);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, actm_relays);

            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_DUT);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_AB13);
            StiIDriver::WaitmSec(5);

	    	// set the source to 5.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 5.0);
	    	StiIDriver::WaitmSec(1);

	    	// measure DZ via AC Meter
            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

	    	// check and log result
            rtnBool &= tester->DLog( AUTONUM, "DUTIO_AC_DZ_Source Test", meter_voltage, 1.0, 1.5, U_V, " DUTIO DZ through AC Source", g_SlotNum, g_ChanNum);

        	breakString = "";
        	breakString.concatSprintf("DC Source closed relays: AB2_HPML, AB4_HPML, HPML_GND, DSHF_DSHS, DSLF_DSLS, DSDZ_BDZ, DSHF_BHF, DSLF_BLF, DFH(A), DFL(A), DGS(A).\n");
        	breakString.concatSprintf("AC Source closed relays: BRD_AB2, BRD_AB4, FH_DUT, FH_AB13.\n");
        	breakString.concatSprintf("AC Meter closed relays: MH_DUT, ML_DUT, MH_AB13, ML_AB24.\n");
        	breakString.concatSprintf("The AC source is set to force 0v and DC source then forces 5V(pseudo-differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 1.2V to 1.3V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
	    	pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
	    	StiIDriver::WaitmSec(1);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_DUT);
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_FH_AB13);
            StiIDriver::WaitmSec(5);

            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_AB13);
            pDctmDriver -> DisconnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_DUT);
            StiIDriver::WaitmSec(5);
            ////////////////////////////////////////////////////////////////////////////////////////////////////////

            ////Test-9.2 DUTIO DZ through AC Meter Test////
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MH_MUX);
            pDctmDriver -> ConnectAC(g_SlotNum, g_ChanNum, DCTM_AC_CONN_MUX_DZ);

	    	// set the source to 5.0 V and measure with DCTM meter
	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 5.0);
	    	StiIDriver::WaitmSec(1);

	    	// measure DZ via AC Meter
            pDctmDriver -> StartACSrc(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> StartACMsr(g_SlotNum, g_ChanNum);
            StiIDriver::WaitmSec(1);
            pDctmDriver -> ReadACMsrCapture(g_SlotNum, g_ChanNum, &meter_voltage);

	    	// check and log result
            rtnBool &= tester->DLog( AUTONUM, "DUTIO_AC_DZ_Meter Test", meter_voltage, 1.0, 1.5, U_V, " DUTIO DZ through AC Meter", g_SlotNum, g_ChanNum);

        	breakString = "";
        	breakString.concatSprintf("DC Source closed relays: AB2_HPML, AB4_HPML, HPML_GND, DSHF_DSHS, DSLF_DSLS, DSDZ_BDZ, DSHF_BHF, DSLF_BLF, DFH(A), DFL(A), DGS(A).\n");
        	breakString.concatSprintf("AC Source closed relays: BRD_AB2, BRD_AB4.\n");
        	breakString.concatSprintf("AC Meter closed relays: ML_DUT, ML_AB24, MH_MUX, MUX_DZ.\n");
        	breakString.concatSprintf("The AC source is set to force 0v and DC source then forces 5V(pseudo-differential mode) to the finger board.\n");
        	breakString.concatSprintf("The AC meter should measure 1.2V to 1.3V.\n");
        	DCV::GenericDlog::Breakpoint( breakString.getSafeString() );

	    	pDctmDriver -> SetDCSrcOutput(g_SlotNum, g_ChanNum, 0.0);
	    	pDctmDriver -> StopACMsr(g_SlotNum, g_ChanNum);
	    	pDctmDriver -> StopACSrc(g_SlotNum, g_ChanNum);
	    	StiIDriver::WaitmSec(1);

	    	//open SmartMatrix DC High force relay A
	    	DCTMX_SM_Disconnect(sm_dc_hf_a_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	//open SmartMatrix DC Low force relay A
	    	DCTMX_SM_Disconnect(sm_dc_lf_a_rsrc);
	    	StiIDriver::WaitmSec(5);

	    	//open SmartMatrix DZ relay A
	    	DCTMX_SM_Disconnect_DZ(sm_dc_hf_a_rsrc);
	    	StiIDriver::WaitmSec(5);
            ////////////////////////////////////////////////////////////////////////////////////////////////////////
    	}

	// Return the Board to the Init Condition and remove all AC and DC connections
	pDctmDriver -> BoardInit(g_SlotNum);
	pDctmDriver -> SetDefault( g_SlotNum);
	pDctmDriver -> WaitmSec(5);

	return( rtnBool );
}


