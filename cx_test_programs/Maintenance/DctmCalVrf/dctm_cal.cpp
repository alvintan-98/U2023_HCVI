//------------------------------------------------------------------------------
//
//  Module : dctm_cal.cxx
//  Purpose: Main Source file for dctm_cal class   
//
//------------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include <unistd.h>

#include "dctm_cal.hxx"  
#include "primitives.h"
#include "diags/x_series/dctm/test_methods/DCTM_ds1621.h"
#include "DvmChannelCard.cpp"  // Contains implementation of DVM Channel Card class
#include "DctmDutIOTest.cpp"  // Contains implementation of Dut IO test & DVM Channel Card class


// This cpp file need to be included only once 
#include "DCTM_ds1621.cpp"

extern bool g_sysPhx;

using namespace UTL;
using UTL::DMMDIAG;
using UTL::DMM;
using namespace LTXC;
using namespace DCV;

// Large Arrays on heap
static double gs_DNL2INLArray[513][5];
static double gs_DVMINLArray[513][5];
static double gs_dvmINLArray[17][5];
static double gs_hiINLArray[17][5];

// These cpp files are needed, but are already #included in dctm_lib.cxx
// #include "Pca9501.cpp"          // Needed by Chicklet.cpp
// #include "Chicklet.cpp"         // Needed by LbSupport.cpp
// #include "LbSupport.cpp"        // For DcvLoadboardInterface::

// EXTERNAL VARIABLES ************************************************************

extern iDctm idctm;

//extern DCTM_RANGE_INFO DctmACMsrRange[];
//extern DCTM_RANGE_INFO DctmACSrcRange[];
//extern double DctmACMsrFrequencyDirect[];
//extern double DctmACSrcFrequency[];
//extern DCTM_FILTER_INFO DctmACSrcFilter[];

using namespace DCV;


//------------------------------------------------------------------------------
// dctm_cal Class Implementation

// Constructor and Destructor
 dctm_cal::dctm_cal( void )
 {
     METER_BOX_GPIB_ADDR = 22;

     ACMsrRngMaxV[0] = 0.16;  //dummy
     ACMsrRngMaxV[DCTM_AMSR_RANGE_0_16V+1]  = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_0_16V);  
     ACMsrRngMaxV[DCTM_AMSR_RANGE_1_6V+1]   = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_1_6V);   
     ACMsrRngMaxV[DCTM_AMSR_RANGE_16V+1]    = idctm.GetACMsrRangeVoltage(DCTM_AMSR_RANGE_16V);                                   

     ACSrcRngMaxV[0] = 1.375; // dummy
     ACSrcRngMaxV[DCTM_ASRC_RANGE_1_375V+1] = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_1_375V);   
     ACSrcRngMaxV[DCTM_ASRC_RANGE_2_75V+1]  = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_2_75V);   
     ACSrcRngMaxV[DCTM_ASRC_RANGE_5_5V+1]   = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_5_5V);     
     ACSrcRngMaxV[DCTM_ASRC_RANGE_11V+1]    = idctm.GetACSrcRangeVoltage(DCTM_ASRC_RANGE_11V);     

     //TODO change index for 7.5K to 5K in driver enum
     ACMsrFreqs[0]  = 1.0e3;
     ACMsrFreqs[1]  = 1.0e3;
     ACMsrFreqs[2]  = 1.0e3;
     ACMsrFreqs[3]  = 1.0e3;
     ACMsrFreqs[4]  = 1.0e3;
     ACMsrFreqs[5]  = 1.0e3;
     ACMsrFreqs[6]  = 1.0e3;

     // TODO: remove following 
     ACSrcFreqs[0]  = 1.0e3;
     ACSrcFreqs[1]  = 1.0e3;
     ACSrcFreqs[2]  = 1.0e3;
     ACSrcFreqs[3]  = 1.0e3;
     ACSrcFreqs[4]  = 1.0e3;
     ACSrcFreqs[5]  = 1.0e3;
     ACSrcFreqs[6]  = 1.0e3;

     //ACNotchFreqs[DCTM_ASRC_NOTCH_NONE] = 0.0e3;
     //ACNotchFreqs[DCTM_ASRC_NOTCH_BYPASS] = 0.0e3;
     ACNotchFreqs[DCTM_ASRC_NOTCH_1KHZ]  = idctm.GetACSrcFilterFrequency(DCTM_ASRC_NOTCH_1KHZ);
     ACNotchFreqs[DCTM_ASRC_NOTCH_10KHZ] = idctm.GetACSrcFilterFrequency(DCTM_ASRC_NOTCH_10KHZ);

     ACMsrResponseFreqs[0] = 0.0;
     ACMsrResponseFreqs[1] = 1.0e3;
     ACMsrResponseFreqs[2] = 3.0e3;
     ACMsrResponseFreqs[3] = 7.0e3;
     ACMsrResponseFreqs[4] = 10.0e3;
     ACMsrResponseFreqs[5] = 15.0e3;
     ACMsrResponseFreqs[6] = 20.0e3;
     ACMsrResponseFreqs[7] = 25.0e3;
     ACMsrResponseFreqs[8] = 30.0e3;
     ACMsrResponseFreqs[9] = 35.0e3;
     ACMsrResponseFreqs[10] = 40.0e3;
     ACMsrResponseFreqs[11] = 42.0e3;
     ACMsrResponseFreqs[12] = 44.0e3;
     ACMsrResponseFreqs[13] = 46.0e3;
     ACMsrResponseFreqs[14] = 48.0e3;
     ACMsrResponseFreqs[15] = 50.0e3;
     //ACMsrResponseFreqs[16] = 0.0; // spares TODO: make assignments as more frequencies are used
     //ACMsrResponseFreqs[17] = 0.0;
     //ACMsrResponseFreqs[18] = 0.0;
     //ACMsrResponseFreqs[29] = 0.0;
     //ACMsrResponseFreqs[20] = 0.0;
     //ACMsrResponseFreqs[21] = 0.0;
     //ACMsrResponseFreqs[22] = 0.0;
     //ACMsrResponseFreqs[23] = 0.0;
     //ACMsrResponseFreqs[24] = 0.0;
      
 
     ACSrcResponseFreqs[0] = 0.0;
     ACSrcResponseFreqs[1] = 1.0e3;
     ACSrcResponseFreqs[2] = 3.0e3;
     ACSrcResponseFreqs[3] = 7.0e3;
     ACSrcResponseFreqs[4] = 10.0e3;
     ACSrcResponseFreqs[5] = 15.0e3;
     ACSrcResponseFreqs[6] = 20.0e3;
     ACSrcResponseFreqs[7] = 25.0e3;
     ACSrcResponseFreqs[8] = 30.0e3;
     ACSrcResponseFreqs[9] = 35.0e3;
     ACSrcResponseFreqs[10] = 40.0e3;
     ACSrcResponseFreqs[11] = 42.0e3;
     ACSrcResponseFreqs[12] = 44.0e3;
     ACSrcResponseFreqs[13] = 46.0e3;
     ACSrcResponseFreqs[14] = 48.0e3;
     ACSrcResponseFreqs[15] = 50.0e3;
     //ACSrcResponseFreqs[16] = 0.0; // spares TODO: make assignments as more frequencies are used
     //ACSrcResponseFreqs[17] = 0.0;
     //ACSrcResponseFreqs[18] = 0.0;
     //ACSrcResponseFreqs[29] = 0.0;
     //ACSrcResponseFreqs[20] = 0.0;
     //ACSrcResponseFreqs[21] = 0.0;
     //ACSrcResponseFreqs[22] = 0.0;
     //ACSrcResponseFreqs[23] = 0.0;
     //ACSrcResponseFreqs[24] = 0.0;

     ACNullResponseFreqs[0] = 0.0;
     ACNullResponseFreqs[1] = 1.0e3;
     ACNullResponseFreqs[2] = 3.0e3;
     ACNullResponseFreqs[3] = 7.0e3;
     ACNullResponseFreqs[4] = 10.0e3;
     ACNullResponseFreqs[5] = 15.0e3;
     ACNullResponseFreqs[6] = 20.0e3;
     ACNullResponseFreqs[7] = 25.0e3;
     ACNullResponseFreqs[8] = 30.0e3;
     ACNullResponseFreqs[9] = 35.0e3;
     ACNullResponseFreqs[10] = 40.0e3;
     ACNullResponseFreqs[11] = 42.0e3;
     ACNullResponseFreqs[12] = 44.0e3;
     ACNullResponseFreqs[13] = 46.0e3;
     ACNullResponseFreqs[14] = 48.0e3;
     ACNullResponseFreqs[15] = 50.0e3;
     //ACNullResponseFreqs[16] = 0.0; // spares TODO: make assignments as more frequencies are used
     //ACNullResponseFreqs[17] = 0.0;
     //ACNullResponseFreqs[18] = 0.0;
     //ACNullResponseFreqs[29] = 0.0;
     //ACNullResponseFreqs[20] = 0.0;
     //ACNullResponseFreqs[21] = 0.0;
     //ACNullResponseFreqs[22] = 0.0;
     //ACNullResponseFreqs[23] = 0.0;
     //ACNullResponseFreqs[24] = 0.0;

}

 dctm_cal::~dctm_cal( void )
 {   
 }


