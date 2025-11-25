//-----------------------------------------------------------------------------
//
//  Module : dctm_cal_ACMsr.cxx
//  Purpose: AC Measure Tests for dctm_cal
//
//-----------------------------------------------------------------------------

#include "dctm_cal.hxx"
#include "PhxXAdapterUtils.h"
#include "dmm/diag/DMMDiag.h"

using UTL::DMMDIAG;
extern bool g_sysPhx;

using namespace DCV;

//------------------------------------------------------------------------------
// Method: 			ACMeter_Amplitude
// Description:		Calibrates and verifies the AC Meter Amplitude,Offset and Phase
//                   
// Preconditions:	OpVars and TestToolVars
//
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------



bool dctm_cal::ACMeter_Amplitude()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";         //dc mode 
//    bool isOK = false;
    bool plotBool = PlotAndReport_ACMeter_Amplitude; 
    EV_String plotDescription ="";

    DctmDcvConnectACEnum ACConnection;
    DCTM_AMSR_CONFIG frontEndEnum;

    const int timeDataArrayLen = 7680;
    double timeDataArray[timeDataArrayLen];

//    double magarray[timeDataArrayLen];
//    double phasearray[timeDataArrayLen];

    double m1; //,m2;
    double meterArrayValues[3]={0.07,0.7,7.0};
    int sourceRange;    

    int  numHarms = 9;                           
    double TestharmonicAmplitudes[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double TestharmonicPhases[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    char paramSufix[100];
    char descriptPrefix[100];


    const unsigned long   freqDataLen = int(timeDataArrayLen/2); 
    double                freqMagDataArray[ freqDataLen ];
    double                freqPhaseDataArray[ freqDataLen ];
//    double utp;
//    double amp1,amp2;
    double phaseVal;
    double offsetVal;
    double gainError;
    double gainVal;
    double gainRef;
    double HPMeterRange;
    double FunOffset;
    double FunAmp;
    double dataLogLimitMultiplier;
    double MsrFilterOnAmp;
    double MsrFilterOffAmp1k;
    double MsrFilterOffAmp;
    double MsrFilterOnPhase;
    double MsrFilterOffPhase;
//    int funBin; 
    double progFundFreq;



    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACMeter_Amplitude", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if (( IsUserSelectedTest()==true)  /*&& (ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD )*/)
    {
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

        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum);

        if ( IsActmPresent==true )
        {
            for ( DCTM_AMSR_RANGE rangeEnum=DCTM_AMSR_RANGE_0_16V; rangeEnum<DCTM_AMSR_RANGE_NUM; rangeEnum = DCTM_AMSR_RANGE(rangeEnum+1) ) // Test all Ranges
            {
                parameterRangeNum=(int)rangeEnum+1;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                // Only execute selected ranges
                if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                //select source range to give maximum source resouloution

                switch (parameterRangeNum)
                {
                case 1:     HPMeterRange = 0.100;   sourceRange = 1; break;
                case 2:     HPMeterRange = 1.0;     sourceRange = 2; break;
                case 3:     HPMeterRange = 10.0;    sourceRange = 4; break;     
                default:    HPMeterRange = 10.0;    sourceRange = 4; break;
                }

                MeterManConfigure3458AVoltageRMSAC( METER_BOX_GPIB_ADDR, HPMeterRange, false, 10.0, 6);

                for ( DCTM_AMSR_CONN_DIRECT connEnum = DCTM_AMSR_CONN_DIRECT_DIFF; connEnum < DCTM_AMSR_CONN_DIRECT_SE_NEG; connEnum = DCTM_AMSR_CONN_DIRECT(connEnum+1) )
                {
                    switch (connEnum)
                    {
                    case DCTM_AMSR_CONN_DIRECT_DIFF:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF;
                        ACConnection = DCTM_CONNECTION_AM_CV_DIRECT_DIFF_GAIN;
                        break;
                    case DCTM_AMSR_CONN_DIRECT_PSEUDO_DIFF:
                        frontEndEnum = DCTM_AMSR_CONFIG_PSEUDO_DIFF;
                        ACConnection = DCTM_CONNECTION_AM_CV_DIRECT_PSEUDO_GAIN;
                        break;
                    case DCTM_AMSR_CONN_DIRECT_SE_POS:
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_POS_LOCAL;
                        ACConnection = DCTM_CONNECTION_AM_CV_DIRECT_SEP_GAIN;
                        break;
                    case DCTM_AMSR_CONN_DIRECT_SE_NEG:
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_NEG_LOCAL;
                        ACConnection = DCTM_CONNECTION_AM_CV_DIRECT_SEN_GAIN;
                        break;
                    default:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF;
                        break;
                    }


                    if ( ProgramMode==CAL_MODE )
                        dataLogLimitMultiplier = 1.0;
                    else
                        dataLogLimitMultiplier =0.05;

                    for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                    {
                        int freqIndex = freqNum-1;
                        if ( ProgramMode==CAL_MODE )
                         progFundFreq = ACMsrResponseFreqs[freqNum];
                        else
                         progFundFreq = ACMsrResponseFreqs[freqNum];

                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && DebugACMsrBitMask&2 ))
                            pConnections->ConnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        // Create parameter identifier strings
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, DCTM_AMSR_FILTER_BYPASS,freqNum );

                        // Define Parameter -------------------1--------Gain--------------
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DGF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier);

                        FunAmp= meterArrayValues[rangeEnum];
                        FunOffset =0.0;


                        // If calibrating set the calibration mode to CCV_PASSED in order to use the calibrated AC source.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_PASSED);

                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, sourceRange, 
                                                      progFundFreq, // Fundamental Frequency hz
                                                      FunAmp, // Fundamental Amplitude V
                                                      0.0, // Fundamental Phase Deg
                                                      numHarms,
                                                      TestharmonicAmplitudes,
                                                      TestharmonicPhases,
                                                      FunOffset, // Offset
                                                      DCTM_ASRC_CONFIG_DIFF, // Output Config Mode,
                                                      SYNCBUS_LINE_DISABLED,                   
                                                      0.0                               //cm offset
                                                    );

                        // If calibrating set the calibration mode back to CCV_NOT_RUN.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_NOT_RUN);

                        //get AC measure ref
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,
                                                            DCTM_AMSR_FILTER_BYPASS,
                                                            timeDataArrayLen/*timelen*/, 
                                                            timeDataArray, 
                                                            true/*srcclk*/,
                                                            1.0e6,
                                                            0.01/*delay*/,
                                                            SYNCBUS_LINE_DISABLED,
                                                            ACConnection,//DCTM_CONNECTION_A_NUM,
                                                            progFundFreq
                                                          );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;

                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && DebugACMsrBitMask&2 )){
							// g_dcv_meter->make_meter_measurement(msrResult);
                            m1 = 2.0*sqrt(2.0) * DMMDIAG.Measure(Dmm_Pin,0)/*pMeterManDriver->Measure3458A( METER_BOX_GPIB_ADDR )*/;
                            if(m1 == 0){m1 = 2.0*sqrt(2.0) * DMMDIAG.Measure(Dmm_Pin,0);}//if meter timed out, read again
						}
                           
                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen,false,0.0,0.0,0.0,0.0,true);
                        MsrFilterOffAmp = 2.0*pACInstrument->GetAmplitude();
                        MsrFilterOffPhase =pACInstrument->GetPhase(); //this will be used to get difference between filter and no filter

                        //the assumption here is that the AC Null measure circuit has a flat freq response from 1K to 50K
                        //per Carl Karanjeff from tina simulations 05/11/09
                        if (progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE )
                        {
                            MsrFilterOffAmp1k = m1;
                            //if connection is single ended divide by 2  because source is full diff into HP Meter
                            if (connEnum > DCTM_AMSR_CONN_DIRECT_DIFF)
                               gainRef = 2.0*MsrFilterOffAmp/m1;
                            else//diff connectiom
                               gainRef = MsrFilterOffAmp/m1;

                            // Dlog Gain
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainRef, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected("ACSource set to %fV %.1fkHz,\n ACMeter Filter Off amplitude = %fVp phase = %frad, DMM amplitude = %fVp\n", FunAmp, progFundFreq/1000.0, MsrFilterOffAmp, MsrFilterOffPhase, MsrFilterOffAmp1k);

                            for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                            {
                                int freqIndex = freqNum-1;        
                                double progFundFreq = ACMsrResponseFreqs[freqNum];
                                pDctmCalibration->SetACMsrFrequencyDirect( freqIndex, progFundFreq );
                                pDctmCalibration->SetACMsrDirectGain (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_BYPASS, connEnum, freqIndex, gainRef); //gainRef
                                pDctmCalibration->SetACMsrDirectPhase (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_BYPASS, connEnum, freqIndex, 0.0); //Set phase to zero for filter off
                            }
                          }// end if (progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE )

                       //need to put some calls to the HPMeter in here for real verify
                       if (ProgramMode==VERIFY_MODE )
                       {
                           if (DebugACMsrBitMask&2)
                           {
                                if (connEnum > DCTM_AMSR_CONN_DIRECT_DIFF)
                                   gainError = (1.0-(m1/(2.0*MsrFilterOffAmp)))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(m1/MsrFilterOffAmp))*1e6;
                           }
                           else
                           {
                               if (connEnum > DCTM_AMSR_CONN_DIRECT_DIFF)
                                   gainError = (1.0-(2.0*FunAmp/MsrFilterOffAmp))*1e6;
                               else//diff connectiom
                                   gainError = (1.0-(4.0*FunAmp/MsrFilterOffAmp))*1e6;
                           }

                           pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DG, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier);
                           dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainError, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                           rtnBool &= dlgBool;

                           pDlog->BreakWhenSelected("Source set to %fHz\t %fVp\n AC meter with filter OFF = %fVpp", progFundFreq, FunAmp, MsrFilterOffAmp);

                       }//end of if verify
                         
                       // Plot
                       // Only plot 1kHz and selected Frequencies 
                       if( freqNum==1 || freqNum==Selected_FreqNum )
                       {
                           plotDescription ="";
                           plotDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );
                           pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, plotDescription.getSafeString() );
                       }

                           pDlog->BreakWhenSelected("ACSource set to %fV %.1fkHz,\n ACMeter Filter Off amplitude = %fVp phase = %frad\n", FunAmp, progFundFreq/1000.0, MsrFilterOffAmp, MsrFilterOffPhase);
                        //get cal factors filter on
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ,freqNum );

                        // If calibrating set the calibration mode to CCV_PASSED in order to use the calibrated AC source.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_PASSED);

                        pDctmDriver->SetACSrcAmplitude(Test_SlotNum, Test_ChanNum,0.0);
                        pDctmDriver->SetACMsrFilter(Test_SlotNum, Test_ChanNum,DCTM_AMSR_FILTER_LOWPASS_200KHZ);
                        pDctmDriver->SetACSrcAmplitude(Test_SlotNum, Test_ChanNum,FunAmp);
						pDctmDriver->WaitWithSlotWrite(10 * 1000, Test_SlotNum);

                        // If calibrating set the calibration mode back to CCV_NOT_RUN.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_NOT_RUN);

                        //get measurement with filter on
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,
                                                            DCTM_AMSR_FILTER_LOWPASS_200KHZ,
                                                            timeDataArrayLen/*timelen*/, 
                                                            timeDataArray, 
                                                            true/*srcclk*/,
                                                            1.0e6,
                                                            0.1/*delay*/,
                                                            SYNCBUS_LINE_DISABLED,
                                                            ACConnection,//DCTM_CONNECTION_A_NUM,
                                                            progFundFreq
                                                          );
 
                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;

                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen,false,0.0,0.0,0.0,0.0,true);
                        MsrFilterOnAmp = 2.0*pACInstrument->GetAmplitude();
                        MsrFilterOnPhase =pACInstrument->GetPhase(); //this will be used to get difference between filter and no filter


                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && !(DebugACMsrBitMask&2) ))
                            pConnections->DisconnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        if ( ProgramMode==CAL_MODE )
                        {
                            gainVal = (MsrFilterOnAmp/MsrFilterOffAmp)*gainRef;
                            phaseVal = MsrFilterOnPhase -MsrFilterOffPhase; 

                            if (phaseVal > 3.15)
                                phaseVal = phaseVal  - 2.0 * M_PI; //if phase has wrapped undo

                            // Define and Dlog Gain Cal Factor 
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DGF, parameterRangeNum, paramSufix,descriptPrefix ,true,dataLogLimitMultiplier); 
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainVal, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Save Gain Cal Factor
                            pDctmCalibration->SetACMsrFrequencyNull( freqIndex, progFundFreq );
                            pDctmCalibration->SetACMsrDirectGain(Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ, connEnum, freqIndex, gainVal);

                            // Define Parameter -------------------2-----------Phase-----------
                            // Define and Dlog Phase Cal Factor 
                            // pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DPF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier ); 
                            // dlgBool = pDlog->DataLogParameterAndBreakOnFail( phaseVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;
                            // Save Gain Cal Factor
                            pDctmCalibration->SetACMsrDirectPhase (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ, connEnum, freqIndex, phaseVal);
                  
                            }//end if cal mode
                       if (ProgramMode==VERIFY_MODE )
                       { 
                           if (DebugACMsrBitMask&1)
                           {
                                if (connEnum > DCTM_AMSR_CONN_DIRECT_DIFF)
                                   gainError = (1.0-(m1/(2.0*MsrFilterOnAmp)))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(m1/MsrFilterOnAmp))*1e6;
                           }
                           else
                           {
                                if (connEnum > DCTM_AMSR_CONN_DIRECT_DIFF)
                                   gainError = (1.0-(2.0*FunAmp/MsrFilterOnAmp))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(4.0*FunAmp/MsrFilterOnAmp))*1e6;
                           }

                           pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DG, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier);
                           dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainError, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                           rtnBool &= dlgBool;    
                       }
                       pDlog->BreakWhenSelected("ACSource set to %fV %.1fkHz,\n ACMeter Filter On amplitude = %fVp phase = %frad\n", FunAmp, progFundFreq/1000.0, MsrFilterOnAmp, MsrFilterOnPhase);

                       pACInstrument->StopTestSource();
                       if ( HasUserRequestedReset()==true ) break;
                    }//end of freq loop


                    // Define Parameter -------------------3---------Offset-------------
                    for ( DCTM_AMSR_FILTER filterEnum=DCTM_AMSR_FILTER_LOWPASS_200KHZ; filterEnum<DCTM_AMSR_FILTER_NUM; filterEnum = DCTM_AMSR_FILTER(filterEnum+1) )
                    {

                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, filterEnum,1 );
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                        pConnections->DisconnectAC(Test_SlotNum,Test_ChanNum,ACConnection);
                        pConnections->DisconnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);
                        pConnections->ConnectAC(Test_SlotNum,Test_ChanNum,DCTM_CONNECTION_AM_CV_DIRECT_OFFSET);
						pDctmDriver->WaitWithSlotWrite(10 * 1000, Test_SlotNum);

                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,           //DCTM_AMSR_CONFIG_NUM = dont change connections.
                                                            filterEnum,
                                                            timeDataArrayLen, 
                                                            timeDataArray, 
                                                            false,
                                                            1.0e6,
                                                            0.01,
                                                            SYNCBUS_LINE_DISABLED,
                                                            DCTM_CONNECTION_AM_CV_DIRECT_OFFSET ,
                                                            1000.0
                                                          );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;

                        //remove the connections
                        pConnections->DisconnectAC(Test_SlotNum,Test_ChanNum,DCTM_CONNECTION_AM_CV_DIRECT_OFFSET);
                        //Reconnect for Gain
                        pConnections->ConnectAC(Test_SlotNum,Test_ChanNum,ACConnection);
                        offsetVal =0.0;
                        for ( int n=0; n < timeDataArrayLen; n++ )
                            offsetVal = offsetVal + timeDataArray[n];

                        offsetVal = offsetVal / timeDataArrayLen ;

                        // Dlog Offset
                        if ( ProgramMode==VERIFY_MODE )
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DO, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier );
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( offsetVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;
                        }

                        if ( ProgramMode==CAL_MODE )
                        {
                            // Define and Dlog Offset Cal Factor -
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_DOF, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier );
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail(offsetVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;            
                            // Save Offset Cal Factors
                            for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                            {
                                int freqIndex = freqNum-1;        
                                double progFundFreq = ACMsrResponseFreqs[freqNum];
                                pDctmCalibration->SetACMsrFrequencyDirect( freqIndex, progFundFreq );
                                pDctmCalibration->SetACMsrDirectOffset (Test_ChanNum, rangeEnum, filterEnum, connEnum, freqIndex, offsetVal);
                            } 
                        }
                        if( filterEnum==DCTM_AMSR_FILTER_LOWPASS_200KHZ)
                            pDlog->BreakWhenSelected("ACSource set to %fV %.1fkHz,\n ACMeter Filter On amplitude = %fVp offset = %fV\n", FunAmp, progFundFreq/1000.0, MsrFilterOnAmp, offsetVal);
                        else
                            pDlog->BreakWhenSelected("ACSource set to %fV %.1fkHz,\n ACMeter Filter Off amplitude = %fVp offset = %fV\n", FunAmp, progFundFreq/1000.0, MsrFilterOnAmp, offsetVal);

                        pACInstrument->StopTestSource();
                    }//end of offset filter loop

                    pDlog->BreakWhenSelected("AC meter input to GND = %fV",  offsetVal);


                    // Check each time through the loop to determine if the user has pressed Reset
                    if ( HasUserRequestedReset()==true ) break;
                } // for meter Connections (frontendEnum)
                // Check each time through the loop to determine if the user has pressed Reset
                if ( HasUserRequestedReset()==true ) break;
            }// for rangeEnum
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
        }
        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);

		pDlog->DataLogTestEnd(rtnBool);
    } // end if( IsUserSelectedTest() )
    return( rtnBool );
} //dctm_cal::ACMeter_Amplitude()
//------------------------------------------------------------------------------
// Method: 			ACNullMeter_Amplitude
// Description:		Calibrates and verifies the AC Null Meter Amplitude,Offset and phase
//                   
// Preconditions:	OpVars and TestToolVars
//
// Inputs:			na
// Return:			true= all tests passed
// 					false= a test failed
// Notes:
//------------------------------------------------------------------------------
bool dctm_cal::ACNullMeter_Amplitude() 
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 3;
    EV_String rangeString = "";
