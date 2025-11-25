//******************************************************************************
//
//  Module : dctm_cal_DCSrc.cxx
//  Purpose: Source file for dctm_cal    
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dmm/diag/DMMDiag.h"
#include "dctm_cal.hxx"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;

using UTL::DMMDIAG;
using namespace DCV;

// Large Arrays on heap
static double gs_DVMINLArray[513][5];
static double gs_dvmINLArray[17][5];



//------------------------------------------------------------------------------
// Method: 			Calibratable
// Description:		
// Preconditions:	
// Inputs:
// Return:
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::Calibratable()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
    EV_String pointString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;

//    double v1=0.0;     // Set Diff/Ps-Diff Voltage 1
//    double v2=0.0;     // Set Diff/Ps-Diff Voltage 2
//    double v3=0.0;     // Set Diff/Ps-Diff Voltage 3
    double m1=0.0;     // Measurement 1
    double m2=0.0;     // Measurement 2
    double m3=0.0;     // Measurement 3
    int c1=0;          // code 1
    int c2=0;          // code 2
    int c3=0;          // code 3

    double Vexpect=0.0;

    double dl = 0;     // Differential Linearity 
//    double pl = 0;     // Pseudo-Differential Linearity 
    double dlworstcase = 0;   // Worst Case
//    double plworstcase = 0;   // Worst Case

    const int numINLPnts = 8;           // number of INL points
    double linArray[numINLPnts+1];       // Array for linearity plotting
    linArray[0]=8.001;
    int pnt = 0;                         // linearity point index variable = 1 to maxNumLinPoints

//    int coarseDacCode = 0x0000;  // 16 bit code for Source Coarse DAC
//    int fineDacCode   = 0x0000;  // 16 bit code for Source Fine DAC
//    unsigned short cmrrCode=0;   //CMMR DAC calibration code
//    double getOverheadF = pDctmCalibration->GetDCSrcCoarseOverhead(); // Applied to gain cal factors prior to setting 
//    double getMatchF = pDctmCalibration->GetDCSrcMatchFactor();    // Applied to match gain cal factors prior to setting 

    double maxRangeV[5] = { 1.0, +1.375, +2.75, +5.5, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range ( note index 0 is a dummy)

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long sourceTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL | 
    DCTM_CONN_RELAY_DSDZ_GND; 

    // Connections for connecting the HP3458A for Differential measurements
    unsigned long long sourceMeasureRelays =  
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    ; 

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
//    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0
//    double plotSegNum = 1.0;
//    double plotStartV = 0.0;


    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DCSourceLinearityCalibratable"; 
    pDlog->DefineTest( (char*)"DCSourceLinearityCalibratable", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Dlog Header
    pDlog->DataLogTestTitle();

    if ( ConnectionMode == BACKPLANEHCLB_MODE )
    {
        pConnections->disconnect_hclb_AllBus(); // Should reset all high.
    } 

	//Connect DVM
	PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
			true,//force_hi,
			false,//sense_hi,
			true,//force_low,
			false,//sense_low,
			false);
    // Set the DC Source to 0V, Differential Mode and set Common Mode Offset to 0V
    pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, +11.0 ); 
    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 

    // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
	Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8 );

	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
    //pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );                                     

    // Make connections
    switch( ConnectionMode )
    {
    case ONBOARD_MODE:
		if (!g_sysPhx) {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );
		} else {
			pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (sourceTestRelays | sourceMeasureRelays)& ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
					false, // force_hi
					true, // sense_hi
					false, // force_low
					true, // sense_low
					false // guard_hi
					);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
		}

        break;
    case SPECIALTY_MODE:
    case BACKPLANE_MODE:
    case BACKPLANEHCLB_MODE:
         pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_LINEARITY_DVM );
        break;
    default:
        break;
    }

    // Select coarse/fine DAC data from fpga register B0 or B1
    pDctmDriver->WriteRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

    // Set the Source Channel internal relays and control
    //TODO: replace pDctmDriver->SetDCSrcCoarseDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1 );
    //TODO: replace pDctmDriver->SetDCSrcFineBuck( Test_SlotNum, Test_ChanNum, DCTM_DSRC_FINE_BUCK_OFF );
    pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000 ); // Vref/2
    pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 );   // Vref/2
	pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

    ////////////////////////////////////////////////////////////////////
    // Perform DC Source Linearity Calibratable test on the lowest range
    // /////////////////////////////////////////////////////////////////
    parameterRangeNum=1; 

    rangeString = "";
    rangeString.concatSprintf( "Range%d", parameterRangeNum );

    // Set the source range voltage
    pDctmDriver->SetDCSrcRange(    Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 
    pDctmDriver->SetDCSrcDiffMode( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

    // Set HP3458A to max range voltage
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,2.0*maxRangeV[parameterRangeNum], false, nplc_1, 8 );  // 2 x max range, don't reset, 8 digits, NPLC=1
#endif
	Set_Meter_Config_Voltage_DC(2.0*maxRangeV[parameterRangeNum], false, nplc_1, 8 );

	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

    // ------1------------DC Source Linearity Calibratable Check----------------------
    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DLWC, Test_ChanNum, "", ",", true );

    c1=0;
    c2=0;
    c3=65535;
    dlworstcase=0.0;
    for( pnt=1; pnt<=8; pnt++)
    {

        // Set and Measure point=1 endpoint voltage
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c1 );
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
        m1 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
		// measure with DVM
		//g_dcv_meter->make_meter_measurement(m1);
		m1 = DMMDIAG.Measure(Dmm_Pin, m1);

        // Set and Measure point voltage
        c2=8192*(pnt-1);
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c2 );
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
        m2 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
		// measure with DVM
		//g_dcv_meter->make_meter_measurement(m2);
		m2 = DMMDIAG.Measure(Dmm_Pin, m2);


        pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %i and measured with DMM = %fV", c2, m2 );

        // Set and Measure point=512 endpoint voltage
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c3 );
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
        m3 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
		// measure with DVM
		//g_dcv_meter->make_meter_measurement(m3);
		m3 = DMMDIAG.Measure(Dmm_Pin, m3);

        // Calc Linearity
        dl = ( ((m2-m1)/(m3-m1)) - ((double)(c2-c1)/(double)(c3-c1)) )*1000000.0; //ppm
        linArray[(int)pnt] = dl;
        Vexpect = ((double)(c2-c1)/(double)(c3-c1))*(m3-m1) + m1;

        // keep track of the worst case dl
        if( fabs( dl) > dlworstcase )
            dlworstcase = fabs(dl);

		//cout << "m1=" << m1 << endl;
		//cout << "m2=" << m2 << endl;
		//cout << "m3=" << m3 << endl;
		//cout << "dl=" << dl << endl;

        // Datalog the 3 readings
        sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, FloatFormat, "meas1 ", 0, -1.024*2.0*maxRangeV[parameterRangeNum], "V", -1.024*2.0*maxRangeV[parameterRangeNum]*1.01, -1.024*2.0*maxRangeV[parameterRangeNum]*.990, readingDescription, ""  );
        sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, FloatFormat, "meas2 ", 0, Vexpect,                                 "V", Vexpect-0.01*fabs(Vexpect)-0.01,                    Vexpect+0.01*fabs(Vexpect)+0.01,                  readingDescription, ""   );
        sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, FloatFormat, "meas3 ", 0, +1.024*2.0*maxRangeV[parameterRangeNum], "V", +1.024*2.0*maxRangeV[parameterRangeNum]*.990, +1.024*2.0*maxRangeV[parameterRangeNum]*1.01, readingDescription, ""  );

        //Dlog Parameter
        sprintf( readingDescription,"Pnt%i,Calibratable,%s, FS,Lin,DC,Src,Diff", pnt, Parameter_Name.getSafeString() );
        dlgBool = pDlog->DataLogReadingAndBreakOnFail( dl, FloatFormat, "DS_DL", Test_ChanNum, 0.0, "xppm", -50.0, +50.0, readingDescription, ""  );
        rtnBool &= dlgBool; 

        // Check each time through the loop to determine if the user has pressed Reset
        if( HasUserRequestedReset()==true ) break;
    } // for pnt

    // Dlog the Worst case dl
    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
    rtnBool &= dlgBool;

    pPlot->SaveData( (char*)"/tmp/LinArray.dat", linArray );
    sprintf(  plotDescription, "Calibratable,Lin,DC,Src,Diff, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum );
    pPlot->PlotData( Plot_DC_SourceLinearityDVM, "/tmp/LinArray.dat", plotDescription, "Points",1, 8, false, "xppm", -200.0, +200.0, false, "INL" );

    //Debug: pPlot->SaveData( (char*)"/tmp/InlCalFactors.dat", (double*)&InlCalFactors );
    //Debug: sprintf( plotDescription, "InlCalFactors: Slot %d Chan %d Range %d ", Test_SlotNum, Test_ChanNum, parameterRangeNum);
    //Debug: pPlot->PlotData( Plot_DC_SourceLinearityDVM, "/tmp/InlCalFactors.dat", plotDescription, "Points",1, 512, false, "CalUnits", -0.000100, +0.000100, false, "INL" );



    pDlog->DataLogTestEnd(rtnBool);


    // Return the Board to the Init Condition
    pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC );  
    pConnections->DisconnectDCAll();
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
    {
        pConnections->disconnect_hclb_AllBus();
    }
	//Disconnect DVM
	//g_dcv_meter->DisconnectDVM(Test_SlotNum);
	//TODO check for xseries
	if(g_sysPhx){
		PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
		PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
	}


    return( rtnBool );
} //dctm_cal::Calibratable()



//------------------------------------------------------------------------------
// Method: 			DC_CMRR_DAC
// Description:		Calibrates or Verifies the DC CMRR DAC Parameters,
//                  in the Differential and Pseudo-Differential Output Modes.
//                  Parameters:
//                      -CMRR DAC CalVerify
// Preconditions:	SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_CMRR_DAC
// Inputs:          None
// Return:          true=pass, false=fail
// Notes:  In Cal mode the Cal factors are stored for the channel from the parameters on one range.
//------------------------------------------------------------------------------
bool dctm_cal::DC_CMRR_DAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // a pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
//    int rngIndex = 0;
    EV_String rangeString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char parameterDescription[DCTM_INFO_STRING_LEN] = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char outputModeStr[DCTM_INFO_STRING_LEN] = "";

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    // Test Variables
    double v1=0.0;          // Common Mode Voltage 1
    double v2=0.0;          // Common Mode Voltage 2
//    double expectedVcm=0.0; // Common Mode Voltage calculated from common mode gain and offset
//    double actualVcm=0.0;   // Common Mode Voltage measured
    double m1=0.0;          // Measurement 1
    double m2=0.0;          // Measurement 2
//    double m3=0.0;          // Measurement 3
//    double m4=0.0;          // Measurement 4
    double cmr=0.0;         // Calculated CMR Common Mode Rejection
//    double cmo=0.0;         // Calculated CMO Common Mode Offset
//    double cmg=0.0;         // Calculated CMG Common Mode Gain
//    double cl=0.0;          // Calculated CML Common Mode Linearity
    unsigned short cmrrCode=0; //CMMR DAC calibration code
    double measArray[100];  // Measurement Array of 100 readings max
    double dcs=0.0;         // Calculated DCS Common Mode Stability ( Differential Mode)
    double dcd=0.0;         // Calculated DCD Common Mode Drift (Differential Mode)
    double deltaFromInitialArray[100]; // Delta from Initial Measurements Array
    double cmrArray[100];  // Calculated CMR values during calibartion
    int cmrIndex=0;
//    double cmlArray[100];  // Calculated CML (Common Mode Multipoint Lineary) values during calibartion

    unsigned short cmrF=0;     // CMRF Cal Factor
//    double cmoF=0.0;           // CMOF Cal Factor
//    double cmgF=0.0;           // CMGF Cal Factor
    int cmrrLoopTestBitNum=0;  // Successive Approximation Test Bit used in calibrating CMRR DAC 
    double maxCommonModeRangeV = +11.0;  // Volts

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long commonModeTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL; 

    // Connections for connecting the HP3458A for specific measurements
    unsigned long long cmrrMeasureRelays =  
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    ; 

    int configIndex=0;
    DCTM_DSRC_DIFF_MODE configDCEnum = DCTM_DSRC_DIFF_MODE_FULL;
    DCTM_DSRC_DIFF_MODE configDCEnums[2] = { DCTM_DSRC_DIFF_MODE_PSEUDO,DCTM_DSRC_DIFF_MODE_FULL};
    bool isPseudoDiffConfig = false;

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
//    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0 

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_CMRR_DAC";
    pDlog->DefineTest( (char*)"DC_CMRR_DAC", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {
        // Dlog Header
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);



        // ----------1--------  Stability - Differential Output CalVerify----------------------
        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCS, 0, "", "" );

        // Set the DC Source configuration to Differential Output Mode 
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum);
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 


        // Make connections for CMRR DAC Cal/Verify
        switch( ConnectionMode )
        {
        case ONBOARD_MODE:
			if (!g_sysPhx) {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays | cmrrMeasureRelays );
			} else {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (commonModeTestRelays | cmrrMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL) );
				PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
						false, // force_hi
						true, // sense_hi
						false, // force_low
						true, // sense_low
						false // guard_hi
						);
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
			}
            break;
        case SPECIALTY_MODE:
        case BACKPLANE_MODE:
        case BACKPLANEHCLB_MODE:
            pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE );  
            pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_MEAS );  
            break;
        default:
            break;
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

        // Set the DC Source to 0V on 11V range and set Common Mode Offset to 0V
        pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxCommonModeRangeV); 
        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix  
        pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
        if( ProgramMode==CAL_MODE )
        {
            // Program the CMRR DAC to Mid-scale
            cmrrCode = 0x800;
            pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
        }
        else // VERIFY_MODE
        {
            // The CMRR DAC is already set when Verifying
        }

        // Set HP3458A to 100mV range( lowest range) and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.12, false, nplc_1, 8 );  // 100mV range, don't reset, 8 digits, 100 NPLC
#endif
		Set_Meter_Config_Voltage_DC(0.12, false, nplc_1, 8);

		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Measure N times using HP3458A into measurement array
        int nMeas = 10;
        for( int i=0; i<nMeas; i++)
        {
            for(int ramp = 1; ramp<=1; ramp++)
            {
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    measArray[i]=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(measArray[i]);
					measArray[i] = DMMDIAG.Measure(Dmm_Pin, measArray[i]);
                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    measArray[i]+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					measArray[i] += DMMDIAG.Measure(Dmm_Pin, measArray[i]);
                }
            }
        }
        for( int i=0; i<nMeas; i++)
        {
            //measArray[i] /= CommonModeNumRamps;
            sprintf( readingDescription,"%s %i ", Parameter_Name.getSafeString(),i );
            pDlog->DataLogReadingAndBreakOnFail( measArray[i], "meas ", 0.0, 0.05, readingDescription);
            pDlog->BreakWhenSelected( (char*)"DC Source and Common Mode Offset to 0V and measured with DMM = %fV", m1 );
            deltaFromInitialArray[i]=( (measArray[i]-measArray[0])/(2*maxCommonModeRangeV))*1000000.0; //ppm
        }
        //Plot Stability
        pPlot->SaveData( (char*)"/tmp/deltaFromInitialArray.dat", deltaFromInitialArray, nMeas );
        sprintf(  plotDescription, "ComMode CMRR DAC Cal Stability, Slot %i, Chan %i, %s", Test_SlotNum, Test_ChanNum, "Full-Diff" );
        pPlot->PlotData( Plot_DC_CommonModeCMRR, "/tmp/deltaFromInitialArray.dat", plotDescription, "Points",1, nMeas, false, "xppm", -50.0, +50.0, false, "Delta From Initial, Vdiff=0, Vcm=0" );


        // Calc DCS Stability at end of measurements and Datalog the Parameter
        double measMax=-999.0;
        double measMin=+999.0;
        for( int i=nMeas-3; i<nMeas; i++)
        {
            if(measArray[i]>measMax)
            {
                measMax=measArray[i];
            }
            if(measArray[i]<measMin)
            {
                measMin=measArray[i];
            }
        }
        dcs = (measMax-measMin); //
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( dcs, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        // Calc DCD drift from first to last measurement
        dcd = (measArray[nMeas-1] - measArray[0]);
        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCD, 0, "", "" );
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( dcd, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO);
        rtnBool &= dlgBool;

        // Perform for Pseudo-Differential and Diffferential output modes
        for( configIndex=0; configIndex<2; configIndex++)
        {
            configDCEnum = configDCEnums[configIndex];
            isPseudoDiffConfig= (configDCEnum==DCTM_DSRC_DIFF_MODE_PSEUDO);
            if( isPseudoDiffConfig )
                strcpy( outputModeStr, "Pseudo-Diff");
            else
                strcpy( outputModeStr, "Full-Diff");

            // Set the DC Source configuration to Differential Output Mode 
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum);
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

            // ----------2--------  CMRR DAC CalVerify----------------------
            if( isPseudoDiffConfig )
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCR, 0, "","", ProgramMode==CAL_MODE, 1500.0/3.1622 );
            else
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCR, 0, "","", ProgramMode==CAL_MODE, 1500.0/3.1622 );

            // Make connections for CMRR DAC Cal/Verify
            switch( ConnectionMode )
            {
            case ONBOARD_MODE:
				if (!g_sysPhx) {
					pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays | cmrrMeasureRelays );
				} else {
					pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (commonModeTestRelays | cmrrMeasureRelays)  & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
					PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
							false, // force_hi
							true, // sense_hi
							false, // force_low
							true, // sense_low
							false // guard_hi
							);
					SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
					SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
				}
                break;
            case SPECIALTY_MODE:
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE );
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_MEAS );
                break;
            default:
                break;
            }
			pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

            // Set the DC Source to 0V and set Common Mode Offset to 0V
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxCommonModeRangeV); 
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix  
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

            // Set HP3458A to 100mV range( lowest range) and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.12, false, nplc_1, 8 );  // 100mV range, don't reset, 8 digits, 10 NPLC
