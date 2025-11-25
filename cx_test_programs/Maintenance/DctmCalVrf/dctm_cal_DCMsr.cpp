//******************************************************************************
//
//  Module : dctm_cal_DCMsr.cxx
//  Purpose: Source file for dctm_cal    
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "dctm_cal.hxx"
#include "PhxXAdapterUtils.h"
#include "dmm/diag/DMMDiag.h"

extern bool g_sysPhx;
using UTL::DMMDIAG;

using namespace DCV;


//------------------------------------------------------------------------------
bool dctm_cal::DC_MeterMod1()
{ 
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result 
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char breakString[DCTM_INFO_STRING_LEN];

//    bool meterOverRange = false;
//    bool overrange[4]; 

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    double m1 = 0;  // DMM measurement 1
    double m2 = 0;  // DMM measurement 2
//    double m3 = 0;  // DMM measurement 3
    double oh = 0;  // Offset high
    double ol = 0;  // Offset Low
    double rh1 = 0; // Hi Meter reading 1 
    double rl1 = 0; // Lo Meter reading 1
    double rh2 = 0; // Hi Meter reading 2
    double rl2 = 0; // Lo Meter reading 2
    double Rh1=0.0;
    double Rh2=0.0;
    double Rl1=0.0;
    double Rl2=0.0;
    double M1=0.0;
    double M2=0.0;
    int numRamps;

    double gh  = 0; // Meter Hi Gain 
    double gl  = 0; // Meter Lo Gain 
                    
    double ch  = 0; // Meter Hi CommonMode 
    double cl  = 0; // Meter Lo CommonMode

    double HP3458A_Range;
    double DCSrcRange;
//    double offsetAdjhi;       //used to adjust the source to stop overloading the meter in 20mV range
//    double offsetAdjlo;       //used to adjust the source to stop overloading the meter in 20mV range
    double offsetAdj;

    double sourceV;
    double HP3458A_Val;              
    int numOfPoints=10;
    bool MeterOverRange = false;

//    const double meterCalOffsetLimits[]={0.000300,0.000800,0.000900,0.012};
//    const double meterCalCMRRLimits[]={0.0000300,0.0000150,0.0000300,0.000300};

//    const double meterOffsetLimits[]={0.000010,0.000015,0.000020,0.000150};
//    const double meterCMRRLimits[]={0.031627,0.070794,0.141353,1.778279};
//    const double meterGainLimits[]={75.0,25.0,25.0,25.0};

    // Characterization limits, need to re-visit ????
//    const double meterCharOffsetLimits[]={0.000015,0.000015,0.000025,0.000250};//{0.000020,0.000080,0.000120,0.001};
//    const double meterCharCMRRLimits[]={0.00000028,0.0000014,0.0000028,0.000158};

    const double testArrayValues[] = {0.015,0.090,0.180,10.0};
    //const double testArrayValues[] = {0.020,0.100,0.200,10.0};
    const double meterArrayValues[] = {0.020,0.100,0.200,10.0};


unsigned long long GainRelaysConfig =
            DCTM_CONN_RELAY_DMHP_DMLP |
            DCTM_CONN_RELAY_DMHD_DMLD | 
            DCTM_CONN_RELAY_DSLS_DMLP |
            DCTM_CONN_RELAY_DSHS_DMLD | 
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSDZ_GND  |
            DCTM_CONN_RELAY_HPMH_DSHS |
            DCTM_CONN_RELAY_HPML_DSLS |
            DCTM_CONN_RELAY_BRD_CAL_HPMH |
            DCTM_CONN_RELAY_BRD_CAL_HPML |
            DCTM_CONN_RELAY_BRD_3458A_FH|
            DCTM_CONN_RELAY_BRD_3458A_FL;


unsigned long long cmrrRelaysConfig =  
            DCTM_CONN_RELAY_DMHD_DMHP |
            DCTM_CONN_RELAY_DMLD_DMLP |
            DCTM_CONN_RELAY_DMHP_DMLP |
            DCTM_CONN_RELAY_DSHS_DMHP |
            DCTM_CONN_RELAY_DSDZ_GND  |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_HPMH_DSHS |
            DCTM_CONN_RELAY_BRD_CAL_HPMH |
            DCTM_CONN_RELAY_BRD_HPML_GND |
            DCTM_CONN_RELAY_BRD_3458A_FH|
            DCTM_CONN_RELAY_BRD_3458A_FL;




unsigned long long cmrrRelaysConfigVer = 
            DCTM_CONN_RELAY_DMHD_DMHP |
            DCTM_CONN_RELAY_DMLD_DMLP |
            DCTM_CONN_RELAY_DSLS_DMLP |
            DCTM_CONN_RELAY_DSHS_DMHP |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_DSDZ_GND  |
            DCTM_CONN_RELAY_HPMH_DSHS |
            DCTM_CONN_RELAY_BRD_CAL_HPMH |
            DCTM_CONN_RELAY_BRD_HPML_GND |
            DCTM_CONN_RELAY_BRD_3458A_FH|
            DCTM_CONN_RELAY_BRD_3458A_FL;
            


unsigned long long offsetRelaysConfig = 
            DCTM_CONN_RELAY_DMHD_DMLD |
            DCTM_CONN_RELAY_DMHD_DMHP |
            DCTM_CONN_RELAY_DMHP_DMLP |
            DCTM_CONN_RELAY_DMLD_DMLP |
            DCTM_CONN_RELAY_DMLP_GND  |
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSDZ_GND  ;

      //relay config For gain   
    unsigned long long  HiGainRelaysConfig =
            DCTM_CONN_RELAY_DMLD_DMLP |
            DCTM_CONN_RELAY_DMHP_DMLP |
            DCTM_CONN_RELAY_DSHS_DMHP |
            DCTM_CONN_RELAY_DSHS_DMLD |
            DCTM_CONN_RELAY_DSLS_DMHD |
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSDZ_GND  |
            DCTM_CONN_RELAY_HPMH_DMHD |
            DCTM_CONN_RELAY_HPML_DMLD |
            DCTM_CONN_RELAY_BRD_CAL_HPMH |
            DCTM_CONN_RELAY_BRD_CAL_HPML |
            DCTM_CONN_RELAY_BRD_3458A_FH|
            DCTM_CONN_RELAY_BRD_3458A_FL;
   //relay config For gain   
    unsigned long long LoGainRelaysConfig =
            DCTM_CONN_RELAY_DMHD_DMHP |
            DCTM_CONN_RELAY_DMHP_DMLP |
            DCTM_CONN_RELAY_DSLS_DMLP |
            DCTM_CONN_RELAY_DSLS_DMHD |
            DCTM_CONN_RELAY_DSHS_DMLD |
            DCTM_CONN_RELAY_DSHF_DSHS |
            DCTM_CONN_RELAY_DSLF_DSLS |
            DCTM_CONN_RELAY_DSDZ_GND  |
            DCTM_CONN_RELAY_HPMH_DSHS |
            DCTM_CONN_RELAY_HPML_DSLS |
            DCTM_CONN_RELAY_BRD_CAL_HPMH |
            DCTM_CONN_RELAY_BRD_CAL_HPML |
            DCTM_CONN_RELAY_BRD_3458A_FH|
            DCTM_CONN_RELAY_BRD_3458A_FL;



    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_Meter";
    pDlog->DefineTest( (char*)"DC_Meter", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );


    // Only execute selected tests
    if ( IsUserSelectedTest() )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();
        //Cal setup test code

        if ( ConnectionMode == BACKPLANEHCLB_MODE )
        {
             pConnections->disconnect_hclb_AllBus();
        }
		//Connect DVM
//		g_dcv_meter->ConnectDVMVoltage(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,
					true,//force_hi,
					false,//sense_hi,
					true,//force_low,
					false,//sense_low,
					false);


        for ( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
        {
            // Only execute selected ranges
            if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;

            //*********************************************************************************
            //**************                    Meter Offset                      *************
            //*********************************************************************************
            // --------1----------Meter Offset Cal Factors----------------------
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OHC, parameterRangeNum, "", ",", true );
            // Make sure Dctm Board is in the default state
            pDctmDriver->SetDCDefault(Test_SlotNum, Test_ChanNum); 

            switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
                    pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,offsetRelaysConfig);
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_OFFSET);
                break;
                default:
                    break;
                }
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR, 0.100, false, 1, 9 );  // 100mV range, don't reset, 10 NPLC,display digits
#endif
				Set_Meter_Config_Voltage_DC(0.100, false, 1, 9 );

                pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);

                sprintf(breakString,"Meter range is set to range %d\n",parameterRangeNum-1);
                //set the source
                pDlog->BreakWhenSelected(breakString);
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
                pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);
                sprintf(breakString,"Offset: Source Voltage is set to range %f\n",0.0);
                pDlog->BreakWhenSelected(breakString);

                // Calc offset 
                for ( int n=0 ; n<numOfPoints; n++) //number of measurements
                {
                    if ( HasUserRequestedReset()==true ) break;
                     MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&HP3458A_Val,&rh1,&rl1,0.0);
                     oh += rh1;
                     ol += rl1;