//------------------------------------------------------------------------------
// Method: 			Execute
// Description:		Performs the complete test
//                  ( iterates through all Slots and Channels and call all tests )
// Preconditions:	OpVars and TestToolVars
// 						MaxNumberDlogParameters
// 						MaxNumberDlogFailures
// 						BreakOnFail
// 						BreakInTest
// 						SlotNums
// 						ChannelNums
// 						EnableAllTests
// 						<Test1Name>_Enabled
// 						<Test2Name>_Enabled etc...
// 						SingleStepMode
// 						BreakInTestNum
// 						FactoryTestMode
// 						output_all_results
// 						output_fail_results
// 						ignore_power_faults
// 						scm_chans_only
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::Execute( int slot )
{
    DiagCriteriaFlt dlogF;           // datalogger class
    bool rtnBool = false;         // bool for Execute return value
    bool slotBool = false;        // bool to determine if slot passes all tests ( ie...ok to save data to cal file) 
    bool isOK = false;            // bool for intermediate operation use
    bool wasResetPressed = false; // bool used to break out of channel loop
    int numChans = 4;                // number of channels on the board
//    int selectedProgramMode = ProgramMode;   // used to save currently selected program mode
    EV_String programAndConnectionsString ="Program: ";

    // Mark the Test Start Time
    time_t startTime;
    time ( &startTime );
    tm t;
    struct tm* ptmStart = localtime_r ( &startTime, &t );
    strftime( zStartTestTimeStr, 24,"%Y%m%d%H%M", ptmStart);


    // Instance the Datalog Helper, Test Utilities and DctmDcvConnections classes
    pDlog = new diagDlogHelper( (char*)"dctm_cal_vfy: ", numChans, 18, 6 );
    pUtil = new diagTestUtils;
	pConnections = new DctmDcvConnections( pDctmDriver, (DctmDcvConnectionModeEnum)ConnectionMode );
    if(ProgramMode==CAL_MODE)
    {
        pDCSpecs = new DctmSpecs( DCTM_SPEC_TYPE_DC_CALVFY, DCTM_SPEC_CV_INSTANCE_RELEASE );
    }
    else
    {
        if(ConnectionMode==ONBOARD_MODE)
            pDCSpecs = new DctmSpecs( DCTM_SPEC_TYPE_DC_CALVFY, ((Use30DayLimits==true)?DCTM_SPEC_CV_INSTANCE_RELEASE_30DAY:DCTM_SPEC_CV_INSTANCE_RELEASE_24HR) );
        else
            pDCSpecs = new DctmSpecs( DCTM_SPEC_TYPE_DC_CALVFY, DCTM_SPEC_CV_INSTANCE_BACKPLANE );
    }
    pACSpecs = new DctmSpecs( DCTM_SPEC_TYPE_AC_CALVFY, ((ConnectionMode==ONBOARD_MODE)?DCTM_SPEC_CV_INSTANCE_RELEASE:DCTM_SPEC_CV_INSTANCE_BACKPLANE) );

/* UserSelections all ready  set prior to Execture()
   // Initialize the Method Class from the OpTool Operator Variables
    isOK = GetUserSelections();
    if( isOK==false )
    {
        dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Error: with User Selections");
        return( rtnBool);
    }
*/
    pDlog->SetSimulationAsPass();
    pDlog->SimulatedDataIsNotAvailable();
    pDlog->Program_SingleStepMode = UserSelected_SingleStepMode;
    pDlog->Program_BreakInTestNum = UserSelected_BreakInTestNum;

    // Enable DiagCriteria break point support
    DiagCriteria::bp_enableBreakPts(); 

    // DiagCriteria - BreakPointTestID and BreakOnPercentLimit entered in OpVars are not yet implemented
    DiagCriteria::bp_setBreakPtTestID(UserSelected_BreakInTestNum); // Set to break on testID entered in OpVar BreakInTestNum
    DiagCriteria::bp_setBreakPtPercentLimit(0.0); // This needs to be set to 0.0 in order to keep from unintentional breaking


    // Report the program mode and connections to the data viewer 
    dlogF.printf("\nProgram Mode is %d\n", ProgramMode );
    switch( ProgramMode)
    {
    case CAL_MODE:
        programAndConnectionsString += "Calibration";
        break;
    default:
        ProgramMode = VERIFY_MODE;
        programAndConnectionsString += "Verification";
        break;
    }
	dlogF.printf("\nConnection Mode is %d\n", ConnectionMode );
    switch( ConnectionMode)
    {
    case ONBOARD_MODE:
       if(ProgramMode == VERIFY_MODE) programAndConnectionsString += ((Use30DayLimits==true)?"(30 Day) ":"(24 Hour) ");
       break;
     case SPECIALTY_MODE:
        programAndConnectionsString += "(SPIO) ";
        break;
    case BACKPLANE_MODE:
        programAndConnectionsString += "(HVLB) ";
        break;
    case BACKPLANEHCLB_MODE:
        programAndConnectionsString += "(HCLB) ";
        break;
    default:
        ConnectionMode = ONBOARD_MODE;
        programAndConnectionsString = "with Onboard Connections ";
        break;
    }
    dlogF.printf("\n%s\n", programAndConnectionsString.getSafeString() );


	// Determine tester mode (using tester or using simulator) 
    IsTesterSimulated = tester->IsEmulating();
	if ( IsTesterSimulated )
	{
		pDlog->SetIsTesterSimulated( IsTesterSimulated);
		dlogF.printf("\nTester Is Being Simulated\n" );
	}

    // Instance the TRMD Thermal Module Temperature Control Class here
    pTRMDControl = new TRMD( pDctmDriver, IsTesterSimulated );
    

    // Set conditions for Factory Mode
    pDlog->Program_FactoryTestMode = UserSelected_FactoryTestMode;
    if( UserSelected_FactoryTestMode==true )
    {
        // Report to data View Factor Mode
        dlogF.printf("\nFactory Test Mode\n" );

        // Set the Guardband if in the Factory Mode
        pDlog->Parameter_GuardBandPercent = 0; // Max - Min is increased by 0%
		dlogF.printf("\nGuardBandPercent is %d\n\n", pDlog->Parameter_GuardBandPercent );
    }
    else
    {
        pDlog->Parameter_GuardBandPercent = 0;
    }


    // Get pointer to instrument drivers  TODO:Release: move into TesterConfigurationChecks
    //pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
    //pOviDriver =  (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
    //pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
    pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
    if( pDctmDriver == NULL )
    {
        dlogF.printf( "Internal Software Error: Could not get pointer to Instrument Driver\n");
        return( rtnBool);
    }
    pACInstrument = new SpectralSrcMsr( pDlog, /*pMeterManDriver,*/ pDctmDriver, /*pSbaDriver,*/ /*pOviDriver,*/ pConnections, IsTesterSimulated, 
                                        UserSelected_FactoryTestMode, 
                                        DebugACSrcBitMask, 
                                        DebugACMsrBitMask, 
                                        Enable_AWeight_THD_ACSource_Spectrum, 
                                        Enable_AWeight_SNR_ACSource_Spectrum, 
                                        Enable_AWeight_SINAD_ACSource_Spectrum, 
                                        Enable_Nyquist_SNR_ACSource_Spectrum, 
                                        Enable_Nyquist_SINAD_ACSource_Spectrum, 
                                        Enable_Include_Skirt_ACSource_Spectrum ); 

    // Tester configuration checks
    Test_SlotNum  = slot; 
    isOK = TesterConfigurationChecks();
    if( isOK==false )
    {
        dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Tester Configuration Failure");
        return( rtnBool);
    }
    dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Tester Configuration Check");

 //   dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Tester Configuration Check - BYPASSED FOR DEBUG PURPOSES - TODO: FIX");

    // Instance additial Classes TODO: move into TesterConfigurationChecks
    pPlot = new DctmPnuPlot();
    gs_DNL2INLArray[0][1]=512.01;
    gs_DNL2INLArray[0][2]=512.01;
    gs_DNL2INLArray[0][3]=512.01;
    gs_DNL2INLArray[0][4]=512.01;
    gs_DVMINLArray[0][1]=512;
    gs_DVMINLArray[0][2]=512.01;
    gs_DVMINLArray[0][3]=512.01;
    gs_DVMINLArray[0][4]=512.01;
    gs_hiINLArray[0][1]=16.01;
    gs_hiINLArray[0][2]=16.01;
    gs_hiINLArray[0][3]=16.01;
    gs_hiINLArray[0][4]=16.01;
    gs_dvmINLArray[0][1]=16.01;
    gs_dvmINLArray[0][2]=16.01;
    gs_dvmINLArray[0][3]=16.01;
    gs_dvmINLArray[0][4]=16.01;


    ///////////////
    // Slot Loop
    ///////////////

    // Set the return status of Execute() to true ( any failing slot must set this to false).
    rtnBool=true;
/*
    // Iterate through all the tester slots
    for( Test_SlotNum = 1; Test_SlotNum < OEM_TOTAL_SLOTS; Test_SlotNum++)
    {
*/
        Test_SlotNum  = slot; //GetSlotNumber();  // slot number from iteration loop in  XS dispatcher
        Test_ChanNum = 0;


        // reset the cal status to true for each slot ( any failing test in this slot must set this to false)
        slotBool=true;

        //dlogF.printf( "Debug: Slot %i, using dlogF.printf\n", Test_SlotNum );  // TODO: why are printf and dlogF.printf different
        //printf( "Debug: Slot %i, using prinf\n", Test_SlotNum );


        // Skip Slots not selected
        if(  !IsUserSelectedSlot(Test_SlotNum) ) 
        { 
            //dlogF.printf( "Debug: Slot %i = NO DCTM, using dlogF.printf\n", Test_SlotNum );
            //printf( "Debug: Slot %i = NO DCTM, using printf\n", Test_SlotNum );
            return( rtnBool);
        }
        else
        {
            //dlogF.printf( "Debug: Slot %i = HAS DCTM, using dlogF.printf\n", Test_SlotNum );
            //printf( "Debug: Slot %i = HAS DCTM, using printf\n", Test_SlotNum );
        }


        // Skip Slots without the correct Board Type
        if(StiIDriver::GetBoardType(Test_SlotNum) != TH_SLOT_DCTM) return( rtnBool);


        // Get the sba slot and intialize for the board being tested
        //unsigned int sbaSlot;                    // the slot of the sba instrument being tested
        //sbaSlot = SbaSlotForCageSlot(Test_SlotNum);
        //pSbaDriver->BoardInit(sbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);


        // instance the Linearity Algorith Class here because it needs to know what sba is used
        pDnl2InlAlgorithm = new  DNL2INL( pDlog, /*pMeterManDriver,*/ pDctmDriver, /*pSbaDriver, sbaSlot,*/ g_sync, IsTesterSimulated, EnableDNL2INLDebugMode );


        // Set the default DUT Slot
        if( UserSelected_DUT_SlotNum >0 )
            DUT_SlotNum = UserSelected_DUT_SlotNum;  
        else
            DUT_SlotNum = Test_SlotNum;  


        // Indicate Slot Status in DataViewer
        dlogF.printf( "\n" );
        dlogF.printf( "-------------------------------------------\n");
        dlogF.printf( "     Slot %d \n", Test_SlotNum );
		if( UserSelected_DUT_SlotNum>0)
		{
			dlogF.printf( "     DUT Slot %d \n", DUT_SlotNum );
		}
        dlogF.printf( "-------------------------------------------\n");
        dlogF.printf( "\n" );
        // TODO: remove slot dlog when dlogger displays slot &chan

        // Initilize the Board ( skip slots that can not be initialized)
        // Don't apply Cal Factors if in the Cal Mode
        pDctmBoard = pDctmDriver->GetBoard(Test_SlotNum);
        bool isCald = (pDctmBoard->GetCalibrated() == CCV_PASSED);
        pDctmCalibration =pDctmBoard->GetCalibration();

        //dlogF.printf( "***DEBUG***//////////////////////////////////////\n");
        //dlogF.printf( "***DEBUG***///////////CCV_STATUS = %i ///////////\n", pDctmBoard->GetCalibrated() );
        //dlogF.printf( "***DEBUG***//////////////////////////////////////\n");
        //pDctmDriver->SetDebug(DCTM_DEBUG_CAL_FACTORS);
        //        isOK = !pDctmDriver->BoardInit( Test_SlotNum ); 
        //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
        //dlogF.printf( "***DEBUG***//////////////////////////////////////\n");
        //dlogF.printf( "\n\n\n");
        

        // Do not use calfactors during Calibration
        if( ProgramMode == CAL_MODE)
        {
            // Set the calibration mode.
            pDctmBoard->SetCalibrated(CCV_NOT_RUN);
            dlogF.printf( "\nInfo: Calibration Mode: Set CCV_NOT_RUN for DCTM board in slot: %d\n\n", Test_SlotNum);
        }
        else
        {
            dlogF.printf( "\nInfo: Verify Mode\n");

            // Make sure the board has been calibrated
            if( isCald && pDctmCalibration  )
            {
                double setpoint = pDctmCalibration->GetDCTemperatureSetPoint();
                dlogF.printf( "\nInfo: TRMD Cal Setpoint is %f C for DCTM Board in slot %d .\n\n", setpoint, Test_SlotNum );
            }
            else
            {
                dlogF.printf( "\nError: DCTM Board in slot %d is not calibrated.\n  Please Run Calibration. \n\n", Test_SlotNum);
                //dlogF.printf( "\n         Is Calibrated is %i\n", isCald );
                //dlogF.printf( "\n         CCV_STATUS is %i\n", pDctmBoard->GetCalibrated() );
                //dlogF.printf( "\n         pDctmCalibration is %x\n", pDctmCalibration );
                //dlogF.printf( "\n         pDctmBoard is %x\n\n", pDctmBoard );
                slotBool=false;
                rtnBool=false;
                return( rtnBool);
            }
        }


        // Initialize the Test Board ( skip Test slots where the Test Board can not be initialized)
        isOK = !pDctmDriver->BoardInit( Test_SlotNum); 
        if( isOK == false )
        {
            dlogF.printf( "Instrument Error: Could not initialize board slot: %d\n", Test_SlotNum);
            slotBool=false;
            rtnBool=false;
            return( rtnBool);
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Initilize the DUT Board ( skip Test slots where the DUT Board can not be initialized)
        if( DUT_SlotNum!=0  && DUT_SlotNum!=Test_SlotNum)
        {
            pDctmBoard = pDctmDriver->GetBoard(DUT_SlotNum);
            // pDctmBoard -> SetCalibrated(CCV_NOT_RUN); // Do not load the FPGA with the Cal Factors
            isOK = !pDctmDriver->BoardInit( DUT_SlotNum);
            if( isOK == false )
            {
                dlogF.printf( "Instrument Error: Could not initialize DUT board slot: %d\n", DUT_SlotNum);
                slotBool=false;
                rtnBool = false;
                return( rtnBool);
            }
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
        }


        // Perform board identification checks prior to testing.
        isOK = BoardIdentificationChecks();
        if( isOK == false )
        {
            dlogF.printf( "Instrument Error: Failed board identification checks in slot: %d\n", Test_SlotNum);
            slotBool=false;
            rtnBool=false;
            //return( rtnBool);
        }


        // Check for shorts and other destructive conditions prior to testing.
        isOK = BoardSafetyChecks();
        if( isOK == false )
        {
            dlogF.printf( "Instrument Error: Failed board safety checks in slot: %d\n", Test_SlotNum);
            slotBool=false;
            rtnBool=false;
            return( rtnBool);
        }
        
        
        if(g_sysPhx){
          slotBool &= DCPresent_HP3458A();
          slotBool &= DCPresent_MeterCable();
        }


        // Datalog the Board Temperatures and DVM Temperatures
        Test_ChanNum=0;     // set Test_ChanNum = 0 to indicate temperature taken at the beginning of the slot loop
        slotBool &= TempLog();


        // Determine if Calibratable when in Cal Mode
        bool isChanOK[5] = {false, false, false, false, false}; // index 1 is dummy
        if( ProgramMode==CAL_MODE)
        {
            // Iterate through all the channels to check for Calibratability
            for( Test_ChanNum=1; Test_ChanNum<=numChans; Test_ChanNum++)
            {
                // Skip Channels not selected
                if( !IsUserSelectedChannel(Test_ChanNum) ) continue;

                isChanOK[Test_ChanNum] = Calibratable();
                slotBool &= isChanOK[Test_ChanNum];

                // Get out of Chan loop if operator presses Reset
                if( HasUserRequestedReset()==true )
                {
                    wasResetPressed=true;
                    break;
                }
            } // for Test_ChanNum

            // Display to Dataviewer a summary of the Calibratable test
            dlogF.printf("\nCalibratable Summary for Slot %i\n", Test_SlotNum);
            for( Test_ChanNum=1; Test_ChanNum<=numChans; Test_ChanNum++)
            {
                // Skip Channels not selected
                if( !IsUserSelectedChannel(Test_ChanNum) ) continue;

                if( isChanOK[Test_ChanNum]==true )
                    dlogF.printf("\tChannel %d: Calibratable.\n", Test_ChanNum);
                else
                    dlogF.printf("\tChannel %d: Not Calibratable.\n", Test_ChanNum);

            } // for Test_ChanNum

            // Skip Slot if not Calibratable ( set return status = false)
            if( slotBool==false )
            {
                rtnBool=false;

                // If any of the DebugDCBitMask bits are set don't exit if the slot is not calibratable
                if( DebugDCBitMask==0 )
                {
                    return( rtnBool);
                }
            }

        } // if ProgramMode==CAL_MODE


        // Get out of Slot loop if operator pressed Reset
        if( wasResetPressed==true ) return( rtnBool);


        // Determine and Set the boards TRMD temperature servo set point
        isOK = TRMDTemperatureControl();
        if( isOK == false )
        {
            dlogF.printf( "Instrument Error: Failed board TRMD Temperature Control in slot: %d\n", Test_SlotNum);
            slotBool=false;
            rtnBool=false;
            return( rtnBool);
        }
        TRMDCalServoSetPoint = pTRMDControl->GetAppliedServoCalSetPoint();

        // Get out of Slot loop if operator pressed Reset
        if( wasResetPressed==true ) return( rtnBool);


        /////////////////
        // Channel Loop
        /////////////////

        // Iterate through all the board channels to Perform Tests
        for( Test_ChanNum=1; Test_ChanNum<=numChans; Test_ChanNum++)
        {
            // Skip Channels not selected
            if( !IsUserSelectedChannel(Test_ChanNum) ) continue;

            //dlogF.printf( "DCV_Debug: UserSelected_DUT_ChanNum=%i", UserSelected_DUT_ChanNum);
 
            // Set the AC DUT Channel
            if( UserSelected_DUT_ChanNum>0 && UserSelected_DUT_ChanNum<=4 )
            {
                // Set DUT to selected channel
                DUT_ChanNum=UserSelected_DUT_ChanNum; 
            }
            else
            {
                // Set DUT to a default channel ( adjacent channel )
            switch( Test_ChanNum)
            {
            case 1: DUT_ChanNum=2;
                break;
            case 2: DUT_ChanNum=1;
                break;
            case 3: DUT_ChanNum=4;
                break;
            case 4: DUT_ChanNum=3;
                break;
            default: DUT_ChanNum=1;
                break;
            }
            }

            /////////////
            // DC Tests
            /////////////

            // Indicate Channel Number in DataViewer
            dlogF.printf( "\n\n\n" );
            dlogF.printf( "-------------------------------------------\n");
            dlogF.printf( "     Channel %d DC Tests \n", Test_ChanNum );
            dlogF.printf( "-------------------------------------------\n");
            dlogF.printf( "\n" );

            slotBool &= DC_MeterMod1();  // This is the code Mike and Denny kindly integrated in Westwood..          code is available
            slotBool &= DC_CMRR_DAC(); 
            slotBool &= DC_Source();
            slotBool &= DC_CommonMode(); 

            //slotBool &= DC_SourceLinearityDNL2INL(); // TODO:

            //slotBool &= DC_SourceLinearityMC2INL();  // TODO:PWL:

            slotBool &= DC_SourceLinearityDVM();
            
            // Plot dfference of DNL2INL to DVMINL Cal Factors for Debug comparison 
            if( EnableDNL2INLDebugMode==true && UserSelected_Enable_DC_SourceLinearityDNL2INL==true && UserSelected_Enable_DC_SourceLinearityDVM==true )
            {
                DebugPlotDNL2INLCalFactors();
            }


            // Perform post calibration adjustments
            if( ProgramMode == CAL_MODE)
            {
                slotBool &= DC_SourceOffsetCalAfterLinearityCal();

                slotBool &= DC_CommonModeOffsetCalAfterLinearityCal();

                sleep(10);
            }

            slotBool &= DC_MeterLinearity(); 

            slotBool &= DC_MeterAndSourceLinearity(); 

            slotBool &= DC_MeterAndSource();           

            slotBool &= DC_SourceLinearityCompare();  


            ////////////
            // AC Tests
            ////////////

            if( DctmBaseLineNumber>1 )
            {
                // Indicate Channel Number and beginning of DC Tests in DataViewer
                dlogF.printf( "\n\n" );
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "     Channel %d AC Tests\n", Test_ChanNum );
                if( UserSelected_FactoryTestMode==true || UseTestTool==true) dlogF.printf( "         AC Ref Slot %d \n", DUT_SlotNum );
                if( UserSelected_FactoryTestMode==true || UseTestTool==true) dlogF.printf( "         AC Ref Chan %d \n", DUT_ChanNum );
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "\n" );

                ///////////////////
                // Cal&Verify Tests
                ///////////////////
                slotBool &= ACSource_CMRR();

                slotBool &= ACSource_DiffOffset();

                slotBool &= ACSource_ComModeDAC();

                slotBool &= ACSource_MainDACAmplitude();

                slotBool &= ACMeter_Amplitude();

                //slotBool &= ACSource_HarmonicDACAmplitude(); // TODO: Add maybe when Harmonic correction is added

                //slotBool &= ACSource_NotchFilter();          // TODO: Add maybe when Harmonic correction is added

                //slotBool &= ACSource_Harmonics();            // TODO: Add maybe when Harmonic correction is added

                slotBool &= ACNullMeter_Amplitude();

                ////////////////////
                // Verify Tests Only
                ////////////////////
                slotBool &= ACSource_DiffAmplitudeImbalance();
                
                slotBool &= ACSource_Spectrum();

                //slotBool &= ACMeter_Spectrum();              // TODO: meter spectrum may be part of source cal  
                 
                //slotBool &= ACNullMeter_Spectrum();          // TODO: Null meter spectrum may be part of source cal 


                //////////////////////////////
                // Debug and Integration Tests
                //////////////////////////////
                slotBool &= ACInstrument();  // Enabled in TestTool Only
            }

            // Perform Factory Mode test only if selected
            if( UserSelected_FactoryTestMode == true )
            {
                // Indicate Start of Factory Mode Tests in DataViewer
                dlogF.printf( "\n" );
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "     Factory Mode  Tests\n");
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "\n" );

                // If there are any special factory mode tests put them here.

            } // if( factoryMode


            // Get out of loop if operator presses Reset
            if( HasUserRequestedReset()==true )
            {
                wasResetPressed=true;
                break;
            }

        } // for( Test_ChanNum=


        // Additional slot processing.

        ////////////
        // Cal File
        ////////////

        // Save Cal Factors if in CAL_MODE
        if( ProgramMode == CAL_MODE)
        {
            if( slotBool==true && wasResetPressed==false )
            {
                // Don't actually mess with the cal file if we are simulating
                if( IsTesterSimulated==false )
                {

                    //pDctmCalibration->SetDCTemperatureSetPoint( (double)TRMDServoSetPointTemperature ); 
                    pDctmBoard -> SetCalibrated(CCV_PASSED);
                    pDctmBoard -> SetLastCalTime();
                    pDctmBoard -> SetLastCalTemperature(IDriver::ReadTemperature(Test_SlotNum));
                    bool IsCalFileWorking =  true; // Avoid saving cal file in development when not working by setting to false.
                    if(IsCalFileWorking==true)
                    {
/*                       int trap = 1;
                        while( trap )
                        {
                            dlogF.printf( "WAITING FOR TRAP FLAG TO BE CLEARED AT LINE 810 in dctm_cal.cxx!!!\n");
                            sleep( 5);
                        }
                        dlogF.printf( "\n" );
                        dlogF.printf( "UPDATING CALIBRATION NOW!!!\n");
*/
                        StiDeviceTestObject::UpdateCalibration(Test_SlotNum);

                        //immediately makes a copy of the cal file
                        //Backup_Cal_File();      removed for release to manufacturing
                        //SaveCalFactorsToFile(); removed for release to manufacturing
                    }
                }
                // Indicate Calibration file have been updated in DataViewer
                dlogF.printf( "\n" );
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "    Slot %i Calibration File Updated\n", Test_SlotNum);
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "\n" );
            }
            else
            {
                // Indicate Calibration file have been updated in DataViewer
                dlogF.printf( "\n" );
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "    Slot %i Calibration File NOT Updated\n", Test_SlotNum);
                dlogF.printf( "-------------------------------------------\n");
                dlogF.printf( "\n" );
            }
        } // end if( ProgramMode...

        //log the temperatures
        Test_ChanNum=0;     // set Test_ChanNum = 5 to indicate temperature taken at the end of the slot loop
        slotBool &= TempLog();

        // update the return status ( any failing slot will cause the return status to fail)
        rtnBool &= slotBool;