//    bool isOK = false;
    bool plotBool = PlotAndReport_ACNullMeter_Amplitude;
    EV_String plotDescription ="";

    DctmDcvConnectACEnum ACConnection;
    DCTM_AMSR_CONFIG frontEndEnum;

    const int timeDataArrayLen = 7680;
    double timeDataArray[timeDataArrayLen];
    double m1; //,m2;
    double meterTestValueArray[3]={0.013,0.13,1.3};     // Meter test values for AC null meter ranges
    char paramSufix[100];
    char descriptPrefix[100];
    int sourceRange=4;    
    double HPMeterRange = 10.0;
    double FunAmp=0.0;
    int  numHarms = 9;
    double TestharmonicAmplitudes[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double TestharmonicPhases[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};

    double MsrFilterOffAmp,MsrFilterOnAmp;
    double MsrFilterOffPhase,MsrFilterOnPhase;
//    double measureoffset =0.0;
    double phaseVal;
    double offsetVal;
    double gainError;
    double gainRef;
    double gainVal;
//    double SourceOffset =0.0;
//    double SourceCMOffset =0.0;
    double dataLogLimitMultiplier;
    double progFundFreq;
//    unsigned long long DisconnectRelays = DCTM_AC_CONN_FH_FHB  | DCTM_AC_CONN_FL_FLB | DCTM_AC_CONN_FL_DUT |DCTM_AC_CONN_FH_DUT;
    const unsigned long   freqDataLen = int(timeDataArrayLen/2); 
    double                freqMagDataArray[ freqDataLen ];
    double                freqPhaseDataArray[ freqDataLen ];

    double nullGainNull = 11.0/10.0;


    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACNullMeter_Amplitude", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( ( IsUserSelectedTest()==true) /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD*/)
    {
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

        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum);
        // Check that the ACTM Rider Board is Present
        if ( IsActmPresent==true )
        {
            // Test all Ranges
            for ( DCTM_AMSR_RANGE rangeEnum=DCTM_AMSR_RANGE_0_16V; rangeEnum<DCTM_AMSR_RANGE_NUM; rangeEnum = DCTM_AMSR_RANGE(rangeEnum+1) )
            {
                if ( ProgramMode==CAL_MODE )
                    dataLogLimitMultiplier = 1.0;
                else
                    dataLogLimitMultiplier =0.05;

                parameterRangeNum=(int)rangeEnum+1;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );
                // Only execute selected ranges
                if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                //select source range to give maximum source resouloution
                switch (parameterRangeNum)
                {
                    case 1:  HPMeterRange = 0.100;  sourceRange = 3;break;
                    case 2:  HPMeterRange = 1.0;    sourceRange = 3;break;
                    case 3:  HPMeterRange = 10.0;   sourceRange = 3;break;
                    default: HPMeterRange = 100.0;  sourceRange = 4;break;
                }

                MeterManConfigure3458AVoltageRMSAC( METER_BOX_GPIB_ADDR, HPMeterRange, false, 10.0, 8);
                // Test all input connections there is no SEN cal factors
                for ( DCTM_AMSR_CONN_NULL connEnum = DCTM_AMSR_CONN_NULL_DIFF; connEnum<=DCTM_AMSR_CONN_NULL_SE_POS; connEnum = DCTM_AMSR_CONN_NULL(connEnum+1) )
                {
                    pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum);
                    switch (connEnum)
                    {
                    case DCTM_AMSR_CONN_NULL_DIFF:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_DIFF_GAIN;
                        break;
                    case DCTM_AMSR_CONN_NULL_SE_POS:
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_POS_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEP_GAIN;
                        break;
                    case DCTM_AMSR_CONN_NULL_SE_NEG://no SEN connection cal factors
                        frontEndEnum = DCTM_AMSR_CONFIG_SE_NEG_NULL;
                        ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEN_GAIN;
                        break;
                    default:
                        frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                        break;
                    }

                    for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                    {
                        int freqIndex = freqNum-1;
                        if ( ProgramMode==CAL_MODE )
                         progFundFreq = ACMsrResponseFreqs[freqNum];
                        else
                         progFundFreq = ACMsrResponseFreqs[freqNum];

                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && DebugACMsrBitMask&2 ))
                            //make connections 
                            pConnections->ConnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        // Create parameter identifier strings
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, DCTM_AMSR_FILTER_BYPASS, freqNum );

                        // Define Parameter -------------------1------------Gain----------
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NGF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier);

                        FunAmp= meterTestValueArray[rangeEnum];
                        MeterManConfigure3458AVoltageRMSAC( METER_BOX_GPIB_ADDR, HPMeterRange, false, 10.0, 8);


                        // If calibrating set the calibration mode to CCV_PASSED in order to use the calibrated AC source.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_PASSED);
                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, sourceRange, 
                                                      progFundFreq,                 // Fundamental Frequency hz
                                                      FunAmp,                       // Fundamental Amplitude V
                                                      0.0,                          // Fundamental Phase Deg
                                                      numHarms,
                                                      TestharmonicAmplitudes,
                                                      TestharmonicPhases,
                                                      0.00,//-SourceOffset,             // Offset
                                                      DCTM_ASRC_CONFIG_DIFF,            // Output Config Mode,
                                                      SYNCBUS_LINE_DISABLED,                   
                                                      0.00 //SourceCMOffset                              //cm offset
                                                    );  
                        // If calibrating set the calibration mode back to CCV_NOT_RUN.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_NOT_RUN);

                     
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,
                                                            DCTM_AMSR_FILTER_BYPASS,  //no msr filter for ref measurement
                                                            timeDataArrayLen, 
                                                            timeDataArray, 
                                                            true,
                                                            1.0e6,
                                                            0.01,
                                                            SYNCBUS_LINE_DISABLED,
                                                            ACConnection,
                                                            progFundFreq
                                                          );
                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;


                        //only Connect in and read the HP3458A if frequency = 1Khz
                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && DebugACMsrBitMask&2 )) {
							//g_dcv_meter->make_meter_measurement(msrResult);
                            m1 = 2.0*sqrt(2.0)*DMMDIAG.Measure(Dmm_Pin, 0);/*pMeterManDriver->Measure3458A( METER_BOX_GPIB_ADDR )*///Change from RMS to Peak to Peak
						}
                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || !(ProgramMode==VERIFY_MODE && DebugACMsrBitMask&2 ))
                            pConnections->DisconnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen);
                        MsrFilterOffAmp =pACInstrument->GetAmplitude()* nullGainNull*2.0;
                        MsrFilterOffPhase =pACInstrument->GetPhase();
                         
                       //the assumption here is that the AC Null measure circuit has a flat freq response from 1K to 50K
                        //per Carl Karanjeff from tina simulations 05/11/09
                        if (progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE )
                        {
                            //if connection is single ended divide by 2 because source is full diff into HP Meter
                            if (connEnum > DCTM_AMSR_CONN_NULL_DIFF)
                                gainRef = MsrFilterOffAmp/(m1/2.0);
                            else//diff connectiom
                                gainRef = MsrFilterOffAmp/m1;

                            // Dlog Gain
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainRef, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected("Source set to %fHz\t %fVp\n HP Meter Diff measure at 1kHz = %fVpp\n AC meter with filter OFF = %fVpp", progFundFreq, FunAmp, m1, MsrFilterOffAmp);


                            for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                            {
                                int freqIndex = freqNum-1;        
                                double progFundFreq = ACMsrResponseFreqs[freqNum];
                                pDctmCalibration->SetACMsrFrequencyNull( freqIndex, progFundFreq );
                                pDctmCalibration->SetACMsrNullGain (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_BYPASS, connEnum, freqIndex, gainRef); //gainRef
                                pDctmCalibration->SetACMsrNullPhase (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_BYPASS, connEnum, freqIndex, 0.0); //Set phase to zero for filter off
                            }
                          }// end if (progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE )


                       //need to put some calls to the HPMeter in here for real verify
                       if (ProgramMode==VERIFY_MODE )
                       {
                           if (DebugACMsrBitMask&2)
                           {
                                if (connEnum > DCTM_AMSR_CONN_NULL_DIFF)
                                   gainError = (1.0-(m1/(2.0*MsrFilterOffAmp)))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(m1/MsrFilterOffAmp))*1e6;
                           }
                           else
                           {
                               if (connEnum > DCTM_AMSR_CONN_NULL_DIFF)
                                   gainError = (1.0-(2.0*FunAmp/MsrFilterOffAmp))*1e6;
                               else//diff connectiom
                                   gainError = (1.0-(4.0*FunAmp/MsrFilterOffAmp))*1e6;
                           }

                           pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NG, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier);
                           dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainError, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                           rtnBool &= dlgBool;    

                           pDlog->BreakWhenSelected("Source set to %fHz\t %fVp\n AC meter with filter OFF = %fVpp", progFundFreq, FunAmp, MsrFilterOffAmp);

                       }

                       // Plot
                       // Only plot 1kHz and selected Frequencies 
                       if( freqNum==1 || freqNum==Selected_FreqNum )
                       {
                           plotDescription ="";
                           plotDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );
                           pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, plotDescription.getSafeString() );
                       }


                       //get cal factors filter on
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ,freqNum );

                        // If calibrating set the calibration mode to CCV_PASSED in order to use the calibrated AC source.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_PASSED);

                        pDctmDriver->SetACSrcAmplitude(Test_SlotNum, Test_ChanNum,0.0);
                        pDctmDriver->SetACMsrFilter(Test_SlotNum, Test_ChanNum,DCTM_AMSR_FILTER_LOWPASS_200KHZ);
                        pDctmDriver->SetACSrcAmplitude(Test_SlotNum, Test_ChanNum,FunAmp);
						pDctmDriver->WaitWithSlotWrite(10 * 1000, Test_SlotNum);

                        // If calibrating set the calibration mode back to CCV_NOT_RUN.
                        if( ProgramMode==CAL_MODE )  pDctmBoard->SetCalibrated(CCV_NOT_RUN);

                        // Create parameter identifier strings
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ, freqNum );
                        // Define Parameter -------------------1------------Gain----------
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NGF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier);


                        //get measurement with filter on
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                            frontEndEnum,
                                                            DCTM_AMSR_FILTER_LOWPASS_200KHZ,  //Turn on filter for cal measurement
                                                            timeDataArrayLen, 
                                                            timeDataArray, 
                                                            true,
                                                            1.0e6,
                                                            0.01,
                                                            SYNCBUS_LINE_DISABLED,
                                                            ACConnection,
                                                            progFundFreq 
                                                          );
                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;

                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen);
                        MsrFilterOnAmp =pACInstrument->GetAmplitude()* nullGainNull*2.0;
                        MsrFilterOnPhase =pACInstrument->GetPhase();

                        if ((progFundFreq == 1000.0 &&  ProgramMode==CAL_MODE ) || (ProgramMode==VERIFY_MODE && !(DebugACMsrBitMask&2) ))
                            pConnections->DisconnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        if ( ProgramMode==CAL_MODE )
                        {
                            gainVal = (MsrFilterOnAmp/MsrFilterOffAmp)*gainRef;
                            phaseVal = MsrFilterOnPhase -MsrFilterOffPhase; 

                            if (phaseVal > 3.15)
                                phaseVal = phaseVal  - 2.0 * M_PI; //if phase has wrapped undo

                            // Define and Dlog Gain Cal Factor 
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NGF, parameterRangeNum, paramSufix,descriptPrefix ,true,dataLogLimitMultiplier); 
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainVal, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;
                            // Save Gain Cal Factor
                            pDctmCalibration->SetACMsrFrequencyNull( freqIndex, progFundFreq );
                            pDctmCalibration->SetACMsrNullGain (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ, connEnum, freqIndex, gainVal);

                            // Define Parameter -------------------2-----------Phase-----------
                            // Define and Dlog Phase Cal Factor 
                           //pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NPF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier ); 
                          // dlgBool = pDlog->DataLogParameterAndBreakOnFail( phaseVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                           rtnBool &= dlgBool;
                            // Save Gain Cal Factor
                            //pDctmCalibration->SetACMsrNullPhase (Test_ChanNum, rangeEnum, DCTM_AMSR_FILTER_LOWPASS_200KHZ, connEnum, freqIndex, phaseVal);
                       }//end if cal mode

                       if (ProgramMode==VERIFY_MODE )
                       {
                           if (DebugACMsrBitMask&2)
                           {
                                if (connEnum > DCTM_AMSR_CONN_NULL_DIFF)
                                   gainError = (1.0-(m1/(2.0*MsrFilterOnAmp)))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(m1/MsrFilterOnAmp))*1e6;
                           }
                           else
                           {
                                if (connEnum > DCTM_AMSR_CONN_NULL_DIFF)
                                   gainError = (1.0-(2.0*FunAmp/MsrFilterOnAmp))*1e6;
                                else//diff connectiom
                                    gainError = (1.0-(4.0*FunAmp/MsrFilterOnAmp))*1e6;
                           }
                           pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NG, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier);
                           dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainError, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                           rtnBool &= dlgBool;    
                       }//end of if verify

                       // Plot
                       // Only plot 1kHz and selected Frequencies 
                       if( freqNum==1 || freqNum==Selected_FreqNum )
                       {
                           plotDescription ="";
                           plotDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );
                           pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, plotDescription.getSafeString() );
                       }

                       pDlog->BreakWhenSelected("Source set to %fHz\t %fVp\n AC meter with filter ON = %fVpp", progFundFreq, FunAmp, MsrFilterOffAmp);


                       pACInstrument->StopTestSource();
                       // Check each time through the loop to determine if the user has pressed Reset
                       if ( HasUserRequestedReset()==true ) break;

                    } // end of freq loop

                    // Define Parameter -------------------3---------Offset-------------


                    for ( DCTM_AMSR_FILTER filterEnum=DCTM_AMSR_FILTER_LOWPASS_200KHZ; filterEnum<DCTM_AMSR_FILTER_NUM; filterEnum = DCTM_AMSR_FILTER(filterEnum+1) )
                    {
                        FillACMeterParameterStrings( paramSufix, descriptPrefix, connEnum, filterEnum,1 );
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );

                        pConnections->DisconnectAC(Test_SlotNum,Test_ChanNum,ACConnection);
                        pConnections->DisconnectACDvm( Test_SlotNum, Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);

                        switch (connEnum)
                        {
                            case DCTM_AMSR_CONN_NULL_DIFF:
                                frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                                ACConnection =  DCTM_CONNECTION_AM_CV_NULL_DIFF_OFFSET;
                                break;
                            case DCTM_AMSR_CONN_NULL_SE_POS:
                                frontEndEnum = DCTM_AMSR_CONFIG_SE_POS_NULL;
                                ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEP_OFFSET;
                                break;
                            case DCTM_AMSR_CONN_NULL_SE_NEG://no SEN Cal Factors
                                frontEndEnum = DCTM_AMSR_CONFIG_SE_NEG_NULL;
                                ACConnection =  DCTM_CONNECTION_AM_CV_NULL_SEN_OFFSET;
                                break;
                            default:
                                frontEndEnum = DCTM_AMSR_CONFIG_DIFF_NULL;
                                break;

                        }


                        pConnections->ConnectAC(Test_SlotNum,Test_ChanNum,DCTM_CONNECTION_AM_CV_DIRECT_OFFSET);
						pDctmDriver->WaitWithSlotWrite(10 * 1000, Test_SlotNum);
                        pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum,( DCTM_AC_CONN_FH_DUT  | DCTM_AC_CONN_FL_DUT ));
						pDctmDriver->WaitWithSlotWrite(1 * 1000, Test_SlotNum);

                        //take offset measurement
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, parameterRangeNum,
                                                                       frontEndEnum,           
                                                                       filterEnum,
                                                                       timeDataArrayLen, 
                                                                       timeDataArray, 
                                                                       false,
                                                                       1.0e6,
                                                                       0.01,
                                                                       SYNCBUS_LINE_DISABLED,
                                                                       ACConnection ,
                                                                       1000.0
                                                                     );
                        if (measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;



                        offsetVal =0.0;
                        for ( int n=0; n < timeDataArrayLen; n++ )
                            offsetVal = offsetVal + timeDataArray[n];

                        offsetVal = offsetVal / timeDataArrayLen;
                        // Dlog Offset
                        if ( ProgramMode==VERIFY_MODE )
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NO, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier );
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( offsetVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;
                        }

                        if ( ProgramMode==CAL_MODE )
                        {
                            // Define and Dlog Offset Cal Factor -
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AM_NOF, parameterRangeNum, paramSufix,descriptPrefix,false,dataLogLimitMultiplier );
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail(offsetVal, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;            
                            // Save Offset Cal Factors
                            for ( int freqNum=1; freqNum<=NUM_ACMSR_FREQS; freqNum++)
                            {
                                int freqIndex = freqNum-1;        
                                double progFundFreq = ACMsrResponseFreqs[freqNum];
                                pDctmCalibration->SetACMsrFrequencyNull ( freqIndex, progFundFreq );
                                pDctmCalibration->SetACMsrNullOffset (Test_ChanNum, rangeEnum, filterEnum, connEnum, freqIndex, offsetVal);
                            } 
                        }
                        pDlog->BreakWhenSelected("Null Meter Offset connections");

                        //remove the connections
                        pConnections->DisconnectAC(Test_SlotNum,Test_ChanNum,ACConnection);
                        pConnections->DisconnectAC(Test_SlotNum,Test_ChanNum,DCTM_CONNECTION_AM_CV_DIRECT_OFFSET);


                    }//end of offset filter loop

                        pDlog->BreakWhenSelected("AC meter input to GND = %fV",  offsetVal);

                    pACInstrument->StopTestSource();
                } // for frontEndEnum
                if ( HasUserRequestedReset()==true ) break;
            }// for rangeEnum
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
        }

        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}