#endif
			Set_Meter_Config_Voltage_DC(0.12, false, nplc_1, 8);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Set the Loop counter to 12 for Cal and 1 for Verify and Set the 12 bit CMRR DAC code to its initial code
            if( ProgramMode==CAL_MODE )
                cmrrLoopTestBitNum = 12; // start with test bit set to Msb bit of the CMRR DAC ON.
            else
                cmrrLoopTestBitNum = 1;  // in VERIFY_MODE one pass is done to measure cmrr
            cmrrCode=0x00;            // Initial CMRR DAC code will be this plus the MSB bit

            // Determine the best CMRR by successively approximating the Test Bit from MSB to LSB
            cmrIndex=0;
            while( cmrrLoopTestBitNum > 0 )
            {
                // Set the CMRR DAC code when Calibrating
                if( ProgramMode==CAL_MODE )
                {
                    // Program the CMRR DAC to the current CMRR DAC code + the Test Bit
                    cmrrCode += (int)pow(2.0,cmrrLoopTestBitNum-1);
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                    pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
                }
                else // VERIFY_MODE
                {
                    // The CMRR DAC is already set when Verifying
                }
                int testLoopCount;
                if( cmrrLoopTestBitNum==1)
                {
                    testLoopCount=1;
                }
                else
                {
                    testLoopCount=1;
                }

                for(int i=0; i<testLoopCount; i++)
                {
                    for(int ramp = 1; ramp<=CommonModeNumRamps; ramp++)
                    {
                        if( ramp==1)
                        {
                            // Set Common Mode DAC V1=+11.0 and Meas Differential Output with 3458A as M1
                            v1=+11.0;
                            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 );
                            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m1=pMeterManDriver->Measure3458A( METER_BOX_GPIB_ADDR );
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m1);
							m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                            // Set Common Mode DAC V2=-11.0 and Meas Differential Output with 3458A as M2
                            v2=-11.0;
                            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v2 );
                            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m2);
							m2 = DMMDIAG.Measure(Dmm_Pin, m2);
                        }
                        else
                        {
                            // Set Common Mode DAC V1=+11.0 and Meas Differential Output with 3458A as M1
                            v1=+11.0;
                            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 );
                            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m1+=pMeterManDriver->Measure3458A( METER_BOX_GPIB_ADDR );
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(mesResult);
							m1 += DMMDIAG.Measure(Dmm_Pin, m1);

                            // Set Common Mode DAC V2=-11.0 and Meas Differential Output with 3458A as M2
                            v2=-11.0;
                            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v2 );
                            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(mesResult);
							m2 += DMMDIAG.Measure(Dmm_Pin, m2);

                        }
                    }

                    m1 /= CommonModeNumRamps;
                    m2 /= CommonModeNumRamps;
                    sprintf( readingDescription,"%s ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription );
                    pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to +%fV and measured with DMM = %fV",v1, m1 );
                    sprintf( readingDescription,"%s code=%x",Parameter_Name.getSafeString(), cmrrCode );
                    pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", 0.0, 0.05, readingDescription );
                    pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured with DMM = %fV",v2, m2 );

                    // Calc CMR 
                    cmr = (m2-m1)/(v2-v1)*1000000.0; //ppm  
                    // Datalog Parameter DS_CMR; TODO: this appears to be redundant
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmr, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    cmrArray[cmrIndex]=cmr;
                    cmrIndex++;
                }

                // Determine if CMRR DAC bit should be left ON 
                if( ProgramMode==CAL_MODE )
                {
                    // Decision is base on the sign of CMR
                    if( cmr > 0 )  
                    {
                        // Keep Test Bit ON
                    }
                    else
                    {
                        // Turn the Test Bit OFF
                        cmrrCode -= (int)pow(2.0,cmrrLoopTestBitNum-1);
                    }
                }
                // Move to the next lower Test Bit
                cmrrLoopTestBitNum--;
            } // end while( cmrrLoopTestBitNum...

            // Datalog Parameter DS_CMR; TODO: this appears to be redundant
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmr, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Return the Source Differential and Common Mode voltage to 0V
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix  
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

            // Disconnect the HP3458A from cmrr differential measurement
            switch( ConnectionMode )
            {
            case ONBOARD_MODE:
				if (!g_sysPhx) {
                pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays | cmrrMeasureRelays );
				} else {
					pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, (commonModeTestRelays | cmrrMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
					PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
							false, // force_hi
							false, // sense_hi
							false, // force_low
							false, // sense_low
							false // guard_hi
							);
					SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
					SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
				}

                break;
            case SPECIALTY_MODE:
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE ); 
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_MEAS );
                break;
            default:
                break;
            }
			pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

            //Plot CMR Calibration curve in CAL mode only
            if( ProgramMode==CAL_MODE )
            {
                pPlot->SaveData( (char*)"/tmp/cmrArray.dat", cmrArray, cmrIndex );
                sprintf(  plotDescription, "ComMode CMRR DAC Calibration Search, Slot %i, Chan %i, %s", Test_SlotNum, Test_ChanNum, outputModeStr );
                pPlot->PlotData( Plot_DC_CommonModeCMRR, "/tmp/cmrArray.dat", plotDescription, "Points",1, cmrIndex, false, "xppm", -50.0, +50.0, false, "Vdiff=0, Vcm=+/-11" );
            }

            // Datalog the best CMRR DAC code and Save the CalFactor when in the Cal mode 
            if( ProgramMode==CAL_MODE )
            {
                // Datalog the last CMRR iteration again with the Verify Limits
                if( isPseudoDiffConfig)
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCR, 0, "","", ProgramMode==CAL_MODE, 5.0/3.1622 );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmr, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    pDlog->DefineParameter( (char*)"DS_PCRF",0, 0x8000, (char*)"code",between, 0x000F, 0xFFF0, (char*)"CalFac,CMRRDACCode,ComMode,Src,PsDiff", (char*)"");
                    cmrF = cmrrCode;
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrF, HexFormat ); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, cmrrCode );
                }
                else
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCR, 0, "","", ProgramMode==CAL_MODE, 5.0/3.1622 );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmr, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    pDlog->DefineParameter( (char*)"DS_DCRF",0, 0x8000, (char*)"code",between, 0x000F, 0xFFF0, (char*)"CalFac,CMRRDACCode,ComMode,DC,Src,Diff", (char*)"");
                    cmrF = cmrrCode;
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrF, HexFormat ); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, cmrrCode );
                }
            } // end if( ProgramMode==CAL_MODE )

        } // end for( configIndex
        pDlog->DataLogTestEnd(rtnBool);
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}

        //Return the Board to the Init Condition
        if(ConnectionMode == ONBOARD_MODE)
        {
            pConnections->DisconnectDCAll();
        }
        else
        {
            pConnections->DisconnectDCAll();
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
            {
                pConnections->disconnect_hclb_AllBus();
            }
            else
                pConnections->disconnect_hvlb_AllBus();
        }
        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );

} // dctm_cal::DC_CMRR_DAC() */


//------------------------------------------------------------------------------
// Method: 			DC_CommonMode
// Description:		Calibrates or Verifies the DC Common Mode Source Parameters,
//                  in the Differential and Pseudo-Differential Output Modes.
//                  Parameters:
//                      -Common Mode Offset CalVerify
//                      -Common Mode Gain CalVerify
//                      -Common Mode Multi-point Linearity Verify
// Preconditions:	SetDefault()
//                  DC CMRR DAC Cal
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_CommonMode
// Inputs:          None
// Return:          true=pass, false=fail
// Notes:  In Cal mode the Cal factors are stored for the channel from the parameters on one range.
//         In the Verify mode the parameters are tested on all ranges.
//------------------------------------------------------------------------------
bool dctm_cal::DC_CommonMode()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // a pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
//    int rngIndex = 0;
    EV_String rangeString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char parameterDescription[DCTM_INFO_STRING_LEN] = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char outputModeStr[DCTM_INFO_STRING_LEN] = "";

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    // Test Variables
    double v1=0.0;          // Common Mode Voltage 1
    double v2=0.0;          // Common Mode Voltage 2
    double expectedVcm=0.0; // Common Mode Voltage calculated from common mode gain and offset
    double actualVcm=0.0;   // Common Mode Voltage measured
    double m1=0.0;          // Measurement 1
    double m2=0.0;          // Measurement 2
    double m3=0.0;          // Measurement 3
    double m4=0.0;          // Measurement 4
//    double cmr=0.0;         // Calculated CMR Common Mode Rejection
    double cmo=0.0;         // Calculated CMO Common Mode Offset
    double cmg=0.0;         // Calculated CMG Common Mode Gain
    double cl=0.0;          // Calculated CML Common Mode Linearity
    unsigned short cmrrCode=0; //CMMR DAC calibration code
//    double measArray[100];  // Measurement Array of 100 readings max
//    double dcs=0.0;         // Calculated DCS Common Mode Stability ( Differential Mode)
//    double dcd=0.0;         // Calculated DCD Common Mode Drift (Differential Mode)
//    double deltaFromInitialArray[100]; // Delta from Initial Measurements Array
//    double cmrArray[100];  // Calculated CMR values during calibartion
//    int cmrIndex=0;
    double cmlArray[100];  // Calculated CML (Common Mode Multipoint Lineary) values during calibartion

//    unsigned short cmrF=0;     // CMRF Cal Factor
    double cmoF=0.0;           // CMOF Cal Factor
    double cmgF=0.0;           // CMGF Cal Factor