//printf("DCTM Meter offsets rh1 = %f   ,rh2  = %f\n",rh1,rl1);
                }
                oh = oh/numOfPoints;
                ol = ol/numOfPoints;

                sprintf(breakString,"Offset Data Read Back\nStable Source set to= %fV\nHigh DCTM Meter = %fV\nLow DCTM Meter=%fV\n",0.0,rh1,rl1);
                pDlog->BreakWhenSelected(breakString);

            // Dlog Parameter
            if ( ProgramMode==CAL_MODE )
            {
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OHCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( oh, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OLCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( ol, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;// Dlog Parameter

                // save Cal Factors
                pDctmCalibration->SetDCMsrOffset(Test_ChanNum,DCTM_DMSR_SIDE_HI,(DCTM_DMSR_RANGE)(parameterRangeNum-1),-oh);
                pDctmCalibration->SetDCMsrOffset(Test_ChanNum,DCTM_DMSR_SIDE_LO,(DCTM_DMSR_RANGE)(parameterRangeNum-1),-ol);    
            }
            if ( ProgramMode==VERIFY_MODE )
            {
                if (ConnectionMode == ONBOARD_MODE)
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OHVS, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( oh, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OLVS, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( ol, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                }
                else
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OHCS, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( oh, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_OLCS, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( ol, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                }               
            }//end of meter offset

            //*********************************************************************************
            //**********                 Get the Common Mode CAL factors                      ********
            //*********************************************************************************
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,10.0, false, 1, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
				Set_Meter_Config_Voltage_DC(10.0, false, 1, 9);
            if ( ProgramMode==CAL_MODE )
            {
                //-------2-----------Meter Common Mode Cal Factors----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHCF, parameterRangeNum, "", ",", true );
                pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum);
    
                pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,offsetRelaysConfig);
				if (!g_sysPhx) {
					pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
				} else {
					pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

    
                //Set the DC meter range
                pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,11.0); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);

                Rh1=0.0;
                Rh2=0.0;
                Rl1=0.0;
                Rl2=0.0;
                M1=0.0;
                M2=0.0;
                numRamps = 9;   // Number of ramps to average
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for (int ramp = 1; ramp <= numRamps; ramp++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //set the source common mode voltage to neg 90% of range     
                    sourceV = -10.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );
                    //Set the source common mode voltage to pos 10V     
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );
    
                    Rh1 += rh1;
                    Rh2 += rh2;
                    Rl1 += rl1;
                    Rl2 += rl2; 
                    M1 += m1;
                    M2 += m2;   
       
                }
                // Average the measurements
                Rh1 /= numRamps;
                Rh2 /= numRamps;    
                Rl1 /= numRamps;
                Rl2 /= numRamps;
                M1 /= numRamps;
                M2 /= numRamps;
    
                // Calc Common Mode Cal Factors
                ch = (Rh1-Rh2)/(M2-M1);
                cl = (Rl1-Rl2)/(M2-M1);
    
                pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
                StiIDriver::WaitWithSlotWrite(200, Test_SlotNum);
    
                // dlog Parameter
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( ch, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CLCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                // save Cal Factors
                pDctmCalibration->SetDCMsrCommonModeGain( Test_ChanNum,DCTM_DMSR_SIDE_HI,(DCTM_DMSR_RANGE)(parameterRangeNum-1),ch);  //TODO: Need to multiply cmrr cal factor by 2 to be applied properly
                pDctmCalibration->SetDCMsrCommonModeGain( Test_ChanNum,DCTM_DMSR_SIDE_LO,(DCTM_DMSR_RANGE)(parameterRangeNum-1),cl);  //TODO: Need to multiply cmrr cal factor by 2 to be applied properly
                
            }
                //*********************************************************************************
                //**********                 End of get Meter CM cal Factor                 *******
                //*********************************************************************************
 
                //*********************************************************************************
                //**********                     Verify DC Meter CMRR                      ********
                //*********************************************************************************
            if ( ProgramMode==VERIFY_MODE )
            {
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,10.0, false, 1, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
				Set_Meter_Config_Voltage_DC(10.0, false, 1, 9);

    
                //-------1-----------Meter Common Mode Verify with SS ----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVC, parameterRangeNum, "", ",", true );
                pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum);

                //high meter
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_OFFSET);
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_HI); 
                    break;
                default:
                    break;
                }
                //Set the DC meter range
                pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                DCSrcRange=10.0;
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);

                Rh1=0.0;
                Rh2=0.0;
                M1=0.0;
                M2=0.0;
                numRamps = 9;   // Number of ramps to average
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for (int ramp = 1; ramp <= numRamps; ramp++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //set the source common mode voltage to neg 90% of range     
                    sourceV = -10.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );
                    //Set the source common mode voltage to pos 10V     
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );
    
                    Rh1 += rh1;
                    Rh2 += rh2;
                    M1 += m1;
                    M2 += m2;   
                }
                // Average the measurements
                Rh1 /= numRamps;
                Rh2 /= numRamps;    
                M1 /= numRamps;
                M2 /= numRamps;
    
                // Calc Common Mode Cal Factors
                ch = (Rh1-Rh2)/(M2-M1);


                //low meter
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_HI);
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_LO); 
                    break;
                default:
                    break;
                }

                Rl1=0.0;
                Rl2=0.0;
                M1=0.0;
                M2=0.0;
                                //Source setup
                DCSrcRange=10.0;
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for (int ramp = 1; ramp <= numRamps; ramp++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //set the source common mode voltage to neg 90% of range     
                    sourceV = -10.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );
                    //Set the source common mode voltage to pos 10V     
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );
    
                    Rl1 += rl1;
                    Rl2 += rl2; 
                    M1 += m1;
                    M2 += m2;   
                }
                // Average the measurements
                Rl1 /= numRamps;
                Rl2 /= numRamps;
                M1 /= numRamps;
                M2 /= numRamps;
    
                // Calc Common Mode Cal Factors
                cl = (Rl1-Rl2)/(M2-M1);

                // Dlog Parameter
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVS, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( ch *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CLVS, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;




                //-------2-----------Meter Common Mode Verify with CM source ----------------------
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVC, parameterRangeNum, "", ",", true );
                //high meter
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_LO);
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_HI); 
                    break;
                default:
                    break;
                }
                DCSrcRange=10.0;
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0.0);

                Rh1=0.0;
                Rh2=0.0;
                M1=0.0;
                M2=0.0;
                numRamps = 9;   // Number of ramps to average
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for (int ramp = 1; ramp <= numRamps; ramp++)
                {
                    if ( HasUserRequestedReset()==true ) break;

                    //set the source common mode voltage to neg 90% of range     
                    sourceV = -10.0;
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );

                    //Set the source common mode voltage to pos 10V     
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,-sourceV);                    
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );
    
                    Rh1 += rh1;
                    Rh2 += rh2;
                    M1 += m1;
                    M2 += m2;   
       
                }
                // Average the measurements
                Rh1 /= numRamps;
                Rh2 /= numRamps;    
                M1 /= numRamps;
                M2 /= numRamps;
    
                // Calc Common Mode Cal Factors
                ch = (Rh1-Rh2)/(M2-M1);

                //low meter
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                    break;
                case SPECIALTY_MODE:
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_HI);
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE_LO); 
                    break;
                default:
                    break;
                }

                DCSrcRange=10.0;
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0.0);

                Rl1=0.0;
                Rl2=0.0;
                M1=0.0;
                M2=0.0;
                numRamps = 9;   // Number of ramps to average
				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for (int ramp = 1; ramp <= numRamps; ramp++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //Source setup 
                    //set the source common mode voltage to neg 90% of range     
                    sourceV = -10.0;
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );

                    //Set the source common mode voltage to pos 10V     
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,-sourceV);                    
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );
    
                    Rl1 += rl1;
                    Rl2 += rl2; 
                    M1 += m1;
                    M2 += m2;   
       
                }
                // Average the measurements
    
                Rl1 /= numRamps;
                Rl2 /= numRamps;
                M1 /= numRamps;
                M2 /= numRamps;


                // Calc Common Mode Cal Factors
                cl = (Rl1-Rl2)/(M2-M1);

                pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
                StiIDriver::WaitWithSlotWrite(200, Test_SlotNum);

                // Dlog Parameter
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVC, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( ch *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CLVC, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            

                //Verify CM cal factor full diff (most common customer configuration)
                if (ConnectionMode==ONBOARD_MODE )
                {
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVD, parameterRangeNum, "", ",", true );
                    //high meter

                    pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum);
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfigVer);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfigVer & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

                    DCSrcRange=10.0;
                    pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);
                    pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);

                    Rl1=0.0;
                    Rl2=0.0;
                    Rh1=0.0;
                    Rh2=0.0;
                    M1=0.0;
                    M2=0.0;
                    numRamps = 9;   // Number of ramps to average
					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                    for (int ramp = 1; ramp <= numRamps; ramp++)
                    {
                        if ( HasUserRequestedReset()==true ) break;

                        //set the source common mode voltage to neg 90% of range     
                        sourceV = -10.0;
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                        pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );

                        //Set the source common mode voltage to pos 10V     
                        pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,-sourceV);                    
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                        pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );

                        Rl1 += rl1;
                        Rl2 += rl2;
                        Rh1 += rh1;
                        Rh2 += rh2;
                        M1 += m1;
                        M2 += m2;   

                    }
                    // Average the measurements
                    Rl1 /= numRamps;
                    Rl2 /= numRamps;
                    Rh1 /= numRamps;
                    Rh2 /= numRamps;    
                    M1 /= numRamps;
                    M2 /= numRamps;

                    // Calc Common Mode Cal Factors
                    ch = (Rh1-Rh2)/(M2-M1);
                    cl = (Rl1-Rl2)/(M2-M1);



                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( ch *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVD, parameterRangeNum, "", ",", true );
                    rtnBool &= dlgBool;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CLVD, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;




                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVCM, parameterRangeNum, "", ",", true );
                    //high meter

                    pDctmDriver->SetDCDefault( Test_SlotNum, Test_ChanNum);
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfigVer);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfigVer & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

                    DCSrcRange=10.0;
                    pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                    pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);
                    pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0.0);
                    pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);

                    Rl1=0.0;
                    Rl2=0.0;
                    Rh1=0.0;
                    Rh2=0.0;
                    M1=0.0;
                    M2=0.0;
                    numRamps = 9;   // Number of ramps to average
					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                    for (int ramp = 1; ramp <= numRamps; ramp++)
                    {
                        if ( HasUserRequestedReset()==true ) break;

                        //set the source common mode voltage to neg 90% of range     
                        sourceV = -10.0;
                        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                        pDlog->BreakWhenSelected( (char*)"Source set to %fV\n,HP3458A = %fv\nHi Meter = %fV\nLow Meter = %fV",sourceV,m1,rh1,rl1 );

                        //Set the source common mode voltage to pos 10V     
                        pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,-sourceV);                    
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                        pDlog->BreakWhenSelected( (char*)"Source set to %fV\nHP3458A = %fV\nHi Meter = %fV\nLow Meter = %fV\n",sourceV,m2,rh2,rl2 );

                        Rl1 += rl1;
                        Rl2 += rl2;
                        Rh1 += rh1;
                        Rh2 += rh2;
                        M1 += m1;
                        M2 += m2;   

                    }
                    // Average the measurements
                    Rl1 /= numRamps;
                    Rl2 /= numRamps;
                    Rh1 /= numRamps;
                    Rh2 /= numRamps;    
                    M1 /= numRamps;
                    M2 /= numRamps;

                    // Calc Common Mode Cal Factors
                    ch = (Rh1-Rh2)/(M2-M1);
                    cl = (Rl1-Rl2)/(M2-M1);