/*
        // Get out of slot loop if operator pressing Reset
        if( wasResetPressed==true)  break;
    } // for ( Test_SlotNum=
*/
    // Disable DiagCriteria break point support
    DiagCriteria::bp_disableBreakPts();

	// Delete newed objects
	if (pACInstrument!=NULL)      delete pACInstrument;
	if (pDlog!=NULL)              delete pDlog;
	if (pUtil!=NULL)              delete pUtil;
	if (!g_sysPhx) {
		if (pConnections!=NULL)   delete pConnections;
	}
	if (pDCSpecs!=NULL)           delete pDCSpecs;
	if (pACSpecs!=NULL)           delete pACSpecs;
	if (pTRMDControl!=NULL)       delete pTRMDControl;
	if (pPlot!=NULL)              delete pPlot;
	if (pDnl2InlAlgorithm!=NULL)  delete pDnl2InlAlgorithm;

    return( rtnBool ); 
} // dctm_cal::Execute */
   


//------------------------------------------------------------------------------
// Method: 			TesterConfigurationChecks
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::TesterConfigurationChecks()
{

    DiagCriteriaFlt dlogF;
    bool rtnBool = true;
    EV_String descriptString="";
   // STISTATUS stiStatus = STISTATUS_OK;
    DvmChcd      dvmChcd;

    Test_Name = "TesterConfigurationChecks";
    pDlog->DefineTest( (char*)"TesterConfigurationChecks", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
    if( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();
        if (!g_sysPhx) {
            dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);
            dvmChcd.BoardInit();
            dvmChcd.DisconnectAll();
            dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);
        }
        g_pmu->init(Test_SlotNum);
        pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        // Initialize DVM Channel Card if it is installed
      #if 0
        dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);
        stiStatus = dvmChcd.BoardInit();
        dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);