//    int cmrrLoopTestBitNum=0;  // Successive Approximation Test Bit used in calibrating CMRR DAC 
    double maxCommonModeRangeV = +11.0;  // Volts

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long commonModeTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL ; 

    // Connections for connecting the HP3458A for specific measurements
    unsigned long long srcHiMeasureRelays =
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS    ;
    unsigned long long srcLoMeasureRelays =
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD    ;

    int configIndex=0;
    DCTM_DSRC_DIFF_MODE configDCEnum = DCTM_DSRC_DIFF_MODE_FULL;
    DCTM_DSRC_DIFF_MODE configDCEnums[2] = { DCTM_DSRC_DIFF_MODE_PSEUDO,DCTM_DSRC_DIFF_MODE_FULL};
    bool isPseudoDiffConfig = false;

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
//    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_CommonMode";
    pDlog->DefineTest( (char*)"DC_CommonMode", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {
        // Dlog Header
        pDlog->DataLogTestTitle();
  
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);


        // Set the DC Source configuration to Differential Output Mode 
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum);
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 

        // Set the DC Source to 0V on 11V range and set Common Mode Offset to 0V
        pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxCommonModeRangeV); 
        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 

        pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

        // Perform for Pseudo-Differential and Diffferential output modes
        for( configIndex=0; configIndex<2; configIndex++)
        {
            configDCEnum = configDCEnums[configIndex];
            isPseudoDiffConfig= (configDCEnum==DCTM_DSRC_DIFF_MODE_PSEUDO);
            if( isPseudoDiffConfig )
                strcpy( outputModeStr, "Pseudo-Diff");
            else
                strcpy( outputModeStr, "Full-Diff");

            // Set the DC Source configuration to Differential Output Mode 
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum);
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

            // ---------1--------- Common Mode Offset CalVerify-----------------------
            if( isPseudoDiffConfig)
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCO, 0, "","", ProgramMode==CAL_MODE, 8000e-6/1500e-6 );
            else
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCO, 0, "","", ProgramMode==CAL_MODE, 8000e-6/1500e-6 );

            // Set HP3458A to 10V range 
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.10, false, nplc_1, 8 );  // .1V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
			Set_Meter_Config_Voltage_DC(0.10, false, nplc_1, 8 );

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Set the DC Source to 0V  and set Common Mode Offset to 0V
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxCommonModeRangeV ); 
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 );

            if( ProgramMode==CAL_MODE  )
            {
                // Get the cal factors from cal object.
                pDctmBoard->SetCalibrated(CCV_PASSED);
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, configDCEnum);
                // Program CMRR DAC to calibrated value
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
            }

            v1=+0.0;
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 ); 
            pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);


            for(int ramp = 1; ramp<=CommonModeNumRamps; ramp++)
            {
                // Connect the HP3458A to the Source Hi Lead and Measure as M1
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays |  srcHiMeasureRelays );
					} else {
						pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (commonModeTestRelays |  srcHiMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
						PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
								false, // force_hi
								true, // sense_hi
								false, // force_low
								true, // sense_low
								false // guard_hi
								);
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
					}
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);
                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                }

                // Connect HP3458A to Source Lo Lead and measure as M2
                // TODO:char pConnections->DisconnectDC(( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                // TODO:Char pConnections->ConnectDC(( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m2);
					m2 = DMMDIAG.Measure(Dmm_Pin, m2);

                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);
                }
                // Disconnect the HP3458A from offset measurement
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:              
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
            }   // for (int ramp = 1; ramp<=CommonModeNumRamps; ramp++)
            m1 /= CommonModeNumRamps;
            m2 /= CommonModeNumRamps;
            sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", v1, 0.05, readingDescription);
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source High Differential Ouput with DMM = %fV", v1, m1  );
            sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", v1, 0.05, readingDescription );
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source Low Differential Ouput with DMM = %fV", v1, m2 );

            // Calc CMO and Datalog Parameter
            cmo = ( (m1+m2)/2.0 ); // V
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmo, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Datalog and Save the Cal Factor in Cal mode on the 20V range
            if( ProgramMode==CAL_MODE  )
            {
                if( isPseudoDiffConfig)
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCOF, 0, "", "" );
                    cmoF = (cmo); // TODO: coordinate with Josue /(2*maxCommonModeRangeV);
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmoF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcOffsetOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, cmoF );
                }
                else
                {
                    //pDlog->DefineParameter( (char*)"DS_DCOF",0, 0.0, (char*)"V",between, -0.00500, +0.00500, (char*)"CalFactor,Offset,ComMode,DC,Src,Diff", (char*)"A_CHX_DSRC_DSHF,A_CHX_DSRC_DSLF,A_CHX_DSRC_DSCM");
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCOF, 0, "", "" );
                    cmoF = (cmo); // TODO: coordinate with Josue /(2*maxCommonModeRangeV);
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmoF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcOffsetOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, cmoF );
                }
            }


            // --------2---------- Common Mode Gain CalVerify-----------------------
            if( isPseudoDiffConfig)
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCG, 0, "","", ProgramMode==CAL_MODE, 4.0/0.010 );
            else
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCG, 0, "","", ProgramMode==CAL_MODE, 4.0/0.010 );

            // Make connections for Common Mode Gain Cal/Verify test
            // commonModeTestRelays are still connected from offset test. 

            // Set HP3458A to 10V range 
			#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
			Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            for(int ramp = 1; ramp<=CommonModeNumRamps; ramp++)
            {
                // Set Common Mode DAC V1= -80%MRV
                v1=-0.80*maxCommonModeRangeV;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 ); 
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                // Connect HP3458A to Source Hi Lead and Measure as M1
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );                
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                }

                // Connect HP3458A to Source Lo Lead and measure as M2
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m2);
					m2 = DMMDIAG.Measure(Dmm_Pin, m2);

                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);
                }

                // Set Common Mode DAC V2= +80%MRV
                v2=+0.80*maxCommonModeRangeV;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v2 ); 
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                // Connect HP3458A to Source Hi Lead and Measure as M3
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m3=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m3);
					m3 = DMMDIAG.Measure(Dmm_Pin, m3);

                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m3+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m3 += DMMDIAG.Measure(Dmm_Pin, m3);
                }
                // Connect HP3458A to Source Lo Lead and measure as M4
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                if( ramp==1)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m4=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m4);
					m4 = DMMDIAG.Measure(Dmm_Pin, m4);

                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    m4+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m4 += DMMDIAG.Measure(Dmm_Pin, m4);
                }

                // Return the Source Differential and Common Mode voltage to 0V
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix  
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                // Disconnect the HP3458A from offset measurement
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );               
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
            }// for (int ramp = 1; ramp<=CommonModeNumRamps; ramp++)
            m1 /= CommonModeNumRamps;
            m2 /= CommonModeNumRamps;
            m3 /= CommonModeNumRamps;
            m4 /= CommonModeNumRamps;
            sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", v1, v1*0.05, readingDescription);
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source High Differential Ouput with DMM = %fV", v1, m1  );
            sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", v1, v1*0.05, readingDescription );
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source Low Differential Ouput with DMM = %fV", v1, m2 );
            sprintf( readingDescription,"%s meas3 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m3,"meas3 ", v2, v2*0.05, readingDescription);
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source High Differential Ouput with DMM = %fV", v2, m3   );
            sprintf( readingDescription,"%s meas4 ",Parameter_Name.getSafeString() );
            pDlog->DataLogReadingAndBreakOnFail( m4,"meas4 ", v2, v2*0.05, readingDescription );
            pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source Low Differential Ouput with DMM = %fV", v2, m4 );

            // Calc CMG
            cmg = ( ((m3+m4)/2-(m1+m2)/2)/(v2-v1) - 1.0 ) * 100.0; // %

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmg, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            if( ProgramMode==CAL_MODE )
            {
                // Save Cal Factor
                if( isPseudoDiffConfig)
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCGF, 0, "", "" );
                    cmgF = (cmg/100+1.0); // TODO: workout with Josue/(2*maxCommonModeRangeV);
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmgF, FloatFormat ); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcOffsetGain(Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, cmgF );
                }
                else // DCTM_DSRC_DIFF_MODE_FULL
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCGF, 0, "", "" );
                    cmgF = (cmg/100+1.0); // TODO: workout with Josue /(2*maxCommonModeRangeV);
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmgF, FloatFormat ); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDctmCalibration->SetDCSrcOffsetGain(Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, cmgF);
                }
            }

            if( ProgramMode==VERIFY_MODE )
            {

                // Set HP3458A to 10V range 
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
				Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);


                // Loop through all of the linearity points and calculate linearity
                int maxCmlIndex=11;
                for( int cmlIndex=0; cmlIndex<=maxCmlIndex; cmlIndex++)
                {
                    v1 = -maxCommonModeRangeV + (((double)cmlIndex/(double)maxCmlIndex)*(2.0*maxCommonModeRangeV));

                    // --------5---------- Common Mode Multi-point Verify---------(depends on cmo and cmg)----------
                    if( isPseudoDiffConfig )
                    {
                        snprintf( parameterDescription, sizeof(parameterDescription), "%.1fVcm,", v1 ); 
                        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCL, 0, "",parameterDescription );
                    }
                    else
                    {
                        snprintf( parameterDescription, sizeof(parameterDescription), "%.1fVcm,", v1 ); 
                        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCL, 0, "",parameterDescription );
                    }

                    // Set Common Mode DAC V1 to Multi-point Linearity point
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 ); 
                    pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                    // Connect HP3458A to Source Hi Lead and Measure as M1
                    switch( ConnectionMode )
                    {
                    case ONBOARD_MODE:
                        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );                        
                        break;
                    case SPECIALTY_MODE:
                    case BACKPLANE_MODE:
                    case BACKPLANEHCLB_MODE:
                        pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                        pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                        break;
                    default:
                        break;
                    }
					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);
                    sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1, FloatFormat,"meas1 ", 0, v1, "V", v1-0.05, v1+0.05, readingDescription, "");
                    pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source High Differential Ouput with DMM = %fV", v1, m1  );

                    // Connect HP3458A to Source Lo Lead and measure as M2
                    switch( ConnectionMode )
                    {
                    case ONBOARD_MODE:
                        pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                        pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );                        
                        break;
                    case SPECIALTY_MODE:
                    case BACKPLANE_MODE:
                    case BACKPLANEHCLB_MODE:
                        pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                        pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                        break;
                    default:
                        break;
                    }
					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m2);
					m2 = DMMDIAG.Measure(Dmm_Pin, m2);

                    sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m2, FloatFormat,"meas2 ", 0, v1, "V", v1-0.05, v1+0.05, readingDescription, "");
                    pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source Low Differential Ouput with DMM = %fV", v1, m2 );

                    // Calc CL for the point based on the line defined by Common Mode Gain and Offset
                    expectedVcm = (cmg/100.0+1.0)*v1 + (cmo);
                    actualVcm = (m1+m2)/2.0 ;
                    cl = ( (actualVcm-expectedVcm)/(2.0*maxCommonModeRangeV) )*100.0 ; // %FSR
                    cmlArray[cmlIndex]=cl;

                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                } // end for cmlIndex

                // Return the Source Differential and Common Mode voltage to 0V
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix  
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                // Disconnect the HP3458A from offset measurement
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays | srcLoMeasureRelays|srcHiMeasureRelays ); 
					} else {
						pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, (commonModeTestRelays | srcLoMeasureRelays|srcHiMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL)); 
						PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
								false, // force_hi
								false, // sense_hi
								false, // force_low
								false, // sense_low
								false // guard_hi
								);
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
					}

                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE );
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                //Plot CMR Calibration curve
                pPlot->SaveData( (char*)"/tmp/cmlArray.dat", cmlArray, maxCmlIndex );
                sprintf(  plotDescription, "ComMode DAC Calibration MultiPoint Linearity, Slot %i, Chan %i, %s", Test_SlotNum, Test_ChanNum, outputModeStr );
                pPlot->PlotData( Plot_DC_CommonModeMultiPointLinearity, "/tmp/cmlArray.dat", plotDescription, "Points",1, maxCmlIndex, false, "x%", -0.025, +0.025, false, "Error from Line defined by Gain and Offset Cal Factors" );

            } // end if( ProgramMode==VERIFY_MODE )

        } // end for( configIndex
        pDlog->DataLogTestEnd(rtnBool);

        //Return the Board to the Init Condition
        if(ConnectionMode == ONBOARD_MODE)
        {
            pConnections->DisconnectDCAll();
        }
        else
        {
            pConnections->DisconnectDCAll();
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
               pConnections->disconnect_hclb_AllBus(); // all High
            else
               pConnections->disconnect_hvlb_AllBus();
        }
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}
        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_CommonMode() */

//------------------------------------------------------------------------------
// Method: 			DC_Source
// Description:		Calibrates or Verifies the DC Source
//                  Parameters:
//                      -Coarse DAC Diff Offset Cal
//                      -Coarse DAC Diff Gain Cal
//                      -Fine Matching DAC Diff Gain Cal
//                      -Coarse DAC Pseudo-Diff Offset Cal
//                      -Coarse DAC Pseudo-Diff Gain Cal
//                      -Fine Matching DAC Pseudo-Diff Gain Cal
//                      -Source Diff Offset Verify
//                      -Source Diff Gain Verify
//                      -Source Pseudo-Diff Offset Verify
//                      -Source Pseudo-Diff Gain Verify
//                      -Source Diff Multi-Point Linearity Accuracy Verify
//                      -Source Pseudo-Diff Multi-Point Linearity Accuracy Verify
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Source
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DC_Source()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    DCTM_DSRC_RANGE rangeEnum = DCTM_DSRC_RANGE_1_375V;
    EV_String rangeString = "";
    EV_String pointString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char parameterDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
//    double measArray[100];  // Measurement Array of 100 readings max
//    double deltaFromInitialArray[100]; // Delta from Initial Measurements Array

    double v1=0.0;     // Set Diff/Ps-Diff Voltage 1
    double v2=0.0;     // Set Diff/Ps-Diff Voltage 2
    double v3=0.0;     // Set Diff/Ps-Diff Voltage 3
    double currMsr=0.0;     // Current Measurement
    double m1=0.0;     // Measurement 1
    double m2=0.0;     // Measurement 2
    double m3=0.0;     // Measurement 3
    int measAvgNum = 16; // mumber of 3 measurement to average for each linearity point
    double mLastEndPoint=0; // last end point measurement used in linearity calculation
    bool isGoingUp=false; // used in linearity calculation to determine which way the ramp is going
                       
    double doF = 0;    // Differential Coase DAC Offset Voltage Cal Factor
    double dgF = 0;    // Differential Coarse DAC Gain Voltage Cal Factor
    double dmF = 0;    // Differertial Fine DAC Match Gain Factor
    double coarseDacGain = 0; // intermediate calculation of coarse DAC gain
    double fineDACGain   = 0; // intermediate calculation of fine DAC gain

    double poF = 0;    // Pseudo-Differential Offset Voltage Cal Factor
    double pgF = 0;    // Pseudo-Differential Gain Voltage Cal Factor
    double pmF = 0;    // Pseudo-Differertial Fine DAC Match Gain Factor

    double do_ = 0;    // Differential Offset Voltage
    double dg = 0;     // Differential Gain Voltage
    double dm = 0;     // Differential Fine DAC Match Gain Ratio
    double dl = 0;     // Differential Linearity 
//    double da = 0;     // Differential Allcode 2 Channel Linearity
    double dlworstcase = 0.0;  // Worstcase

    double po = 0;     // Pseudo-Differential Offset Voltage
    double pg = 0;     // Pseudo-Differential Gain Voltage
    double pm = 0;     // Pseudo-Differential Fine DAC Match Gain Ratio
    double pl = 0;     // Pseudo-Differential Linearity 
//    double pa = 0;     // Pseudo-Differential Allcode 2 Channel Linearity
    double plworstcase = 0.0;  // Worstcase

    double maxNumLinPoints = 0; // maximum number of Linearity points to measure
    double linArray[140000];       // Array for linearity plotting
    double point = 0; // linearity point index variable = 1 to maxNumLinPoints

    int coarseDacCode = 0x0000;  // 16 bit code for Source Coarse DAC
    int fineDacCode   = 0x0000;  // 16 bit code for Source Fine DAC
    unsigned short cmrrCode=0;   //CMMR DAC calibration code
    double getOverheadF = pDctmCalibration->GetDCSrcCoarseOverhead(); // Applied to gain cal factors prior to setting 
    double getMatchF = pDctmCalibration->GetDCSrcMatchFactor();    // Applied to match gain cal factors prior to setting 

    double maxRangeV[5] = { 1.0, +1.375, +2.75, +5.5, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range ( note index 0 is a dummy)

//    double limitOffsetFD[5] =   { 1.0, 15.0e-6, 25.0e-6, 50.0e-6, 100.0e-6 };   // V limits for Offset Full Differential 4 ranges ( note index 0 is a dummy)
//    double limitOffsetPD[5] =   { 1.0, 10.0e-6, 15.0e-6, 25.0e-6, 50.0e-6  };   // V limits for Offset Pseudo-Differential 4 ranges ( note index 0 is a dummy)
//    double limitGainFD[5] =     { 1.0, 30.0, 30.0, 20.0, 45.0  };   // ppm limits for Gain Full Differential 4 ranges ( note index 0 is a dummy)
//    double limitGainPD[5] =     { 1.0, 30.0, 30.0, 20.0, 25.0  };   // ppm limits for Gain Pseudo-Differential 4 ranges ( note index 0 is a dummy)
//    double limitINLFD[5] =      { 1.0, 1.2, 1.2, 0.8, 2.0 };    // ppm limits for INL Full Full Differential 4 ranges ( note index 0 is a dummy)
//    double limitINLPD[5] =      { 1.0, 1.2, 1.2, 0.8, 1.2 };    // ppm limits for INL Pseudo-Differential 4 ranges ( note index 0 is a dummy)

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long sourceTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL | 
    DCTM_CONN_RELAY_DSDZ_GND; 

    // Connections for connecting the HP3458A for Differential measurements
    unsigned long long sourceMeasureRelays =  
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    ; 

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0
    double plotSegNum = 1.0;
    double plotStartV = 0.0;
//    char plotFileName[512] = "/tmp/plotFileName";

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_Source";
    pDlog->DefineTest( (char*)"DC_Source", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);

        // Set the DC Source to 0V, Differential Mode and set Common Mode Offset to 0V
        pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, +11.0 ); 
        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 

            // Set the DC Source configuration to Differential Output Mode 
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 

        // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
		Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
        switch( ConnectionMode )
        {
        case ONBOARD_MODE:
			if (!g_sysPhx) {

				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );                                  
			}else{
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (sourceTestRelays | sourceMeasureRelays) &~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));                                  
				PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
						false, // force_hi
						true, // sense_hi
						false, // force_low
						true, // sense_low
						false // guard_hi
						);
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
			}
            break;
        case SPECIALTY_MODE:
        case BACKPLANE_MODE:
        case BACKPLANEHCLB_MODE:
            pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_OFFSET );
            break;
        default:
            break;
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

        // TODO: maybe create an array of range names for dlog purposes
        for( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );
            rangeEnum = (DCTM_DSRC_RANGE)(parameterRangeNum-1);

            if( ProgramMode==CAL_MODE )
            {
                // --------1---------Coarse DAC Diff Offset Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DOC, parameterRangeNum, "", "" );

                // Select coarse/fine DAC data from fpga register B0 or B1
                pDctmDriver->WriteRegister(Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

                // Set to Full-Differential Mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

                // Program CMRR DAC to calibrated value
                pDctmBoard->SetCalibrated(CCV_PASSED);
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);
                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_10, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
				Set_Meter_Config_Voltage_DC(0.100, false, nplc_10, 8 );
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Set the source range voltage
                pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 

                // Set Coarse DAC 0x8000 with Fine DAC set to 0x8000
                coarseDacCode = 0x8000;
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                fineDacCode = 0x8000;
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin, m1);
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m1 );

                // Calc DO and Datalog the Parameter
                do_ = m1; // V
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( do_, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Dlog Cal Factor DOF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DOF, parameterRangeNum, "", "" );
                doF = m1/2.0; // Volts
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( doF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO);
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, rangeEnum, doF );  


                // ---------2---------Coarse DAC Diff Gain Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DGC, parameterRangeNum, "", "" );

                // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
                if( maxRangeV[parameterRangeNum] < 11.0)
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
					Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
                }
                else
                {
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,22.0, false, nplc_1, 8 );  // 100V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
					Set_Meter_Config_Voltage_DC(22, false, nplc_1, 8);
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Improve the measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;

                    // Set Coarse DAC 0x0000 with Fine DAC set to 0x8000
                    coarseDacCode = 0x0000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                    // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                    pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m1 );

                    // Set Coarse DAC code to 0xFFFF with Fine DAC set to 0x8000
                    coarseDacCode = 0xFFFF;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                    // Meas M2
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);
                    pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m2 );
                }
                m1 /= measAvgNum; 
                m2 /= measAvgNum;

                // Datalog the 2 readings
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", -2.0*maxRangeV[parameterRangeNum]*1.024, -0.05, readingDescription);
                sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", +2.0*maxRangeV[parameterRangeNum]*1.024, 0.05, readingDescription);

                // Calc Coarse DAC Gain ( V0xFFFF-V0x0000)
                coarseDacGain = (m2-m1)/(4.0*maxRangeV[parameterRangeNum]*(65535.0/65536.0)); // fraction

                // DataLog DG parameter
                dg = (coarseDacGain-1)*100;  // %
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dg, FloatFormat, 5);
                rtnBool &= dlgBool;

                // Dlog Cal Factor DGF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DGF, parameterRangeNum, "", "" );
                dgF = coarseDacGain/getOverheadF; // fraction
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dgF, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcGain( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, rangeEnum, dgF );  


                // --------3----------Fine Matching DAC Diff Gain Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DM, parameterRangeNum, "", "" );

                // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_1, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
				Set_Meter_Config_Voltage_DC(0.100, false, nplc_1, 8);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Improve the measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;

                    // Set Fine DAC code to 0x0000 with the Coarse DAC at 0x8000
                    coarseDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x0000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                    pDlog->BreakWhenSelected( (char*)"Fine DAC Code set to %i and measured with DMM = %fV", fineDacCode, m1 );


                    // Set Fine DAC code to 0xFFFF with the Coarse DAC at 0x8000
                    fineDacCode = 0xFFFF;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);

                    pDlog->BreakWhenSelected( (char*)"Fine DAC Code set to %i and measured with DMM = %fV", fineDacCode, m2  );
                }
                m1 /= measAvgNum; 
                m2 /= measAvgNum;

                // Datalog the 2 readings
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", -2.0*maxRangeV[parameterRangeNum]*1.024/248.0, -0.010, readingDescription);
                sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", +2.0*maxRangeV[parameterRangeNum]*1.024/248.0, +0.010, readingDescription);

                //Calc Fine DAC gain 
                fineDACGain = (m2-m1)/(4.0*maxRangeV[parameterRangeNum]*(65535.0/65536.0)); // fraction

                // DataLog DM parameter
                dm = coarseDacGain/fineDACGain; // num
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dm, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Dlog Cal Factor DMF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DMF, parameterRangeNum, "", "" );
                dmF = dm/getMatchF; // num
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dmF, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcMatchGain( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, rangeEnum, dmF );  


                // ---------4---------Coarse DAC Pseudo-Diff Offset Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_POC, parameterRangeNum, "", "" );

                // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_10, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
				Set_Meter_Config_Voltage_DC(0.100, false, nplc_10, 8);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Set to Pseudo-Differrential Mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);

                // Program CMRR DAC to calibrated value
                pDctmBoard->SetCalibrated(CCV_PASSED);
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);
                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                // Set Coarse DAC 0x8000 with Fine DAC set to 0x8000
                coarseDacCode = 0x8000;
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                fineDacCode = 0x8000;
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin, m1);
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m1 );

                // Calc PO and Datalog the Parameter
                po = m1; // V
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( po, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Dlog Cal Factor POF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_POF, parameterRangeNum, "", "" );
                poF = m1; // Volts
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( poF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO);
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum, poF );  

                // ---------5---------Coarse DAC Psuedo-Diff Gain Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PGC, parameterRangeNum, "", "" );

                // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
				Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Improve the measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;

                    // Set Coarse DAC 0x0000 with Fine DAC set to 0x8000
                    coarseDacCode = 0x0000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                    // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                    pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m1 );

                    // Set Coarse DAC code to 0xFFFF with Fine DAC set to 0x8000
                    coarseDacCode = 0xFFFF;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                    // Meas M2
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);

                    pDlog->BreakWhenSelected( (char*)"Coarse DAC Code set to %i and measured with DMM = %fV", coarseDacCode, m2 );
                }
                m1 /= measAvgNum; 
                m2 /= measAvgNum;

                // Datalog the 2 readings
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", -maxRangeV[parameterRangeNum]*1.024, -0.05, readingDescription);
                sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", maxRangeV[parameterRangeNum]*1.024, 0.05, readingDescription);

                // Calc Coarse DAC Gain ( V0xFFFF-V0x0000)
                coarseDacGain = (m2-m1)/(2.0*maxRangeV[parameterRangeNum]*(65535.0/65536.0)); // fraction

                // DataLog DG parameter
                pg = (coarseDacGain-1)*100;  // %
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( pg, FloatFormat, 5);
                rtnBool &= dlgBool;

                // Dlog Cal Factor DGF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PGF, parameterRangeNum, "", "" );
                pgF = coarseDacGain/getOverheadF; // fraction
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( pgF, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcGain( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum, pgF );

                // --------6----------Fine Matching DAC Pseudo-Diff Gain Cal and save Cal Factor----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PM, parameterRangeNum, "", "" );

                // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_1, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
				Set_Meter_Config_Voltage_DC(0.100, false, nplc_1, 8);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Improve the measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;

                    // Set Fine DAC code to 0x0000 with the Coarse DAC at 0x8000
                    coarseDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0x0000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
                    pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m1+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m1 += DMMDIAG.Measure(Dmm_Pin, m1);
                    pDlog->BreakWhenSelected( (char*)"Fine DAC Code set to %i and measured with DMM = %fV", fineDacCode, m1 );

                    // Set Fine DAC code to 0xFFFF with the Coarse DAC at 0x8000
                    coarseDacCode = 0x8000;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, coarseDacCode );
                    fineDacCode = 0xFFFF;
                    pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, fineDacCode );