//printf(" Hp meter expected -10.0V\t Measured = %f\n",M1);
//printf(" Hp meter expected 10.0V\t Measured = %f\n",M2);

                    // Dlog Parameter
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CHVCM, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( ch *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_CLVCM, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cl *1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;


                }//end of if onboard mode



            }//end of if vrify


            //*********************************************************************************
            //**************                    Meter Gains Single pass          **************
            //*********************************************************************************
            // --------3----------Meter Gain Cal Factors----------------------
            
            if ( ProgramMode==CAL_MODE )
            {
                // Dlog Parameter
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GHCF, parameterRangeNum, "", ",", true );
                pDctmDriver->SetDCDefault(Test_SlotNum, Test_ChanNum);

                switch ( parameterRangeNum )
                {
                case 1: HP3458A_Range = 0.1;     DCSrcRange = 1.375; break;
                case 2: HP3458A_Range = 1.0;     DCSrcRange = 1.375; break;
                case 3: HP3458A_Range = 1.0;     DCSrcRange = 1.375; break;
                case 4: HP3458A_Range = 10.0;   DCSrcRange = 11.0;  break;
                default:HP3458A_Range= 10.0;    DCSrcRange = 11.0;  break;
                }
                //Setup the source
                DCSrcRange=11.0;
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
					} else {
						pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE);
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI);
                    break;
                default:
                    break;
                }         
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, 1, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, 1, 9);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&offsetAdj,&rl1,0.0);

                if (fabs(offsetAdj) > 0.010)
                {
                    dlogF.printf("***DEBUG***     Source-meter offset too large, &fV\n", offsetAdj);
                    dlogF.printf("***DEBUG***     Source-meter offset set = 0.00V\n");
                    offsetAdj =0.00;
                }

                if (ConnectionMode == ONBOARD_MODE)
                    offsetAdj = -offsetAdj;
                //*******   get the data   *******
                gh=0.0;
                gl=0.0;

				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                {
                    //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                    //sourceV = (testArrayValues[parameterRangeNum-1] - offsetAdj);
                    sourceV = testArrayValues[parameterRangeNum-1];
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,& rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                    //***************  Negetive side  ********************
                    //sourceV = -(testArrayValues[parameterRangeNum-1]+offsetAdj);
                    sourceV = -testArrayValues[parameterRangeNum-1];
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);

                    gh = gh + (m2-m1)/(rh2-rh1);
                    gl = gl + (m2-m1)/(rl2-rl1);

                //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\n",rh1,rh2,offsetAdj);
                //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",m1,m2,testArrayValues[parameterRangeNum-1]);
                }

                // Calc Gain differential 
                gh = gh/numOfPoints;
                gl = gl/numOfPoints;
                sprintf(breakString,"***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\nHP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",rh1,rh2,offsetAdj,m1,m2,testArrayValues[parameterRangeNum-1]);
                pDlog->BreakWhenSelected(breakString);


                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GHCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( gh, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GLCF, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( gl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                // save Cal Factors
                pDctmCalibration->SetDCMsrGain( Test_ChanNum,DCTM_DMSR_SIDE_HI,(DCTM_DMSR_RANGE) (parameterRangeNum-1),gh);
                pDctmCalibration->SetDCMsrGain( Test_ChanNum,DCTM_DMSR_SIDE_LO,(DCTM_DMSR_RANGE)(parameterRangeNum-1),gl);
            }

            if ( ProgramMode==VERIFY_MODE )
            {                    
                switch ( parameterRangeNum )
                {
                case 1: HP3458A_Range = 0.1;     DCSrcRange = 1.375; break;
                case 2: HP3458A_Range = 1.0;     DCSrcRange = 1.375; break;
                case 3: HP3458A_Range = 1.0;     DCSrcRange = 1.375; break;
                case 4: HP3458A_Range = 10.0;   DCSrcRange = 11.0;  break;
                default:HP3458A_Range= 10.0;    DCSrcRange = 11.0;  break;
                }
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, 1, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, 1, 9);

                if (ConnectionMode==ONBOARD_MODE)
                {
                
                    pDctmDriver->SetDCDefault(Test_SlotNum, Test_ChanNum);
                    pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);
                    pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                                // Set source output back to 0V
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
                    pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);
    
                    switch ( ConnectionMode )
                    {
                    case ONBOARD_MODE:
						if (!g_sysPhx) {
							pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
						} else {
							pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI);
                        break;
                    default:
                        break;
                    }         
    
    
    
                    //****************** verify Psuedo diff mode ***************************
                    pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_PSEUDO);
                    gh=0.0;
					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                    for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                    {
                        //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                        sourceV = testArrayValues[parameterRangeNum-1];
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,& rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                        //***************  Negetive side  ********************
                        sourceV = -testArrayValues[parameterRangeNum-1];
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
  
                        gh = gh + (m2-m1)/(rh2-rh1);
                    //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\n",rh1,rh2,offsetAdj);
                    //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",m1,m2,testArrayValues[parameterRangeNum-1]);
                    }
                    // Calc Gain 
                    gh = gh/numOfPoints;
    
                    //LOW SIDE
                    switch ( ConnectionMode )
                    {
                        case ONBOARD_MODE:
							if (!g_sysPhx) {
								pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
							} else {
								pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                        pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI);
                        pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO);
                            break;
                        default:
                            break;
                    }       
    
    
                    gl=0.0;
					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                    for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                    {
                        //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                        sourceV = testArrayValues[parameterRangeNum-1];
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,& rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                        //***************  Negetive side  ********************
                        sourceV = -testArrayValues[parameterRangeNum-1];
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);

                        gl = gl + (m2-m1)/(rl2-rl1);

                    //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\n",rh1,rh2,offsetAdj);
                    //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",m1,m2,testArrayValues[parameterRangeNum-1]);
                    }
                    // Calc Gain 
                    gl = gl/numOfPoints;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GHVP, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( (1.0-gh)*1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GLVP, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( (1.0-gl)*1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;


                }//end of if onboard



                pDctmDriver->SetDCDefault(Test_SlotNum, Test_ChanNum);
                pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,meterArrayValues[parameterRangeNum-1]);
                pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange); 
                            // Set source output back to 0V
                pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
                pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI);
                    break;
                default:
                    break;
                }
                    
                //verify full diff mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                gh=0.0;

				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                {
                    //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                    sourceV = testArrayValues[parameterRangeNum-1]/2.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,& rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                    //***************  Negetive side  ********************
                    sourceV = -testArrayValues[parameterRangeNum-1]/2.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    
                    gh = gh + (m2-m1)/(rh2-rh1);

                //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\n",rh1,rh2,offsetAdj);
                //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",m1,m2,testArrayValues[parameterRangeNum-1]);
                }

                // Calc Gain 
                gh = gh/numOfPoints;
            
                switch ( ConnectionMode )
                {
                case ONBOARD_MODE:
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI);
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO);
                    break;
                default:
                    break;
                }       

                //verify full diff mode
                pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,   DCTM_DSRC_DIFF_MODE_FULL);
                gl=0.0;

				pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                {
                    //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                    sourceV = testArrayValues[parameterRangeNum-1]/2.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,& rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                    //***************  Negetive side  ********************
                    sourceV = -testArrayValues[parameterRangeNum-1]/2.0;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);

                    gl = gl + (m2-m1)/(rl2-rl1);

                //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f    OffsetAdj     = %f\n",rh1,rh2,offsetAdj);
                //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f    Source Target = %f\n",m1,m2,testArrayValues[parameterRangeNum-1]);
                }
                // Calc Gain 
                gl = gl/numOfPoints;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GHVD, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( (1.0-gh)*1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GLVD, parameterRangeNum, "", ",", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( (1.0-gl)*1000000, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;


                if (ConnectionMode==BACKPLANEHCLB_MODE)
                   //check combined meter in backplane verify only
                {

                    pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO);
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_COMBINED);

					pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
                    gl=0.0;
                    for ( int n=0 ; n<numOfPoints; n++)//number 0f gain points to average adjust gain divider below
                    {
                        //***************  Positive side  ********************  //negeted offset addjust for off board connection compatibility
                        sourceV = testArrayValues[parameterRangeNum-1]/2.0;
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rl1,0.0);//sample, HP Reading,Hi DCTM Meter.Low DCTM Meter
                        //***************  Negetive side  ********************
                        sourceV = -testArrayValues[parameterRangeNum-1]/2.0;
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, sourceV);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rl2,0.0);
    
                        gl = gl + (m2-m1)/(rl2-rl1);
                    }
                    //printf("r1 = %f\tm1 = %f\tr2 = %f\tm2 = %f\n",rl1,m1,rl2,m2);
                    // Calc Gain 
                    gl = gl/numOfPoints;
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_GVCOM, parameterRangeNum, "", ",", true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( (1.0-gl)*1000000, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;                   
                }

            }//end of Gain verify mode


            // Set source output back to 0V
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, 0.0);
            pDctmDriver->SetDCSrcOffset (Test_SlotNum, Test_ChanNum, 0.0);

            switch ( ConnectionMode )
            {
            case ONBOARD_MODE:
                pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,offsetRelaysConfig);
				if (!g_sysPhx) {
					pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig);
				} else {
					pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,cmrrRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
				if (!g_sysPhx) {
                pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,HiGainRelaysConfig);
				} else {
					pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,HiGainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
				if (!g_sysPhx) {
                pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,LoGainRelaysConfig);
				} else {
					pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,LoGainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_OFFSET);
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_COMMODE); 
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI); 
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO);
                break;
            default:
                break;
            }          
			pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
        }// for parameterRangeNum
        if (MeterOverRange==true)
        { 
            pDlog->DefineParameter((char*)"DM_OR", 5,false,passfail,(char*)"Meter Over Range",(char*)"TBD");
            dlgBool = pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
            rtnBool &= dlgBool;
        }

        pDlog->DataLogTestEnd(rtnBool);


        //Return the Board to the Init Condition
        if (ConnectionMode == ONBOARD_MODE)
            pConnections->DisconnectDCAll();
        else
        {
            pConnections->DisconnectDCAll();
            if ( ConnectionMode == BACKPLANEHCLB_MODE )
                pConnections->disconnect_hclb_AllBus();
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
        pDctmDriver->SetDCDefault(Test_SlotNum, Test_ChanNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_MeterMod1() */ 
//------------------------------------------------------------------------------
// Method: 			DC_MeterAndSourceLinearity
// Description:		Verifies the DC Meter and DC Source combination
//                  Parameters:
//                      -Meter Diff Multi-Point Linearity Accuracy Verify
//                      -Meter Pseudo-Diff Multi-Point Linearity Accuracy Verify
// Preconditions:	SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Meter
// Inputs:          None
// Return:          true = all parameters pass
//                  false = a parameters failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DC_MeterAndSourceLinearity()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    bool MeterOverRange = false;
//    bool overrange[4]; 
//    char mtrErrStr[1024];
//    const char* overLoadStr[4] = {"High+", "High-", "Low+", "Low-"};

//    double DCTM_ReadValue[100];     
    double m1 = 0;  // DMM measurement 1
    double m2 = 0;  // DMM measurement 2
    double m3 = 0;  // DMM measurement 3
    double r1 = 0; // Meter reading 1 
    double r2 = 0; // Meter reading 2
    double r3 = 0; // Meter reading 3
    double dl = 0;  // Meter Differential Linearity Accuracy
    double dlworstcase=0.0; // differntial linearity worstcase
    int measAvgNum = 9;// TODO: change back to 9; // mumber of 3 measurement to average for each linearity point
    double mLastEndPoint=0; // last end point measurement with HP meter used in linearity calculation
    double rLastEndPoint=0; // last end point measurement with dctm meter used in linearity calculation
    double mLastTestPoint=0; // last Test point measurement with HP meter used in linearity calculation
    double rLastTestPoint=0; // last Test point measurement with dctm meter used in linearity calculation
    bool isGoingUp=false; // used in linearity calculation to determine which way the ramp is going


    double NPLC; //number of power Line cycles
    double testVoltage;
    int drivingChannel = 1; // need to initialize to valid channel
//    double beforeDelay;                                            
//    double betweenDelay;
 //   double measureWait;
//    int noToAverage;                     
//    int noofPoints;  //number of averages to take

//    FILE * pFile1;
    EV_String filename ="";

//    int NoofSamplePoints=100;
//    double maxMeterValue=5.0;
//    double minMeterValue=-5.0;

//    double maxNumLinPoints = 0; // maximum number of Linearity points to measure
//    double point = 0; // linearity point index variable = 1 to maxNumLinPoints
//    double maxRangeV[4] = { +0.020, +0.100, +0.200, +11.0};  // Maximum Range Voltage is 1/2 Fullscale Range
//    double MsrRange;
//    double maxSrcVal;
    double HP3458A_Range;
    double DCSrcRange;
    const double DCSrcRangeArray[]={1.375,2.75,5.5,11.0};
//    const double testArrayFactors[]= {0.9,0.7,0.5,0.3,0.1,0.0,-0.1,-0.3,-0.5,-0.7,-0.9};
//    const double INLLimitsFD[]= {2.3, 1.7, 1.1, 2.1};
//    const double INLLimitsPD[]= {3.4, 2.3, 1.3, 1.5};
    char descriptSuffix[200];

    //relay config for channel under test           
    unsigned long long testChannelConnections =  
    DCTM_CONN_RELAY_DSHS_DMHP   |
    DCTM_CONN_RELAY_DSLS_DMLP   |              
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSDZ_GND    |
    DCTM_CONN_RELAY_HPMH_DMHD   |
    DCTM_CONN_RELAY_HPML_DMLD   |
    DCTM_CONN_RELAY_BRD_CAL_HPMH |
    DCTM_CONN_RELAY_BRD_CAL_HPML |
    DCTM_CONN_RELAY_BRD_3458A_FH|
    DCTM_CONN_RELAY_BRD_3458A_FL;

    //Use another channel as the DUT
    unsigned long long drivingChannelConnections =  
    DCTM_CONN_RELAY_HPMH_DSHS   | 
    DCTM_CONN_RELAY_HPML_DSLS   |
    DCTM_CONN_RELAY_DSHF_DSHS   |
    DCTM_CONN_RELAY_DSLF_DSLS   |
    DCTM_CONN_RELAY_DSDZ_GND;

    // Perform only in the CAL_MODE
    if( ProgramMode != VERIFY_MODE )
        return( rtnBool );

    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_MeterAndSourceLinearity";
    pDlog->DefineTest( (char*)"DC_MeterAndSourceLinearity", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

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


//*********************************************************************************
//*******          Start Meter(100mV) & Source(All Ranges) INL               *******
//*********************************************************************************
//*********************************************************************************

        //EnableDCMeterAndSourceLinearityExtendedTests=false; //TODO: Put back in TestTool - somehow it was removed

        for ( parameterRangeNum=1; parameterRangeNum<5; parameterRangeNum++)
        {
            dlworstcase=0;
            if ( ( IsUserSelectedRange( parameterRangeNum )==false ) ||  ( EnableDCMeterAndSourceLinearityExtendedTests==false && parameterRangeNum!=4 ) ) continue;

                DCSrcRange =DCSrcRangeArray[parameterRangeNum-1]; 
            //set the driving channel
            if (Test_ChanNum == 4)
                drivingChannel = 1;
            else
                drivingChannel=Test_ChanNum+1;
            //Set the connection OnBoard, Specialty or Backplane
            switch ( ConnectionMode )
            {
            case ONBOARD_MODE:
                pDctmDriver->SetDefault( Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
				if (!g_sysPhx) {
                pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,testChannelConnections);
				} else {
					pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,testChannelConnections & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

                pDctmDriver->ConnectDC(Test_SlotNum,drivingChannel,drivingChannelConnections);
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                break;
            case SPECIALTY_MODE:
                break;
            case BACKPLANE_MODE:
                break;
            case BACKPLANEHCLB_MODE:
         	pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_LINEARITY_TESTCHAN); 
         	pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_LINEARITY_DRIVECHAN); 
                break;
            default:
                break;
            }
            if (parameterRangeNum < 4)
                HP3458A_Range = 10.00;
            else  
                HP3458A_Range = 100.00;

            //Configure HP3458A
            NPLC=1; 
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );  // 10V range, reset,NumPowerLineCycles,display digits
#endif
				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9);


            //*********            Full diff            *********
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, drivingChannel,0);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, drivingChannel, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange(Test_SlotNum, drivingChannel,DCSrcRange);
            //Set tne Meter measure range to 100mV
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, 0.100);
            dlworstcase=0;
            int max_m = 10;

            // Do if EnableDCMeterAndSourceLinearityExtendedTests is true
            if(EnableDCMeterAndSourceLinearityExtendedTests)
            {
                // Turn OFF Auto Zero mode
                //pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF");  // or ONCE?
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");  // AZERO OFF needs to be the first command in this sequence
#endif
				//g_dcv_meter->send_meter_command("AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");// AZERO OFF needs to be the first command in this sequence
				DMMDIAG.WriteString(Dmm_Pin, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n");

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Set and Measure to the first end points
                pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -DCSrcRange);
                pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, -DCSrcRange);
                pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
                isGoingUp = true;

                for( int m=-max_m ; m< max_m+1; m++)
                {
                    // Improve the linearity measurement repeatability by averaging multiple readings
                    m1=0.0;
                    m2=0.0;
                    m3=0.0;
                    r1=0.0;
                    r2=0.0;
                    r3=0.0;
                    for( int measNum=1; measNum<=measAvgNum; measNum++)
                    {
                        if ( HasUserRequestedReset()==true ) break;
                        // remember the last endpoint
                        if( isGoingUp==true )
                        {
                            m1 += mLastEndPoint;
                            r1 += rLastEndPoint;
                        }
                        else
                        {
                            m3 += mLastEndPoint;
                            r3 += rLastEndPoint;
                        }

                        testVoltage = (double)m/(double)max_m*DCSrcRange;
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage);
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, testVoltage);
                        pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastTestPoint,&rLastTestPoint,0.0);
                        m2 += mLastTestPoint;
                        r2 += rLastTestPoint;
                        pDlog->BreakWhenSelected( (char*)"Differential DC Source set to %f and measured with DCTM = %fV, DMM = %fV", testVoltage, rLastTestPoint, mLastTestPoint );

                        if( isGoingUp==true )
                        {
                            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, DCSrcRange);
                            pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, DCSrcRange);
                            pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                            MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
                            m3 += mLastEndPoint;
                            r3 += rLastEndPoint;
                            isGoingUp=false;
                        }
                        else // isGoingUp==false
                        {
                            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -DCSrcRange);
                            pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, -DCSrcRange);
                            pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                            MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
                            m1 += mLastEndPoint;
                            r1 += rLastEndPoint;
                            isGoingUp = true;
                        }
                    } //for( int measNum=
                    m1 /= measAvgNum; 
                    m2 /= measAvgNum; 
                    m3 /= measAvgNum; 
                    r1 /= measAvgNum; 
                    r2 /= measAvgNum; 
                    r3 /= measAvgNum; 

                    // Calc Linearity
                    dl = ((r2-r1)/(r3-r1) - (m2-m1)/(m3-m1))*1000000 ;
                    // keep track of the worst case dhl and dll
                    if( fabs( dl) > dlworstcase )
                        dlworstcase = fabs(dl);

                    snprintf( descriptSuffix, sizeof(descriptSuffix), ",Pnt%i,", m+max_m+1 ); 
                    pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_DL, parameterRangeNum, "", descriptSuffix, true );
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    // Check each time through the loop to determine if the user has pressed Reset
                    if ( HasUserRequestedReset()==true ) break;

                }//end for( int m=-max_m testvoltages

                // Turn back ON Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
                pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO ON");  // or ONCE?