#endif

        /*     // commented out SIO test for it's no longer supported
        bool isSIOBlockPresent = false;
        if ( stiStatus == STISTATUS_OK)
        {
            // Setup local variables for the DcvPmu
            const DcvPmu::PmuInfo *pmu_info = g_pmu->get_pmu_info();
            UINT PMU_CHAN1 = pmu_info->first_channel_num;
            UINT PMU_CHAN2 = PMU_CHAN1 + 1;
         
            // Get the ovi slot and intialize for the board being tested
            //UINT oviSlot = OviSlotForCageSlot(dvmChcd.GetBoardSlotNum());
            //pOviDriver->BoardInit(oviSlot);
            g_pmu->init(Test_SlotNum);
			pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

            dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);

            // Disconnect all DVM channel card relays
            stiStatus = dvmChcd.DisconnectAll();

            // Connect 3458 Force and Sense to DUT IO and ABus 1, 2, 3, & 4
            stiStatus = dvmChcd.Connect( DVMCHCD_CONN_RELAY_FH_AB1_SH_AB2 | DVMCHCD_CONN_RELAY_FL_AB3_SL_AB4); // | DVMCHCD_CONN_3458_FS_DB25_TO_DUT

            dvmChcd.SetDebug(DVMCHCD_DEBUG_OFF);

            // Connect OVI channels 1 & 2 to ABus 1 & 3
            //pOviDriver->ConnectAnalog(oviSlot, OVI_CHAN1, OVI_LOCAL);
            //pOviDriver->ConnectAnalog(oviSlot, OVI_CHAN2, OVI_LOCAL);
            g_pmu->close_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN1, 1); // close all analog bus relays
            g_pmu->close_relay_analog_bus_lo(Test_SlotNum, PMU_CHAN1, 2);
            g_pmu->close_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN2, 3);
            g_pmu->close_relay_analog_bus_lo(Test_SlotNum, PMU_CHAN2, 4);

            // Set OVI ch1 to 2V, measure with OVI ch2
            //pOviDriver->SetVoltage(oviSlot, OVI_CHAN1, 2.0, 0.02, -0.02);
            g_pmu->force(Test_SlotNum, PMU_CHAN1, 2.0, 16.0, 20.0e-3, 20.0e-3, DcvPmu::ForceVoltage);
            g_pmu->set_measure_mode_voltage(Test_SlotNum, PMU_CHAN2, 16.0);
            //pOviDriver->GateOn(oviSlot, OVI_CHAN1);
            g_pmu->gate_on(Test_SlotNum, PMU_CHAN1);
            //pOviDriver->GateOn(oviSlot, OVI_CHAN2);
            g_pmu->gate_on(Test_SlotNum, PMU_CHAN2);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OVI ch2
            //double ovi_meas = pOviDriver->MeasureAverageVoltage(oviSlot, OVI_CHAN2, 100 );
            double pmu_meas;
            g_pmu->measure_average(Test_SlotNum, PMU_CHAN2, 100, SAMPLE_PERIOD_MINIMUM, &pmu_meas);
            descriptString.concatSprintf( "Measured %fV with PMU ch2.", pmu_meas);

            // Test for Agilent 3458A SIO presence
            if( pmu_meas < 0.5 && pmu_meas > -0.5 )
            {
                dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, descriptString.getSafeString() );
                // dlogF.printf( "Measured %fV with PMU.\n", pmu_meas );
            }
            else
            {
                // Detected Agilent 3458A SIO in the up position.
                isSIOBlockPresent = true;
                dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, descriptString.getSafeString() );
                dlogF.printf( " %s\n Detected DVM 3458A SIO in the up position. Remove or place in the down position.\n", descriptString.getSafeString() );
            }


            // Disconnect OVI channels 1 & 2
            //pOviDriver->GateOff(oviSlot, OVI_CHAN1);
            g_pmu->gate_off(Test_SlotNum, PMU_CHAN1);
            //pOviDriver->GateOff(oviSlot, OVI_CHAN2);
            g_pmu->gate_off(Test_SlotNum, PMU_CHAN2);

            //pOviDriver->Disconnect(oviSlot, OVI_CHAN1);
            //pOviDriver->Disconnect(oviSlot, OVI_CHAN2);
            g_pmu->open_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN1, 1); // open all analog bus relays
            g_pmu->open_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN1, 2);
            g_pmu->open_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN2, 3);
            g_pmu->open_relay_analog_bus_hi(Test_SlotNum, PMU_CHAN2, 4);

            // Disconnect all DVM channel card relays
            stiStatus = dvmChcd.DisconnectAll();

        }

        // If detected Agilent 3458A SIO in the up position or if 3458 DUT Site Interconnect Board is not installed.
        if( isSIOBlockPresent || stiStatus == STISTATUS_WARNING )
        {
            bool loadboardOK = DcvLoadboardInterface::AskForLoadboard(lbtypenum);
            if ( !(loadboardOK) && !(IsTesterSimulated))
            {
                // Cancelling loadboard removal aborts the program
                dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Loadboard installation cancelled");
                return false;
            }
        }
        */

        if(IsTesterSimulated == false)
        {

            // Init the box and check for rear terminal connections
            //if( (pMeterManDriver->BoxInit(METER_BOX_GPIB_ADDR)) )
            //{

			Dmm_Pin = PinML("ALL_DMM3458A")[0];
                //if( pMeterManDriver->Is3458A(METER_BOX_GPIB_ADDR)==true )
			if(Dmm_Pin.Valid())
                {
					DMM.Initialize(Dmm_Pin);

                    dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "System DVM (HP3458A) initialized successfully.");
                    dlogF.printf(         "  System DVM (HP3458A) initialized successfully.\n");
                    if( DMMDIAG.UsingRearTerminals(Dmm_Pin, false)/*pMeterManDriver->RearTerminalsConnected3458A( METER_BOX_GPIB_ADDR ) == true*/ )
                    {
                        //pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 12.0,true, 100.0, 8 ); // 10V range, doreset,NPLC, display digits
						Set_Meter_Config_Voltage_DC(12.0, true, 100, 8);
                        // Turn DISP OFF if not BreakInTest or FactoryTestMode
                        if(UserSelected_SingleStepMode==false && UserSelected_BreakInTestNum==0 && UserSelected_FactoryTestMode==false)
                            //pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "DISP OFF");  // DISP OFF
							DMMDIAG.DisplayOff(Dmm_Pin, true,"Display Off");
                        //pMeterManDriver->Wait( 2.0 ); // seconds
						pDctmDriver->WaitWithSlotWrite(1000 * 2000, Test_SlotNum);
                        dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "System DVM (HP3458A) is configured for rear terminal input.");
                        dlogF.printf(         "  System DVM (HP3458A) is configured for rear terminal input.\n");
                        dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "DUT site power is on.");
                        dlogF.printf(         "  DUT site power is on.\n");
                    }
                    else
                    {
                        dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "System DVM (HP3458A) is not configured for rear terminal input.");
                        dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Push in the DVM's 'Terminals' button and rerun.");
                        rtnBool = false;
                    }
                }
                else
                {
                    dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "System DVM is not an HP3458A. Connect the HP3458A DVM and rerun.");
                    rtnBool = false;
                }
           /* }
            else
            {
                dlogF.fail(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "System DVM failed to initialize. Connect or fix the HP3458A System DVM and rerun.");
                rtnBool = false;
            }*/
        }
        else
        {
            // Indicate passing when tester is simulated.
            dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "  System DVM (3458A) initialized successfully.");
            dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "  System DVM (3458A) is configured for rear terminal input.");
            dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "  DUT site power is on.");
            dlogF.printf("  System DVM (3458A) simulated and initialized successfully.\n");
            dlogF.printf("  System DVM (3458A) simulated and is configured for rear terminal input.\n");
            dlogF.printf("  DUT site power simulated and is on.\n");
        }
        pDlog->DataLogTestEnd(rtnBool);
    }
    return(rtnBool);
} // dctm_cal::TesterConfigurationChecks() */