#if 0 //Remove all direct references to the HP3458 meter 
                    m2+=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin, m2);
					pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
                    pDlog->BreakWhenSelected( (char*)"Fine DAC Code set to %i and measured with DMM = %fV", fineDacCode, m2 );
                }
                m1 /= measAvgNum; 
                m2 /= measAvgNum;

                // Datalog the 2 readings
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", -maxRangeV[parameterRangeNum]*1.024/248.0, -0.005, readingDescription);
                sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", maxRangeV[parameterRangeNum]*1.024/248.0, 0.005, readingDescription);

                //Calc Fine DAC gain 
                fineDACGain = (m2-m1)/(2.0*maxRangeV[parameterRangeNum]*(65535.0/65536.0)); // fraction

                // DataLog DM parameter
                pm = coarseDacGain/fineDACGain; // num
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( pm, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Dlog Cal Factor DMF and Save
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PMF, parameterRangeNum, "", "" );
                pmF = pm/getMatchF; // num
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( pmF, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDctmCalibration->SetDCSrcMatchGain( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum, pmF );  

                // ------------------Coarse DAC Linearity Cal and save Cal Factor----------------------
                // Moved to it's own DC_SourceLinearity Test 
            }
            else // VERIFY_MODE
            {
                // Set the source range voltage
                pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 


                //////////////////////////
                // Full Differential Mode
                //////////////////////////

                // Only execute selected diff mode
                if( Selected_DCSrcDiffMode==0  || (int)DCTM_DSRC_DIFF_MODE_FULL+1==Selected_DCSrcDiffMode )
                {
                    // ---------1---------Source Diff Offset Verify----------------------
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DO, parameterRangeNum, "", "" );

                    // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_10, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
					Set_Meter_Config_Voltage_DC(0.100, false, nplc_10, 8 );

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Set DC source to coarse DAC and Full Differential Mode
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
                    pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

                    // Set Source DAC V1=0.0
                    v1=0.0;
                    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                    sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                    pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v1, m1 );

                    // Calc DO and Datalog the Parameter
                    do_ = m1; // V
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( do_, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    // ---------2---------Source Diff Gain Verify----------------------
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DG, parameterRangeNum, "", "" );

                    if( maxRangeV[parameterRangeNum] < 11.0)
                    {
#if 0 //Remove all direct references to the HP3458 meter 
                        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
						Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
                    }
                    else
                    {
#if 0 //Remove all direct references to the HP3458 meter 
                        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,22.0, false, nplc_1, 8 );  // 100V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
						Set_Meter_Config_Voltage_DC(22.0, false, nplc_1, 8 );
                    }
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Improve the measurement repeatability by averaging multiple readings
                    m1=0.0;
                    m2=0.0;
                    for( int measNum=1; measNum<=measAvgNum; measNum++)
                    {
                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;

                        // Set DC Source V1=-3/4MRV 
                        v1 = -0.75*maxRangeV[parameterRangeNum];
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                        pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                        // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
						currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(currMsr);
						currMsr = DMMDIAG.Measure(Dmm_Pin, currMsr);
                        m1+=currMsr;
                        pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v1, currMsr );

                        // Set Common Mode DAC V2=+3/4MRV
                        v2 = +0.75*maxRangeV[parameterRangeNum];
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
                        pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
                        // Meas M2
#if 0 //Remove all direct references to the HP3458 meter 
						currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(currMsr);
						currMsr = DMMDIAG.Measure(Dmm_Pin, currMsr);
                        m2+=currMsr;
                        pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v2, currMsr );
                    }
                    m1 /= measAvgNum; 
                    m2 /= measAvgNum;

                    // Datalog the 2 readings
                    sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 2*v1, -0.05, readingDescription);
                    sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", 2*v2, 0.05, readingDescription);


                    // Calc DG and DataLog parameter
                    dg = ( (0.5*(m2-m1))/(v2-v1) -1 )*1000000.0;  // xppm
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dg, FloatFormat, 5);
                    rtnBool &= dlgBool;

                    // ------3a------------Source Diff Full-Scale Multi-Point Linearity Accuracy Verify----------------------
                    maxNumLinPoints = (double) DCSourceMultipointLinearityFSNumPoints;  // 12;
                    linArray[0] = maxNumLinPoints+0.01;
                    dlworstcase = 0.0;

                    // Turn OFF Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");  // AZERO OFF needs to be the first command in this sequence
#endif
					//g_dcv_meter->send_meter_command("AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");
					DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_OFF);
					DMMDIAG.WriteString(Dmm_Pin,"TARM AUTO; TRIG SYN; NRDGS 1,AUTO\n");

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Set and Measure to the first end points
                    v1 = -maxRangeV[parameterRangeNum];
                    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                    pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
                    mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);// TODO why measure twice?
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mLastEndPoint);
					mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                    pDlog->BreakWhenSelected( (char*)"3 AZERO OFF Differential DC Source set to %f and measured with DMM = %fV", v1, mLastEndPoint );
                    isGoingUp = true;

                    for( point=1; point<=maxNumLinPoints; point++)
                    {
                        snprintf( parameterDescription, sizeof(parameterDescription), "Pnt%i,FS,", (int)point ); 
                        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DL, parameterRangeNum, "", parameterDescription );

                        // Improve the linearity measurement repeatability by averaging multiple readings
                        m1=0.0;
                        m2=0.0;
                        m3=0.0;
                        for( int measNum=1; measNum<=measAvgNum; measNum++)
                        {
                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;

                            // remember the last endpoint
                            if( isGoingUp==true )
                                m1 += mLastEndPoint;
                            else
                                m3 += mLastEndPoint;

                            v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]) -maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
                            pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(currMsr);
							currMsr = DMMDIAG.Measure(Dmm_Pin, currMsr);

                            m2+=currMsr;
                            pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v2, currMsr );

                            if( isGoingUp==true )
                            {
                                v3 = +maxRangeV[parameterRangeNum];
                                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v3 );
                                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
								mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
								// measure with DVM
								//g_dcv_meter->make_meter_measurement(mLastEndPoint);
								mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                                m3 += mLastEndPoint;
                                isGoingUp=false;
                            }
                            else // isGoingUp==false
                            {
                                v1 = -maxRangeV[parameterRangeNum];
                                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                                pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
								mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
								// measure with DVM
								//g_dcv_meter->make_meter_measurement(mLastEndPoint);
								mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                                m1 += mLastEndPoint;
                                isGoingUp = true;
                            }
                        }
                        m1 /= measAvgNum; 
                        m2 /= measAvgNum; 
                        m3 /= measAvgNum; 

                        // Datalog the 3 readings
                        sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", 2.0*v1, 0.02*v1, readingDescription  );
                        sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "meas2 ", 2.0*v2, 0.02*v2, readingDescription   );
                        sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", 2.0*v3, 0.02*v3, readingDescription  );

                        // Calc Linearity
                        dl = ( ((m2-m1)/(m3-m1)) - ((v2-v1)/(v3-v1)) )*1000000.0; //ppm
                        linArray[(int)point] = dl;

                        // keep track of the worst case dl
                        if( fabs( dl) > dlworstcase )
                            dlworstcase = fabs(dl);

                        // Dlog Parameter
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    }

                    // Turn back ON Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO ON");  // or ONCE?
#endif
					//g_dcv_meter->send_meter_command("AZERO ON");

					DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_ON);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Dlog the Worst case dl
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DLW, parameterRangeNum, "", "" );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    sprintf( fileNameString, "/tmp/LinFullDiffArrayS%dC%dR%dP%d.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)maxNumLinPoints );
                    pPlot->SaveData( fileNameString, linArray );
                    sprintf(  plotDescription, "FS,Multi-Pnt,Lin,DC,Src,Diff, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum );
                    pPlot->PlotData( Plot_DC_SourceMultiPointLinearity, fileNameString, plotDescription, "Points",1, (int)maxNumLinPoints, false, "xppm", -4.0, +4.0, false, "INL" ); //TODO

                    if( Enable_ExtraDCSourceMultipointLinearity==true)
                    {
                        // ------3b------------Source Diff Segment Multi-Point Linearity Accuracy Verify----------------------
                        maxNumLinPoints = 800; //160;  use NPLCMultiplier ???
                        plotSegNum = (double)ExtraDCSourceMultipointLinearitySegment;
                        linArray[0] = maxNumLinPoints+0.01;
                        for( point=1; point<=maxNumLinPoints; point++)
                        {
                            snprintf( parameterDescription, sizeof(parameterDescription), "Pnt%i,Seg,", (int)point ); 
                            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DL, parameterRangeNum, "", parameterDescription );

                            // Set Measure each point with respect to the end points
                            v1 = -maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

#if 0 //Remove all direct references to the HP3458 meter 
                            m1 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m1);
							m1= DMMDIAG.Measure(Dmm_Pin,m1);
                            plotStartV = maxRangeV[parameterRangeNum] - ((plotSegNum-1.0)/16)*2.0*maxRangeV[parameterRangeNum];
                            v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]/512.0*32.0) - plotStartV; // 800/32 = 25 points per 1/512 segment
                            //v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]/512.0*32.0) - plotStartV; // 160/32 = 5 points per 1/512 segment
                            //v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]) -maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m2 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m2);
							m2= DMMDIAG.Measure(Dmm_Pin,m2);
                            pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v2, m2 );

                            v3 = +maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v3 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m3 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m3);
							m3= DMMDIAG.Measure(Dmm_Pin,m3);
                            // Datalog the 3 readings
                            sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", 2.0*v1, 0.02*v1, readingDescription  );
                            sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "meas2 ", 2.0*v2, 0.02*v2, readingDescription   );
                            sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", 2.0*v3, 0.02*v3, readingDescription  );

                            // Calc Linearity
                            dl = ( ((m2-m1)/(m3-m1)) - ((v2-v1)/(v3-v1)) )*1000000.0; //ppm
                            linArray[(int)point] = dl;

                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        }// for

                        pPlot->SaveData( (char*)"/tmp/LinArray.dat", linArray );
                        sprintf(  plotDescription, "Seg Multi-Pnt,Seg%i,Lin,DC,Src,Diff, Slot%i, Chan%i, Range%i", ExtraDCSourceMultipointLinearitySegment,Test_SlotNum, Test_ChanNum, parameterRangeNum );
                        //if( parameterRangeNum == 3)
                        pPlot->PlotData( Plot_DC_SourceMultiPointLinearity, "/tmp/LinArray.dat", plotDescription, "Points",1, (int)maxNumLinPoints, false, "xppm", -15.0, +15.0, false, "INL" );

                        // ------3c------------Source Diff Fine Multi-Point Linearity Accuracy Verify----------------------
                        maxNumLinPoints = 80;
                        plotSegNum = (double)ExtraDCSourceMultipointLinearitySegment;
                        linArray[0] = maxNumLinPoints+0.01;
                        for( point=1; point<=maxNumLinPoints; point++)
                        {
                            snprintf( parameterDescription, sizeof(parameterDescription), "Pnt%i,Fine,", (int)point ); 
                            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DL, parameterRangeNum, "", parameterDescription );

                            // Set Measure each point with respect to the end points
                            v1 = -maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m1 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m1);
							m1= DMMDIAG.Measure(Dmm_Pin,m1);
                            plotStartV = maxRangeV[parameterRangeNum] - ((plotSegNum-1.0)/16)*2.0*maxRangeV[parameterRangeNum];
                            v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]/512.0*2) - plotStartV; // 50/2 = 25 points per 1/512 segment
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m2 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m2);
							m2= DMMDIAG.Measure(Dmm_Pin,m2);
                            pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v2, m2 );

                            v3 = +maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v3 );
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m3 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(m3);
							m3= DMMDIAG.Measure(Dmm_Pin,m3);
                            // Datalog the 3 readings
                            sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", 2.0*v1, 0.02*v1, readingDescription  );
                            sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "meas2 ", 2.0*v2, 0.02*v2, readingDescription   );
                            sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", 2.0*v3, 0.02*v3, readingDescription  );

                            // Calc Linearity
                            dl = ( ((m2-m1)/(m3-m1)) - ((v2-v1)/(v3-v1)) )*1000000.0; //ppm
                            linArray[(int)point] = dl;

                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        }//for

                        pPlot->SaveData( (char*)"/tmp/LinArray.dat", linArray );
                        sprintf(  plotDescription, "Fine,Multi-Pnt,Seg%i,Lin,DC,Src,Diff, Slot%i, Chan%i, Range%i", ExtraDCSourceMultipointLinearitySegment, Test_SlotNum, Test_ChanNum, parameterRangeNum );
                        //if( parameterRangeNum == 3)
                        pPlot->PlotData( Plot_DC_SourceMultiPointLinearity, "/tmp/LinArray.dat", plotDescription, "Points",1, (int)maxNumLinPoints, false, "xppm", -10.0, +10.0, false, "INL" );

                    } // if( Enable_ExtraDCSourceMultipointLinearity )       
                } // if( Selected_DCSrcDiffMode==0  || (int)DCTM_DSRC_DIFF_MODE_FULL+1==Selected_DCSrcDiffMode


                ///////////////////////////
                // Pseudo Differential Mode
                ///////////////////////////

                // Only execute selected diff mode
                if( Selected_DCSrcDiffMode==0  || (int)DCTM_DSRC_DIFF_MODE_PSEUDO+1==Selected_DCSrcDiffMode )
                {
                    // --------4----------Source Pseudo-Diff Offset Verify----------------------
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PO, parameterRangeNum, "", "" );

                    // Set HP3458A to 100mV range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, nplc_10, 8 );  // 100mV range, don't reset, 8 digits, NPLC, 100mV range