void dctm_cal::FillACMeterParameterStrings( char* paramSufix, char* descriptPrefix,  DCTM_AMSR_CONN_DIRECT connEnum, DCTM_AMSR_FILTER filterEnum, int freqNum )
{
    // DCTM_AMSR_CONN_DIFF, DCTM_AMSR_CONN_PSEUDO_DIFF, DCTM_AMSR_CONN_SE_POS, DCTM_AMSR_CONN_SE_NEG, DCTM_AMSR_CONN_NUM
    char connPrefix[5][10] =   {  "Diff", "Pse", "SEP", "SEN",  ""  };
    char connSufix[5] [2]  =   {  "D",    "P",    "H",   "L",   "." };

    // DCTM_AMSR_FILTER_LOWPASS_200KHZ, DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_NUM, DCTM_AMSR_FILTER_UNKNOWN
    char filterPrefix[4][10] =   { "LPF",  "By",  ".",  "."  };
    char filterSufix[4][4]   =   { "F",    "B",   ".",  "."  };


    //   DCTM_AMSR_FREQ_DC, DCTM_AMSR_FREQ_1KHZ, DCTM_AMSR_FREQ_2KHZ, DCTM_AMSR_FREQ_5KHZ, DCTM_AMSR_FREQ_10KHZ, DCTM_AMSR_FREQ_NUM
    char freqPrefix[25][10] =   {  "DC","1KHZ","3KHZ","7KHZ","10KHZ",  
                                   "15KHZ","20KHZ", "25KHZ", "30KHZ", "35KHZ",
                                   "40KHZ","42KHZ", "44KHZ", "46KHZ", "48KHZ",
                                   "50KHZ","0", "0", "0", "0"
                                   "0","0", "0", "0", "0"};


    sprintf( paramSufix, "_%s%s%i", connSufix[(int)connEnum], filterSufix[(int)filterEnum], freqNum  );
    sprintf( descriptPrefix, "%s,%s,%s,",  freqPrefix[freqNum] , filterPrefix[(int)filterEnum], connPrefix[(int)connEnum] );


}

 
void dctm_cal::FillACMeterParameterStrings( char* paramSufix, char* descriptPrefix,  DCTM_AMSR_CONN_NULL connEnum, DCTM_AMSR_FILTER filterEnum, int freqNum )
{
    // DCTM_AMSR_CONN_DIFF, DCTM_AMSR_CONN_PSEUDO_DIFF, DCTM_AMSR_CONN_SE_POS, DCTM_AMSR_CONN_SE_NEG, DCTM_AMSR_CONN_NUM
    char connPrefix[5][10] =   {  "NDiff", "NSEP", "NSEN",  ""  };
    char connSufix[5] [3]  =   {  "ND",    "NH",   "NL",    "." };

    // DCTM_AMSR_FILTER_LOWPASS_200KHZ, DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_NUM, DCTM_AMSR_FILTER_UNKNOWN
    char filterPrefix[4][10] =   { "LPF",  "By",  ".",  "."  };
    char filterSufix[4][4]   =   { "F",    "B",   ".",  "."  };


    //   DCTM_AMSR_FREQ_DC, DCTM_AMSR_FREQ_1KHZ, DCTM_AMSR_FREQ_2KHZ, DCTM_AMSR_FREQ_5KHZ, DCTM_AMSR_FREQ_10KHZ, DCTM_AMSR_FREQ_NUM
        char freqPrefix[25][10] =   {  "DC","1KHZ","3KHZ","7KHZ","10KHZ",  
                                       "15KHZ","20KHZ", "25KHZ", "30KHZ", "35KHZ",
                                       "40KHZ","42KHZ", "44KHZ", "46KHZ", "48KHZ",
                                       "50KHZ","0", "0", "0", "0"
                                       "0","0", "0", "0", "0"};
     
    sprintf( paramSufix, "_%s%s%i", connSufix[(int)connEnum], filterSufix[(int)filterEnum], (int)freqNum  );
    sprintf( descriptPrefix, "%s,%s,%s,",  freqPrefix[freqNum] , filterPrefix[(int)filterEnum], connPrefix[(int)connEnum] );
}