#endif
				//g_dcv_meter->send_meter_command("AZERO ON");
				DMMDIAG.WriteString(Dmm_Pin, "AZERO ON\n");

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Data log the worst cas dl
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_DLW, parameterRangeNum, "", "", true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlworstcase, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            } // if(EnableDCMeterAndSourceLinearityExtendedTests)
       
            //**************        Pseudo Diff    *******************************
            HP3458A_Range = 10.00;
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );               
#endif
			Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, drivingChannel, DCTM_DSRC_DIFF_MODE_PSEUDO);
            dlworstcase=0;

            // Turn OFF Auto Zero mode
            //pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF");  // or ONCE?
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");  // AZERO OFF needs to be the first command in this sequence
#endif
			//g_dcv_meter->send_meter_command("AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1,SYN");// AZERO OFF needs to be the first command in this sequence
			DMMDIAG.WriteString(Dmm_Pin, "AZERO OFF; TARM AUTO; TRIG SYN; NRDGS 1, AUTO\n");
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Set and Measure to the first end points
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -DCSrcRange);
            pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, -DCSrcRange);
            pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
            MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
            isGoingUp = true;

            for( int m=-max_m ; m< max_m+1; m++)
            {
                // Improve the linearity measurement repeatability by averaging multiple readings
                m1=0.0;
                m2=0.0;
                m3=0.0;
                r1=0.0;
                r2=0.0;
                r3=0.0;
                for( int measNum=1; measNum<=measAvgNum; measNum++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    // remember the last endpoint
                    if( isGoingUp==true )
                    {
                        m1 += mLastEndPoint;
                        r1 += rLastEndPoint;
                    }
                    else
                    {
                        m3 += mLastEndPoint;
                        r3 += rLastEndPoint;
                    }
 
                    testVoltage = (double)m/(double)max_m*DCSrcRange;
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage);
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, testVoltage);
                    pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastTestPoint,&rLastTestPoint,0.0);
                    m2 += mLastTestPoint;
                    r2 += rLastTestPoint;
                    pDlog->BreakWhenSelected( (char*)"Pseudo-Differential DC Source set to %f and measured with DCTM = %fV, DMM = %fV", testVoltage, rLastTestPoint, mLastTestPoint );
 
                    if( isGoingUp==true )
                    {
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, DCSrcRange);
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, DCSrcRange);
                        pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
                        m3 += mLastEndPoint;
                        r3 += rLastEndPoint;
                        isGoingUp=false;
                    }
                    else // isGoingUp==false
                    {
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -DCSrcRange);
                        pDctmDriver->SetDCSrcOutput (Test_SlotNum, drivingChannel, -DCSrcRange);
                        pDctmDriver->WaitWithSlotWrite(10000, Test_SlotNum);
                        MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&mLastEndPoint,&rLastEndPoint,0.0);
                        m1 += mLastEndPoint;
                        r1 += rLastEndPoint;
                        isGoingUp = true;
                    }
                } //for( int measNum=
                m1 /= measAvgNum; 
                m2 /= measAvgNum; 
                m3 /= measAvgNum; 
                r1 /= measAvgNum; 
                r2 /= measAvgNum; 
                r3 /= measAvgNum; 

                // Calc Linearity
                dl = ((r2-r1)/(r3-r1) - (m2-m1)/(m3-m1))*1000000 ;

                // keep track of the worst case dhl and dll
                if( fabs( dl) > dlworstcase )
                    dlworstcase = fabs(dl);

                snprintf( descriptSuffix, sizeof(descriptSuffix), ",Pnt%i,", m+max_m+1 ); 
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_PL, parameterRangeNum, "", descriptSuffix, true );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
                // keep track of the worst case dhl and dll
                if( fabs( dl) > dlworstcase )
                    dlworstcase = fabs(dl);
            }//end for testvoltages
            // Check each time through the loop to determine if the user has pressed Reset
            if ( HasUserRequestedReset()==true ) break;
    
            // Turn back ON Auto Zero mode
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO ON");  // or ONCE?
#endif
			//g_dcv_meter->send_meter_command("AZERO ON");
			DMMDIAG.WriteString(Dmm_Pin, "AZERO ON\n");
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Data log the worst cas dl
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_PLW, parameterRangeNum, "", "", true );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
            //end pseudo Diff
    
        }//range loop 