#endif
					Set_Meter_Config_Voltage_DC(0.100, false, nplc_10, 8 );
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Set to Pseudo-Differrential Mode
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);

                    // Set Source DAC V1=0.0 
                    v1=0.0;
                    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                    // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(m1);
					m1= DMMDIAG.Measure(Dmm_Pin,m1);
                    sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                    pDlog->BreakWhenSelected( (char*)"Pseudo-Differential DC Source set to %f and measured with DMM = %fV", v1, m1  );

                    // Calc PO and Datalog the Parameter
                    po = m1; // V
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( po, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    // --------5----------Source Pseudo-Diff Gain Verify----------------------
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PG, parameterRangeNum, "", "" );

                    // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
					Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Improve the measurement repeatability by averaging multiple readings
                    m1=0.0;
                    m2=0.0;
                    for( int measNum=1; measNum<=measAvgNum; measNum++)
                    {
                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;

                        // Set Common Mode DAC V1=-3/4MRV
                        v1 = -0.75*maxRangeV[parameterRangeNum];
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                        pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                        // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                        currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(currMsr);
						currMsr= DMMDIAG.Measure(Dmm_Pin,currMsr);
                        m1+=currMsr;
                        pDlog->BreakWhenSelected( (char*)"Pseudo-Differential DC Source set to %f and measured with DMM = %fV", v1, currMsr  );

                        // Set Common Mode DAC V2=+3/4MRV
                        v2 = +0.75*maxRangeV[parameterRangeNum];
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
                        pDctmDriver->WaitWithSlotWrite(1000, Test_SlotNum);

                        // Meas M2
#if 0 //Remove all direct references to the HP3458 meter 
                        currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(currMsr);
						currMsr= DMMDIAG.Measure(Dmm_Pin,currMsr);
                        m2+=currMsr;
                        pDlog->BreakWhenSelected( (char*)"Pseudo-Differential DC Source set to %f and measured with DMM = %fV", v2, currMsr );
                    }
                    m1 /= measAvgNum; 
                    m2 /= measAvgNum;

                    // Datalog the 2 readings
                    sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", v1, -0.05, readingDescription);
                    sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                    pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", v2, 0.05, readingDescription);

                    // Calc PG and DataLog parameter
                    pg = ( ((m2-m1)/(v2-v1)) -1)*1000000.0;  // xppm
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( pg, FloatFormat, 5);
                    rtnBool &= dlgBool;


                    // --------6----------Source Pseudo-Diff Multi-Point Linearity Accuracy Verify----------------------
                    maxNumLinPoints = (double) DCSourceMultipointLinearityFSNumPoints;  // 12;
                    linArray[0] = maxNumLinPoints+0.01;
                    plworstcase = 0.0;

                    // Turn OFF Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");  // AZERO OFF needs to be the first command in this sequence
#endif
					//g_dcv_meter->send_meter_command("AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");
					DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_OFF);
					DMMDIAG.WriteString(Dmm_Pin,"TARM AUTO; TRIG SYN; NRDGS 1,AUTO\n");
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Set and Measure to the first end points
                    v1 = -maxRangeV[parameterRangeNum];
                    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                    pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
                    mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);// TODO why measure twice?
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mLastEndPoint);
					mLastEndPoint= DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                    isGoingUp = true;

                    for( point=1; point<=maxNumLinPoints; point++)
                    {
                        snprintf( parameterDescription, sizeof(parameterDescription), "Pnt%i,FS,", (int)point ); 
                        pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PL, parameterRangeNum, "", parameterDescription );

                        // Set Measure each point with respect to the end points
                        // Improve the linearity measurement repeatability by averaging multiple readings
                        m1=0.0;
                        m2=0.0;
                        m3=0.0;
                        for( int measNum=1; measNum<=measAvgNum; measNum++)
                        {
                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;

                            // remember the last endpoint
                            if( isGoingUp==true )
                                m1 += mLastEndPoint;
                            else
                                m3 += mLastEndPoint;

                            v2 = ((point-1)/(maxNumLinPoints-1))*(2.0*maxRangeV[parameterRangeNum]) -maxRangeV[parameterRangeNum];
                            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2 );
                            pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            currMsr=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							// measure with DVM
							//g_dcv_meter->make_meter_measurement(currMsr);
							currMsr= DMMDIAG.Measure(Dmm_Pin,currMsr);
                            m2+=currMsr;
                            pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DMM = %fV", v2, currMsr );

                            if( isGoingUp==true )
                            {
                                v3 = +maxRangeV[parameterRangeNum];
                                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v3 );
                                pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                                mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
								// measure with DVM
								//g_dcv_meter->make_meter_measurement(mLastEndPoint);
								mLastEndPoint= DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                                m3 += mLastEndPoint;
                                isGoingUp=false;
                            }
                            else // isGoingUp==false
                            {
                                v1 = -maxRangeV[parameterRangeNum];
                                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1 );
                                pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                                mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
								// measure with DVM
								//g_dcv_meter->make_meter_measurement(mLastEndPoint);
								mLastEndPoint= DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                                m1 += mLastEndPoint;
                                isGoingUp = true;
                            }
                        }
                        m1 /= measAvgNum; 
                        m2 /= measAvgNum; 
                        m3 /= measAvgNum; 

                        // Datalog the 3 readings
                        sprintf( readingDescription,"%s meas1",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", v1, 0.01*v1, readingDescription  );
                        sprintf( readingDescription,"%s meas2",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "meas2 ", v2, 0.01*v2, readingDescription   );
                        sprintf( readingDescription,"%s meas3 ",Parameter_Name.getSafeString() );
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", v3, 0.01*v3, readingDescription  );

                        // Calc Linearity
                        pl = ( ((m2-m1)/(m3-m1)) - ((v2-v1)/(v3-v1)) )*1000000.0; //ppm
                        linArray[(int)point] = pl;


                        // keep track of the worst case dl
                        if( fabs( pl) > plworstcase )
                            plworstcase = fabs(pl);

                        // Dlog Parameter
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( pl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    }

                    // Turn back ON Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO ON");  // or ONCE?
#endif
					//g_dcv_meter->send_meter_command("AZERO ON");
					DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_ON);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Dlog the Worst case dl
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PLW, parameterRangeNum, "", "" );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( plworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    sprintf( fileNameString, "/tmp/LinPsDiffArrayS%dC%dR%dP%d.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)maxNumLinPoints );
                    pPlot->SaveData( (char*)fileNameString, linArray );
                    sprintf(  plotDescription, "FS,Multi-Pnt,Lin,DC,Src,PsDiff, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum );
                    pPlot->PlotData( Plot_DC_SourceMultiPointLinearity, fileNameString, plotDescription, "Points",1, (int)maxNumLinPoints, false, "xppm", -4.0, +4.0, false, "INL" );

                } // if( Selected_DCSrcDiffMode==0  || (int)DCTM_DSRC_DIFF_MODE_PSEUDO+1==Selected_DCSrcDiffMode )

            } // end else VERIFY_MODE

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);
		PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
				false, // force_hi
				false, // sense_hi
				false, // force_low
				false, // sense_low
				false // guard_hi
				);
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
		SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44


        //Return the Board to the Init Condition
        if(ConnectionMode == ONBOARD_MODE)
        {
            pConnections->DisconnectDCAll();
        }
        else
        {
            pConnections->DisconnectDCAll();
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
            {
                pConnections->disconnect_hclb_AllBus();
            }
            else
                pConnections->disconnect_hvlb_AllBus();
        }
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
        }
        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_Source() */



/*
// Debug Analysis -----------------------------------------------------------------------------------------------------------
                // 511 Points DNL Linearity (from pLoDnlErrorArray which contains 512 DNLs)
                double LoDnl511ErrArray[512]; // DNL start at index 1
                LoDnl511ErrArray[0]=511;      // number of DNL points
                for( int i=1; i<=511; i++ )
                {
                    if( i<pLoDnlErrorArray[0] ) // protect from arrays out of bounds
                    {
                        LoDnl511ErrArray[i]=pLoDnlErrorArray[i];
                    }
                }
                // 512 Points INL Linearity - code 0 to 511*128
                double* pLoInl512ErrArray;
                pLoInl512ErrArray = pDnl2InlAlgorithm->CalcINLErr( LoDnl511ErrArray );
                pDnl2InlAlgorithm->EndpointAdjust( pLoInl512ErrArray );
                // plot
                pPlot->SaveData( (char*)"/tmp/EndAdjustLoInl512ErrArray.dat", pLoInl512ErrArray );
                pPlot->PlotData( Plot_DC_SourceLinearityDN2INL, "/tmp/EndAdjustLoInl512ErrArray.dat", "End Adjust Lo INL Error", "Points",1, 512, false, "Volts", -0.00100, +0.00100, false, "INL LO" );
                // Datalog 
                for( int i=1; i<=pLoInl512ErrArray[0]; i++)
                {
                    sprintf( readingDescription,"%s InlErr Pnt %d",Parameter_Name.getSafeString(), i );
                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( pLoInl512ErrArray[i], "InlErr ", 0, 0.001, readingDescription  );
                }
                delete [] pLoInl512ErrArray;
                if( HasUserRequestedReset()==true) break;
// Debug Analysis -----------------------------------------------------------------------------------------------------------
*/


//------------------------------------------------------------------------------
// Method: 			DC_SourceLinearityDVM
// Description:		Calibrates the DC Source linearity using 512 DVM
//                  Parameters:
//                      -Coarse DAC 512 INL Cal Factors
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_SourceLinearityDVM
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
//------------------------------------------------------------------------------
bool dctm_cal::DC_SourceLinearityDVM()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    DCTM_DSRC_RANGE rangeEnum = DCTM_DSRC_RANGE_1_375V;
    EV_String rangeString = "";
    EV_String pointString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char paramSuffix[DCTM_INFO_STRING_LEN]=""; 
    char descriptPrefix[DCTM_INFO_STRING_LEN]="";

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
//    double v1=0.0;     // Set Diff/Ps-Diff Voltage 1
//    double v2=0.0;     // Set Diff/Ps-Diff Voltage 2
//    double v3=0.0;     // Set Diff/Ps-Diff Voltage 3
    double m1=0.0;     // Measurement 1
    double m2=0.0;     // Measurement 2
    double m3=0.0;     // Measurement 3
    double mLastEndPoint=0.0;   // last end pointMeasurement used in linearity calculation
    int c1=0;          // code 1
    int c2=0;          // code 2
    int c3=0;          // code 3
    int measAvgNum = 16; // number of 3 measurements to average for each linearity point
    bool isGoingUp = true; // use in linearity point calculation

    double Vmeas=0.0;
    double Vexpect=0.0;
    double calFactorV2LSB=0.0;

    double dl = 0;     // Differential Linearity 
    double pl = 0;     // Pseudo-Differential Linearity 
    double dlworstcase = 0;   // Worst Case
    double plworstcase = 0;   // Worst Case

    const int numINLPnts = 512;         // number of INL points
    double InlCalFactors[numINLPnts+1]; // Linearity CalFactors starting at index 1 and going to 512
    InlCalFactors[0]=512.001;

    double linArray[numINLPnts+1];       // Array for linearity plotting
    linArray[0]=512.001;
    int pnt = 0;                         // linearity point index variable = 1 to maxNumLinPoints

//    int coarseDacCode = 0x0000;  // 16 bit code for Source Coarse DAC
//    int fineDacCode   = 0x0000;  // 16 bit code for Source Fine DAC
//    unsigned short cmrrCode=0;   //CMMR DAC calibration code
//    double getOverheadF = pDctmCalibration->GetDCSrcCoarseOverhead(); // Applied to gain cal factors prior to setting 
//    double getMatchF = pDctmCalibration->GetDCSrcMatchFactor();    // Applied to match gain cal factors prior to setting 

    double maxRangeV[5] = { 1.0, +1.375, +2.75, +5.5, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range ( note index 0 is a dummy)

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long sourceTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL | 
    DCTM_CONN_RELAY_DSDZ_GND; 

    // Connections for connecting the HP3458A for Differential measurements
    unsigned long long sourceMeasureRelays =  
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    ; 

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
//    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0
//    double plotSegNum = 1.0;
//    double plotStartV = 0.0;
    char plotFileName[512] = "/tmp/plotFileName";

    // Perform only in the CAL_MODE
    if( ProgramMode != CAL_MODE )
        return( rtnBool );

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_SourceLinearityDVM";
    pDlog->DefineTest( (char*)"DC_SourceLinearityDVM", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE ) 
        {
             pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);


        // Set the DC Source to 0V, Differential Mode and set Common Mode Offset to 0V
        pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, +11.0 ); 
        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 

        // Set HP3458A to 10V range and Connect to the DC Source Differential Outputs
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,12.0, false, nplc_1, 8 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
		Set_Meter_Config_Voltage_DC(12.0, false, nplc_1, 8 );
        // Turn OF Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF");  // or ONCE?
#endif
		DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_OFF);
		//g_dcv_meter->send_meter_command("AZERO OFF");

		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        switch( ConnectionMode )
        {
        case ONBOARD_MODE:
			if (!g_sysPhx) {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );                                     
			} else {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (sourceTestRelays | sourceMeasureRelays)  & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));                                     
				PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
						false, // force_hi
						true, // sense_hi
						false, // force_low
						true, // sense_low
						false // guard_hi
						);
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
			}
            break;
        case SPECIALTY_MODE:
        case BACKPLANE_MODE:
        case BACKPLANEHCLB_MODE:
            pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_LINEARITY_DVM );
            break;
        default:
            break;
        }
        // Select coarse/fine DAC data from fpga register B0 or B1
        pDctmDriver->WriteRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0xAB, (unsigned short)0x8000);

        // Set the Source Channel internal relays and control
        //TODO: replace pDctmDriver->SetDCSrcCoarseDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_COARSE_DAC_DAC1 );
        //TODO: replace pDctmDriver->SetDCSrcFineBuck( Test_SlotNum, Test_ChanNum, DCTM_DSRC_FINE_BUCK_OFF );
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, 0x8000 ); // Vref/2
        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 );   // Vref/2
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        //////////////////////////////////////////////////////////////////////////////
        // Perform Cal in Full-Diff mode on range 3 only and apply to all 4 ranges
        // ///////////////////////////////////////////////////////////////////////////
        for( parameterRangeNum=3; parameterRangeNum<=3; parameterRangeNum++)
        {
            // Only execute selected ranges
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;

            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );
            rangeEnum = (DCTM_DSRC_RANGE)(parameterRangeNum-1);

            // Set the source range voltage
            pDctmDriver->SetDCSrcRange(    Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 
            pDctmDriver->SetDCSrcDiffMode( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);

            // Set HP3458A to max range voltage
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,2.0*maxRangeV[parameterRangeNum], false, nplc_1, 8 );  // 2 x max range, don't reset, 8 digits, NPLC=1
#endif
			Set_Meter_Config_Voltage_DC(2.0*maxRangeV[parameterRangeNum], false, nplc_1, 8 );
			pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

            // Measure the linearity at 512 points
            c1=0;
            c2=0;
            c3=128*511;
            dlworstcase=0.0;

            // Set and Measure the first endpoint voltage
            pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c1 );
            pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
            mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
            mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);// TODO why measure twice?