//------------------------------------------------------------------------------
// Method: 			DCPresent_HP3458A
// Description:		Checks for the presence of the HP3458A and that it is operational
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DCPresent_HP3458A()
{
    bool rtnBool = true;

    pDlog->DefineTest( (char*)"DCPresent_HP3458A", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    if ( IsUserSelectedTest() )
    {
        // Dlog Header
        pDlog->DataLogTestTitle();

        rtnBool = Dctmck_DutIO_Present_HP3458A(Test_SlotNum);

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DCPresent_HP3458A() */

//------------------------------------------------------------------------------
// Method: 			DCPresent_MeterCable
// Description:		Checks that the HP meter cable is present and that there is
//                  minimal drift when shorted to ground on the DCTM
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DCPresent_MeterCable()
{
    bool rtnBool = true;
    int slotsPerCage = 32;
    
    Core::TesterBus::UserSystemTranslator const &xlator = Core::TesterBusIf().getUserSystemTranslator();
    slotsPerCage = xlator.getMaxLogicalSlotsPerCage();

    pDlog->DefineTest( (char*)"DCPresent_MeterCable", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    if ( IsUserSelectedTest() ) 
    {
        // Dlog Header
        pDlog->DataLogTestTitle();
        ///tester->DLogTestTitle("dctm_cal_vfy: DCPresent_MeterCable");
        
        //LB_TYPE does not seem to have a registered loadboard for Pheonix system
        //Since DCPresent metercable and hp3458a in cal will only run on Pheonix,
        //CurrentLoadBoardType has been set to LB_NONE.
        LB_TYPE CurrentLoadBoardType = LB_NONE;
        // Initialize DcvLoadboardInterface class
        
        bool IsLoadBoardPresent = false;
        int iModule = Test_SlotNum / slotsPerCage;
		LTXC::Core::Instrument *mstreet = Phx_digitalUtils::getMainStreet(iModule);
		if (mstreet)
		{
			IsLoadBoardPresent = true;
		}

        rtnBool &= Dctmck_DutIO_Present_DCTM_MeterCable(Test_SlotNum, CurrentLoadBoardType, IsLoadBoardPresent); // Need to use a channel 1 to send a 1V signal through the cable

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DCPresent_MeterCable() */


//------------------------------------------------------------------------------
// Method: 			BoardIdentificationChecks
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::BoardIdentificationChecks()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool = true;
//    bool dlgBool = false;
    StiFlashHeader eeprom;
    EV_String eepromString="";
    EV_String descriptionStr;
//    char loggerString[32];
    int result;
    int actmPresentVal = 0;
    unsigned short fpga_revision;


    Test_Name ="BoardIdentificationChecks";
    pDlog->DefineTest( (char*)"BoardIdentificationChecks", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    if( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();

        // Parameter ----0---------------BoardBaseLineNum ----------------------
        DctmBaseLineNumber = pDctmBoard->GetBaseline();

        // Parameter ----1---------------DCTM EEPROM Status ----------------------
		if (!g_sysPhx) {
        pDlog -> DefineParameter("ID_DCEES", 0, 0, "", between, 0, 0, "DCTM EEPROM Read Status, 0 = Pass, 1 = Fail!", "");
        result = pDctmDriver->ReadEEPromHeader(Test_SlotNum, eeprom);
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(result, DecimalFormat);
		}

        // Parameter ----2---------------ACTM is present ----------------------
        if( DctmBaseLineNumber<2 )
            pDlog->DefineParameter("ID_ACPR", 0, 0, "", between, 0, 0, "ACTM Rider Board Present", "");
        else
            pDlog->DefineParameter("ID_ACPR", 0, 1, "", between, 1, 1, "ACTM Rider Board Present", "");
        if( IsTesterSimulated==false)
            pDctmDriver ->GetStatus(Test_SlotNum, DCTM_BRD_FLAG_DC_AC_PRESENT, &IsActmPresent);
        else
            IsActmPresent=true;

        if(IsActmPresent == true)
            actmPresentVal = 1;
        else
            actmPresentVal = 0;


        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(actmPresentVal, DecimalFormat);
        pDlog->BreakWhenSelected("ID_ACPR");
		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(Test_SlotNum));
		const Core::InstrumentId &instrId(instr->getId());


        // Parameter ----3---------------DCTM Part Number ----------------------
		if (!g_sysPhx)
			eepromString = eeprom.GetPartNumber();
		else
			eepromString = instrId.partNum().c_str();			
        pDlog -> DefineParameter("ID_DCEEPN", 0, 1,  between, 1, 1, "", "", "DCTM Part #: %s", eepromString.getSafeString());
        if( !g_sysPhx )
        {
            result = eepromString.found("974-1123");  // find string 974-1123 in eepromString start at default index 0
        }
        else
        {
            result = eepromString.found("974-1571");  // find string 974-1571 without ACTM in eepromString start at default index 0
	    if( result != 1)
	    	result = eepromString.found("979-1571");  // find string 979-1571 with ACTM in eepromString start at default index 0
        }

        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(result, DecimalFormat);
        DctmPartNumberString = eepromString.getSafeString();

        // Parameter ----4---------------DCTM Version ----------------------
		if (!g_sysPhx)
			eepromString = eeprom.GetBoardVersion();
		else
			eepromString = instrId.variationId().c_str();
        pDlog->DefineParameter("ID_DCEEBV", 0, 0, between, 0, 99, "",  "",  "DCTM Board Version: %s", eepromString.getSafeString());
        DctmBoardVersionNumber = atoi(eepromString.getSafeString());
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail((int) DctmBoardVersionNumber, DecimalFormat);
        DctmBoardVersionString = eepromString.getSafeString();

        // Parameter ----5---------------DCTM Revision ----------------------
		if (!g_sysPhx)
			eepromString = eeprom.GetBoardRevision();
		else
			eepromString = instrId.revisionId().c_str();
        pDlog->DefineParameter("ID_DCEEBR", 0, 0, between, 0, 0, "", "", "DCTM Board Revision: %s", eepromString.getSafeString());
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(0, DecimalFormat);
        DctmBoardRevisionString = eepromString.getSafeString();
        DctmBoardVersionRevisionString = DctmBoardVersionString + DctmBoardRevisionString;

        // Parameter ----6---------------DCTM Board Serial Number ----------------------
		if (!g_sysPhx)
			eepromString = eeprom.GetSerialNumber();
		else
			eepromString = instrId.serialNum().c_str();
        pDlog->DefineParameter("ID_DCEESN", 0, 0, between, 0, 0, "", "", "DCTM Serial Number: %s", eepromString.getSafeString());
        rtnBool &= pDlog->DataLogParameterAndBreakOnFail(0, DecimalFormat);
        DctmBoardSerialNumber = atoi( eepromString.getSafeString() );
        DctmBoardSerialNumberString = eepromString.getSafeString();

        // Parameter ----7---------------DCTM FPGA Revision ----------------------
        if(DctmBoardVersionNumber < 2){
			if (!g_sysPhx)
            pDlog -> DefineParameter("ID_DCFPGA", 0, 40, "", between, 34, 99, "DCTM FPGA Revision", "");
        else
            pDlog -> DefineParameter("ID_DCFPGA", 0, 143, "", between, 143, 255, "DCTM FPGA Revision", "");
		}else{
			pDlog -> DefineParameter("ID_DCFPGA", 0, 143, "", between, 143, 255, "DCTM FPGA Revision", "");
		}
        pDctmDriver -> GetDCFPGARevision(Test_SlotNum, &fpga_revision);
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(fpga_revision, DecimalFormat);


        if( IsActmPresent == true)
        {
            // Parameter ----8---------------ACTM EEPROM Status ----------------------
            pDlog->DefineParameter("ID_ACEES", 0, 0, "", between, 0, 0, "ACTM EEPROM Read Status, 0 = Pass, 1 = Fail!", "");
            result = pDctmDriver->ReadEEPromHeader(Test_SlotNum, eeprom, 0x101);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(result, DecimalFormat);

            // Parameter ----9---------------ACTM Part Number ----------------------
            eepromString = eeprom.GetPartNumber();
            pDlog -> DefineParameter("ID_ACEEPN", 0, 1, between, 1, 1, "", "", "ACTM Part #: %s", eepromString.getSafeString());
            result = eepromString.found("1166",4);  // find string 1166 in eepromString start at index 4
            rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(result, DecimalFormat);
            ActmPartNumberString = eepromString.getSafeString();

            // Parameter ----10---------------ACTM Version ----------------------
            eepromString = eeprom.GetBoardVersion();
            pDlog -> DefineParameter("ID_ACEEBV", 0, 0, between, 0, 99, "", "", "ACTM Board Version: %s", eepromString.getSafeString());
            result = atoi(eepromString.getSafeString());
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(result, DecimalFormat);
            ActmBoardVersionNumber = result;
            ActmBoardVersionString = eepromString.getSafeString();

            // Parameter ----11---------------ACTM Revision ----------------------
            eepromString = eeprom.GetBoardRevision();
            pDlog -> DefineParameter("ID_ACEEBR", 0, 0, between, 0, 0, "", "", "ACTM Board Revision: %s", eepromString.getSafeString());
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(0, DecimalFormat);
            ActmBoardRevisionString = eepromString.getSafeString();
            ActmBoardVersionRevisionString = ActmBoardVersionString + ActmBoardRevisionString;

            // Parameter ----12---------------ACTM Serial Number ----------------------
            eepromString = eeprom.GetSerialNumber();
            pDlog->DefineParameter("ID_ACEESN", 0, 0, between, 0, 0, "", "", "ACTM Serial Number: %s", eepromString.getSafeString());
            pDlog->DataLogParameterAndBreakOnFail(0, DecimalFormat);
            ActmBoardSerialNumber = atoi( eepromString.getSafeString() );
            ActmBoardSerialNumberString = eepromString.getSafeString();

            // Parameter ----13---------------ACTM FPGA Revision----------------------
            pDlog -> DefineParameter("ID_ACFPGA", 0, 0, "", between, 0, 99, "ACTM FPGA Revision", "");
            pDctmDriver->GetACFPGARevision(Test_SlotNum, &fpga_revision);
            rtnBool &= pDlog->DataLogParameterAndBreakOnFail(fpga_revision, DecimalFormat);
        }

        // Add additional board Id checks here.

        // Print even if not datalogging
        BuildID = ev_GetBuildId();        
        dlogF.printf("      enVision Build ID  %s\n",BuildID);
        dlogF.printf("      DCTM Serial Number %d\n",DctmBoardSerialNumber);
        dlogF.printf("      DCTM Version and Revision %s\n",DctmBoardVersionRevisionString.getSafeString() );
        if( IsActmPresent == true)
            dlogF.printf("      ACTM Version and Revision %s\n",ActmBoardVersionRevisionString.getSafeString()  );

        pDlog->DataLogTestEnd(rtnBool);
    }
    return(rtnBool);
} // dctm_cal::BoardIdentificationChecks(Dctm* pDctmDriver) */

//------------------------------------------------------------------------------
// Method: 			BoardSafetyChecks
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::BoardSafetyChecks()
{   
    DiagCriteriaFlt dlogF;
    bool rtnBool = true;
//    bool dlgBool=true;
    EV_String descriptionString = "";  

    Test_Name = "BoardSafetyChecks";
    pDlog->DefineTest((char*)"BoardSafetyChecks", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    if( IsUserSelectedTest() )
    {
        pDlog->DataLogTestTitle();

        // Add board safety checks here.

        dlogF.pass(DCV::SlotChannel{Test_SlotNum,TR_NO_INT}, "Board safety checks");

        pDlog->DataLogTestEnd(rtnBool);
        rtnBool = true;
    }



    return(rtnBool);
} // dctm_cal::BoardSafetyChecks(Dctm* pDctmDriver) */

//------------------------------------------------------------------------------
// Method: 			TempLog
// Description:		Logs the temperatures of
//                  DCTM Board
//                  THMD Module
//                  HP3458A
//                  HP3458A Last Cal Temp
// Preconditions:	Needs HP3458A and DCTM Board Installed
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:           Is called from execute beginning and end
// .------------------------------------------------------------------------------
bool dctm_cal::TempLog()
{

    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    char breakString[DCTM_INFO_STRING_LEN];

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "TempLog"; 
    pDlog->DefineTest( (char*)"TempLog", (char*)"974-1571-00AA", Test_SlotNum, Test_ChanNum, (char*)"THMD", (char*)"BRD" );

    // Dlog Header
    pDlog->DataLogTestTitle();

    //Log the temperatures
    //Board Temp
    double temperature = pDctmDriver -> ReadTemperature(Test_SlotNum);
    pDlog->DefineParameter( (char*)"TPB_MSL", 0, 30.0,  (char*)"C", between, 10.0, 60.0,  (char*)"DS1621 Temperature",  (char*)"");
    dlgBool = pDlog-> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
    rtnBool &= dlgBool;
    pDlog->BreakWhenSelected( (char*)"DS1621 Temperature");


    //THMD Temp
    pDctmDriver -> GetMonitor(Test_SlotNum,DCTM_BRD_MONITOR_THMD_TEMP,&ThmdTemp);
    pDlog->DefineParameter( (char*)"TPM_MSL", 0, 30.0, (char*)"C", between, 0.0, 120.0, (char*)"THMD Temperature", (char*)"");
    dlgBool = pDlog->DataLogParameterAndBreakOnFail(ThmdTemp, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
    rtnBool &= dlgBool;
    pDlog->BreakWhenSelected( (char*)"THMD Temperature");
#if 0 //Remove all direct references to the HP3458 meter 	
    //HP2458A Temperature
    HP3458ATemp=pMeterManDriver->GetInternalTemperature3458A(METER_BOX_GPIB_ADDR);   
    pDlog->DefineParameter( (char*)"TPM_58A", 0, 30.0,  (char*)"C", between, 10.0, 65.0,  (char*)"HP3458A Temperature",  (char*)"");
    dlgBool = pDlog-> DataLogParameterAndBreakOnFail(HP3458ATemp, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
    rtnBool &= dlgBool;
    pDlog->BreakWhenSelected( (char*)"HP3458A Temperature");
    //HP2458A Last cal Temperature
    temperature=pMeterManDriver->GetLastDCCalTemperature3458A(METER_BOX_GPIB_ADDR);
    pDlog->DefineParameter( (char*)"TPMC_58A", 0, 30.0,  (char*)"C", between, 10.0, 65.0,  (char*)"HP3458A Last Cal Temp",  (char*)"");
    dlgBool = pDlog-> DataLogParameterAndBreakOnFail(temperature, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);
    rtnBool &= dlgBool;
    pDlog->BreakWhenSelected( (char*)"HP3458A last CAl Temp");
#endif

    //Accurate Board Temp 
    pDlog->DefineParameter((char*)"TPB_AT", 0, 30.0, (char*)"C", between, 10.0, 60.0, (char*)"Accurate temp from DS1621",(char*)"");
    BoardTemp=DCTMReadAccurateTemperature(Test_SlotNum,1,1);
    rtnBool &=  pDlog-> DataLogParameterAndBreakOnFail(BoardTemp, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO);

    pDlog->DataLogTestEnd(rtnBool);

    return(rtnBool); 
} // dctm_cal::TempLog() */


//------------------------------------------------------------------------------
// Method: 			TRMDTemperatureControl
// Description:		Determines and Applies the TRMD temperature control servo set point
//                  when the ProgramMode is CAL_MODE
// Preconditions:	ProgramMode
//                  Test_SlotNum                 
// Inputs:          None
// Return:          true=successful, false=not successful
// Notes:  This is performed only when ProgramMode is CAL_MODE.
//         This takes a long time and is required to be done before parameter calibrations.
//------------------------------------------------------------------------------
bool dctm_cal::TRMDTemperatureControl()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool = true;
    double servoCalSetPoint = 0.0;
    double servoControlTemperature = 0.0;


    if( ProgramMode==CAL_MODE )
    {
        pDlog->DefineTest((char*)"TRMDTemperatureControl", (char*)"974-1571-00AA",Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");
        pDlog->DataLogTestTitle();


        if( IsTesterSimulated==false && EnableTRMDServoCal==true )
        {
            // Determine the Servo Cal Set Point
            servoCalSetPoint = pTRMDControl->DetermineServoCalSetPoint( Test_SlotNum );

            // Create parameter identifier strings
            char descriptString[200]="";
            // Create parameter identifier strings
            snprintf( descriptString, sizeof(descriptString), "Deviation from Servo CAl Set Point of %f C", servoCalSetPoint );

            //Define Parameter------------------------- 1 -------------Servo Control Temperature----------------------
            pDlog->DefineParameter((char*)"SCSP", 0, 0.0, (char*)"C", between, -1.0, +1.0, (char*)descriptString,(char*) "");

            // Apply the Servo Cal Set Point
            pTRMDControl->ApplyServoCalSetPoint( Test_SlotNum, pDctmBoard, pDctmCalibration, servoCalSetPoint );
            dlogF.printf( "TRMD Waiting 100 seconds to servo to Set Point...\n" );

            for( int i=0; i<100; i++) // 100 seconds total
            {
                pDctmDriver->Wait( 1.0 ); //seconds
                dlogF.printf( "." );
            }
            dlogF.printf( "\n" ); 
            servoControlTemperature = pTRMDControl->MeasureTemperature( Test_SlotNum, 100, 0.005 );
            dlogF.printf( "TRMD Servo Control Temperature: %f degC\n", servoControlTemperature );

            //datalog Servo Control Temperature
            rtnBool=pDlog->DataLogParameterAndBreakOnFail(servoControlTemperature-servoCalSetPoint, DecimalFormat); // DecimalFormat, HexFormat,

            // Report the Servo Control Temperature to the testtool
            TRMDCalServoSetPoint = servoControlTemperature;
        }
        else
        {
            // Set point not determined
            dlogF.printf( "TRMD Servo Set Point Temperature: Not Measured\n" );
            dlogF.printf( "TRMD Servo Control Temperature: Not Set\n" );
        }

        pDlog->DataLogTestEnd( rtnBool );

    } // if ProgramMode...

    return( rtnBool );
} // dctm_cal::TRMDTemperatureControl() */



//---------------------------------------------------------------------------------------------------------------------
// Set_Meter_Config
//---------------------------------------------------------------------------------------------------------------------
void dctm_cal::Set_Meter_Config_Voltage_DC(double voltage, bool doReset, double nplc, int displayDigits)
{
	DiagCriteriaFlt dlogF;           // datalogger class
	char cmdStr[1024];

	//Do reset
	if(doReset){
		DMM.Initialize(Dmm_Pin);
		DMMDIAG.WriteString(Dmm_Pin, "RESET\n");

		// PRESET NORM is optimized for remote operation
		DMMDIAG.WriteString(Dmm_Pin, "PRESET NORM\n");

        // INBUF ON is optimized for remote operation
        DMMDIAG.WriteString(Dmm_Pin, "INBUF ON\n");

        // enable EOI (End Or Identify) function
		// required - the HP3458A is not responsive to read commands without this
		DMMDIAG.WriteString(Dmm_Pin, "END ALWAYS\n");

		// not required, but insures that minimal numeric information is sent
		// the alternative is ALPHA which sends longer messages which must be parsed
		DMMDIAG.WriteString(Dmm_Pin, "QFORMAT NORM\n");

		// set up single trgger with no read buffer
		// note: SYN refers to synchronized - this will trigger on a read
		DMMDIAG.WriteString(Dmm_Pin, "TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n");
	}

	DMM.SetMeasureMode(Dmm_Pin, DMM_MODE_MEASURE_V);
	//Set Range
	DMMDIAG.SetMeasureRange(Dmm_Pin, voltage);

	//Set NPLC
	DMMDIAG.setNPLC(Dmm_Pin, DMM_MODE_MEASURE_V, nplc);

	//Set NDIG

	sprintf(cmdStr, "NDIG %d\n", displayDigits);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);

/*	double scale;

	voltage *= (voltage < 0.0 ? -1.0 : 1.0);
	DcvMeter::Measure_Range scale_volt;

	if (voltage < 0.110)
	{
		scale = 0.1;
		scale_volt = DcvMeter::DCVM_100_MILLI_V;
	}
	else if(voltage < 1.10)
	{
		scale = 1.0;
		scale_volt = DcvMeter::DCVM_1_V;
	}
	else if(voltage < 11.0)
	{
		scale = 10.0;
		scale_volt = DcvMeter::DCVM_10_V;
	}
	else
	{
		scale = 100.0;
		scale_volt = DcvMeter::DCVM_100_V;
	}

	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, scale_volt, DcvMeter::DCVM_FAST_RATE, 0.00001*scale);
*/
}; // end Set_Meter_Config_Voltage_DC()




//------------------------------------------------------------------------------
// Method: 			Read_DCTM_and_HP3458_Meters
// Description:		Reads the HP3458A and combined DCTM meters+source and returns 1 reading for each
//                  Converts num of samples into PLC for HP3458A
// Preconditions:	DCTM Meter Range set,HP3458A range and PLC set

// Inputs:			Number of samples,HP3458A Range
//                  
// Return:			HP3458A Value, Hcombined meter and source,
// Notes:           
//------------------------------------------------------------------------------
bool dctm_cal::Read_DCTM_and_HP3458_Meters(int NumSamples,double *HP3458A,double *dctmMeter,double HP3458A_Range)
{
double beforeDelay =1.0e-6;                         
//double betweenDelay =double(NumSamples+2)*1e-6;               
unsigned int noofPoints =1;                             
unsigned int noofTriggers =1;                    //number of averages to take
double NPLC;
double measureWait = 1.0; //(betweenDelay * noofPoints)*1.05;
bool retVal = false;
//double sourceValRet;
bool overrange[4]; 
double Dctm_Meter;
DiagCriteriaFlt dlogF;           // datalogger class


            //Configure HP3458A
    if(HP3458A_Range != 0.0)
            {
                NPLC= (0.0000010204 * NumSamples)/0.016666; //calculate number of PLC
#if 0 //Remove all direct references to the HP3458 meter 

                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );  // 10V range, reset,NumPowerLineCycles,display digits
#endif
				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9);
            }
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints,DCTM_DMSR_CAPTURE_MODE_AVERAGE,NumSamples,beforeDelay); 
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofTriggers,2.0e-6);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
#if 0 //Remove all direct references to the HP3458 meter 
            *HP3458A=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif

			// measure with DVM
			*HP3458A = DMMDIAG.Measure(Dmm_Pin, *HP3458A);
//			g_dcv_meter->make_meter_measurement( *HP3458A);

            //Read Back the data form the meter Mh-Ml + SS 
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &Dctm_Meter,measureWait,&overrange[0], true);
            //pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &Dctm_Meter,measureWait,&overrange[0]);
            *dctmMeter = Dctm_Meter;
    for(short flag = 0 ; flag < 4 ; flag++)
        if(overrange[flag])
                {
                    dlogF.printf("**** ERROR: Meter Over Range ****\n");
                    retVal = true;
                }

            return( retVal );
} // dctm_cal_tests::Read_DCTM_and_HP3458A_Meters(unsigned int NumSamples,double HP3458A,double dctmMeter,double HP3458A_Range) */

//------------------------------------------------------------------------------
// Method: 			Read_DCTM_and_HP3458_Meters
// Description:		Reads the HP3458A and DCTM meters(high and low) and returns 1 reading for each
//                  Converts num of samples into PLC for HP3458A
// Preconditions:	DCTM Meter Range set,HP3458A range and PLC set

// Inputs:			Number of samples,HP3458A Range
//                  
// Return:			HP3458A Value, High meter array ,Low meter Array,HP3458A Range
// Notes:           
//------------------------------------------------------------------------------
bool dctm_cal::Read_DCTM_and_HP3458_Meters(int NumSamples,double* HP3458A,double* hiMeter,double* loMeter,double HP3458A_Range)
{

double beforeDelay =1e-6;                         
//double betweenDelay =double(NumSamples+2)*1e-6;               
unsigned int noofPoints =1;                             
unsigned int noofTriggers =1;                    //number of averages to take
double NPLC;
double measureWait = 1.0; //(betweenDelay * noofPoints)*1.05;
bool retVal = false;
double sourceValRet;
bool overrange[4]; 
DiagCriteriaFlt dlogF;           // datalogger class
double hiMeterVal;
double loMeterVal;

            //Configure HP3458A
    if(HP3458A_Range != 0)
            {
                NPLC= (0.0000010204 * NumSamples)/0.016666; //calculate number of PLC
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );  // 10V range, reset,NumPowerLineCycles,display digits
#endif

				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9);

            }
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints,DCTM_DMSR_CAPTURE_MODE_AVERAGE,NumSamples,beforeDelay); 
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED,noofTriggers,2.0e-6);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum,Test_ChanNum);
#if 0 //Remove all direct references to the HP3458 meter 

            *HP3458A=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
			// measure with DVM
			*HP3458A = DMMDIAG.Measure(Dmm_Pin, *HP3458A);
		//	g_dcv_meter->make_meter_measurement( *HP3458A);

            //Read Back the data form the meter Mh-Ml + SS
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &hiMeterVal,&loMeterVal, &sourceValRet, measureWait,&overrange[0]);
            *hiMeter = hiMeterVal;
            *loMeter = loMeterVal;


    for(short flag = 0 ; flag < 4 ; flag++)
        if(overrange[flag])
                {
                    dlogF.printf("**** ERROR: Meter Over Range ****\n");
                    retVal = true;
                }

            return( retVal );
} // dctm_cal_tests::Read_DCTM_and_HP3458_Meters() */



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedSlot
// Description:		Parses the UserSelected_SlotNums property and determines if
// 					the specified slotNum is found.
// Preconditions:   UserSelected_SlotNums
// Inputs:			slotNum to determine if it is selected
// Return:			true if slotNum is in UserSelected_SlotNums or UserSelected_SlotNums=0
// 					false if not
// Notes:			UserSelected_SlotNums must =0 for all slots to be selected.
// 					Current parsing only recognizes a single slot.
//------------------------------------------------------------------------------
bool dctm_cal::IsUserSelectedSlot( int slotNum)
{
#define SLOTARRAYMAX 10
    bool rtnBool = false;
    const int ALLSLOTS = 0;
    const int NOSLOTS = 999;
    int userSelectedSlots[SLOTARRAYMAX];
    for( int arrayIndex=0; arrayIndex<SLOTARRAYMAX; arrayIndex++)
    {
        userSelectedSlots[arrayIndex]=NOSLOTS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedSlots[0] = UserSelected_SlotNums; // TODO:Enhance: get working to parse a string atoi( UserSelected_SlotNums.getSafeString() );
    //TODO:Enhance: improve parse to handle multiple slots and ignore errors in input string

    // Return true if slotNum is in UserSelected_Slots or if the a selected slot is 0.
    for( int arrayIndex=0; arrayIndex<SLOTARRAYMAX; arrayIndex++)
    {
        //Debug: printf( "IsUserSelectedSlot: userSelectedSlots[%d]=%d, slotNum=%d\n", arrayIndex, userSelectedSlots[arrayIndex], slotNum); 
        if( (userSelectedSlots[arrayIndex]==ALLSLOTS) || 
            (userSelectedSlots[arrayIndex]==slotNum)   )
        {
            rtnBool=true;
            break;
        }
    }
    return(rtnBool);
} // dctm_cal::IsUserSelectedSlot( int slotNum) */

//------------------------------------------------------------------------------
// Method: 			IsUserSelectedTest
// Description:		Determines if the test is a user selected test and Reset has 
// 					has not been pressed
// Preconditions:	UserSeleted_TestName
// 					UserSelected_EnableALlTests
// 					UserSelected_<TestName>_Enabled
// Inputs:
// Return:			true= test is selected and reset not pressed
// 					false= test not selected or Reset has been pressed
// Notes: This method also handles providing the developer with a list of tests in the dataview,
//        handles recognizing that the max dlog parameters and failures has been reached.
//------------------------------------------------------------------------------
bool dctm_cal::IsUserSelectedTest()
{
    DiagCriteriaFlt dlogF;
    bool rtnBool = false;
    EV_String testname = "TemplateTest";  

    if( UserSelected_Enable_AllTests==true )
    {
        //printf("all passed\n");
        rtnBool=true;
    }
    else if(
           ( (UserSelected_Enable_AllTests==false) && (
             ( (Test_Name.compare( "TesterConfigurationChecks")==0) )|| 
             ( (Test_Name.compare( "BoardIdentificationChecks")==0) )|| 
             ( (Test_Name.compare( "BoardSafetyChecks")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_CMRR_DAC==true))                             && (pDlog->Test_Name.compare( "DC_CMRR_DAC")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_CommonMode==true))                           && (pDlog->Test_Name.compare( "DC_CommonMode")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_Source==true))                               && (pDlog->Test_Name.compare( "DC_Source")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_SourceLinearityDNL2INL==true))               && (pDlog->Test_Name.compare( "DC_SourceLinearityDNL2INL")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_SourceLinearityMC2INL==true))                && (pDlog->Test_Name.compare( "DC_SourceLinearityMC2INL")==0)  )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_SourceLinearityDVM==true))                   && (pDlog->Test_Name.compare( "DC_SourceLinearityDVM")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_SourceOffsetCalAfterLinearityCal==true))     && (pDlog->Test_Name.compare( "DC_SourceOffsetCalAfterLinearityCal")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_CommonModeOffsetCalAfterLinearityCal==true)) && (pDlog->Test_Name.compare( "DC_CommonModeOffsetCalAfterLinearityCal")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_SourceLinearityCompare==true))               && (pDlog->Test_Name.compare( "DC_SourceLinearityCompare")==0) )|| 
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_Meter==true))                                && (pDlog->Test_Name.compare( "DC_Meter")==0) )||
             //( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_MeterAndSourceLinearity==true))              && (pDlog->Test_Name.compare( "DC_MeterAndSourceLinearity")==0) )||
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_MeterLinearity==true))                       && (pDlog->Test_Name.compare( "DC_MeterLinearity")==0) )||
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_Meter_DNL==true))                            && (pDlog->Test_Name.compare( "DC_Meter_DNL")==0) )||
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_MeterAndSource==true))                       && (pDlog->Test_Name.compare( "DC_MeterAndSource")==0) )||
             ( ((UserSelected_Enable_All_DCTests==true) || (UserSelected_Enable_DC_MeterAndSourceLinearity==true))              && (pDlog->Test_Name.compare( "DC_MeterAndSourceLinearity")==0) ) ||

             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_Amplitude==true))                       && (pDlog->Test_Name.compare( "ACMeter_Amplitude")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACNullMeter_Amplitude==true))                   && (pDlog->Test_Name.compare( "ACNullMeter_Amplitude")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_DiffAmplitudeImbalance==true))         && (pDlog->Test_Name.compare( "ACSource_DiffAmplitudeImbalance")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_ComModeDAC==true))                     && (pDlog->Test_Name.compare( "ACSource_ComModeDAC")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_MainDACAmplitude==true))               && (pDlog->Test_Name.compare( "ACSource_MainDACAmplitude")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_HarmonicDACAmplitude==true))           && (pDlog->Test_Name.compare( "ACSource_HarmonicDACAmplitude")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_DiffOffset==true))                     && (pDlog->Test_Name.compare( "ACSource_DiffOffset")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_NotchFilter==true))                    && (pDlog->Test_Name.compare( "ACSource_NotchFilter")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Harmonics==true))                      && (pDlog->Test_Name.compare( "ACSource_Harmonics")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACMeter_Spectrum==true))                        && (pDlog->Test_Name.compare( "ACMeter_Spectrum")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACNullMeter_Spectrum==true))                    && (pDlog->Test_Name.compare( "ACNullMeter_Spectrum")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_Spectrum==true))                       && (pDlog->Test_Name.compare( "ACSource_Spectrum")==0) ) ||
             ( ((UserSelected_Enable_All_ACTests==true) || (UserSelected_Enable_ACSource_CMRR==true))                           && (pDlog->Test_Name.compare( "ACSource_CMRR")==0) ) ||

             ( (Enable_ACInstrument==true)                                                                                      && (pDlog->Test_Name.compare( "ACInstrument")==0) )
           ))
           )
    {
        //printf("selected passed\n");
        rtnBool=true;
    }

    // Disable the test if the operator pressed reset
    if( tr_sp->reset_flag != EVs_RUN_MODE )
    {
        rtnBool=false;
    }

    // Short circuit the test and Datalog the Test_Name so a list of all the tests is created for the developer,
    // when run with one slot and one channel selected.
    if( DumpTestNameListToDataView == true )
    {
        dlogF.printf("%s\n",Test_Name.getSafeString());
        rtnBool=false; 
    }

    return( rtnBool );
} // dctm_cal::IsUserSelectedTest() */



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedChannel
// Description:		Parses the UserSelected_ChannelNums property and determines if
// 					the specified chanNum is found
// Preconditions:   UserSelected_ChannelNums
// Inputs:			chanNum to check for
// Return:			true if chanNum is in UserSelected_ChannelNums or UserSelected_ChannelNums=0
// 					false if not
// Notes:			UserSelected_ChannelNums must =0 for all channels to be selected.
// 					Current parsing only recognizes a single channel.
//------------------------------------------------------------------------------
bool dctm_cal::IsUserSelectedChannel( int chanNum)
{
#define CHANARRAYMAX 10
    bool rtnBool = false;
    const int ALLCHANS = 0;
    const int NOCHANS = 999;
    int userSelectedChans[CHANARRAYMAX];
    for( int arrayIndex=0; arrayIndex<CHANARRAYMAX; arrayIndex++)
    {
        userSelectedChans[arrayIndex]=NOCHANS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedChans[0] = UserSelected_ChannelNums; // TODO:Enhance:  get working parsing a string into the array atoi( UserSelected_ChannelNums.getSafeString() );
    //TODO:Enhance:  improve parse to handle multiple slots

    // Determine if chanNum is in UserSelected_Slots
    for( int arrayIndex=0; arrayIndex<CHANARRAYMAX; arrayIndex++)
    {
        //Debug: printf( "IsUserSelectedChannel: userSelectedChans[%d]=%d, chanNum=%d\n", arrayIndex, userSelectedChans[arrayIndex], chanNum); 
        if( (userSelectedChans[arrayIndex]==ALLCHANS) || 
            (userSelectedChans[arrayIndex]==chanNum)   )
        {
            rtnBool=true;
            break;
        }
    }   
    return(rtnBool);

} // dctm_cal::IsUserSelectedChannel( int chanNum) */



//------------------------------------------------------------------------------
// Method: 			IsUserSelectedRange
// Description:		Parses the UserSelected_RangeNums property and determines if
// 					the specified rngNum is found
// Preconditions:   UserSelected_RangeNums
// Inputs:			rngNum to check for
// Return:			true if rngNum is in UserSelected_RangeNums or UserSelected_RangeNums=0
// 					false if not
// Notes:			UserSelected_RangeNums must =0 for all Ranges to be selected.
// 					Current parsing only recognizes a single Range.
//------------------------------------------------------------------------------
bool dctm_cal::IsUserSelectedRange( int rngNum )
{
#define RNGARRAYMAX 10
    bool rtnBool = false;
    const int ALLRNGS = 0;
    const int NORNGS = 999;
    int userSelectedRngs[RNGARRAYMAX];
    for( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        userSelectedRngs[arrayIndex]=NORNGS;
    }

    // Parse UserSelected_SlotNums into usersSlots array
    userSelectedRngs[0] = UserSelected_RangeNums; // TODO:Enhance:  get working parsing a string into the array atoi( UserSelected_RangeNums.getSafeString() );
    //TODO:Enhance:  improve parse to handle multiple slots

    // Determine if rngNum is in UserSelected_Rngs
    for( int arrayIndex=0; arrayIndex<RNGARRAYMAX; arrayIndex++)
    {
        //Debug: printf( "IsUserSelectedRang: userSelectedRngs[%d]=%d, rngNum=%d\n", arrayIndex, userSelectedRngs[arrayIndex], rngNum); 
        if( (userSelectedRngs[arrayIndex]==ALLRNGS) || 
            (userSelectedRngs[arrayIndex]==rngNum)   )
        {
            rtnBool=true;
            break;
        }
    }   
    return(rtnBool);
} // dctm_cal::IsUserSelectedRange( int rngNum ) */


//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::HasUserRequestedReset()
{
    bool rtnBool = false;
/*
    if( tr_sp->reset_flag != EVs_RUN_MODE )
    {
        rtnBool=true;
    }
    else
    {
        rtnBool=false;
    }
*/
    return( rtnBool);
} // dctm_cal::HasUserRequestedReset() */

//------------------------------------------------------------------------------
// Method: 			ZoomInArray
// Description:		Returns a zoomArray[] around the zoomPoint location in the dataArray[]
// Preconditions:	dataArray[0] = length of the array to zoom in on
//                  zoomArray[0] = length of the zoom array
// Inputs:          zoomPoint is the point to center zoom around 
//                  dataArray is an array of data to zoom in on
//                  zoomArray is the returned array of zoom data
// Return:          start of the zoom data
// Notes:
//------------------------------------------------------------------------------
int dctm_cal::ZoomInArray( int zoomPoint, double *dataArray, double *zoomArray )
{
    int startZoomArray=1;

    // Zoom in on point location
    if( (zoomPoint + (int)(zoomArray[0]/2) ) > (int)dataArray[0])
    {
        startZoomArray = (int)(dataArray[0] - zoomArray[0]) + 1;
    }
    else if( (zoomPoint - (int)(zoomArray[0]/2) ) < 1)
    {
        startZoomArray = 1;
    }
    else
    {
        startZoomArray = zoomPoint - (int)(zoomArray[0]/2) ;
    }
    // Copy zoom points window into zoom array
    for(int pnt = 1; pnt<=(int)zoomArray[0]; pnt++)
    {
        zoomArray[pnt] = dataArray[startZoomArray + pnt-1];
    }

    return(startZoomArray);
}


// Debug method to plot the DNL to INL Cal Factors for evaluation purposes
bool  dctm_cal::DebugPlotDNL2INLCalFactors()
{
    bool rtnBool = true;
    char plotDescription[DCTM_INFO_STRING_LEN] = "";

    // adjust the hi line to the dvm line
//    double m = 0;
//    double b = 0.0;

    // take the difference of the 16 point line
    double d1,h1,dx,hx,dif;
    for(int pnt=1; pnt<=16; pnt++)
    {
        // adjust the endpoints to zero
        for( int rng=1; rng<=4; rng++)
        {
            d1 =  gs_dvmINLArray[pnt][rng];
            h1 =  gs_hiINLArray[pnt][rng];
            dx = ( gs_dvmINLArray[pnt][rng] - gs_dvmINLArray[1][rng] - (double)(pnt-1)*(gs_dvmINLArray[16][rng] - gs_dvmINLArray[1][rng])/15.0 ); 
            hx = ( gs_hiINLArray[pnt][rng] - gs_hiINLArray[1][rng] - (double)(pnt-1)*(gs_hiINLArray[16][rng] - gs_hiINLArray[1][rng])/15.0 ); 
            dif = hx - dx;
            gs_hiINLArray[pnt][rng] = dif;
            printf( "Chan=%i, Rng=%i, Pnt=%i, hi=%f, dvm=%f, hx=%f, dx=%f, diff=%f\n", 
                    Test_ChanNum, rng, pnt, h1, d1,  hx, dx, dif );
        }
    }
    // plot 16
    double hiLinDifArray[17];
    hiLinDifArray[0]=16.01;
    for( int j=1;j<=16;j++)
    {
        hiLinDifArray[j]=gs_hiINLArray[ j][1];
    }
    pPlot->SaveData( (char*)"/tmp/hiLinDiffArray1.dat", (double*)&hiLinDifArray );
    sprintf(  plotDescription, "hiINL - DVMINL hi DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 1 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/hiLinDiffArray1.dat", plotDescription, "Points",1, 16, false, "xppm", -10.0, +10.0, false, "hiINL-DVMINL" );

    for( int j=1;j<=16;j++)
    {
        hiLinDifArray[j]=gs_hiINLArray[ j][2];
    }
    pPlot->SaveData( (char*)"/tmp/hiLinDiffArray2.dat", (double*)&hiLinDifArray );
    sprintf(  plotDescription, "hiINL - DVMINL hi DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 2 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/hiLinDiffArray2.dat", plotDescription, "Points",1, 16, false, "xppm", -10.0, +10.0, false, "hiINL-DVMINL" );

    for( int j=1;j<=16;j++)
    {
        hiLinDifArray[j]=gs_hiINLArray[ j][3];
    }
    pPlot->SaveData( (char*)"/tmp/hiLinDiffArray3.dat", (double*)&hiLinDifArray );
    sprintf(  plotDescription, "hiINL - DVMINL hi DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 3 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/hiLinDiffArray3.dat", plotDescription, "Points",1, 16, false, "xppm", -10.0, +10.0, false, "hiINL-DVMINL" );

    for( int j=1;j<=16;j++)
    {
        hiLinDifArray[j]=gs_hiINLArray[ j][4];
    }
    pPlot->SaveData( (char*)"/tmp/hiLinDiffArray4.dat", (double*)&hiLinDifArray );
    sprintf(  plotDescription, "hiINL - DVMINL hi DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 4 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/hiLinDiffArray4.dat", plotDescription, "Points",1, 16, false, "xppm", -10.0, +10.0, false, "hiINL-DVMINL" );


    // take the difference of the 512 point line
    for(int pnt=1; pnt<=512; pnt++)
    {
        for( int rng=1; rng<=4; rng++)
        {
            h1 = gs_DNL2INLArray[ pnt][rng];
            d1 = gs_DVMINLArray[ pnt][rng];
            dif = gs_DNL2INLArray[ pnt][rng] - gs_DVMINLArray[ pnt][rng];
            gs_DNL2INLArray[ pnt][rng] = dif;
            printf( "Chan=%i, Rng=%i, Pnt=%i, dnl2inl=%f, dvm=%f, diff=%f\n", 
                    Test_ChanNum, rng, pnt, h1, d1, dif );
        }
    }
    // plot 512
    double LinDifArray[513];
    LinDifArray[0]=512;
    for( int j=1;j<=512;j++)
    {
        LinDifArray[j]=gs_DNL2INLArray[ j][1];
    }
    pPlot->SaveData( (char*)"/tmp/LinDiffArray1.dat", (double*)&LinDifArray );
    sprintf(  plotDescription, "DNL2INL - DVMINL CalFactors,DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 1 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/LinDiffArray1.dat", plotDescription, "Points",1, 512, false, "xppm", -10.0, +10.0, false, "DNL2INL-DVMINL" );

    for( int j=1;j<=512;j++)
    {
        LinDifArray[j]=gs_DNL2INLArray[ j][2];
    }
    pPlot->SaveData( (char*)"/tmp/LinDiffArray2.dat", (double*)&LinDifArray );
    sprintf(  plotDescription, "DNL2INL - DVMINL CalFactors,DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 2 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/LinDiffArray2.dat", plotDescription, "Points",1, 512, false, "xppm", -10.0, +10.0, false, "DNL2INL-DVMINL" );

    for( int j=1;j<=512;j++)
    {
        LinDifArray[j]=gs_DNL2INLArray[ j][3];
    }
    pPlot->SaveData( (char*)"/tmp/LinDiffArray3.dat", (double*)&LinDifArray );
    sprintf(  plotDescription, "DNL2INL - DVMINL CalFactors,DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 3 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/LinDiffArray3.dat", plotDescription, "Points",1, 512, false, "xppm", -10.0, +10.0, false, "DNL2INL-DVMINL" );

    for( int j=1;j<=512;j++)
    {
        LinDifArray[j]=gs_DNL2INLArray[ j][4];
    }
    pPlot->SaveData( (char*)"/tmp/LinDiffArray4.dat", (double*)&LinDifArray );
    sprintf(  plotDescription, "DNL2INL - DVMINL CalFactors,DC,Src, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, 4 );
    pPlot->PlotData( Plot_DC_SourceLinearityDN2INL,"/tmp/LinDiffArray4.dat", plotDescription, "Points",1, 512, false, "xppm", -10.0, +10.0, false, "DNL2INL-DVMINL" );

    return( rtnBool );
}


// TODO Raname  MeterManConfigure3458AVoltageRMSAC function and remove UINT box parametr
bool dctm_cal::MeterManConfigure3458AVoltageRMSAC(UINT box, double rngV, BOOL doReset, double nplc, int displayDigits)  
{
    char cmdStr[1024];

    if(IsHWEmulating())
    {
        return TRUE;
    }
#if 0 //Remove all direct references to the HP3458 meter 

    if(! pMeterManDriver->IsDevice(box))
    {
        //if(!MeterManIs3458A(box)) {
        return FALSE;
    }
#endif

    if( doReset )
    {
        //Initialize3458A(box);
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->BoxInit(box);
#endif
		//g_dcv_meter->meter_reset();
		DMM.Initialize(Dmm_Pin);
		DMMDIAG.WriteString(Dmm_Pin, "RESET\n");

		// PRESET NORM is optimized for remote operation
		DMMDIAG.WriteString(Dmm_Pin, "PRESET NORM\n");

        // INBUF ON is optimized for remote operation
        DMMDIAG.WriteString(Dmm_Pin, "INBUF ON\n");

		// enable EOI (End Or Identify) function
		// required - the HP3458A is not responsive to read commands without this
		DMMDIAG.WriteString(Dmm_Pin, "END ALWAYS\n");

		// not required, but insures that minimal numeric information is sent
		// the alternative is ALPHA which sends longer messages which must be parsed
		DMMDIAG.WriteString(Dmm_Pin, "QFORMAT NORM\n");

		// set up single trgger with no read buffer
		// note: SYN refers to synchronized - this will trigger on a read
		DMMDIAG.WriteString(Dmm_Pin, "TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n");
    }

    if( rngV == INVALID_FLOAT )
    {
        rngV = -1; // set to autorange
    }


     sprintf(cmdStr, "NDIG %d\n", displayDigits);
     //MeterManWriteGpib( box, cmdStr);
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Write(box,cmdStr);
#endif
	//g_dcv_meter->send_meter_command(cmdStr);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);


     sprintf(cmdStr, "SETACV ANA\n");
      //pMeterManDriver->MeterManWriteGpib( box, cmdStr);
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Write(box,cmdStr);
#endif
	//g_dcv_meter->send_meter_command(cmdStr);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);
   
    
     sprintf(cmdStr, "ACV %E\n",rngV);
      //pMeterManDriver->MeterManWriteGpib( box, cmdStr);
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Write(box,cmdStr);
#endif
	//g_dcv_meter->send_meter_command(cmdStr);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);
   

    sprintf(cmdStr, "NPLC %lg\n", nplc);
    //pMeterManDriver->MeterManWriteGpib( box, cmdStr);
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Write(box,cmdStr);
#endif
	//g_dcv_meter->send_meter_command(cmdStr);
	DMMDIAG.WriteString(Dmm_Pin, cmdStr);


//pMeterManDriver->Write(box, "ERR?");
//char errstr[1024];
//pMeterManDriver->Read(box,errstr, 78);
//double rtnVal=0;
//sscanf(errstr, "%lf", &rtnVal);
//printf( "rtnVal=%f\n", rtnVal);


    return TRUE;
}