//*********************************************************************************
//*******              End Meter(100mV) & Source(All Ranges) INL            ********
//*********************************************************************************
//*********************************************************************************
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}

        if (MeterOverRange == true)
        {
             pDlog->DefineParameter((char*)"DM_OR", 0, false, passfail, (char*)"Meter Over Range",(char*)"TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
             rtnBool &= dlgBool;
        }   
        pDlog->DataLogTestEnd(rtnBool);
    } // end if( IsUserSelectedTest() )
 
    // Return the Board to the Init Condition
    if ( !(ConnectionMode == ONBOARD_MODE) ) 
    {
         pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_LINEARITY_TESTCHAN); 
         pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_LINEARITY_DRIVECHAN); 
    }

    pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 
    pDctmDriver->SetDefault( Test_SlotNum, drivingChannel,DCTM_STAGE_DC); 

    return( rtnBool );
} // dctm_cal::DC_MeterAndSourceLinearity() */
 
//------------------------------------------------------------------------------
// Method: 			DC_MeterLinearity of the Meter Only
// Description:		Performs INL at multiple points and compared to HP3458A
//                   
// Preconditions:	OpVars and TestToolVars
//
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::DC_MeterLinearity()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakString[DCTM_INFO_STRING_LEN];
    char paramSuffix[100];
    char descriptPrefix[200];

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    bool MeterOverRange = false;
    int NoofSamplePoints=100;
    double m1 = 0;  // DMM measurement 1
    double m2 = 0;  // DMM measurement 2
    double m3 = 0;  // DMM measurement 3
    double rh1 = 0; // Meter reading 1 
    double rh2 = 0; // Meter reading 2
    double rh3 = 0; // Meter reading 3
    double dhl = 0;  // High Meter Linearity Accuracy
    double rl1 = 0; // Meter reading 1 
    double rl2 = 0; // Meter reading 2
    double rl3 = 0; // Meter reading 3
    double dll = 0; // High Meter  Linearity Accuracy
    double dhlworstcase=0.0;
    double dllworstcase=0.0;
    double NPLC; //number of power Line cycles
    double testVoltage;
    
    double MsrRange;
    double HP3458A_Range;
    double DCSrcRange;
    double offsetAdj;
//    const double testArrayFactors[]= {0.9,0.7,0.5,0.3,0.1,0.0,-0.1,-0.3,-0.5,-0.7,-0.9};
    const double INLLimits[]= {65.0,15.0,12.0,12.0};
    const double maxRangeV[4] = { +0.015, +0.100, +0.200, +10.0};  // Maximum Range Voltage is 1/2 Fullscale Range


unsigned long long GainRelaysConfig =
    DCTM_CONN_RELAY_DMHP_DMLP   |              
        DCTM_CONN_RELAY_DMHD_DMLD | 
        DCTM_CONN_RELAY_DSLS_DMLP |
        DCTM_CONN_RELAY_DSHS_DMLD | 
        DCTM_CONN_RELAY_DSHF_DSHS |
        DCTM_CONN_RELAY_DSLF_DSLS |
        DCTM_CONN_RELAY_DSDZ_GND  |
        DCTM_CONN_RELAY_HPMH_DSHS |
        DCTM_CONN_RELAY_HPML_DSLS |
        DCTM_CONN_RELAY_BRD_CAL_HPMH |
        DCTM_CONN_RELAY_BRD_CAL_HPML |
        DCTM_CONN_RELAY_BRD_3458A_FH|
        DCTM_CONN_RELAY_BRD_3458A_FL;

    //relay config For gain   
//    unsigned long long  HiMeterRelaysConfig =
//        DCTM_CONN_RELAY_DMLD_DMLP |
//        DCTM_CONN_RELAY_DMHP_DMLP |
//        DCTM_CONN_RELAY_DSHS_DMHP |
//        DCTM_CONN_RELAY_DSHS_DMLD |
//        DCTM_CONN_RELAY_DSLS_DMHD |
//        DCTM_CONN_RELAY_DSHF_DSHS |
//        DCTM_CONN_RELAY_DSLF_DSLS |
//        DCTM_CONN_RELAY_DSDZ_GND  |
//        DCTM_CONN_RELAY_HPMH_DSHS |
//        DCTM_CONN_RELAY_HPML_DSLS |
//        DCTM_CONN_RELAY_BRD_CAL_HPMH |
//        DCTM_CONN_RELAY_BRD_CAL_HPML |
//        DCTM_CONN_RELAY_BRD_3458A_FH|
//        DCTM_CONN_RELAY_BRD_3458A_FL;
   //relay config For gain   