#endif
			// measure with DVM
			//g_dcv_meter->make_meter_measurement(mLastEndPoint);
			mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
            isGoingUp = true;

            for( pnt=1; pnt<=512; pnt++)
            {

                // ------1------------Source Full Diff DVM Linearity Cal----------------------
                snprintf( paramSuffix, sizeof(paramSuffix), "%03d", pnt ); 
                snprintf( descriptPrefix, sizeof(descriptPrefix), "Pnt%i,", pnt ); 
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DVL, parameterRangeNum, paramSuffix, descriptPrefix );

                // Improve the linearity measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                m3=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    // remember the last endpoint
                    if( isGoingUp==true )
                        m1 += mLastEndPoint;
                    else
                        m3 += mLastEndPoint;

                    // Set and Measure point voltage
                    c2=128*(pnt-1);
                    pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c2 );
                    pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m2 += pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					// measure with DVM
					//g_dcv_meter->make_meter_measurement(mesResult);
					m2 += DMMDIAG.Measure(Dmm_Pin,m2);
                    pDlog->BreakWhenSelected( (char*)"Differential DC Source CoarseDAC code set to %i and measured with DMM = %fV", c2, m2/(double)measNum );

                    // Set and Measure next endpoint voltage
                    if( isGoingUp==true )
                    {
                        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c3 );
                        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
						pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(mLastEndPoint);
						mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                        m3 += mLastEndPoint;
                        isGoingUp=false;
                    }
                    else // isGoingUp==false
                    {
                        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c1 );
                        pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
						pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
                        mLastEndPoint = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						// measure with DVM
						//g_dcv_meter->make_meter_measurement(mLastEndPoint);
						mLastEndPoint = DMMDIAG.Measure(Dmm_Pin,mLastEndPoint);
                        m1 += mLastEndPoint;
                        isGoingUp=true;
                    }
                }
                m1 /= measAvgNum; 
                m2 /= measAvgNum; 
                m3 /= measAvgNum; 

                // Calc Linearity
                dl = ( ((m2-m1)/(m3-m1)) - ((double)(c2-c1)/(double)(c3-c1)) )*1000000.0; //ppm
                linArray[(int)pnt] = dl;
                Vmeas = m2;
                Vexpect = ((double)(c2-c1)/(double)(c3-c1))*(m3-m1) + m1;
                calFactorV2LSB = 1.0 / ( 1.024*2.0*maxRangeV[parameterRangeNum] );  // multiplied by 2^27 in driver
                InlCalFactors[pnt] = 0.5 * (Vmeas-Vexpect) * calFactorV2LSB;

                // keep track of the worst case dl
                if( fabs( dl) > dlworstcase )
                    dlworstcase = fabs(dl);

                // Save INL Cal Factors for Debug comparison
                if( EnableDNL2INLDebugMode==true  )
                {
                    gs_DVMINLArray[(int)pnt][parameterRangeNum] =  dl;
                }


                // Datalog the 3 readings
                sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", -1.024*2.0*maxRangeV[parameterRangeNum], -1.024*2.0*maxRangeV[parameterRangeNum]*0.01, readingDescription  );
                sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, FloatFormat, "meas2 ", 0, Vexpect, "V",Vexpect-0.01*fabs(Vexpect)-0.010, Vexpect+0.10*fabs(Vexpect)+0.010, readingDescription, ""   );
                sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", +1.024*2.0*maxRangeV[parameterRangeNum], +1.024*2.0*maxRangeV[parameterRangeNum]*0.01, readingDescription  );

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            } // for pnt

            // Dlog the Worst case dl
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DVLW, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // simulate a sawtooth linearity
            if( IsTesterSimulated==true )
            {
                    for( int i=1; i<=16; i++)
                    {
                        for( int j=1; j<=32; j++ )
                        {
                            gs_DVMINLArray[ (i-1)*32 + (j-1) + 1][ parameterRangeNum ] = (double)(j-1)*44e-6/8.0 / (4.0*maxRangeV[parameterRangeNum])*1.0e6; //4ppm ramp
                            linArray[(i-1)*32 + (j-1) + 1] = ( (double)(j-1)*44e-6/8.0 ) / (4.0*maxRangeV[parameterRangeNum])*1.0e6; // 4ppm ramps
                        }
                    }
                    // adjust to endpoints
                    double b512 = gs_DVMINLArray[1][parameterRangeNum];
                    double m512 = (gs_DVMINLArray[512][parameterRangeNum]-gs_DVMINLArray[1][parameterRangeNum])/(511.0);
                    double b16 = linArray[1];
                    double m16= ( linArray[512] - linArray[1] ) / 512.0;
                    for( int i=1; i<=512; i++)
                    {
                        gs_DVMINLArray[i][parameterRangeNum] -= (  b512 + (double)(i-1) * m512    );
                        linArray[i] -= (  b16 + (double)(i-1) * m16    );
                    }

                    for( int i=1; i<=16; i++)
                    {
                        gs_dvmINLArray[i][parameterRangeNum] = gs_DVMINLArray[(i-1)*32+1][parameterRangeNum]; 
                    } 
                    
            }

            //sprintf( plotFileName, "/tmp/CalLinArrSN%iS%iC%iR%i_%s.dat", DctmBoardSerialNumber,Test_SlotNum, Test_ChanNum, parameterRangeNum, zStartTestTimeStr);
            sprintf( plotFileName, "/tmp/CalLinArrC%iR%i.dat", Test_ChanNum, parameterRangeNum );
            pPlot->SaveData( plotFileName, linArray );
            sprintf(  plotDescription, "FS,DVM,Lin,DC,Src,Diff, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum );
            pPlot->PlotData( Plot_DC_SourceLinearityDVM, plotFileName, plotDescription, "Points",1, 512, false, "xppm", -25.0, +25.0, false, "INL" );

            // Save Cal Factor for both Full and Pseudo Differential modes
            for( pnt=1; pnt<=512; pnt++ )
            {
                // Save the same Cal Factor for all 4 ranges both Full-Diff and Pseudo-Diff modes
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL,   DCTM_DSRC_RANGE_1_375V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, DCTM_DSRC_RANGE_1_375V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );

                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL,   DCTM_DSRC_RANGE_2_75V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, DCTM_DSRC_RANGE_2_75V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );

                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL,   DCTM_DSRC_RANGE_5_5V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, DCTM_DSRC_RANGE_5_5V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );

                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL,   DCTM_DSRC_RANGE_11V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, DCTM_DSRC_RANGE_11V, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );

                //Debug: dlogF.printf( "CalFactor[%i]=%19.15e\n", pnt, InlCalFactors[pnt^0x100] ); 
            }

            //Debug: pPlot->SaveData( (char*)"/tmp/InlCalFactors.dat", (double*)&InlCalFactors );
            //Debug: sprintf( plotDescription, "InlCalFactors: Slot %d Chan %d Range %d ", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            //Debug: pPlot->PlotData( Plot_DC_SourceLinearityDVM, "/tmp/InlCalFactors.dat", plotDescription, "Points",1, 512, false, "CalUnits", -0.000100, +0.000100, false, "INL" );

               // Load up global debug arrays with data for comparison of the hi array to DVM
            if( EnableDNL2INLDebugMode==true )
            {
                for( int i=1; i<=16; i++ )
                {
                    gs_dvmINLArray[i][parameterRangeNum]=linArray[(i-1)*32+1]; //ppm   1,33,65,...481
                    printf( "dvm[%i,%i]=%f\n", (i-1)*32+1, parameterRangeNum, gs_dvmINLArray[i][parameterRangeNum] );
                } 
            }

        } // for parameterRangeNum


        ////////////////////////////////////////////////////////////
        // DO NOT     Perform Calibration for range4 (22V ) in Pseudo-Diff mode
        // /////////////////////////////////////////////////////////
        for( parameterRangeNum=1; parameterRangeNum==4; parameterRangeNum++)
        {
            // Only execute selected ranges
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;

            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );
            rangeEnum = (DCTM_DSRC_RANGE)(parameterRangeNum-1);

            // Set the source range voltage
            pDctmDriver->SetDCSrcRange(    Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 
            pDctmDriver->SetDCSrcDiffMode( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);

            // Set HP3458A to max range voltage
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,maxRangeV[parameterRangeNum], false, nplc_1, 8 );  // max range, don't reset, 8 digits, NPLC=1
#endif
			Set_Meter_Config_Voltage_DC(maxRangeV[parameterRangeNum], false, nplc_1, 8);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure the linearity at 512 points
            c1=0;
            c2=0;
            c3=128*511;
            for( pnt=1; pnt<=512; pnt++)
            {
                // ------2------------Source Pseudo Diff DVM Linearity Cal----------------------
                snprintf( paramSuffix, sizeof(paramSuffix), "%03d", pnt ); 
                snprintf( descriptPrefix, sizeof(descriptPrefix), "Pnt%i,", pnt ); 
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PVL, parameterRangeNum, paramSuffix, descriptPrefix );

                // Set and Measure point=1 endpoint voltage
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c1 );
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                m1 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin,m1);
                // Set and Measure point voltage
                c2=128*(pnt-1);
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c2 );
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                m2 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m2);
				m2 = DMMDIAG.Measure(Dmm_Pin,m2);
                pDlog->BreakWhenSelected( (char*)"Differential DC Source CoarseDAC code set to %i and measured with DMM = %fV", c2, m2 );

                // Set and Measure point=512 endpoint voltage
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_COARSE, c3 );
                pDctmDriver->SetDCSrcDAC( Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_FINE, 0x8000 ); 
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                m3 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m3);
				m3 = DMMDIAG.Measure(Dmm_Pin,m3);

                // Calc Linearity
                pl = ( ((m2-m1)/(m3-m1)) - ((double)(c2-c1)/(double)(c3-c1)) )*1000000.0; //ppm
                linArray[(int)pnt] = pl;
                Vmeas = m2;
                Vexpect = ((double)(c2-c1)/(double)(c3-c1))*(m3-m1) + m1;
                calFactorV2LSB = 1.0 / ( 1.024*2.0*maxRangeV[parameterRangeNum] );  // multiplied by 2^27 in driver
                InlCalFactors[pnt] =  (Vmeas-Vexpect) * calFactorV2LSB;

                // keep track of the worst case pl
                if( fabs( pl) > plworstcase )
                    plworstcase = fabs(pl);

                // Save INL Cal Factors for Debug comparison
                if( true) //EnableDNL2INLDebugMode==true && UserSelected_Enable_DC_SourceLinearityDNL2INL==true && UserSelected_Enable_DC_SourceLinearityDVM==true )
                {
                    gs_DVMINLArray[ (int)pnt][ parameterRangeNum ] =  pl;
                }

                // Datalog the 3 readings
                sprintf( readingDescription,"%s Meas1 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas1 ", -1.024*maxRangeV[parameterRangeNum], -1.024*maxRangeV[parameterRangeNum]*0.01, readingDescription  );
                sprintf( readingDescription,"%s Meas2 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, FloatFormat, "meas2 ", 0, Vexpect, "V",Vexpect -0.01*fabs(Vexpect)-0.010, Vexpect+0.01*fabs(Vexpect)+0.010, readingDescription, ""   );
                sprintf( readingDescription,"%s Meas3 ",Parameter_Name.getSafeString() );
                rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "meas3 ", +1.024*maxRangeV[parameterRangeNum], +1.024*maxRangeV[parameterRangeNum]*0.01, readingDescription  );

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( pl, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            }

            // Dlog the Worst case pl
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PVLW, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( plworstcase, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            pPlot->SaveData( (char*)"/tmp/LinArray.dat", linArray );
            sprintf(  plotDescription, "FS,DVM,Lin,DC,Src,PsDiff, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum );
            pPlot->PlotData( Plot_DC_SourceLinearityDVM, "/tmp/LinArray.dat", plotDescription, "Points",1, 512, false, "xppm", -25.0, +25.0, false, "INL" );

            // Save Cal Factor 
            for( pnt=1; pnt<=512; pnt++ )
            {
                // Save the same Cal Factor of both Pseudo-Diff and Full-Diff modes
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, rangeEnum, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                pDctmCalibration->SetDCSrcLinearity( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum, pnt-1, InlCalFactors[((pnt-1)^0x100)+1] );
                //Debug: dlogF.printf( "CalFactor[%i]=%f12\n", pnt, InlCalFactors[pnt] );   

            }

            //Debug: pPlot->SaveData( (char*)"/tmp/InlCalFactors.dat", (double*)&InlCalFactors );
            //Debug: sprintf( plotDescription, "InlCalFactors: Slot %d Chan %d Range %d ", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            //Debug: pPlot->PlotData( Plot_DC_SourceLinearityDVM, "/tmp/InlCalFactors.dat", plotDescription, "Points",1, 512, false, "CalUnits", -0.000100, +0.000100, false, "INL" );

            // Load up global debug arrays with data for comparison of the hi array to DVM
            if( EnableDNL2INLDebugMode==true )
            {
                for( int i=1; i<=16; i++ )
                {
                    gs_dvmINLArray[i][parameterRangeNum] = linArray[(i-1)*32+1]; //ppm   1,33,65,...481
                    printf( "dvm[%i,%i]=%f\n", (i-1)*32+1, parameterRangeNum, gs_dvmINLArray[i][parameterRangeNum] );
                } 

            }


        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);

        pConnections->DisconnectDCAll();

        if ( ConnectionMode == BACKPLANEHCLB_MODE ) 
        {
             pConnections->disconnect_hclb_AllBus();
        }
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}

    } // end if( IsUserSelectedTest() )

    // Restor Auto Zero mode on DVM
#if 0 //Remove all direct references to the HP3458 meter 
    pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO ON"); 
#endif
	DMMDIAG.SetAutoZero(Dmm_Pin, DMM_AUTO_ZERO_OFF);
	//g_dcv_meter->send_meter_command("AZERO ON");
    // Return the Board to the Init Condition
    pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC );  // TODO:Release: until BoardInit doesn't affect the TRMD servo control
    return( rtnBool );
} // dctm_cal::DC_SourceLinearityDVM() */

//------------------------------------------------------------------------------
// Method: 			DC_CommonModeOffsetCalAfterLinearityCal
// Description:		Calibrates the DC CommonMode Offset after the DC Source Linearity Cal
//                  Parameters:
//                      dcoaF - Differential Coase DAC Offset Voltage Cal Factor
//                      pcoaF - Pseudo-Differential Offset Voltage Cal Factor
//                      dcoF -  Pseudo-Differential Offset Voltage Cal Factor in cal object
//                      pcoF -  Pseudo-Differential Offset Voltage Cal Factor in cal object
//                      dcoa -  Differential Offset Voltage
//                      pcoa -  Pseudo-Differential Offset Voltage
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Source
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DC_CommonModeOffsetCalAfterLinearityCal()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // a pass/fail test result
//    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
//    int rngIndex = 0;
    EV_String rangeString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char parameterDescription[DCTM_INFO_STRING_LEN] = "";
//    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char outputModeStr[DCTM_INFO_STRING_LEN] = "";

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    // Test Variables
    double v1=0.0;          // Common Mode Voltage 1
//    double v2=0.0;          // Common Mode Voltage 2
//    double expectedVcm=0.0; // Common Mode Voltage calculated from common mode gain and offset
//    double actualVcm=0.0;   // Common Mode Voltage measured
    double m1=0.0;          // Measurement 1
    double m2=0.0;          // Measurement 2
    double cmo=0.0;         // Calculated CMO Common Mode Offset
    unsigned short cmrrCode=0; //CMMR DAC calibration code
//    double measArray[100];  // Measurement Array of 100 readings max

    double cmoF=0.0;           // CMOF Cal Factor in cal object
    double cmoaF=0.0;          // CMOF Cal Factor After Linearity Cal
    double maxCommonModeRangeV = +11.0;  // Volts

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long commonModeTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL ; 

    // Connections for connecting the HP3458A for specific measurements
    unsigned long long srcHiMeasureRelays =
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DSHS    ;
    unsigned long long srcLoMeasureRelays =
    DCTM_CONN_RELAY_BRD_HPML_GND |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_HPMH_DMHD    |
    DCTM_CONN_RELAY_DSLS_DMHD    ;

    int maxLoopCnt = 3;
    int loopCnt = 1;

    double offsetTarget = 0.5*(22.528/65535.0);     // Target for Offset Voltage Adjustment 1/2 LSB in Volts

    // Parameter Limits ( same for pseudo and full differential modes)
    // TODO: set 2 cpk limits

    int configIndex=0;
    DCTM_DSRC_DIFF_MODE configDCEnum = DCTM_DSRC_DIFF_MODE_FULL;
    DCTM_DSRC_DIFF_MODE configDCEnums[2] = { DCTM_DSRC_DIFF_MODE_PSEUDO,DCTM_DSRC_DIFF_MODE_FULL};
    bool isPseudoDiffConfig = false;

    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
//    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0

    // Perform only in the CAL_MODE
    if( ProgramMode != CAL_MODE )
        return( rtnBool );

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_CommonModeOffsetCalAfterLinearityCal";
    pDlog->DefineTest( (char*)"DC_CommonModeOffsetCalAfterLinearityCal", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {
        // Dlog Header
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);


        // Set the DC Source configuration to Differential Output Mode 
        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
        pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum); 

        // Set the DC Source to 0V on 11V range and set Common Mode Offset to 0V
        pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxCommonModeRangeV); 
        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
        pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);

        // Set HP3458A to 100mV range 
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.10, false, nplc_1, 8 );  // .1V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
		Set_Meter_Config_Voltage_DC(0.10, false, nplc_1, 8);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Connect the HP3458A to the DCTM board and connect DC Source Force and Sense leads
        switch( ConnectionMode )
        {
        case ONBOARD_MODE:
			if (!g_sysPhx) {
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays );
			} else {
				pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, commonModeTestRelays & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
				PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
						false, // force_hi
						true, // sense_hi
						false, // force_low
						true, // sense_low
						false // guard_hi
						);
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
				SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
			}
            break;
        case SPECIALTY_MODE:
        case BACKPLANE_MODE:
        case BACKPLANEHCLB_MODE:
            pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE );
            break;
        default:
            break;
        }
		pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

        // Perform for Pseudo-Differential and Diffferential output modes
        for( configIndex=0; configIndex<2; configIndex++)
        {
            configDCEnum = configDCEnums[configIndex];
            isPseudoDiffConfig= (configDCEnum==DCTM_DSRC_DIFF_MODE_PSEUDO);
            if( isPseudoDiffConfig )
                strcpy( outputModeStr, "Pseudo-Diff");
            else
                strcpy( outputModeStr, "Full-Diff");

            // Set the DC Source configuration to Differential Output Mode 
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum);

            // ---------1--------- Common Mode Offset CalVerify-----------------------
            if( isPseudoDiffConfig)
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCOA, 0, "", "" );
            else
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCOA, 0, "", "" );

            // Loop for fine adjustment of DC source offset
            // do while( (loopCnt++ < maxLoopCnt) && !((fabs(doa) < offsetTarget)) )
            m1=0.0;
            m2=0.0;
            cmo=0.0;  
            loopCnt = 1;
            do
            {
                // Get the cal factors from cal object.
                pDctmBoard->SetCalibrated(CCV_PASSED);
                cmoF = pDctmCalibration->GetDCSrcOffsetOffset(Test_ChanNum, configDCEnum);
                // Calc cmoaf
                cmoaF = (cmo)+cmoF; // TODO: coordinate with Josue /(2*maxCommonModeRangeV);
                pDctmCalibration->SetDCSrcOffsetOffset( Test_ChanNum, configDCEnum, cmoaF );

                // Set Common Mode Offset to 0V
                v1=+0.0;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1); 
                // Set the DC Source configuration to Differential Output Mode 
                //pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, configDCEnum); 
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
                pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v1 ); 
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
                pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
                // Program CMRR DAC to calibrated value
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, configDCEnum);
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                pDctmDriver->WaitWithSlotWrite(200, Test_SlotNum);
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);

                // Connect the HP3458A to the Source Hi Lead and Measure as M1
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin,m1);

                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", v1, 0.05, readingDescription);
                pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source High Differential Ouput with DMM = %fV", v1, m1  );

                // Connect HP3458A to Source Lo Lead and measure as M2
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcHiMeasureRelays );
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_HI_MEAS );
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

#if 0 //Remove all direct references to the HP3458 meter 
                m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m2);
				m2 = DMMDIAG.Measure(Dmm_Pin,m2);
                sprintf( readingDescription,"%s meas2 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", v1, 0.05, readingDescription );
                pDlog->BreakWhenSelected( (char*)"Common Mode Voltage set to %fV and measured Source Low Differential Ouput with DMM = %fV", v1, m2 );


                // Disconnect the HP3458A from offset measurement
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:              
                    pDctmDriver->DisconnectDC( Test_SlotNum, Test_ChanNum, srcLoMeasureRelays );
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_COMMODE_LO_MEAS );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                // Calc cmo and cmoaf
                cmo = ( (m1+m2)/2.0 ); // V
/*
                dlogF.printf( "CMRR cal factor : 0x%x\n", cmrrCode);
                dlogF.printf( "Offset Offset cal factor cmoF: %f\n", cmoF);
                dlogF.printf( "Offset Offset cal factor cmoaF: %f\n", cmoaF);
*/
            }while( (loopCnt++ < maxLoopCnt) && (fabs(cmo) > offsetTarget) );

            // Datalog CMO Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmo, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Datalog and Save the Cal Factor in Cal mode on the 20V range
            if( isPseudoDiffConfig)
            {
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_PCOAF, 0, "", "" );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmoaF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            }
            else
            {
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DCOAF, 0, "", "" );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmoaF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            }


/*
//////////////////////////Debug:
                // Read back cal factors
                double readFltCF = 0;


                dlogF.printf( "configDCEnum : %d\n", configDCEnum);
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, configDCEnum);
                dlogF.printf( "CMRR cal factor : %x\n", cmrrCode);

                // Offset Offset cal factor
                readFltCF = pDctmCalibration->GetDCSrcOffsetOffset(Test_ChanNum, configDCEnum);
                dlogF.printf( "Offset Offset cal factor : %f\n", readFltCF);

                // Offset Gain cal factor
                readFltCF = pDctmCalibration->GetDCSrcOffsetGain(Test_ChanNum, configDCEnum);
                dlogF.printf( "Offset Gain cal factor : %f\n", readFltCF);
///////////////////////////
*/

        } 
        // end for( configIndex
        pDlog->DataLogTestEnd(rtnBool);

        pConnections->DisconnectDCAll();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
            pConnections->disconnect_hclb_AllBus();
        }
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}
        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_CommonModeOffsetCalAfterLinearityCal() */


//------------------------------------------------------------------------------
// Method: 			DC_SourceOffsetCalAfterLinearityCal
// Description:		Calibrates the DC Source Offset after the DC Source Linearity Cal
//                  Parameters:
//                      doaF - Differential Coase DAC Offset Voltage Cal Factor
//                      poaF - Pseudo-Differential Offset Voltage Cal Factor
//                      doF -  Pseudo-Differential Offset Voltage Cal Factor in cal object
//                      poF -  Pseudo-Differential Offset Voltage Cal Factor in cal object
//                      doa -  Differential Offset Voltage
//                      poa -  Pseudo-Differential Offset Voltage
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Source
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DC_SourceOffsetCalAfterLinearityCal()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    DCTM_DSRC_RANGE rangeEnum = DCTM_DSRC_RANGE_1_375V;
    EV_String rangeString = "";
    EV_String pointString = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char plotDescription[DCTM_INFO_STRING_LEN] = "";

    int maxLoopCnt = 4;
    int loopCnt = 1;

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    double offsetTarget = 0.000005;     // Target for Offset Voltage Adjustment in Volts

    unsigned short cmrrCode=0;   //CMMR DAC calibration code
    double m1=0.0;      // Measurement 1
    double doaF = 0;    // Differential Coase DAC Offset Voltage Cal Factor
    double poaF = 0;    // Pseudo-Differential Offset Voltage Cal Factor
    double doF = 0;     // Pseudo-Differential Offset Voltage Cal Factor in cal object
    double poF = 0;     // Pseudo-Differential Offset Voltage Cal Factor in cal object
    double doa = 0;     // Differential Offset Voltage
    double poa = 0;     // Pseudo-Differential Offset Voltage

    double maxRangeV[5] = { 1.0, +1.375, +2.75, +5.5, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range ( note index 0 is a dummy)

    // Connections for connecting the HP3458A to the DCTM board and connecting DC Source Force and Sense leads
    unsigned long long sourceTestRelays =  
    DCTM_CONN_RELAY_DSHF_DSHS    |
    DCTM_CONN_RELAY_DSLF_DSLS    |
    DCTM_CONN_RELAY_BRD_3458A_FH |
    DCTM_CONN_RELAY_BRD_3458A_FL | 
    DCTM_CONN_RELAY_DSDZ_GND; 

    // Connections for connecting the HP3458A for Differential measurements
    unsigned long long sourceMeasureRelays =  
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_HPMH_DSHS    |
    DCTM_CONN_RELAY_HPML_DSLS    ; 

//    double nplc_1 = 1.0*NPLCMultiplier;     // default NPLCMultiplier=1.0
    double nplc_10 = 10.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_25 = 25.0*NPLCMultiplier;   // default NPLCMultiplier=1.0
//    double nplc_100 = 100.0*NPLCMultiplier;  // default NPLCMultiplier=1.0


    // Perform only in the CAL_MODE
    if( ProgramMode != CAL_MODE )
        return( rtnBool );

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_SourceOffsetCalAfterLinearityCal";
    pDlog->DefineTest( (char*)"DC_SourceOffsetCalAfterLinearityCal", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
             pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
		//g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);

        // Set HP3458A to 100mV range 
#if 0 //Remove all direct references to the HP3458 meter 
        pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.10, false, nplc_10, 8 );  // .1V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
		Set_Meter_Config_Voltage_DC(0.10, false, nplc_10, 8);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // TODO: maybe create an array of range names for dlog purposes
        for( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );
            rangeEnum = (DCTM_DSRC_RANGE)(parameterRangeNum-1);

            // --------1---------Coarse DAC Diff Offset Cal and save Cal Factor----------------------

            // Loop for fine adjustment of DC source offset
            // do while( (loopCnt++ < maxLoopCnt) && !((fabs(doa) < offsetTarget)) )
            m1=0.0;  
            loopCnt = 1;
            do
            {
                // Need to use the new cal factors
                pDctmBoard->SetCalibrated(CCV_PASSED);
                // Load the newly determined cal factors into the FPGA 
                pDctmDriver->BoardInit( Test_SlotNum, TRMDCalServoSetPoint); 
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );                                     
					} else {
						pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (sourceTestRelays | sourceMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));                                     
						PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
								false, // force_hi
								true, // sense_hi
								false, // force_low
								true, // sense_low
								false // guard_hi
								);
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
					}
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_LINEARITY_DVM );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                // Set the source range voltage
                pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO); 
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
                // Set to Full-Differential Mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
                // Program CMRR DAC to calibrated value
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                doF = pDctmCalibration->GetDCSrcOffset(Test_ChanNum,DCTM_DSRC_DIFF_MODE_FULL, rangeEnum);
                //dlogF.printf( "\n Diff Range %i Offset Cal Factor from cal object %2.8f\n", parameterRangeNum, doF );
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);
				pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);

                // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin,m1);
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                pDlog->BreakWhenSelected( (char*)"DC Src output set to %fV and measured with DMM = %fV", 0.0, m1 );

                // Save Cal Factor to cal object for next iteration
                doaF = m1/2.0 + doF; // TODO: Volts
                pDctmCalibration->SetDCSrcOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL, rangeEnum, doaF );

            }while( (loopCnt++ < maxLoopCnt) && (fabs(m1) > offsetTarget) );

            // Calc DOA and Datalog the Parameter
            doa = m1; // V
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DOA, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( doa, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Dlog Cal Factor DOAF and Save
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_DOAF, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( doaF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO);
            rtnBool &= dlgBool;


            // ---------2---------Coarse DAC Pseudo-Diff Offset Cal and save Cal Factor----------------------

            // Loop for fine adjustment of DC source offset
            // do while( (loopCnt++ < maxLoopCnt) && !((fabs(doa) < offsetTarget)) )
            m1=0.0;  
            loopCnt = 1;
            do
            {
                // Need to use the cal factors
                pDctmBoard->SetCalibrated(CCV_PASSED);
                // Load the newly determined cal factors into the FPGA 
                pDctmDriver->BoardInit( Test_SlotNum, TRMDCalServoSetPoint); 
				pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
                switch( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, sourceTestRelays | sourceMeasureRelays );                                     
					} else {
						pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, (sourceTestRelays | sourceMeasureRelays) & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));                                     
						PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,
								false, // force_hi
								true, // sense_hi
								false, // force_low
								true, // sense_low
								false // guard_hi
								);
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", true); // K41
						SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", true); // K44
					}
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DS_LINEARITY_DVM );
                    break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                // Set the source range voltage
                pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, maxRangeV[parameterRangeNum] ); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL); 
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
                // Set to Pseudo-Differrential Mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
                // Program CMRR DAC to calibrated value
                cmrrCode = pDctmCalibration->GetDCSrcCMRRCode(Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcDAC(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DAC_CM_RR, cmrrCode );
                poF = pDctmCalibration->GetDCSrcOffset(Test_ChanNum,DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum);
                //dlogF.printf( " Pseudo-Diff Range %i Offset Cal Factor from cal object %2.8f\n\n", parameterRangeNum, poF ); 
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 ); 
                pDctmBoard->SetCalibrated(CCV_NOT_RUN);
				pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);

                // Measure using HP3458A as M1
#if 0 //Remove all direct references to the HP3458 meter 
                m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
				// measure with DVM
				//g_dcv_meter->make_meter_measurement(m1);
				m1 = DMMDIAG.Measure(Dmm_Pin,m1);
                sprintf( readingDescription,"%s meas1 ",Parameter_Name.getSafeString() );
                pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.05, readingDescription);
                pDlog->BreakWhenSelected( (char*)"DC Src output set to %fV and measured with DMM = %fV", 0.0, m1 );

                // Save Cal Factor to cal object for next iteration
                poaF = m1 + poF; // TODO: Volts
                pDctmCalibration->SetDCSrcOffset( Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO, rangeEnum, poaF );

            }while( (loopCnt++ < maxLoopCnt) && (fabs(m1) > offsetTarget) );


            // Calc POA and Datalog the Parameter
            poa = m1; // V
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_POA, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( poa, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Dlog Cal Factor POAF and Save
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_POAF, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( poaF, EngNotFormat, 8, DCV::DLOG_SCALE_AUTO);
            rtnBool &= dlgBool;

            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);

        pConnections->DisconnectDCAll();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
             pConnections->disconnect_hclb_AllBus();
        }
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
        }

        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_SourceOffsetCalAfterLinearityCal() */



//------------------------------------------------------------------------------
// Method: 			DC_SourceLinearityCompare
// Description:		Verifies the DC Source Linearity by comparing 2 calibrate channels
//                  Parameters:
//                      -Source Diff Two Channel All Codes Linearity Verify
//                      -Source Pseudo-Diff Two Channel All Codes Linearity Verify
// Preconditions:   SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Source
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
// Notes:  TODO: Haven't determine limits and ranges to test yet
//------------------------------------------------------------------------------
bool dctm_cal::DC_SourceLinearityCompare()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    EV_String rangeString = "";

    char plotDescription[DCTM_INFO_STRING_LEN] = "";