//    unsigned long long LoMeterRelaysConfig =
//
//        DCTM_CONN_RELAY_DMHD_DMHP |
//        DCTM_CONN_RELAY_DMHP_DMLP |
//        DCTM_CONN_RELAY_DSLS_DMLP |
//        DCTM_CONN_RELAY_DSHS_DMLD |
 //       DCTM_CONN_RELAY_DSHF_DSHS |
//        DCTM_CONN_RELAY_DSLF_DSLS |
//        DCTM_CONN_RELAY_DSDZ_GND  |
//        DCTM_CONN_RELAY_HPMH_DSHS |
//        DCTM_CONN_RELAY_HPML_DSLS |
//        DCTM_CONN_RELAY_BRD_CAL_HPMH |
//        DCTM_CONN_RELAY_BRD_CAL_HPML |
//        DCTM_CONN_RELAY_BRD_3458A_FH|
//        DCTM_CONN_RELAY_BRD_3458A_FL;

    // Perform only in the Verify mode
    if( ProgramMode != VERIFY_MODE )
        return( rtnBool );
    // Perform the test on Test_Slot and Test_Chan is test is selected
    Test_Name = "DC_MeterLinearity";
    pDlog->DefineTest( (char*)"DC_MeterLinearity", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );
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


        for( parameterRangeNum=1; parameterRangeNum<5; parameterRangeNum++)
        {
            if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
            //set the measure range
            MsrRange =maxRangeV[parameterRangeNum-1]; 
            //Reset the connectionns
            pDctmDriver->SetDefault(Test_SlotNum, Test_ChanNum,DCTM_STAGE_DC); 
			pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
            switch( ConnectionMode )
            {
                case ONBOARD_MODE:
                    pDctmDriver->SetDefault( Test_SlotNum);
					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
					if (!g_sysPhx) {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
					} else {
						pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                    break;
                case SPECIALTY_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI); 
                    break;
                case BACKPLANE_MODE:
                case BACKPLANEHCLB_MODE:
                    pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI); 
                    break;
                default:
                    break;
            }
            switch( parameterRangeNum )
            {
                case  1: HP3458A_Range = 0.1000;DCSrcRange = 1.375;break;
                case  2: HP3458A_Range = 0.1000;DCSrcRange = 1.375;break;
                case  3: HP3458A_Range = 1.0000;DCSrcRange = 1.375;break;
                case  4: HP3458A_Range = 10.000;DCSrcRange = 11.00;break;
                default: HP3458A_Range = 100.00;DCSrcRange = 11;break;
            } 
            //Configure HP3458A
            NPLC=1; 
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );  // 10V range, reset,NumPowerLineCycles,display digits
#endif
			Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9 );

            //Setup the Source and Meter
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange);
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, MsrRange);

            MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&offsetAdj,&rl1,0.0);

            const int maxPnts =12;       //num of points to test linearity at.
            dhlworstcase=0.0;
            double highlinarray[maxPnts];
            for(int pnt=1; pnt<= maxPnts; pnt++)
            {
                testVoltage =  ( 2.0*(double)(pnt-1)/(double)(maxPnts-1)*MsrRange ) - MsrRange ;
                //Set INL error =0 for average
                dhl =0;
                dll=0;


               
                switch( parameterRangeNum )
                {
                    case  1:  NoofSamplePoints=9;break;
                    case  2:  NoofSamplePoints=4;break;
                    case  3:  NoofSamplePoints=2;break;
                    case  4:  NoofSamplePoints=1;break;
                    default:  NoofSamplePoints=1;break;
                } 



                for( int n=0 ; n<NoofSamplePoints; n++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //************        First Measurement(Pos)       **************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, MsrRange/2-offsetAdj);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter hi = %fV\nHP3458A = %fV\n",MsrRange/2-offsetAdj, rh1, m1);
                    //************        Second  measurement(Test)    **************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage/2);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter hi = %fV\nHP3458A = %fV\n",testVoltage/2, rh2, m2);
                    //**************        Third measurement(Neg)      *************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -MsrRange/2+offsetAdj);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m3,&rh3,&rl3,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter hi = %fV\nHP3458A = %fV\n",-MsrRange/2+offsetAdj, rh3, m3);
                    //Add to the running Sum on INL_Error
                    dhl = dhl + ((rh2-rh1)/(rh3-rh1) - (m2-m1)/(m3-m1))*1000000;

                    //printf("equation for linearity is dhl = ((rh2-rh1)/(rh3-rh1) - (m2-m1)/(m3-m1))*1000000\n");
                    //printf("***DEBUG***DCTM Meter rh1 = %f   ,rh2  = %f   ,rh3  = %f,  OffsetAdj     = %f\n",rh1,rh2,rh3,offsetAdj);
                    //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f   ,m3  = %f    Source Target = %f\n",m1,m2,m3,testVoltage/2);
                }//end for averaging
                dhl =dhl/NoofSamplePoints;
                highlinarray[pnt-1]=dhl;


                // keep track of the worst case dhl
                if( fabs( dhl) > dhlworstcase )
                    dhlworstcase = fabs(dhl);
                //datalog the results
                snprintf( paramSuffix, sizeof(paramSuffix), "%03d", pnt ); 
                snprintf( descriptPrefix, sizeof(descriptPrefix), "Pnt%i,", pnt ); 
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_HL, parameterRangeNum, paramSuffix, descriptPrefix );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dhl, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            }//end for testvoltages high meter
            //Data log the worst case high meter
        //*****************************************************************************************
        //**********************               Plot Option                **************************
        //******************************************************************************************
        bool plotEnable =false;
        if (plotEnable ==true)
        {
            char plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACLinearityVfy.dat", &highlinarray[0],maxPnts );
            sprintf(  plotDescription, "DC High Meter Linearity Verify 4 PLC, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACLinearityVfy.dat", plotDescription, "Points",0, maxPnts, false, "ppm", -INLLimits[parameterRangeNum-1],INLLimits[parameterRangeNum-1], false, "Meter voltage" );
        }

            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_HLW, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dhlworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            //Low Meter
            switch( ConnectionMode )
            {
            case ONBOARD_MODE:
                pDctmDriver->SetDefault( Test_SlotNum);
				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
				if (!g_sysPhx) {
					pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig);
				} else {
					pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,GainRelaysConfig & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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


				pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);
                break;
            case SPECIALTY_MODE:
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI); 
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO); 
                break;
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_HI); 
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DM_GAIN_LO);
                break;
            default:
                break;
            }
            switch( parameterRangeNum )
            {
                case  1: HP3458A_Range = 0.1000;DCSrcRange = 1.375;break;
                case  2: HP3458A_Range = 0.1000;DCSrcRange = 1.375;break;
                case  3: HP3458A_Range = 1.0000;DCSrcRange = 1.375;break;
                case  4: HP3458A_Range = 10.000;DCSrcRange = 11.00;break;
                default: HP3458A_Range = 100.00;DCSrcRange = 11;break;
            } 
            //Configure HP3458A
            NPLC=1; 
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,HP3458A_Range, false, NPLC, 9 );  // 10V range, reset,NumPowerLineCycles,display digits
#endif
				Set_Meter_Config_Voltage_DC(HP3458A_Range, false, NPLC, 9 );

            //Setup the Source and Meter
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange(Test_SlotNum, Test_ChanNum,DCSrcRange);
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum, MsrRange);

            MsrRange =maxRangeV[parameterRangeNum-1]; 
            //Low Meter 
            dllworstcase=0.0;
            double lowlinarray[ maxPnts];
            for(int pnt=1; pnt<= maxPnts; pnt++)
            {
                //testVoltage = testArrayFactors[m]*MsrRange;
                testVoltage =  ( 2.0*(double)(pnt-1)/(double)(maxPnts-1)*MsrRange ) - MsrRange ;
                //Set INL error =0 for average
                dll=0;
                for( int n=0 ; n<NoofSamplePoints; n++)
                {
                    if ( HasUserRequestedReset()==true ) break;
                    //************        First Measurement(Pos)       **************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, MsrRange/2-offsetAdj);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m1,&rh1,&rl1,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter lo = %fV\nHP3458A = %fV\n",MsrRange/2-offsetAdj, rl1, m1);
                    //************        Second  measurement(Test)    **************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, testVoltage/2);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m2,&rh2,&rl2,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter lo = %fV\nHP3458A = %fV\n",testVoltage/2, rl2, m2);
                    //**************        Third measurement(Neg)      *************
                    pDctmDriver->SetDCSrcOutput (Test_SlotNum, Test_ChanNum, -MsrRange/2+offsetAdj);
                    MeterOverRange |= Read_DCTM_and_HP3458_Meters(16384,&m3,&rh3,&rl3,0.0);
                    pDlog->BreakWhenSelected("Source set to %fV\nDCTM Meter lo = %fV\nHP3458A = %fV\n",-MsrRange/2+offsetAdj, rl3, m3);
                    //Add to the running Sum on INL_Error

                    dll = dll + ((rl2-rl1)/(rl3-rl1) - (m2-m1)/(m3-m1))*1000000;

                    //printf("***DEBUG***DCTM Meter rl1 = %f   ,rl2  = %f   ,rl3  = %f,  OffsetAdj     = %f\n",rl1,rl2,rl3,offsetAdj);
                    //printf("***DEBUG***HP 3458A    m1 = %f   ,m2   = %f   ,m3  = %f    Source Target = %f\n",m1,m2,m3,testVoltage/2);
                }//end for averaging

                dll =dll/NoofSamplePoints;  
                lowlinarray[pnt-1]=dll;

                if( fabs( dll) > dllworstcase )
                    dllworstcase = fabs(dll);

                snprintf( paramSuffix, sizeof(paramSuffix), "%03d", pnt ); 
                snprintf( descriptPrefix, sizeof(descriptPrefix), "Pnt%i,", pnt ); 
                pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_LL, parameterRangeNum, paramSuffix, descriptPrefix );
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dll, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
            }//end for testvoltages



        //*****************************************************************************************
        //**********************               Plot Option                **************************
        //******************************************************************************************
        plotEnable =false;
        if (plotEnable ==true)
        {
            char plotDescription[DCTM_INFO_STRING_LEN] = "";
            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &lowlinarray[0],maxPnts );
            sprintf(  plotDescription, "DC Low Meter Linearity Verify %d PLC LoadBoard, Slot %i, Chan %i, Range %i",NoofSamplePoints, Test_SlotNum, Test_ChanNum, parameterRangeNum);
            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",0, maxPnts, false, "ppm", -INLLimits[parameterRangeNum-1],INLLimits[parameterRangeNum-1], false, "Meter voltage" );
        }

            // Data log the worst case dhl and dll
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DM_LLW, parameterRangeNum, "", "" );
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( dllworstcase, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
            // Check each time through the loop to determine if the user has pressed Reset
            if( HasUserRequestedReset()==true ) break;
        } //**************            End of Get Check Meter INL  (Range Loop)         ******************
        //Check meter overload
        if (MeterOverRange == true)
        {
             pDlog->DefineParameter((char*)"DM_OR", 0, false, passfail, (char*)"Meter Over Range",(char*)"TBD");
             dlgBool = pDlog->DataLogParameterAndBreakOnFail(MeterOverRange);
             rtnBool &= dlgBool;
        }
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
                pConnections->disconnect_hclb_AllBus();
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

        pDctmDriver->SetDefault( Test_SlotNum, Test_ChanNum, DCTM_STAGE_DC ); 

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::DC_MeterLinearity() */


//------------------------------------------------------------------------------
// Method: 			DC_MeterAndSource
// Description:		Verifies the DC Meter and DC Source combination
//                  Parameters:
//                      -Meter Diff Offset Accuracy Verify
//                      -Meter Diff Gain Accuracy Verify
//                      -Meter Diff CMRR Accuracy Verify
//                      -Meter Pseudo-Diff Offset Accuracy Verify
//                      -Meter Pseudo-Diff Gain Accuracy Verify
//                      -Meter Pseudo-Diff CMRR Accuracy Verify
// Preconditions:	SetDefault()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Meter
// Inputs:          None
// Return:          true = all parameters pass
//                  false = a parameters failed
// Notes:
//----------------------------------------------------DefineParameter--------------------------
bool dctm_cal::DC_MeterAndSource()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;     // AND the dlogBool result with this for each parameter
    bool dlgBool = false;    // true=pass from dlogF or dlogI between function
//    bool passBool = false;   // pass/fail test result
    int parameterRangeNum = 4;  // Source range
//    int parameterRangeMax = 4;
//    DCTM_DSRC_RANGE rangeEnum = DCTM_DSRC_RANGE_1_375V;
    EV_String rangeString = "";
    EV_String pointString = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char breakDescription[DCTM_INFO_STRING_LEN] = "";
    char breakString[DCTM_INFO_STRING_LEN] = "";
//    char plotDescription[DCTM_INFO_STRING_LEN] = "";
//    double measArray[100];  // Measurement Array of 100 readings max
//    double deltaFromInitialArray[100]; // Delta from Initial Measurements Array

	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;
    double v1,v2;
    double m1,r1,m2,r2;
    double /*offset,*/gain,cmrr;
    int sampleSize=16334;  // 1 PLC
    bool overrange[4]; 
    bool MeterOverRange =false;
    unsigned int DUTChannel;
    double measureTimout = 1.0; //(betweenDelay * noofPoints)*1.05;
    double beforeDelay =1.0e-6;                         
//    double betweenDelay =double(sampleSize+2)*1e-6;               
    unsigned int noofPoints =1;                             
    unsigned int noofTriggers =1;                    //number of averages to take

//setup 1
//connect thru the cross channel relays
     unsigned long long testChannelConnections=
                DCTM_CONN_RELAY_DSHF_DSHS   |
                DCTM_CONN_RELAY_DSLF_DSLS   |
                DCTM_CONN_RELAY_DSLS_DMLP   |
                DCTM_CONN_RELAY_DSHS_DMHP   |
                DCTM_CONN_RELAY_HPMH_DSHS   |
                DCTM_CONN_RELAY_HPML_DSLS   |
                DCTM_CONN_RELAY_BRD_CAL_HPMH |
                DCTM_CONN_RELAY_BRD_CAL_HPML |
                DCTM_CONN_RELAY_BRD_3458A_FH|
                DCTM_CONN_RELAY_BRD_3458A_FL|
                DCTM_CONN_RELAY_DSDZ_GND;


//Use another channel as the DUT measure
     unsigned long long DUTChannelConnections=  
                DCTM_CONN_RELAY_DSHF_DSHS   |
                DCTM_CONN_RELAY_DSLF_DSLS   |
                DCTM_CONN_RELAY_HPMH_DSHS   |
                DCTM_CONN_RELAY_HPML_DSLS   |
                DCTM_CONN_RELAY_BRD_CAL_HPMH |
                DCTM_CONN_RELAY_BRD_CAL_HPML |
                DCTM_CONN_RELAY_DSDZ_GND;


            //set the connections
            //relay config for offset   
     unsigned long long offsetConfig =  
                DCTM_CONN_RELAY_DMHD_DMLD |
                DCTM_CONN_RELAY_DSLS_DMLP |
                DCTM_CONN_RELAY_DSHS_DMHP |
                DCTM_CONN_RELAY_DSHF_DSHS |
                DCTM_CONN_RELAY_DSLF_DSLS |
                DCTM_CONN_RELAY_DSCM_DMLD |    
                DCTM_CONN_RELAY_DSDZ_GND  ;
    
     unsigned long long CMRRtestChannelConnections=
                DCTM_CONN_RELAY_DSHF_DSHS   |
                DCTM_CONN_RELAY_DSLF_DSLS   |
                DCTM_CONN_RELAY_DSLS_DMLP   |
                DCTM_CONN_RELAY_DSHS_DMHP   |
                DCTM_CONN_RELAY_DMLD_DMLP   |
                DCTM_CONN_RELAY_DMHD_DMHP   |
                DCTM_CONN_RELAY_HPMH_DMHD   |
                DCTM_CONN_RELAY_BRD_CAL_HPMH |
                DCTM_CONN_RELAY_BRD_3458A_FH|
                DCTM_CONN_RELAY_BRD_3458A_FL|
                DCTM_CONN_RELAY_BRD_HPML_GND;
 



     // Only perform this test in the Verify mode
     if( ProgramMode != VERIFY_MODE )
         return( rtnBool );

    
    Test_Name = "DC_MeterAndSource";
    pDlog->DefineTest( (char*)"DC_MeterAndSource", (char*)"912-1123-00F00", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH" );

    // Only execute selected tests
    if( IsUserSelectedTest() )
    {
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

        if ( ProgramMode==VERIFY_MODE )
        {
            // -------1-----------Meter Diff Offset Accuracy Verify----------------------
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_DO, parameterRangeNum, "", "", true );
            pDctmDriver->SetDefault( Test_SlotNum); 
            switch ( ConnectionMode )
            {
            case ONBOARD_MODE:
                pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,offsetConfig);
                break;
            case SPECIALTY_MODE:
                //pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_OFFSET); 
                //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
                sprintf(breakString,"Connect Mecca Hi and Lo to DZ for slot %d channel %d\n",Test_SlotNum, Test_ChanNum);
                break;                                                
            case BACKPLANE_MODE:
            case BACKPLANEHCLB_MODE:
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_OFFSET);
                break;
            default:
                break;
            }    

            sampleSize=163334;  // 10 PLC
            //*************** Meter and Source  Diff Offset   ***********
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, 11.0 );
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.1 );pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,0.100);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints, DCTM_DMSR_CAPTURE_MODE_AVERAGE, sampleSize, beforeDelay); 
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED, noofTriggers, 2.0e-6);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum, Test_ChanNum);
            //Read Back the data form the meter Mh-Ml + SS 
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &r1, measureTimout, &overrange[0], true);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {
                    dlogF.printf("**** ERROR: Meter Over Range ****\n");
                    MeterOverRange = true;
                }
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( r1, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;
            pDlog->BreakWhenSelected( (char*)"Full diff Meter and source offset DCMeter = %.9fV", r1 );


            // -------2-----------Meter and Source Pseudo Offset Accuracy Verify----------------------
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_PO, parameterRangeNum, "", "", true );
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, 0.0 );

			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
            pDctmDriver->SetDCMsrCapture (Test_SlotNum, Test_ChanNum, noofPoints, DCTM_DMSR_CAPTURE_MODE_AVERAGE, sampleSize, beforeDelay); 
            pDctmDriver->StartDCMsr(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_DISABLED, noofTriggers, 2.0e-6);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);
            pDctmDriver->GenerateDCSelfTestTriggers(Test_SlotNum, Test_ChanNum);
            //Read Back the data form the meter Mh-Ml + SS 
            pDctmDriver->ReadDCMsrCapture(Test_SlotNum, Test_ChanNum, &r1, measureTimout, &overrange[0], true);
            for (short flag = 0 ; flag < 4 ; flag++)
                if (overrange[flag])
                {
                    dlogF.printf("**** ERROR: Meter Over Range ****\n");
                    MeterOverRange = true;
                }
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( r1, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            pDlog->BreakWhenSelected( (char*)"Pseudo diff Meter and source offset DCMeter = %.9fV", r1 );
            if ( ConnectionMode == ONBOARD_MODE )
                pDctmDriver->DisconnectDC(Test_SlotNum,Test_ChanNum,offsetConfig);
            else 
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_OFFSET);
                
           //pMeterManDriver->Write( METER_BOX_GPIB_ADDR, "AZERO OFF"); 