//    char plotLegend[DCTM_INFO_STRING_LEN] = "";
//    char parameterDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";
    char descriptSuffix[DCTM_INFO_STRING_LEN] = "";

    double maxRangeV[5] = { 1, +1.375, +2.75, +5.5, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range ( note index 0 is a dummy)

    const int numComparePoints = DC_SourceLinearityCompareFSNumPoints;          // Number of full scale points to compare, default is 65535
//   const int numErrorArrayZoomPoints = DC_SourceLinearityCompareZoomNumPoints; // Number of zoom points, defalut is 400
    const int CompareArraySize = 262145;          // Number of full scale points to compare, default is 65535
    const int ZoomArraySize = 65536; // Number of zoom points, defalut is 400
    int numAverages = DC_SourceLinearityCompareNumSamples;                // Number of samples averaged into a point, defalut is 100
    int numCompareRamps = DC_SourceLinearityCompareNumRamps;              // Number of Linearity Compare ramps, defalut is 1 
    double* pInlDnlCompareErrorArray;  // pointer to dynamically allocated array in volts -- 16340 * 1.02e-6 sec = 1PLC
    double InlCompareErrorArray[CompareArraySize];  
    double Dnl1CompareErrorArray[CompareArraySize];  
    double Dnl2CompareErrorArray[CompareArraySize];  
    double InlCompareErrorArrayZoom[ZoomArraySize];
    double Dnl1CompareErrorArrayZoom[ZoomArraySize];
    double Dnl2CompareErrorArrayZoom[ZoomArraySize]; 
    int startErrorArrayZoom;    // Start of zoom window
    int zoomPoint;              // Point to zoom in on
    double stepV;
//    double worstcaseV;
//    char plotFileName[512] = "/tmp/plotFileName";

    // Initialize size of arrays at index [0]
    InlCompareErrorArray[0] = DC_SourceLinearityCompareFSNumPoints + 0.0001; // assure conversion to int later  
    Dnl1CompareErrorArray[0] = DC_SourceLinearityCompareFSNumPoints + 0.0001; // assure conversion to int later
    Dnl2CompareErrorArray[0] = DC_SourceLinearityCompareFSNumPoints + 0.0001; // assure conversion to int later  
    InlCompareErrorArrayZoom[0] = DC_SourceLinearityCompareZoomNumPoints + 0.0001; // assure conversion to int later
    Dnl1CompareErrorArrayZoom[0] = DC_SourceLinearityCompareZoomNumPoints + 0.0001; // assure conversion to int later
    Dnl2CompareErrorArrayZoom[0] = DC_SourceLinearityCompareZoomNumPoints + 0.0001; // assure conversion to int later

    // Only perform this test in the Verify mode
    if( ( ProgramMode != VERIFY_MODE ) || ( Test_ChanNum == 2 ) || ( Test_ChanNum == 4 ) )
        return( rtnBool );

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_SourceLinearityCompare";
    pDlog->DefineTest( (char*)"DC_SourceLinearityCompare", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() && ConnectionMode==ONBOARD_MODE )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();

        // Make connections for ...
        pDnl2InlAlgorithm->ConfigSourceAndBuckCompare( Test_SlotNum, Test_ChanNum, pConnections, (DctmDcvConnectionModeEnum)ConnectionMode );
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        for( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++ ) // do range 4 only for now
        {
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
            rangeString = "";
            rangeString.concatSprintf( "Range%d", parameterRangeNum );

            // Set the Source and Double Bucking ranges 
            pDnl2InlAlgorithm->SetSourceAndBuckRanges( parameterRangeNum, DCTM_DSRC_DIFF_MODE_FULL, 16 );

            // Define Flt Parameter -------------------1----------------------

            ////////////
            // Zero out the arrays
            for ( int i=1; i<=numComparePoints; i++ )
            {
                InlCompareErrorArray[i] = 0.0; 
                Dnl1CompareErrorArray[i] = 0.0;
                Dnl2CompareErrorArray[i] = 0.0;
            }

            // numCompareRamps is the number of times to step from -FS to +FS
            for ( int rampNum=1; rampNum<=numCompareRamps; rampNum++)
            {
                if ( HasUserRequestedReset()==true ) break;
                // Get 2^16-1 DNL Compare points 
                pInlDnlCompareErrorArray = pDnl2InlAlgorithm->GetINLDNLCompareErr( numComparePoints, numAverages, 0.000005 ); // numpoints, numsamples, secsettling

                // Post process the returned INLDNL compare measurement array into seperate INL and 2 DNL compare arrays
                stepV = (double)(2.0*maxRangeV[parameterRangeNum])/(double)(numComparePoints);
                for ( int i=1; i<=numComparePoints; i++ )
                {
                    InlCompareErrorArray[i] += pInlDnlCompareErrorArray[2*i-1]; // INL compare channels are set to the same voltage for all odd points measured M(1), M(2), ... M(n).
                    Dnl1CompareErrorArray[i] += pInlDnlCompareErrorArray[2*i] - pInlDnlCompareErrorArray[2*(i+1)-1] - 2*stepV; // DNL1 is the Source channel bucked against the DUT channel -- (M2 - M3 - IdealStepV).
                    Dnl2CompareErrorArray[i] += pInlDnlCompareErrorArray[2*i] - pInlDnlCompareErrorArray[2*i-1] - 2*stepV; // DNL2 is the DUT channel bucked against the Source channel -- (M2 - M1 - IdealStepV).
                }
                // Delete the array that is no longer used
                if ( pInlDnlCompareErrorArray!=NULL )
                {
                    delete [] pInlDnlCompareErrorArray ;pInlDnlCompareErrorArray=NULL;
                }

            }

            // Averge each point by the number of ramps
            for ( int i=1; i<=numComparePoints; i++ )
            {
                InlCompareErrorArray[i] /= numCompareRamps; 
                Dnl1CompareErrorArray[i] /= numCompareRamps;
                Dnl2CompareErrorArray[i] /= numCompareRamps;
            }
            ////////////

            if ( EnableDNL2INLDebugMode==true )
            {
                pPlot->SaveData( (char*)"/tmp/InlCompareErrorArray.dat", InlCompareErrorArray );
                snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error: Slot %d Chan %d Range %d, Averages = %d", Test_SlotNum, Test_ChanNum, parameterRangeNum, numAverages);
                pPlot->PlotData( Plot_DC_SourceLinearityCompare, "/tmp/InlCompareErrorArray.dat", plotDescription, "Points",1, InlCompareErrorArray[0], false, "Volts", -0.000044*10.0, +0.000044*10.0, false, "2 Chan INL Compare" );
            }

            pDnl2InlAlgorithm->EndpointAdjust( InlCompareErrorArray );
            //if( EnableDNL2INLDebugMode==true )
            {
                snprintf( fileNameString, sizeof(fileNameString), "/tmp/InlCompareErrorAdjustedArrayS%dC%dC%dR%dP%dRamps%d.dat", Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numComparePoints, numCompareRamps );
                pPlot->SaveData( (char*)fileNameString, InlCompareErrorArray );
                snprintf( plotDescription, sizeof(plotDescription), "INL Compare Adjusted Error: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps);
                pPlot->PlotData( Plot_DC_SourceLinearityCompare, fileNameString, plotDescription, "Points",1, InlCompareErrorArray[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Adjusted" );
            }

            // determine the worst case INL error in ppmFSR
            double InlCompareErrorworstcase=0.0;
            int InlComparePointworstcase=0;
            for ( int i=1; i<=InlCompareErrorArray[0]; i++ )
            {
                if ( fabs(InlCompareErrorArray[i]) > InlCompareErrorworstcase )
                {
                    InlCompareErrorworstcase = fabs(InlCompareErrorArray[i]);
                    InlComparePointworstcase = i;
                }

            }
            double InlCompareworstcasePPM = ( InlCompareErrorworstcase / (4.0*maxRangeV[parameterRangeNum]) ) * 1e6;  //ppmFSR  

            // Zoom in on worst case point location
            zoomPoint = InlComparePointworstcase;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i, Worst Point = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, zoomPoint, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareWorstCaseZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );

            // zoom at the beginning
            zoomPoint = 1;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareMultiZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );

            // zoom at the 1/4 point
            zoomPoint = numComparePoints/4;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareMultiZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );

            // zoom at the midpoint
            zoomPoint = numComparePoints/2;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareMultiZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );

            // zoom at the 3/4 point
            zoomPoint = numComparePoints*3/4;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareMultiZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );

            // zoom at the end
            zoomPoint = numComparePoints;
            startErrorArrayZoom = ZoomInArray( zoomPoint, InlCompareErrorArray, InlCompareErrorArrayZoom );
            pPlot->SaveData( (char*)"/tmp/InlCompareErrorAdjustedArrayZoom.dat", InlCompareErrorArrayZoom );
            snprintf( plotDescription, sizeof(plotDescription), "INL Compare Error Zoom Start = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
            pPlot->PlotData( Plot_DC_SourceLinearityCompareMultiZoom, "/tmp/InlCompareErrorAdjustedArrayZoom.dat", plotDescription, "Points", 1, InlCompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );


            // Define Flt Parameter -------------------1----------------------
            snprintf( descriptSuffix, sizeof(descriptSuffix), ",Point=%i,Msr%i,Src%i,Src%i,", InlComparePointworstcase, Test_ChanNum, Test_ChanNum, pDnl2InlAlgorithm->GetBuckChanNum() ); 
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_AL, parameterRangeNum, "", descriptSuffix, true );

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( InlCompareworstcasePPM, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Set up to break on worst case point
            if(UserSelected_SingleStepMode==true || UserSelected_BreakInTestNum>0)
            {
                pInlDnlCompareErrorArray = pDnl2InlAlgorithm->GetINLDNLCompareErr( numComparePoints, numAverages, 0.000005, InlComparePointworstcase, 1 ); // numpoints, numsamples, secsettling, setBreakTestPoint, breakInlDnl (1=BreakInl, 2=breakDnl)
                // Delete the array that is no longer used
                if ( pInlDnlCompareErrorArray!=NULL )
                {
                    delete [] pInlDnlCompareErrorArray ;pInlDnlCompareErrorArray=NULL;
                }
            }


            // Define Flt Parameter -------------------2----------------------

            // determine the worst case DNL error in ppmFSR
            double Dnl1CompareErrorworstcase=0.0;
            int Dnl1ComparePointworstcase=0;
            for ( int i=1; i<=Dnl1CompareErrorArray[0]; i++ )
            {
                if ( fabs(Dnl1CompareErrorArray[i]) > Dnl1CompareErrorworstcase )
                {
                    Dnl1CompareErrorworstcase = fabs(Dnl1CompareErrorArray[i]);
                    Dnl1ComparePointworstcase = i;
                }

            }
            double Dnl1CompareworstcasePPM = ( (Dnl1CompareErrorworstcase) / (4.0*maxRangeV[parameterRangeNum]) ) * 1e6;  //ppmFSR  

            if ( EnableDNL2INLDebugMode==true )
            {
                pPlot->SaveData( (char*)"/tmp/Dnl1CompareErrorArray.dat", Dnl1CompareErrorArray );
                snprintf( plotDescription, sizeof(plotDescription), "DNL1 Compare Error: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps);
                pPlot->PlotData( Plot_DC_SourceLinearityCompare, "/tmp/Dnl1CompareErrorArray.dat", plotDescription, "Points",1, Dnl1CompareErrorArray[0], false, "Volts", -0.000022*10.0, +0.000022*10.0, false, "2 Chan DNL1 Compare" );
            }

            // Zoom in on worst case point location
            if ( EnableDNL2INLDebugMode==true )
            {
                zoomPoint = Dnl1ComparePointworstcase;
                startErrorArrayZoom = ZoomInArray( zoomPoint, Dnl1CompareErrorArray, Dnl1CompareErrorArrayZoom );
                pPlot->SaveData( (char*)"/tmp/Dnl1CompareErrorArrayZoom.dat", Dnl1CompareErrorArrayZoom );
                snprintf( plotDescription, sizeof(plotDescription), "DNL1 Compare Error Zoom Start = %i, Worst Point = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, zoomPoint, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
                pPlot->PlotData( Plot_DC_SourceLinearityCompareWorstCaseZoom, "/tmp/Dnl1CompareErrorArrayZoom.dat", plotDescription, "Points", 1, Dnl1CompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );
            }

            // Define Flt Parameter -------------------2----------------------
            snprintf( descriptSuffix, sizeof(descriptSuffix), ",Point=%i,Msr%i,Src%i,Src%i,", Dnl1ComparePointworstcase, Test_ChanNum, Test_ChanNum, pDnl2InlAlgorithm->GetBuckChanNum() ); 
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_AD1L, parameterRangeNum, "", descriptSuffix, true );

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( Dnl1CompareworstcasePPM, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Set up to break on worst case point
            if(UserSelected_SingleStepMode==true || UserSelected_BreakInTestNum>0)
            {
                pInlDnlCompareErrorArray = pDnl2InlAlgorithm->GetINLDNLCompareErr( numComparePoints, numAverages, 0.000005, Dnl1ComparePointworstcase, 2 ); // numpoints, numsamples, secsettling, setBreakTestPoint, breakInlDnl (1=BreakInl, 2=breakDnl)
                // Delete the array that is no longer used
                if ( pInlDnlCompareErrorArray!=NULL )
                {
                    delete [] pInlDnlCompareErrorArray ;pInlDnlCompareErrorArray=NULL;
                }
            }

            // Define Flt Parameter -------------------3----------------------

            // determine the worst case DNL error in ppmFSR
            double Dnl2CompareErrorworstcase=0.0;
            int Dnl2ComparePointworstcase=0;
            for ( int i=1; i<=Dnl2CompareErrorArray[0]; i++ )
            {
                if ( fabs(Dnl2CompareErrorArray[i]) > Dnl2CompareErrorworstcase )
                {
                    Dnl2CompareErrorworstcase = fabs(Dnl2CompareErrorArray[i]);
                    Dnl2ComparePointworstcase = i;
                }

            }
            double Dnl2CompareworstcasePPM = ( (Dnl2CompareErrorworstcase) / (4.0*maxRangeV[parameterRangeNum]) ) * 1e6;  //ppmFSR  

            if ( EnableDNL2INLDebugMode==true )
            {
                pPlot->SaveData( (char*)"/tmp/Dnl2CompareErrorArray.dat", Dnl2CompareErrorArray );
                snprintf( plotDescription, sizeof(plotDescription), "DNL2 Compare Error: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps);
                pPlot->PlotData( Plot_DC_SourceLinearityCompare, "/tmp/Dnl2CompareErrorArray.dat", plotDescription, "Points",1, Dnl2CompareErrorArray[0], false, "Volts", -0.000022*10.0, +0.000022*10.0, false, "2 Chan DNL2 Compare" );
            }

            // Zoom in on worst case point location
            if ( EnableDNL2INLDebugMode==true )
            {
                zoomPoint = Dnl2ComparePointworstcase;
                startErrorArrayZoom = ZoomInArray( zoomPoint, Dnl2CompareErrorArray, Dnl2CompareErrorArrayZoom );
                pPlot->SaveData( (char*)"/tmp/Dnl2CompareErrorArrayZoom.dat", Dnl2CompareErrorArrayZoom );
                snprintf( plotDescription, sizeof(plotDescription), "DNL2 Compare Error Zoom Start = %i, Worst Point = %i: Slot %d Chan %d&%d Range %d, Averages = %d, Ramps = %i", startErrorArrayZoom, zoomPoint, Test_SlotNum, Test_ChanNum, Test_ChanNum+1, parameterRangeNum, numAverages, numCompareRamps );
                pPlot->PlotData( Plot_DC_SourceLinearityCompareWorstCaseZoom, "/tmp/Dnl2CompareErrorArrayZoom.dat", plotDescription, "Points", 1, Dnl2CompareErrorArrayZoom[0], false, "Volts", -0.000044*parameterRangeNum, +0.000044*parameterRangeNum, false, "2 Chan INL Compare Zoom" );
            }

            // Define Flt Parameter -------------------3----------------------
            snprintf( descriptSuffix, sizeof(descriptSuffix), ",Point=%i,Msr%i,Src%i,Src%i,", Dnl2ComparePointworstcase, Test_ChanNum, Test_ChanNum, pDnl2InlAlgorithm->GetBuckChanNum() ); 
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DS_AD2L, parameterRangeNum, "", descriptSuffix, true );

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( Dnl2CompareworstcasePPM, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            // Set up to break on worst case point
            if(UserSelected_SingleStepMode==true || UserSelected_BreakInTestNum>0)
            {
                pInlDnlCompareErrorArray = pDnl2InlAlgorithm->GetINLDNLCompareErr( numComparePoints, numAverages, 0.000005, Dnl2ComparePointworstcase, 2 ); // numpoints, numsamples, secsettling, setBreakTestPoint, breakInlDnl (1=BreakInl, 2=breakDnl)
                // Delete the array that is no longer used
                if ( pInlDnlCompareErrorArray!=NULL )
                {
                    delete [] pInlDnlCompareErrorArray ;pInlDnlCompareErrorArray=NULL;
                }
            }

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum

        pDlog->DataLogTestEnd(rtnBool);

        pConnections->DisconnectDCAll();

        // Return the Board to the Init Condition
        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 
        pDctmDriver->SetDefault( Test_SlotNum, pDnl2InlAlgorithm->GetBuckChanNum(), DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_SourceLinearityCompare() */