//***********************************************************************************************
//****************************** Meter and Source Full Diff Gain Verify *************************
//***********************************************************************************************
            pDctmDriver->SetDefault( Test_SlotNum); 
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,100.0, false, 1.0, 8 );  // 100V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
			Set_Meter_Config_Voltage_DC(100.0, false, 1.0, 8);

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            if (Test_ChanNum == 4)
                DUTChannel = 1;
            else
                DUTChannel=Test_ChanNum+1;
            
            if ( ConnectionMode == ONBOARD_MODE )
            {
				if (!g_sysPhx) {
                pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, testChannelConnections);
				} else {
					pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, testChannelConnections & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

                pDctmDriver->ConnectDC( Test_SlotNum, DUTChannel, DUTChannelConnections);
            }
            else {
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_GAIN_TESTCHAN); 
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_GAIN_DRIVECHAN);
            }

            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, DUTChannel, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, 11.0);
            pDctmDriver->SetDCSrcRange( Test_SlotNum, DUTChannel, 11.0);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, DUTChannel, 0.0 ); 
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, DUTChannel);

            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,0.100);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);


            sampleSize=16334;  // 1 PLC
            int numOfPoints =10;
            gain=0;
            for ( int n=0 ; n<numOfPoints; n++) //number of measurements
            {
                if ( HasUserRequestedReset()==true ) break;
                //Negetive side 
                v1 =-11.0;
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v1);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, DUTChannel,v1);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m1,&r1,0.0);

                //positive Side
                v2 =-v1;
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, DUTChannel, v2 );
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m2,&r2,0.0);    
                // Calc DG and DataLog parameter
                gain = gain + (r1-r2)/(m1-m2);

            }
            gain = (gain/numOfPoints -1 )*1000000.0;

            // --------3----------Meter Full Diff Gain Accuracy Verify----------------------
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_DG, parameterRangeNum, "", "", true );

            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gain, FloatFormat, 5);
            rtnBool &= dlgBool;
            pDlog->BreakWhenSelected( (char*)"Full diff Meter and source gain,\n HPMeter m1 = %fV m2 = %fV,\n DCMeter r1 = %fV r2 = %fV\n gain = %f, gain calculation = (r1-r2)/(m1-m2)", m1, m2, r1, r2, gain ); 

//***********************************************************************************************
//****************************** Meter and Source Pseudo Diff Gain Verify ***********************
//***********************************************************************************************
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,10.0, false, 1.0, 9 );  // 100V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
			Set_Meter_Config_Voltage_DC(10.0, false, 1.0, 9 );

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum,  DCTM_DSRC_DIFF_MODE_PSEUDO);
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, DUTChannel,  DCTM_DSRC_DIFF_MODE_PSEUDO);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 ); // TODO:Release: until driver fix 
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, DUTChannel, 0.0 ); // TODO:Release: until driver fix 
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, Test_ChanNum);
            pDctmDriver->SetDCSrcOffsetToGround (Test_SlotNum, DUTChannel);
            gain=0;
            for ( int n=0 ; n<numOfPoints; n++) //number of measurements
            {
                if ( HasUserRequestedReset()==true ) break;
                //Negetive side 
                v1 =-11.00;
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,v1);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, DUTChannel,v1);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m1,&r1,0.0);
                //pDlog->BreakWhenSelected( (char*)"Pseudo diff Meter and source gain Negetive Side HPMeter m1 = %fV, DCMeter r1 = %fV", m1, r1 );

                //Positive Side
                v2 =-v1;
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum, v2);
                pDctmDriver->SetDCSrcOutput( Test_SlotNum, DUTChannel, v2 );                                   
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m2,&r2,0.0);
                gain = gain + (r1-r2)/(m1-m2); 
                //pDlog->BreakWhenSelected( (char*)"Pseudo diff Meter and source gain, Positive Side HPMeter m2 = %fV, DCMeter r2 = %fV", m2, r2 ); 
            }
            gain = (gain/numOfPoints -1 )*1000000.0;

            // ----------3----------Meter Pseudo Gain Accuracy Verify----------------------
            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_PG, parameterRangeNum, "", "", true );
            // Calc DG and DataLog parameter
            gain =  ((r1-r2)/(m1-m2) -1 )*1000000.0; 
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gain, FloatFormat, 5);
            rtnBool &= dlgBool;
            pDlog->BreakWhenSelected( (char*)"Pseudo diff Meter and source gain,\n HPMeter m1 = %fV m2 = %fV,\n DCMeter r1 = %fV r2 = %fV\n gain = %f, gain calculation = (r1-r2)/(m1-m2)", m1, m2, r1, r2, gain ); 

            //clean Up and exit
            if ( !(ConnectionMode == ONBOARD_MODE) ) 
            {
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_GAIN_TESTCHAN); 
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_GAIN_DRIVECHAN);
            }
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0);
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, DUTChannel,0);
            pDctmDriver->SetDefault( Test_SlotNum); 



//***********************************************************************************************
//****************************** Meter and Source  Diff CMRR Verify       ***********************
//***********************************************************************************************

            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_CMRD, parameterRangeNum, "", "", true );
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,10.0, false, 1.0, 9 );  // 10V range, don't reset, 8 digits, 10 NPLC, 10V range
#endif
			Set_Meter_Config_Voltage_DC(10.0, false, 1.0, 9);

			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
            if ( ConnectionMode == ONBOARD_MODE ) 
            {
				if (!g_sysPhx) {
                pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, CMRRtestChannelConnections);
				} else {
					pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, CMRRtestChannelConnections & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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

            }
            else 
            {
                pConnections->ConnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_CMRR_TESTCHAN); 
            }
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_FULL);
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, 11.0);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0.0);
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,0.100);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);

            cmrr=0;
            for ( int n=0 ; n<numOfPoints; n++) //number of measurements
            {
                if ( HasUserRequestedReset()==true ) break;
                //Negetive side 
                v1 =-5.5;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,v1);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m1,&r1,0.0);
                //Positive Side
                v2 =-v1;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v2);                                   
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m2,&r2,0.0);
                cmrr = cmrr + (r1-r2)/(m1-m2); 
            }
            cmrr = (cmrr/numOfPoints)*1000000;
            //cmrr = 20*log10(fabs(cmrr/numOfPoints));
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrr, FloatFormat, 5);
            rtnBool &= dlgBool;
            pDlog->BreakWhenSelected( (char*)"Full diff Meter and source CMRR,\n HPMeter m1 = %fV m2 = %fV,\n DCMeter r1 = %.9fV r2 = %.9fV\n cmrr = %.9f, cmrr calculation = (r1-r2)/(m1-m2)", m1, m2, r1, r2, cmrr ); 
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);


            pDCSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_DSM_CMRP, parameterRangeNum, "", "", true );
            pDctmDriver->SetDCSrcDiffMode(Test_SlotNum, Test_ChanNum, DCTM_DSRC_DIFF_MODE_PSEUDO);
            pDctmDriver->SetDCSrcRange( Test_SlotNum, Test_ChanNum, 11.0);
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, 0.0 );
            pDctmDriver->SetDCSrcOutput( Test_SlotNum, Test_ChanNum,0.0);
            pDctmDriver->SetDCMsrRange (Test_SlotNum, Test_ChanNum,0.100);
			pDctmDriver->WaitWithSlotWrite(1000 * 20, Test_SlotNum);

            cmrr=0;
            for ( int n=0 ; n<numOfPoints; n++) //number of measurements
            {
                if ( HasUserRequestedReset()==true ) break;
                //Negetive side 
                v1 =-11.0;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,v1);
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m1,&r1,0.0);
                //Positive Side
                v2 =-v1;
                pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum, v2);                                   
                MeterOverRange |= Read_DCTM_and_HP3458_Meters(sampleSize,&m2,&r2,0.0);
                cmrr = cmrr + (r1-r2)/(m1-m2); 
            }
            cmrr = (cmrr/numOfPoints)*1000000;
            // cmrr = 20*log10(fabs(cmrr/numOfPoints));
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrr, FloatFormat, 5);
            rtnBool &= dlgBool;
            pDlog->BreakWhenSelected( (char*)"Pseudo diff Meter and source CMRR,\n HPMeter m1 = %fV m2 = %fV,\n DCMeter r1 = %.9fV r2 = %.9fV\n cmrr = %.9f, cmrr calculation = (r1-r2)/(m1-m2)", m1, m2, r1, r2, cmrr );
            pDctmDriver->SetDCSrcOffset( Test_SlotNum, Test_ChanNum,0.0);

            if ( !(ConnectionMode == ONBOARD_MODE) ) 
            {
                pConnections->DisconnectDC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_DSM_CMRR_TESTCHAN); 
            }

        } // end else VERIFY_MODE
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx){
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
			PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum,false);
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BHS_DHF_N", false); // K41
			SYSTEMDIAG.SetRelay(thctl_slot, "O_BLS_DLF_N", false); // K44
		}
       // 
        pDlog->DataLogTestEnd(rtnBool);
    } // end if( IsUserSelectedTest() )

    // Return the Board to the Init Condition
    pDctmDriver->SetDefault( Test_SlotNum); 
    return( rtnBool );
} // dctm_cal::DC_MeterAndSource() */


