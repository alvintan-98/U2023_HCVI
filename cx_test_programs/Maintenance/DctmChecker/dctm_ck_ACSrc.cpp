//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_ACSrc.cxx
//  Purpose: AC Source Tests for dctm_ck class
//
//-----------------------------------------------------------------------------


// IMPORT LIBRARIES ************************************************************

#include "fftw/dspFunctions.h"
#include "fftw/mathConstants.h"
#include "system/diag/SYSTEMDiag.h"
#include "dctm_ck.h"  
#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

extern bool g_sysPhx;
using namespace DCV;
using UTL::SYSTEMDIAG;
using namespace UTL;

// Large Arrays
static double gs_timeDataArray[ 2000000]; 
static double  gs_freqMagDataArray[ 1000000 ];
static double  gs_freqPhaseDataArray[ 1000000 ];
static double  gs_freqDataArray[1000000];


// File Scope 
static      const unsigned int                 fMaxtimeDataLen = 2000000;
//static      double                              fTimeDataArray[ fMaxtimeDataLen ];
static      const unsigned int                 fMaxfreqDataLen = fMaxtimeDataLen/2; 
//static      double                              fFreqMagDataArray[ fMaxfreqDataLen ];
//static      double                              fFreqPhaseDataArray[ fMaxfreqDataLen ];
static      const  unsigned int                fMaxFFTAvgNum = 16;
static      double                              fFreqMagAvgDataArray[ fMaxfreqDataLen ][ fMaxFFTAvgNum ];


// Notch Amplitude Variable
enum DCTM_ASRC_AMPL
{
    DCTM_ASRC_AMPL_20,
    DCTM_ASRC_AMPL_40,
    DCTM_ASRC_AMPL_60,
    DCTM_ASRC_AMPL_80,
    DCTM_ASRC_AMPL_100,
    DCTM_ASRC_AMPL_NUM
};

//------------------------------------------------------------------------------
// Method: 			ACSource_Ranges_SineDAC()
// Description:		Checks the range gain of the AC source at 1kHz and 10kHz 
//                  with the OVI
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACSource_Ranges_SineDAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;             // AND the dlogBool result with this for each parameter
    bool measBool = true;            // Used to check the return of the get measure status
    bool dlgBool = false;            // true=pass from dlogF or dlogI between function
//    bool passBool = false;           // pass/fail test result 
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    int measRangeNum = 3;
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";
    EV_String rangeString = "";
    EV_String breakString = "";
    EV_String oviNameString = "";
    EV_String dctmAbusRelayNameString = "";
    EV_String dctmACSrcAbusRelayNameString = "";
    EV_String dctmACSrcMtrABusRelayNameString = "";
    EV_String dctmACSrcBPRelayNameString = "";
    EV_String dctmDCMtrBPRelayNameString = "";
    bool isOK = false;

    // frequency variables
    int             fundBin;
    double          fundMag;
    double          binFreq;

    int				freqTestPoint;
    const int       NUM_TEST_FREQ = 2;

    //////////////////////////////////
    // Enter Test Condition Variables
    //////////////////////////////////

    // Dctm AC meter Variables
    const int       numOfHarmonics = 9;
    double          harmonicAmplitudesV[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double          harmonicPhasesDeg[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    const int       dctmACDataLen = 1000;
    double          dctmACDataArray[dctmACDataLen];
    double          sampleFreq =  1000000.0;
    const int       timeDataLen = 10000;
//    double          gs_timeDataArray[timeDataLen];
//    double          dctmACWindowDataArray[timeDataLen];
    const int       freqDataLen = timeDataLen/2;
//    double          gs_freqDataArray[freqDataLen];
    double          MeasWaitReadingDelay = 0.01;

    // Bins for 10000 samples
    const int       dctmACMtrBinForFreq[NUM_TEST_FREQ+1] = 
    {
        //1,        // 100  Hz
        10,         // 1000  Hz
        100         // 10000  Hz
    };

    // AC source test frequency
    const double acSrcTestFreq[NUM_TEST_FREQ] = 
    {
        1e3,        // 1kHz
        10e3        // 10kHz
    };

    unsigned long long acInstrumentConnectsOnBoard =      
    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
    DCTM_AC_CONN_FL_AB24        |   // ASRC_ABUS_L
    DCTM_AC_CONN_MH_AB24        |   // AMTR_ABUS_H
    DCTM_AC_CONN_ML_AB13;           // AMTR_ABUS_L
    unsigned long long acInstrumentConnectsHclb =      
    DCTM_AC_CONN_FH_FHB        |   // BKP_AFH
    DCTM_AC_CONN_FL_FLB        |   // BKP_AFL
    DCTM_AC_CONN_MH_MHB        |   // BKP_AMH
    DCTM_AC_CONN_ML_MLB;           // BKP_AML
    unsigned long long acInstrumentConnects;

    dctmACSrcMtrABusRelayNameString = "ASRC_ABUS_H, ASRC_ABUS_L, AMTR_ABUS_L, AMTR_ABUS_H";

    // Perform the test on Test_Slot and Test_Chan is test is selected
    pDlog->DefineTest( "ACSource_Ranges_SineDAC", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
    {
        // Dlog Header
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Initialize
        // Get ready to test
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        isOK=true;
        if ( isOK == true )
        {
            switch ( ConnectionMode )
            {
                case BACKPLANE_MODE :
                case BACKPLANEHCLB_MODE :
                    acInstrumentConnects = acInstrumentConnectsHclb;
                    break;
                case ONBOARD_MODE :
                default:
                    acInstrumentConnects = acInstrumentConnectsOnBoard;
                    break;
            }
            for ( parameterRangeNum=parameterRangeMax; parameterRangeNum>=1; parameterRangeNum--)
            {
                if ( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                //////////////////////////////////
                // ACTM Connection
                //////////////////////////////////

                // Make the AC Instrument connections
                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC );
                pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum,acInstrumentConnects);


                // Create parameter identifier strings
                char paramSufix[100]="";
                char descriptSuffix[200]="";

                snprintf( descriptSuffix, sizeof(descriptSuffix), ",Msr%iRng%i,Src%i", Test_ChanNum, measRangeNum, Test_ChanNum );


                //////////////////////////////////
                // DCTM AC Check Zero Offset
                //////////////////////////////////

                // Define Flt Parameter -------------------2----------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_SOZ_AM, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); // example using Spec Class

                // Set test source amplitude to zero
                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                              1e3,               // Fundamental Frequency hz
                                              0.0,              // Fundamental Amplitude V
                                              0.0,                                          // Fundamental Phase Deg
                                              numOfHarmonics,
                                              harmonicAmplitudesV,
                                              harmonicPhasesDeg,
                                              0.0,                                          // SineDAC Offset
                                              DCTM_ASRC_CONFIG_DIFF,    // Set to Full Diff for measure with DCTM
                                              SYNCBUS_LINE_DISABLED
                                            );      


				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);


                // DCTM AC Measure Zero Offset
                measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, 
                                                    DCTM_AMSR_CONFIG_DIFF,
                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                    dctmACDataLen,
                                                    dctmACDataArray,
                                                    false,  // source clock
                                                    1.0e6, // meter clock sample rate hz if source clock false
                                                    MeasWaitReadingDelay,   // delay sec
                                                    SYNCBUS_LINE_DISABLED,
                                                    DCTM_CONNECTION_A_NUM,
                                                    0.0 );

                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                rtnBool &= measBool;

                // Calculate DC Offset - Note: meter inversion in direct mode
                double dcOffset = -ArrayAverage( dctmACDataArray, dctmACDataLen);

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dcOffset, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                breakString="";
                breakString.concatSprintf( "AC Test Source is Set and Started\n Chan %i AC source DC Offset set to %fV\n AC Measure Zero Offset %fV\n", Test_ChanNum, 0.0, dcOffset );
                breakString.concatSprintf( " ACSource connected to ACMeter though ABUS relays:\n %s", dctmACSrcMtrABusRelayNameString.getSafeString() );
                pDlog->BreakWhenSelected( breakString.getSafeString() );



                //////////////////////////////////
                // DCTM AC Check Positive Offset
                //////////////////////////////////

                // Define Flt Parameter -------------------1----------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_SOP_AM, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); // example using Spec Class

                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                              1e3,              // Fundamental Frequency hz
                                              0.0,              // Fundamental Amplitude V
                                              0.0,              // Fundamental Phase Deg
                                              numOfHarmonics,
                                              harmonicAmplitudesV,
                                              harmonicPhasesDeg,
                                              ACSrcRngMaxV[parameterRangeNum],  // SineDAC Offset
                                              DCTM_ASRC_CONFIG_DIFF,            // Set to Full Diff for measure with DCTM
                                              SYNCBUS_LINE_DISABLED
                                            );      

                // Pulse appropriate CPU Trigger Register Bit
                //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // DCTM AC Measure Positive Offset
                measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, 
                                                    DCTM_AMSR_CONFIG_DIFF,
                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                    dctmACDataLen,
                                                    dctmACDataArray,
                                                    false,  // source clock
                                                    1.0e6, // meter clock sample rate hz if source clock false
                                                    MeasWaitReadingDelay,   // delay sec
                                                    SYNCBUS_LINE_DISABLED,
                                                    DCTM_CONNECTION_A_NUM,
                                                    0.0 );

                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                rtnBool &= measBool;

                // Calculate DC Offset
                dcOffset = ArrayAverage( dctmACDataArray, dctmACDataLen);

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dcOffset, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                breakString="";
                breakString.concatSprintf( "AC Test Source is Set and Started\n Chan %i AC source DC Offset set to %fV\n AC Measure Positive Offset %fV\n", Test_ChanNum, ACSrcRngMaxV[parameterRangeNum], dcOffset );
                breakString.concatSprintf( " ACSource connected to ACMeter though ABUS relays:\n %s", dctmACSrcMtrABusRelayNameString.getSafeString() );
                pDlog->BreakWhenSelected( breakString.getSafeString() );


                //////////////////////////////////
                // DCTM AC Check Negative Offset
                //////////////////////////////////

                // Define Flt Parameter -------------------2----------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_SON_AM, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); // example using Spec Class

                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                              1e3,              // Fundamental Frequency hz
                                              0.0,              // Fundamental Amplitude V
                                              0.0,              // Fundamental Phase Deg
                                              numOfHarmonics,
                                              harmonicAmplitudesV,
                                              harmonicPhasesDeg,
                                              -ACSrcRngMaxV[parameterRangeNum],  // SineDAC Offset
                                              DCTM_ASRC_CONFIG_DIFF,            // Set to Full Diff for measure with DCTM
                                              SYNCBUS_LINE_DISABLED
                                            );      

                // Pulse appropriate CPU Trigger Register Bit
                //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // DCTM AC Measure Negative Offset
                measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, 
                                                    DCTM_AMSR_CONFIG_DIFF,
                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                    dctmACDataLen,
                                                    dctmACDataArray,
                                                    false,  // source clock
                                                    1.0e6, // meter clock sample rate hz if source clock false
                                                    MeasWaitReadingDelay,   // delay sec
                                                    SYNCBUS_LINE_DISABLED,
                                                    DCTM_CONNECTION_A_NUM,
                                                    0.0 );

                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                rtnBool &= measBool;

                // Calculate DC Offset - Note: meter inversion in direct mode
                dcOffset = ArrayAverage( dctmACDataArray, dctmACDataLen);

                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dcOffset, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;

                breakString="";
                breakString.concatSprintf( "AC Test Source is Set and Started\n Chan %i AC source DC Offset set to %fV\n AC Measure Negative Offset %fV\n", Test_ChanNum, -ACSrcRngMaxV[parameterRangeNum], dcOffset );
                breakString.concatSprintf( " ACSource connected to ACMeter though ABUS relays:\n %s", dctmACSrcMtrABusRelayNameString.getSafeString() );
                pDlog->BreakWhenSelected( breakString.getSafeString() );


                // Set test source amplitude back to zero
                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                              1e3,               // Fundamental Frequency hz
                                              0.0,              // Fundamental Amplitude V
                                              0.0,                                          // Fundamental Phase Deg
                                              numOfHarmonics,
                                              harmonicAmplitudesV,
                                              harmonicPhasesDeg,
                                              0.0,                                          // SineDAC Offset
                                              DCTM_ASRC_CONFIG_DIFF,    // Set to Full Diff for measure with DCTM
                                              SYNCBUS_LINE_DISABLED
                                            );      


				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Stop the AC Source
                pACInstrument->StopTestSource();


                for ( freqTestPoint=1; freqTestPoint<=NUM_TEST_FREQ; freqTestPoint++)
                {
                    // Program the test frequecy
                    double progFundFreq = acSrcTestFreq[freqTestPoint-1];

                    // Create parameter identifier strings
                    snprintf( descriptSuffix, sizeof(descriptSuffix), ",%.0fKHz,Msr%dRng%d,Src%d", progFundFreq/1000.0, Test_ChanNum, measRangeNum, Test_ChanNum );

                    // Define Flt Parameter -------------------4----------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_SG_AM, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); // example using Spec Class

                    double progFundAmplitude = ACSrcRngMaxV[parameterRangeNum];
                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  progFundFreq,               // Fundamental Frequency hz
                                                  progFundAmplitude,              // Fundamental Amplitude V
                                                  0.0,                                          // Fundamental Phase Deg
                                                  numOfHarmonics,
                                                  harmonicAmplitudesV,
                                                  harmonicPhasesDeg,
                                                  0.0,                                          // SineDAC Offset
                                                  DCTM_ASRC_CONFIG_DIFF,    // Set to Full Diff for measure with DCTM
                                                  SYNCBUS_LINE_DISABLED
                                                );      

                    // Pulse appropriate CPU Trigger Register Bit
                    //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    //////////////////////////////////
                    // DCTM AC Measure
                    //////////////////////////////////
                    measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, 
                                                        DCTM_AMSR_CONFIG_DIFF,
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                        timeDataLen,
                                                        gs_timeDataArray,
                                                        false,  // source clock
                                                        sampleFreq, // meter clock sample rate hz if source clock false
                                                        MeasWaitReadingDelay,   // delay sec
                                                        SYNCBUS_LINE_DISABLED,
                                                        DCTM_CONNECTION_A_NUM,
                                                        0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    // Get Mag Array; Determine Fundamental Magnitude in volts peak
                    LogdBV( timeDataLen, gs_timeDataArray, gs_freqDataArray);

                    binFreq = sampleFreq / (double)(timeDataLen);
                    fundBin = dctmACMtrBinForFreq[freqTestPoint-1];
                    fundMag = pow( 10.0, gs_freqDataArray[fundBin]/20.0)*MLIB_SQRT2;


                    char xAxisDescscription[100] = "";
                    int xAxisLen = timeDataLen / dctmACMtrBinForFreq[freqTestPoint-1];
                    pPlot->SaveData( (char*)"/tmp/ACSource_Ranges_SineDAC_TimeData.dat", gs_timeDataArray, timeDataLen );
                    sprintf( plotDescription, "ACSource SineDAC, AC Meter Capture, Slot %d Chan %d Range %d Test Freq %d Hz", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)acSrcTestFreq[freqTestPoint-1] );
                    sprintf(  xAxisDescscription, "Points (1 point = %.3E sec)",1.0/sampleFreq);
                    pPlot->PlotData( Plot_AC_SourceRangesSineDAC, "/tmp/ACSource_Ranges_SineDAC_TimeData.dat", plotDescription, xAxisDescscription, 1, xAxisLen, false, "Volts", -2.0*progFundAmplitude, +2.0*progFundAmplitude, false, "Volts vs Time" );

                    xAxisLen = freqDataLen / 3;
                    sprintf( fileNameString, "/tmp/ACSource_Ranges_SineDAC_FFTDataS%dC%dR%dFreq%d.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)acSrcTestFreq[freqTestPoint-1] );
                    pPlot->SaveData( (char*)fileNameString, gs_freqDataArray, freqDataLen  );
                    sprintf( plotDescription, "ACSource SineDAC, AC Meter Capture Filter On, Slot %d Chan %d Range %d Test Freq %d Hz", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)acSrcTestFreq[freqTestPoint-1] );
                    sprintf(  xAxisDescscription, "Bins (1 bin = %.1f Hz)",binFreq);
                    pPlot->PlotData( Plot_AC_SourceRangesSineDAC, fileNameString, plotDescription, xAxisDescscription, 1, xAxisLen, false, "dBV", -140.0, 40.0, false, "Magnitude FFT" );

                    // Meas value
                    double dlogValue = 2.0*fundMag; // peak to peak voltage
                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlogValue, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    breakString="";
                    breakString.concatSprintf( "AC Test Source is Set and Started\n Chan %i AC source is Set to %.2f KHz %f Vp\n", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude );
                    breakString.concatSprintf( " ACSource connected to ACMeter though ABUS relays:\n %s", dctmACSrcMtrABusRelayNameString.getSafeString() );
                    pDlog->BreakWhenSelected( breakString.getSafeString() );

                    // Stop the AC Source
                    pACInstrument->StopTestSource();

                    // Check each time through the loop to determine if the user has pressed Reset
                    if ( HasUserRequestedReset()==true ) break;
                } // for freqTestPoint

                //////////////////////////////////
                // ACTM Disconnection
                //////////////////////////////////

                // Make the AC Instrument connections
                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC );
                pDctmDriver->DisconnectAC( Test_SlotNum, Test_ChanNum,acInstrumentConnects);

				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                // Check each time through the loop to determine if the user has pressed Reset
                if ( HasUserRequestedReset()==true ) break;
            }// for parameterRangeNum
        } // isOK Connection

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ACSource_RangesCorrectionDAC()
// Description:		Checks the range gain the correction DAC for the 9 harmonics 
//                  of the 1kHz fundamental using the DCTM
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACSource_Ranges_CorrectionDAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;             // AND the dlogBool result with this for each parameter
    bool measBool = true;            // Used to check the return of the get measure status
    bool dlgBool = false;            // true=pass from dlogF or dlogI between function
//    bool passBool = false;           // pass/fail test result
    int parameterRangeNum = 1;
    int parameterRangeMax = 4;
    int measRangeNum = 1;   // msr range 1 = 0.16V
    char plotDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";
//    UINT oviChannel;                    // Ovi Channel to use 
    EV_String rangeString = "";
    EV_String breakString = "";
    EV_String oviNameString = "";
    EV_String dctmAbusRelayNameString = "";
    EV_String dctmACSrcAbusRelayNameString = "";
    EV_String dctmACSrcMtrABusRelayNameString = "";
    EV_String dctmACSrcBPRelayNameString = "";
    EV_String dctmDCMtrBPRelayNameString = "";
    bool isOK = false;

    //////////////////////////////////
    // Enter Test Condition Variables
    //////////////////////////////////
    const int       numOfHarmonics = 9;

    // intermediate variables
    int             harmonicBin;
    double          harmonicMag;
    double          binFreq;

    // Dctm AC meter Variables
    double          sampleFreq =  1000000.0;
//    double          samplePeriod = 1.0/sampleFreq;
    const int       numSamples = 10000;
    const int       timeDataLen = numSamples;
//    double          gs_timeDataArray[timeDataLen];
    const int       freqDataLen = numSamples/2;
//    double          gs_freqDataArray[freqDataLen];
    double          MeasWaitReadingDelay = 0.01; 


    // Bin number for associated test frequency
    // To avoid overlaps between harmonic distortion components and signal components
    // we should select bins that are mutually prime with the number of samples and with one another.
    // TODO: Check for intermodulation components (2nd and 3rd order components -- the sum and differences between any two testTones)
    const int       NUM_TEST_FREQ = numOfHarmonics;

    // Bins for 60000 samples -- Where harmonicBin = Freq * numSamples / sampleFreq
    const int       harmFreqBinArray[NUM_TEST_FREQ] = 
    {
        //1,        // 100  Hz
        //10,       // 1000  Hz // Fundamental
        20,	    // 2000  Hz
        30,	    // 3000  Hz
        40,	    // 4000  Hz
        50,	    // 5000  Hz
        60,	    // 6000  Hz
        70,	    // 7000  Hz
        80,	    // 8000  Hz
        90,	    // 9000  Hz
        100         // 10000  Hz
    };

    // AC Connections for connecting the AC Source to the Abus relays
//    unsigned long long dctmACSourceABRelays = 
    // DCTM_AC_CONN_FH_DUT         | // This relay is set by the DCTM_DSRC_DIFF_MODE
    // DCTM_AC_CONN_FL_DUT         | // This relay is set by the DCTM_DSRC_DIFF_MODE
//    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
//    DCTM_AC_CONN_FL_AB24;           // ASRC_ABUS_L

    dctmACSrcAbusRelayNameString = "ASRC_ABUS_H, ASRC_ABUS_L";

    // AC Connections for connecting the AC Source to AC Meter Differential Inputs
    unsigned long long acInstrumentConnectsOnBoard =      
    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
    DCTM_AC_CONN_FL_AB24        |   // ASRC_ABUS_L
    DCTM_AC_CONN_MH_AB24        |   // AMTR_ABUS_H
    DCTM_AC_CONN_ML_AB13;           // AMTR_ABUS_L

    unsigned long long acInstrumentConnectsHclb =      
    DCTM_AC_CONN_FH_FHB        |   // BKP_AFH
    DCTM_AC_CONN_FL_FLB        |   // BKP_AFL
    DCTM_AC_CONN_MH_MHB        |   // BKP_AMH
    DCTM_AC_CONN_ML_MLB;           // BKP_AML
    unsigned long long acInstrumentConnects;      

    dctmACSrcMtrABusRelayNameString = "ASRC_ABUS_H, ASRC_ABUS_L, AMTR_ABUS_L, AMTR_ABUS_H";


    // Perform the test on Test_Slot and Test_Chan is test is selected
    pDlog->DefineTest( "ACSource_Ranges_CorrectionDAC", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests
    if ( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */)
    {
        // Dlog Header
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Initialize
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum );

        //////////////////////////////////
        // DCTM Connection
        //////////////////////////////////

        // Make the AC Instrument connections
        //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC );
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE :
            case BACKPLANEHCLB_MODE :
                acInstrumentConnects = acInstrumentConnectsHclb;
                break;
            case ONBOARD_MODE :
            default:
                acInstrumentConnects = acInstrumentConnectsOnBoard;
                break;
        }
        pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum,acInstrumentConnects);
		if(g_sysPhx)
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
		else
			pDctmDriver->WaitmSec(10);

        isOK=true;
        if( isOK == true )
        {
			if(g_sysPhx)
			{		
				PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
				PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
			}

            // Test on highest range only
            for ( parameterRangeNum=parameterRangeMax; parameterRangeNum>=parameterRangeMax; parameterRangeNum--)
            {
                //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                //////////////////////////////////
                // DCTM Connection
                //////////////////////////////////

                // Make the AC Instrument connections
                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC );
                pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum, acInstrumentConnects);
				if(g_sysPhx)
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
				else
					pDctmDriver->WaitmSec(10);


                // AC source test frequency
                double fundamentalFreq = 1e3;        // 1kHz
//                int sourceCycles;
                double harmAmpl = ACSrcRngMaxV[parameterRangeNum];  // actual harmonic amplitudes are -43.8dB (or 1/156) of SineDAC
                double harmonicAmplitudesV[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0 };
                double harmonicPhasesDeg[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0 };

                // Check each individual harmonic amplitude by setting it to ACSrcRngMaxV while all other harmonics are programmed to 0.0V
                for( int freqTestPoint=1; freqTestPoint<=NUM_TEST_FREQ; freqTestPoint++)
                {
                    // Create parameter identifier strings
                    char paramSufix[100]="";
                    char descriptSuffix[200]="";
                    // Create parameter identifier strings
                    snprintf( paramSufix, sizeof(paramSufix), "_%i", (int)((1+freqTestPoint)*fundamentalFreq/1000.0) );
                    snprintf( descriptSuffix, sizeof(descriptSuffix), ",%ikHz,Msr%iRng%i,Src%i", (int)((1+freqTestPoint)*fundamentalFreq/1000.0), Test_ChanNum, measRangeNum, Test_ChanNum );

                    // Define Flt Parameter -------------------1----------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_CG, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                    // Set the test harmonic amplitude to ACSrcRngMaxV
                    harmonicAmplitudesV[freqTestPoint-1] = harmAmpl;  


                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  fundamentalFreq,                  // Fundamental Frequency hz
                                                  0.0,                              // Fundamental Amplitude V
                                                  0.0,                              // Fundamental Phase Deg
                                                  numOfHarmonics,
                                                  harmonicAmplitudesV,
                                                  harmonicPhasesDeg,
                                                  0.0,                              // SineDAC Offset
                                                  DCTM_ASRC_CONFIG_DIFF,            // Set to Full Diff for measure with DCTM
                                                  SYNCBUS_LINE_1
                                                );      
					pDctmDriver->WaitmSec(10);

                    // Pulse appropriate CPU Trigger Register Bit
                    //pSbaDriver->SyncBusCPUTrigger(SbaSlot, SYNCBUS_LINE_1);
					if (g_sysPhx){
						PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
						pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
					}else {
						tester->TriggerSyncBus( Test_SlotNum, SYNCBUS_LINE_1);
						pDctmDriver->WaitmSec(10);
					}

                    //////////////////////////////////
                    // DCTM AC Measure
                    //////////////////////////////////
                    measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, 
                                                        DCTM_AMSR_CONFIG_DIFF,
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                        timeDataLen,
                                                        gs_timeDataArray,
                                                        false,  // source clock
                                                        sampleFreq, // meter clock sample rate hz if source clock false
                                                        MeasWaitReadingDelay,   // delay sec
                                                        SYNCBUS_LINE_DISABLED,
                                                        DCTM_CONNECTION_A_NUM,
                                                        0.0);

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    // Get Mag Array; Determine Fundamental Magnitude in volts peak
                    LogdBV( timeDataLen, gs_timeDataArray, gs_freqDataArray);

                    binFreq = sampleFreq / (double)(numSamples);
                    harmonicBin = harmFreqBinArray[freqTestPoint-1];
                    harmonicMag = pow( 10.0, gs_freqDataArray[harmonicBin]/20.0)*MLIB_SQRT2;

                    // Meas value
                    double dlogValue = 2.0*harmonicMag; // peak to peak voltage

                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlogValue, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    char xAxisDescscription[100] = "";
                    int xAxisLen = timeDataLen / harmFreqBinArray[freqTestPoint-1];
                    pPlot->SaveData( (char*)"/tmp/ACSource_Ranges_CorrectionDAC_TimeData.dat", gs_timeDataArray, timeDataLen );
                    snprintf( plotDescription, sizeof(plotDescription), "ACSource CorrectionDAC, AC Meter Capture, Slot %d Chan %d Range %d Harmonic Freq %d Hz", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)((1+freqTestPoint)*fundamentalFreq) );
                    snprintf(  xAxisDescscription, sizeof(xAxisDescscription), "Points (1 point = %.3E sec)",1.0/sampleFreq);
                    pPlot->PlotData( Plot_AC_SourceRangesCorrectionDAC, "/tmp/ACSource_Ranges_CorrectionDAC_TimeData.dat", plotDescription, xAxisDescscription, 1, xAxisLen, false, "Volts", -harmAmpl/50.0, +harmAmpl/50.0, false, "Volts vs Time" );

                    snprintf( fileNameString, sizeof(fileNameString), "/tmp/ACSource_Ranges_CorrectionDAC_FFTDataS%dC%dR%dFreq%d.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)1e3 );
                    pPlot->SaveData( (char*)fileNameString, gs_freqDataArray, freqDataLen  );
                    snprintf( plotDescription, sizeof(plotDescription), "ACSource CorrectionDAC, AC Meter Capture, Slot %d Chan %d Range %d Harmonic Freq %d Hz", Test_SlotNum, Test_ChanNum, parameterRangeNum, (int)((1+freqTestPoint)*fundamentalFreq) );
                    snprintf(  xAxisDescscription, sizeof(xAxisDescscription), "Bins (1 bin = %.1f Hz)",binFreq);
                    pPlot->PlotData( Plot_AC_SourceRangesCorrectionDAC, fileNameString, plotDescription, xAxisDescscription, 1, freqDataLen, false, "dBV", -140.0, 20.0, false, "Magnitude FFT" );

                    breakString="";
                    breakString.concatSprintf( "Test Measure Array is Captured\n %sRng%i\n ACSource connected to ACMeter though ABUS relays:\n %s",
                                               descriptSuffix, parameterRangeNum, dctmACSrcMtrABusRelayNameString.getSafeString() );
                    pDlog->BreakWhenSelected( breakString.getSafeString() );

                    // Set test harmonic amplitude back to 0.0V
                    harmonicAmplitudesV[freqTestPoint-1] = 0.0;       

                    // Check each time through the loop to determine if the user has pressed Reset
                    if ( HasUserRequestedReset()==true ) break;
                } // for freqTestPoint

                // Stop the AC Source
                pACInstrument->StopTestSource();

                //////////////////////////////////
                // DCTM Disconnection
                //////////////////////////////////

                // Make the AC Instrument connections
                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC );
                pDctmDriver->DisconnectAC( Test_SlotNum, Test_ChanNum,acInstrumentConnects);
				if(g_sysPhx)
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
				else
					pDctmDriver->WaitmSec(10);


            }// for parameterRangeNum
        } // isOK Connection

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault(Test_SlotNum);
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
    } // end if( IsUserSelectedTest() )

    return( rtnBool );
}
bool dctm_ck::ACSource_Ranges_ComModeDAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 0;
    double measureOviV;                                 // measured OVI voltage
    double m2;                                // measured OVI voltage
    double m1;                                // measured OVI voltage
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    EV_String oviNameString = "";
    EV_String dcBrdRelayNameString = "";
    EV_String acBrdRelayNameString = "";
//    UINT oviChannel, oviChannel1;

    // Holds ABus relay values for connecting DCTM board to ABus - dependent on the channel number selected
    unsigned long long dctmACBusRelays;
    unsigned long long dctmDCBusRelays;

    // Connections for Pmu to AB1 and then connected to one side of each of the AC ABUS1..4 relays
    unsigned long long dctmDCPmuAbusRelays =
        DCTM_DC_CONN_RELAY_BRD_AB1_AB2    | 
        DCTM_DC_CONN_RELAY_BRD_AB1_HPMH   | 
        DCTM_DC_CONN_RELAY_BRD_AB3_HPMH   |
        DCTM_DC_CONN_RELAY_BRD_AB3_AB4    ;
        
    if(!g_sysPhx)
      dctmDCPmuAbusRelays |= DCTM_CONN_RELAY_BRD_AB1_AB12;

    // Connections for connecting the DC ABus Relays to the Cal Bus Relays
//    unsigned long long dctmDCAbus12Relays =
//    DCTM_DC_CONN_RELAY_BRD_AB1_HPMH   | // AB1_HPMH path to Cal Bus
//    DCTM_DC_CONN_RELAY_BRD_AB2_HPML;    // AB2_HPML path to Cal Bus

//    unsigned long long dctmDCAbus34Relays =
//    DCTM_DC_CONN_RELAY_BRD_AB3_HPMH   | // AB3_HPMH path to Cal Bus
//    DCTM_DC_CONN_RELAY_BRD_AB4_HPML;    // AB4_HPML path to Cal Bus

    // Connections for connecting the AC Source to the Cal Bus Relays
//    unsigned long long dctmDCCalBusRelays =
//    DCTM_CONN_RELAY_BRD_34401_FH        | // 34401_FH
//    DCTM_CONN_RELAY_BRD_34401_FL;         // 34401_FL

    // Connections for connecting the AC ABus Relays to the Cal Bus Relays
    unsigned long long dctmACAbus12Relays =
    DCTM_AC_CONN_BRD_AB1   | // ABUS1
    DCTM_AC_CONN_BRD_AB2;    // ABUS2

    unsigned long long dctmACAbus34Relays =
    DCTM_AC_CONN_BRD_AB3   | // ABUS3
    DCTM_AC_CONN_BRD_AB4;    // ABUS4

    unsigned long long dctmACSrcToAbusRelays =
    //DCTM_AC_CONN_FH_DUT         |   // ASRC_OUT_H -- This relay is set by the DCTM_DSRC_DIFF_MODE
    //DCTM_AC_CONN_FL_DUT         |   // ASRC_OUT_L -- This relay is set by the DCTM_DSRC_DIFF_MODE
    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
    DCTM_AC_CONN_FL_AB24;           // ASRC_ABUS_L

    unsigned long long dctmACSrcToDUTRelays =
    DCTM_AC_CONN_FH_FHB        |   // BPK_AFH
    DCTM_AC_CONN_FL_FLB;           // BPK_AFL

    // Set AC and DC relay connection variables based on Test_ChanNum 
    switch ( ConnectionMode )
    {
        case BACKPLANE_MODE :
        case BACKPLANEHCLB_MODE :
            dctmDCBusRelays = 0;
            dctmACBusRelays = dctmACSrcToDUTRelays;
            break;
        case ONBOARD_MODE :
        default:
    if (Test_ChanNum == 1 || Test_ChanNum == 2)
    {   // For Dctm Chan1 or Chan2 connect to Abus1 & Abus2
        dctmDCBusRelays = dctmDCPmuAbusRelays;
        dctmACBusRelays = dctmACAbus12Relays | dctmACSrcToAbusRelays;
        dcBrdRelayNameString =  "AB1_AB12, AB1_AB2, AB1_HPMH, AB3_HPMH, AB3_AB4";
        acBrdRelayNameString =  "ASRC_OUT_H, ASRC_OUT_L, ASRC_ABUS_H, ASRC_ABUS_L, ABUS1 or ABUS2";
    }
    // For Dctm Chan3 or Chan4 connect to Abus3 & Abus4
    else if (Test_ChanNum == 3 || Test_ChanNum == 4)
    {
        dctmDCBusRelays = dctmDCPmuAbusRelays;
        dctmACBusRelays = dctmACAbus34Relays | dctmACSrcToAbusRelays;
        dcBrdRelayNameString =  "AB1_AB12, AB1_AB2, AB1_HPMH, AB3_HPMH, AB3_AB4";
        acBrdRelayNameString =  "ASRC_OUT_H, ASRC_OUT_L, ASRC_ABUS_H, ASRC_ABUS_L, ABUS3 ot ABUS4";
    }
            break;
    }


    pDlog->DefineTest( (char*)"ACSource_Ranges_ComModeDAC",  (char*)"", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */)
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Intialize for the board being tested
        //pOviDriver->BoardInit(OviSlot);
        g_pmu->init(Test_SlotNum); 
        int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
        
        //int pmu_chan1 = pmu_chan + 1;

//        pSbaDriver->BoardInit(SbaSlot);
        pDctmDriver->SetDefault(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Set AC source to Full Differential Mode
//pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);
        pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

        // Close Test Path relays
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE :
            case BACKPLANEHCLB_MODE :
                // For DC
                //oviChannel = OVI_CHAN7;
                //oviChannel1 = OVI_CHAN8;
                pConnections->connect_hclb_DCLoadBus(Test_SlotNum, Test_ChanNum);
                break;
            case ONBOARD_MODE :
            default:
                //oviChannel = OVI_CHAN1;
                //oviChannel1 = OVI_CHAN2;
                pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmDCBusRelays);
                break;
        }
        pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, dctmACBusRelays);

        // Set the AC source Common Mode offset
        pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

        // Set up OVI for differential measurements
        // Connections for connecting the OVI Ch1 force and sense to CAL_FORCE_LO and OVI Ch2 force and sense to CAL_FORCE_HI
        // Connect to Analog Bus
        switch ( ConnectionMode )
        {
            case BACKPLANE_MODE :
            case BACKPLANEHCLB_MODE :
                //pOviDriver->Connect(OviSlot, oviChannel, OVI_REMOTE);
                //pOviDriver->Connect(OviSlot, oviChannel1, OVI_REMOTE);
                //g_pmu->connect_force( Test_SlotNum, pmu_chan);
                //g_pmu->connect_force( Test_SlotNum, pmu_chan1);
                break;
            case ONBOARD_MODE :
            default:
                //SsbaAbus1Abus2CalForceLo(SbaSlot,  true);
                //SsbaAbus3Abus4CalForceHi(SbaSlot,  true);
                //pOviDriver->ConnectAnalog(OviSlot, oviChannel, OVI_REMOTE);
                //pOviDriver->ConnectAnalog(OviSlot, oviChannel1, OVI_REMOTE);
                //g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close all analog bus relays
                //g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
                //g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan1, 3);
                //g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan1, 4);
                break;
        }

        if(g_sysPhx){
              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
        
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false, false, false, false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            }
            else{
              g_pmu->close_relay_analog_bus_hi( Test_SlotNum, pmu_chan, 1);// close all analog bus relays
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            }

        // Set Ovi test current to 0.0mA with +/-12V clamp
        //pOviDriver->SetCurrent(OviSlot, oviChannel, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        //pOviDriver->SetCurrent(OviSlot, oviChannel1, 0.0 mA, 12.0, -12.0, OVI_RANGE_5MA);
        g_pmu->force( Test_SlotNum, pmu_chan, 12.0, 12.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
        //g_pmu->force( Test_SlotNum, pmu_chan1, 12.0, 12.0, 0.0, 5.0e-3, DcvPmu::ForceCurrent);
        if(!g_sysPhx)
          g_pmu->connect_force(Test_SlotNum, pmu_chan);  // LOCAL 
        g_pmu->close_local_ground_sense( Test_SlotNum);

        // Define Flt Parameter -------------------1----------------------
        pDlog->DefineParameter( "AS_CMP", parameterRangeNum, 10.0, "V", between, 9.3, 10.7, "Pos,RngV,AC,Src,CM Offset", "TBD");

        // Set the AC source Common Mode offset
        pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 10.0 ); // TODO: replace


        // Connect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, oviChannel);
        //pOviDriver->GateOn(OviSlot, oviChannel1);
        g_pmu->gate_on( Test_SlotNum, pmu_chan);
        //g_pmu->gate_on( Test_SlotNum, pmu_chan1);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        //m1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 1000);
        g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmu_chan, (g_sysPhx)?600:1000, 10e-6, &m1);

        sprintf( readingDescription,"%s meas FL ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 10.0, 0.2, readingDescription, 2);

        // Disconnect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Connect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //m2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel1, 1000);
        //g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan1, 16.0);
        g_pmu->measure_average(Test_SlotNum, pmu_chan, (g_sysPhx)?600:1000, 10e-6, &m2);

        sprintf( readingDescription,"%s meas FH ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", 10.0, 0.2, readingDescription, 2);
        measureOviV = (m2 + m1)/2;

        // Disconnect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV full scale value.\n", 10.0 );
        breakString.concatSprintf( " PMU measument %f, Test limit %fV +/- 0.2V.\n", measureOviV, 10.0 );
        breakString.concatSprintf( " PMU FH measument %f.\n", m2 );
        breakString.concatSprintf( " PMU FL measument %f.\n", m1 );
        breakString.concatSprintf( " DC board path relays %s.\n", dcBrdRelayNameString.getSafeString() );
        breakString.concatSprintf( " AC board path relays %s.\n", acBrdRelayNameString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        //pOviDriver->GateOff(OviSlot, oviChannel1);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
//g_pmu->gate_off( Test_SlotNum, pmu_chan1);

        // Define Flt Parameter -------------------2----------------------
        pDlog->DefineParameter( "AS_CMZ", parameterRangeNum, 0.0, "V", between, -0.1, 0.1, "Zero,RngV,AC,Src,CM Offset", "TBD");

        // Set the AC source Common Mode offset
        pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0 );

        // Connect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, oviChannel);
        //pOviDriver->GateOn(OviSlot, oviChannel1);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
//g_pmu->gate_on( Test_SlotNum, pmu_chan1);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        //m1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 1000);
//g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure_average(Test_SlotNum, pmu_chan,(g_sysPhx)?600:1000, 10e-6, &m1);

        sprintf( readingDescription,"%s meas FL ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", 0.0, 0.1, readingDescription, 2);

        // Disconnect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Connect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //m2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel1, 1000);
//g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan1, 16.0);
g_pmu->measure_average(Test_SlotNum, pmu_chan, (g_sysPhx)?600:1000, 10e-6, &m2);

        sprintf( readingDescription,"%s meas FH ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", 0.0, 0.1, readingDescription, 2);
        measureOviV = (m2 + m1)/2;

        // Disconnect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV mid scale value.\n", 0.0 );
        breakString.concatSprintf( " PMU measument %f, Test limit %fV +/- 0.1V.\n", measureOviV, 0.0 );
        breakString.concatSprintf( " PMU FH measument %f.\n", m2 );
        breakString.concatSprintf( " PMU FL measument %f.\n", m1 );
        breakString.concatSprintf( " DC board path relays %s.\n", dcBrdRelayNameString.getSafeString() );
        breakString.concatSprintf( " AC board path relays %s.\n", acBrdRelayNameString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        //pOviDriver->GateOff(OviSlot, oviChannel1);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
//g_pmu->gate_off( Test_SlotNum, pmu_chan1);

        // Define Flt Parameter -------------------3----------------------
        pDlog->DefineParameter( "AS_CMN", parameterRangeNum, -10.0, "V", between, -10.7, -9.3, "Neg,RngV,AC,Src,CM Offset", "TBD");

        // Set the AC source Common Mode offset
        pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, -10.0 );

        // Connect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Apply the test current
        //pOviDriver->GateOn(OviSlot, oviChannel);
        //pOviDriver->GateOn(OviSlot, oviChannel1);
g_pmu->gate_on( Test_SlotNum, pmu_chan);
//g_pmu->gate_on( Test_SlotNum, pmu_chan1);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        // Measure Voltage
        //m1 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel, 1000);
//g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
g_pmu->measure_average(Test_SlotNum, pmu_chan, (g_sysPhx)?600:1000, 10e-6, &m1);

        sprintf( readingDescription,"%s meas FL ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m1,"meas1 ", -10.0, -0.2, readingDescription, 2);

        // Disconnect to AC Pos output ABUS1 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB1);
        // Else connect AC High output ABUS 3 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB3);

        // Connect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        //m2 = pOviDriver->MeasureAverageVoltage(OviSlot, oviChannel1, 1000);
//g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan1, 16.0);
g_pmu->measure_average(Test_SlotNum, pmu_chan, (g_sysPhx)?600:1000, 10e-6, &m2);

        sprintf( readingDescription,"%s meas FH ",Parameter_Name.getSafeString() );
        pDlog->DataLogReadingAndBreakOnFail( m2,"meas2 ", -10.0, -0.2, readingDescription, 2);
        measureOviV = (m2 + m1)/2;

        // Disconnect to AC Neg output ABUS2 for Chan 1&2
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB2);
        // Else connect AC High output ABUS 4 for Chan 3&4
        else
            pDctmDriver->DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_BRD_AB4);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        breakString = "";
        breakString.concatSprintf( "Offset DAC set to %fV -full scale value.\n", -10.0 );
        breakString.concatSprintf( " PMU measument %f, Test limit %fV +/- 0.3V.\n", measureOviV, -10.0 );
        breakString.concatSprintf( " PMU FH measument %f.\n", m2 );
        breakString.concatSprintf( " PMU FL measument %f.\n", m1 );
        breakString.concatSprintf( " DC board path relays %s.\n", dcBrdRelayNameString.getSafeString() );
        breakString.concatSprintf( " AC board path relays %s.\n", acBrdRelayNameString.getSafeString() );

        // Dlog Parameter
        dlgBool = pDlog->DataLogParameterAndBreakOnFail( measureOviV, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
        rtnBool &= dlgBool;

        pDlog->BreakWhenSelected( breakString.getSafeString() );

        // Remove the test current
        //pOviDriver->GateOff(OviSlot, oviChannel);
        //pOviDriver->GateOff(OviSlot, oviChannel1);
g_pmu->gate_off( Test_SlotNum, pmu_chan);
//g_pmu->gate_off( Test_SlotNum, pmu_chan1);

        // Set the AC source Common Mode offset
        pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

        pDlog->DataLogTestEnd(rtnBool);

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault( Test_SlotNum );
        //pOviDriver->BoardInit(OviSlot);
g_pmu->init(Test_SlotNum); 
//        pSbaDriver->BoardInit(SbaSlot);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
}

bool dctm_ck::ACSource_Ranges_ComModeTrimDAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;                             // AND the dlogBool result with this for each parameter
    bool dlgBool = false;                            // true=pass from dlogF or dlogI between function
//    bool passBool = false;                           // pass/fail test result
    int parameterRangeNum = 0;
    double dcMeterRange = 11.0;
//    double zeroTrim;                                 // measured OVI voltage
    double posMaxTrim;                                 // measured OVI voltage
    double posMinTrim;                                 // measured OVI voltage
    double negMaxTrim;                                 // measured OVI voltage
    double negMinTrim;                                 // measured OVI voltage
    double m2;                                // measured OVI voltage
    double m1;                                // measured OVI voltage
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
    EV_String rangeString = "";
    EV_String descriptionString = "";                   // Parameter description used in pDlog->DefineParameter()
    EV_String breakString = "";                         // Break information used in pDlog->BreakWhenSelected()
    EV_String oviNameString = "";
    EV_String dctmAbusRelayNameString = "";
    EV_String dctmACSrcAbusRelayNameString = "";
    EV_String dctmACSrcMtrABusRelayNameString = "";
//    UINT oviChannel, oviChannel1;

    // Holds ABus relay values for connecting DCTM board to ABus - dependent on the channel number selected
    unsigned long long dctmACBusRelays;
    unsigned long long dctmDCBusRelays;

    // Connections for connecting the DC ABus Relays to the Cal Bus Relays
    unsigned long long dctmDCAbus12Relays =
    DCTM_DC_CONN_RELAY_BRD_AB1_HPMH   | // AB1_HPMH path to Cal Bus
    DCTM_DC_CONN_RELAY_BRD_AB2_HPML;    // AB2_HPML path to Cal Bus

    unsigned long long dctmDCAbus34Relays =
    DCTM_DC_CONN_RELAY_BRD_AB3_HPMH   | // AB3_HPMH path to Cal Bus
    DCTM_DC_CONN_RELAY_BRD_AB4_HPML;    // AB4_HPML path to Cal Bus

    // Connections for connecting the AC ABus Relays to the Cal Bus Relays
    unsigned long long dctmACAbus12Relays =
    DCTM_AC_CONN_BRD_AB1   | // ABUS1
    DCTM_AC_CONN_BRD_AB2;    // ABUS2

    unsigned long long dctmACAbus34Relays =
    DCTM_AC_CONN_BRD_AB3   | // ABUS3
    DCTM_AC_CONN_BRD_AB4;    // ABUS4

    unsigned long long dctmACSrcToAbusRelays =
    //DCTM_AC_CONN_FH_DUT         |   // ASRC_OUT_H -- This relay is set by the DCTM_DSRC_DIFF_MODE
    //DCTM_AC_CONN_FL_DUT         |   // ASRC_OUT_L -- This relay is set by the DCTM_DSRC_DIFF_MODE
    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
    DCTM_AC_CONN_FL_AB24;           // ASRC_ABUS_L

    unsigned long long dctmACSrcToDUTRelays =
    DCTM_AC_CONN_FH_FHB        |    // BPK_AFH
    DCTM_AC_CONN_FL_FLB;            // BPK_AFL

    // Connections for connecting the AC Source to the Cal Bus Relays
//    unsigned long long dctmDCCalBusRelays =
//    DCTM_CONN_RELAY_BRD_34401_FH        |
//    DCTM_CONN_RELAY_BRD_34401_FL;

    // Connections for connecting the DC Meter to the Cal Bus Relays
    unsigned long long dctmDCMeterToCalBusRelays =
    DCTM_DC_CONN_RELAY_BRD_CAL_HPMH     | // CAL_HPMH
    DCTM_DC_CONN_RELAY_BRD_CAL_HPML     | // CAL_HPML
    DCTM_DC_CONN_RELAY_HPMH_DMHD        | // HPMH_DMHD
    DCTM_DC_CONN_RELAY_HPML_DMLD        | // HPML_DMLD
//        DCTM_DC_CONN_RELAY_AB_BMH        | // AB_BMH
//        DCTM_DC_CONN_RELAY_AB_BML        | // AB_BML
//        DCTM_CONN_RELAY_BMH_DMHD    |   // BMH_DMHD
//        DCTM_CONN_RELAY_BML_DMLD    |   // BML_DMLD

//    DCTM_CONN_RELAY_DMHD_DMHP           | // DMHD_DMHP
//    DCTM_CONN_RELAY_DMLD_DMLP           | // DMLD_DMLP
//    DCTM_CONN_RELAY_DMHP_DMLP           | // DMHP_DMLP
//    DCTM_CONN_RELAY_DMLD_DMLP           | // DMLD_DMLP
    DCTM_CONN_RELAY_DMHP_DMLP           | // DMHP_DMLP
    DCTM_CONN_RELAY_DMLP_GND            | // DMLP_GND
    DCTM_CONN_RELAY_DSDZ_GND;             // DSDZ_GND

    // DC Connections for connecting the AC Source through the backplane to DC Meter Differential Inputs (DMHP and DMLP connect to GND)
    unsigned long long dctmDCMeterBPRelays = 
    DCTM_CONN_RELAY_BMH_DMHD    |   // BMH_DMHD
    DCTM_CONN_RELAY_BML_DMLD    |   // BML_DMLD
    DCTM_CONN_RELAY_DMHP_DMLP   |   // DMHP_DMLP
    DCTM_CONN_RELAY_DMLP_GND    |   // DMLP_GND
    DCTM_CONN_RELAY_DSDZ_GND;       // DSDZ_GND

    // AC Connections for connecting the AC Source through the backplane to DC Meter Differential Inputs
//    unsigned long long dctmACSourceBPRelays = 
//    DCTM_AC_CONN_MH_MHB         |   // BKP_AMH
//    DCTM_AC_CONN_ML_MLB         |   // BKP_AML
//    DCTM_AC_CONN_FH_DUT         |   // ASRC_OUT_H
//    DCTM_AC_CONN_FL_DUT         |   // ASRC_OUT_L
//    DCTM_AC_CONN_FH_AB13        |   // ASRC_ABUS_H
//    DCTM_AC_CONN_FL_AB24        |   // ASRC_ABUS_L
//    DCTM_AC_CONN_MH_AB24        |   // AMTR_ABUS_H
//    DCTM_AC_CONN_ML_AB13;           // AMTR_ABUS_L


    // Set AC and DC relay connection variables based on Test_ChanNum 
    switch ( ConnectionMode )
    {
    case BACKPLANE_MODE :
    case BACKPLANEHCLB_MODE :
        //dctmDCBusRelays = 0;
        dctmDCBusRelays = dctmDCMeterBPRelays;
        dctmACBusRelays = dctmACSrcToDUTRelays;
        break;
    case ONBOARD_MODE :
    default:
        // Set AC and DC relay connection variables based on Test_ChanNum 
        if (Test_ChanNum == 1 || Test_ChanNum == 2)
        {   // For Dctm Chan1 or Chan2 connect to Abus1 & Abus2
            dctmDCBusRelays = dctmDCAbus12Relays | dctmDCMeterToCalBusRelays;
            dctmACBusRelays = dctmACAbus12Relays | dctmACSrcToAbusRelays;
            dctmAbusRelayNameString =  "AB1_AB12, AB2_AB12, ABUS1, ABUS2";
        }
        // For Dctm Chan3 or Chan4 connect to Abus3 & Abus4
        else if (Test_ChanNum == 3 || Test_ChanNum == 4)
        {
            dctmDCBusRelays = dctmDCAbus34Relays | dctmDCMeterToCalBusRelays;
            dctmACBusRelays = dctmACAbus34Relays | dctmACSrcToAbusRelays;
            dctmAbusRelayNameString =  "AB3_AB34, AB4_AB34, ABUS3, ABUS4";
        }
        break;
    }


    pDlog->DefineTest( (char*)"ACSource_Ranges_ComModeTrimDAC",  (char*)"", Test_SlotNum, Test_ChanNum, (char*)"_CHX", (char*)"_CH");

    if( IsUserSelectedTest() && actm_present==1 /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */)
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Intialize for the board being tested
        pDctmDriver->SetDefault(Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

        // Test all output connections 
        for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<=DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum + 1))
        {
            // Set the output configuration mode for each connection
            DCTM_ASRC_CONFIG outEnum;
            switch(connEnum)
            {
            case DCTM_ASRC_CONN_DIFF:
                outEnum = DCTM_ASRC_CONFIG_DIFF;
                break;
            case DCTM_ASRC_CONN_PSEUDO_DIFF:
                outEnum = DCTM_ASRC_CONFIG_PSEUDO_DIFF;
                break;
            default:
                outEnum = DCTM_ASRC_CONFIG_DIFF;
                break;
            }

            // Set AC source to Full Differential Mode
            pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum, outEnum);

            // Close Test Path relays
            switch ( ConnectionMode )
            {
                case BACKPLANE_MODE :
                case BACKPLANEHCLB_MODE :
                    // For DC
                    pConnections->connect_hclb_DCMeasureBus(Test_SlotNum, Test_ChanNum);
                    break;
                case ONBOARD_MODE :
                default:
                    //oviChannel = OVI_CHAN1;
                    //oviChannel1 = OVI_CHAN2;
                    pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmDCBusRelays);
                    //pDctmDriver->ConnectDC(Test_SlotNum, Test_ChanNum, dctmDCMeterBPRelays);
                    break;
            }
            pDctmDriver->ConnectDC( Test_SlotNum, Test_ChanNum, dctmDCBusRelays);
            pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, dctmACBusRelays);
            //pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, dctmACSourceBPRelays);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);


            // Set the AC source Common Mode offset
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

            // Set the AC source Common Mode trim to Mid range
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0x800);

            // Apply the test current
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);


            // Measure OUTP and OUTN Voltage
            //ReadDctmDCMeter(&m2, &m1, 1000, dcMeterRange );

            // Datalog OUTP
            //sprintf( readingDescription,"OUTP to GND, CMV=0" );
            //dlgBool = pDlog->DataLogReadingAndBreakOnFail( m2,"OUTP", 0.0, 0.1, readingDescription, 3);
            //rtnBool &= dlgBool;

            // Datalog OUTN
            //sprintf( readingDescription,"OUTN to GND, CMV=0" );
            //dlgBool = pDlog->DataLogReadingAndBreakOnFail( m1,"OUTN", 0.0, 0.1, readingDescription, 3);
            //rtnBool &= dlgBool;

            // Calculate OUTP - OUTN at mid-range Trim with CMV=0
            //zeroTrim =  m2-m1;

            //sprintf( readingDescription,"OUTP-OUTN,CMV=0V" );
            //dlgBool = pDlog->DataLogReadingAndBreakOnFail( zeroTrim,"zeroTrim", 0.0, 0.2, readingDescription, 3);

            //breakString = "";
            //breakString.concatSprintf( "Offset TRIM DAC set to 0x800, Common Mode set to %fV.\n", 0.0 );
            //breakString.concatSprintf( " OUTP to GND = %fV,  measured with DCTM DC Meter.\n", m2 );
            //breakString.concatSprintf( " OUTN to GND = %fV,  measured with DCTM DC Meter.\n", m1 );
            //breakString.concatSprintf( " Calculate OUTP - OUTN %fV\n", zeroTrim);
            //pDlog->BreakWhenSelected( breakString.getSafeString() );
            //rtnBool &= dlgBool;

            // Define Flt Parameter -------------------1----------------------
            if( connEnum == DCTM_ASRC_CONN_DIFF )
                pDlog->DefineParameter( "AS_DCTP", parameterRangeNum, 13.2e-3, "V", between, 10.7e-3, 15.7e-3, " Pos,CMV,TrimDAC,Range,Diff,AC,Src", "TBD");
            else
                pDlog->DefineParameter( "AS_PCTP", parameterRangeNum, 6.6e-3, "V", between, 4.1e-3, 9.1e-3, " Pos,CMV,TrimDAC,Range,Pseudo,AC,Src", "TBD");

            // Set the AC source 0V and start
            pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1e3, 0.0, 0.0, 0.0);
            pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum );
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Set the AC source Common Mode offset
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 10.0 );

            // Set the AC source Common Mode trim to MAX
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0xFFF);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OUTP and OUTN Voltage
            ReadDctmDCMeter(&m2, &m1, 1000, dcMeterRange );

            // Datalog OUTP
            sprintf( readingDescription,"OUTP to GND, CMV=+10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m2,"OUTP", 10.0, 0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Datalog OUTN
            sprintf( readingDescription,"OUTN to GND, CMV=+10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m1,"OUTN", 10.0, 0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Calculate OUTP - OUTN at CMV
            posMaxTrim =  m2-m1;

            sprintf( readingDescription,"OUTP-OUTN,CMV=+10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( posMaxTrim,"posMaxTrim", 0.005, 0.020, readingDescription, 3);

            breakString = "";
            breakString.concatSprintf( "Offset TRIM DAC set to 0xFFF, Common Mode set to %fV.\n", 10.0 );
            breakString.concatSprintf( " OUTP to GND = %fV,  measured with DCTM DC Meter.\n", m2 );
            breakString.concatSprintf( " OUTN to GND = %fV,  measured with DCTM DC Meter.\n", m1 );
            breakString.concatSprintf( " Calculate OUTP - OUTN %fV\n", posMaxTrim);
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set the AC source Common Mode trim to MIN
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0x000);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OUTP and OUTN Voltage
            ReadDctmDCMeter(&m2, &m1, 1000, dcMeterRange );

            // Datalog OUTP
            sprintf( readingDescription,"to GND, CMV=+10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m2,"OUTP", 10.0, 0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Datalog OUTN
            sprintf( readingDescription,"to GND, CMV=+10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m1,"OUTN", 10.0, 0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Calculate OUTP - OUTN at +CMV
            posMinTrim =  m2-m1;

            sprintf( readingDescription,"OUTP-OUTN,CMV=+10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( posMinTrim,"posMinTrim", -0.005, -0.020, readingDescription, 3);
            rtnBool &= dlgBool;

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( (posMaxTrim-posMinTrim), EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "Offset TRIM DAC set to 0x000, Common Mode set to %fV.\n", 10.0 );
            breakString.concatSprintf( " OUTP to GND = %fV,  measured with DCTM DC Meter.\n", m2 );
            breakString.concatSprintf( " OUTN to GND = %fV,  measured with DCTM DC Meter.\n", m1 );
            breakString.concatSprintf( " Calculate OUTP - OUTN %fV\n", posMinTrim);
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Define Flt Parameter -------------------2----------------------
            if( connEnum == DCTM_ASRC_CONN_DIFF )
                pDlog->DefineParameter( "AS_DCTN", parameterRangeNum, -13.2e-3, "V", between, -15.7e-3, -10.7e-3, " Neg,CMV,TrimDAC,Range,Diff,AC,Src", "TBD");
            else
                pDlog->DefineParameter( "AS_PCTN", parameterRangeNum, -6.6e-3, "V", between, -9.1e-3, -4.1e-3, " Neg,CMV,TrimDAC,Range,Pseudo,AC,Src", "TBD");

            // Set the AC source Common Mode offset
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, -10.0 );

            // Set the AC source Common Mode trim to MAX
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0xFFF);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OUTP and OUTN Voltage
            ReadDctmDCMeter(&m2, &m1, 1000, dcMeterRange );

            // Datalog OUTP
            sprintf( readingDescription,"to GND, CMV=-10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m2,"OUTP", -10.0, -0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Datalog OUTN
            sprintf( readingDescription,"to GND, CMV=-10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m1,"OUTN", -10.0, -0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Calculate OUTP - OUTN at -CMV
            negMaxTrim =  m2-m1;

            sprintf( readingDescription,"OUTP-OUTN,CMV=-10V,DAC7811=0xFFF" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( negMaxTrim,"negMaxTrim", -0.005, -0.020, readingDescription, 3);
            rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "Offset TRIM DAC set to 0xFFF, Common Mode set to %fV.\n", -10.0 );
            breakString.concatSprintf( " OUTP to GND = %fV,  measured with DCTM DC Meter.\n", m2 );
            breakString.concatSprintf( " OUTN to GND = %fV,  measured with DCTM DC Meter.\n", m1 );
            breakString.concatSprintf( " Calculate OUTP - OUTN %fV\n", negMaxTrim);
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            // Set the AC source Common Mode trim to MIN
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0x000);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            // Measure OUTP and OUTN Voltage
            ReadDctmDCMeter(&m2, &m1, 1000, dcMeterRange );

            // Datalog OUTP
            sprintf( readingDescription,"to GND, CMV=-10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m2,"OUTP", -10.0, -0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Datalog OUTN
            sprintf( readingDescription,"to GND, CMV=-10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( m1,"OUTN", -10.0, -0.2, readingDescription, 3);
            rtnBool &= dlgBool;

            // Calculate OUTP - OUTN at -CMV
            negMinTrim =  m2-m1;

            sprintf( readingDescription,"OUTP-OUTN,CMV=-10V,DAC7811=0x000" );
            dlgBool = pDlog->DataLogReadingAndBreakOnFail( negMinTrim,"negMinTrim", +0.005, 0.020, readingDescription, 3);
            rtnBool &= dlgBool;

            // Dlog Parameter
            dlgBool = pDlog->DataLogParameterAndBreakOnFail( (negMaxTrim-negMinTrim), EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            rtnBool &= dlgBool;

            breakString = "";
            breakString.concatSprintf( "Offset TRIM DAC set to 0x000, Common Mode set to %fV.\n", -10.0 );
            breakString.concatSprintf( " OUTP to GND = %fV,  measured with DCTM DC Meter.\n", m2 );
            breakString.concatSprintf( " OUTN to GND = %fV,  measured with DCTM DC Meter.\n", m1 );
            breakString.concatSprintf( " Calculate OUTP - OUTN %fV\n", negMinTrim);
            pDlog->BreakWhenSelected( breakString.getSafeString() );

            //-------------------
            // Datalog CMRR CODE TODO
            //-------------------

            // Set the AC source Common Mode trim to midrange
            pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR, 0x800);

            // Set the AC source Common Mode offset
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0 );

            // Remove the test current

        } //for connEnum =

        // Return the Board to the Init Condition
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pDctmDriver->SetDefault( Test_SlotNum );
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ACSource_HarmonicCorrection()
// Description:		Checks the phase range for each of the harmonics are working 
//                  
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACSource_HarmonicCorrection()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
//    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool   = Plot_AC_SourceHarmonicCorrection; //PlotAndReport_Plot && PlotAndReport_ACSource_HarmonicCorrection; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACSource_HarmonicCorrection;
    EV_String fileNameBase = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ 2000000]; //maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_HarmonicCorrection", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD*/ )
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Check that the ACTM Rider Board is Present
        if( actm_present==1 )
        {
            // this test only works for DUT slot = Test slot ( Notch filter in Test slot )
            DUT_SlotNum = Test_SlotNum;

            // Select a DUT channel that connects through the miniABus and the Direction
            DCTM_ASRC_DIRECTION directEnum;
            switch( Test_ChanNum)
            {
            case 1: 
                DUT_ChanNum=2;
                directEnum = DCTM_ASRC_DIRECTION_12_34; // Use this enum to select FORWARD direction within a miniABus for datalog only
                break;
            case 2: 
                DUT_ChanNum=1;
                directEnum = DCTM_ASRC_DIRECTION_34_12; // Use this enum to select REVERSE direction within a miniABus for datalog only
                break;
            case 3: 
                DUT_ChanNum=4;
                directEnum = DCTM_ASRC_DIRECTION_12_34; // Use this enum to select FORWARD direction within a miniABus for datalog only
                break;
            case 4: 
                DUT_ChanNum=3;
                directEnum = DCTM_ASRC_DIRECTION_34_12; // Use this enum to select REVERSE direction within a miniABus for datalog only
                break;
            default: 
                DUT_ChanNum=2;
                directEnum = DCTM_ASRC_DIRECTION_12_34; // Use this enum to select FORWARD direction within a miniABus for datalog only
                break;
            }

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            // Make Connections ( No Notch - Connections to the mini-ABusses )
            isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_HARMDAC_TEST,//TODO: Remove
 // MODIFY? isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_HARMDAC_TEST,//TODO: Remove
                                             DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_HARMDAC_DUT);
            //isOK=true; //TODO: Remove
            if( isOK == true )
            {
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<=DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum + 1))
                {
                    // Set the output configuration mode for each connection
                    DCTM_ASRC_CONFIG outEnum;
                    switch(connEnum)
                    {
                    case DCTM_ASRC_CONN_DIFF:
                        outEnum = DCTM_ASRC_CONFIG_DIFF;
                        break;
                    case DCTM_ASRC_CONN_PSEUDO_DIFF:
                        outEnum = DCTM_ASRC_CONFIG_PSEUDO_DIFF;
                        break;
                    default:
                        outEnum = DCTM_ASRC_CONFIG_DIFF;
                        break;
                    }
			if(g_sysPhx)
			{		
				PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
				PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
			}
                    // Test all Ranges TODO: just checking one range now
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1))
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        // Test all Notch Frequencies
                        for( DCTM_ASRC_NOTCH notchEnum=DCTM_ASRC_NOTCH_1KHZ; notchEnum<DCTM_ASRC_NOTCH_10KHZ/*<DCTM_ASRC_NOTCH_NUM*/ ; notchEnum = DCTM_ASRC_NOTCH(notchEnum + 1)) //TODO: use both notch filters
                        {
                            // Program the frequecy to the notch frequency
                            double progFundFreq = ACNotchFreqs[notchEnum];

                            DCTM_ASRC_FREQ acSrcFreqEnum;
                            switch( notchEnum)
                            {
                            case DCTM_ASRC_NOTCH_1KHZ:
                                acSrcFreqEnum = DCTM_ASRC_FREQ_1KHZ;
                                break;
                            case DCTM_ASRC_NOTCH_10KHZ:
                                acSrcFreqEnum = DCTM_ASRC_FREQ_10KHZ;
                            default:
                                acSrcFreqEnum = DCTM_ASRC_FREQ_NUM;
                                break;
                            }

                            // Create parameter identifier strings
                            char paramSufix[100];
                            char descriptPrefix[200];
                           // Identifier strings for use on plots
                            FillACSourceParameterStrings( paramSufix, descriptPrefix, acSrcFreqEnum, 0,  (int)DCTM_ASRC_AMPL_NUM, directEnum, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                            // Define Parameter -------------------1-----------Harmonic Gain -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHPI, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHPI, parameterRangeNum, paramSufix,descriptPrefix ); 

                            //---------------------------------------------
                            // Mearure Test Source Harmonic Mags and Phases
                            //---------------------------------------------
                            
                            // (1) Program the Test channel to the Notch Center Frequency with harmonic mags set to 0.8 FSV and phases set to 0 degrees ( No Notch Filter)
//                            double progFundAmplitude = 0.0; // Set fundamental amplitude to 0.0V
                            const int  numHarms = 9;
                            double harmAmpl = 0.1*ACSrcRngMaxV[parameterRangeNum];  // actual amplitudes are 1/156
                            //if( harmAmpl>0.08*100.0 ) harmAmpl=0.080*100.0;
                            double harmPhase =  0.0;
                            double TestharmonicAmplitudes[numHarms] = { harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl};
                            double TestharmonicPhases[numHarms] = {harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase};
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_1
                                                        ); 
								pDctmDriver->WaitmSec(10);
                            double DUTharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            double DUTharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         DUTharmonicAmplitudes,
                                                         DUTharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_1
                                                       ); 
							if (!g_sysPhx)
								pDctmDriver->WaitmSec(10);

                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							if (g_sysPhx){
								PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
								pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
							}else {
								tester->TriggerSyncBus( Test_SlotNum, SYNCBUS_LINE_1);
								pDctmDriver->WaitmSec(50);
							}



                            // (2) Measure Time Domain

                            double utp = 0.010;
                            double sampleFreq = 768e3;
                            unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            unsigned int   freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true)
                            {
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
//                                double binFreq = sampleFreq/(double)timeDataLen;
//                                double fundBin = progFundFreq/binFreq; 
                                dlogF.printf("%s, harmAmpl=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                             rangeString.getSafeString(), harmAmpl, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                            }

                            double MeasWaitReadingDelay = 0.010;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, 1, // msr range 1 = 0.16V
                                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                timeDataLen,
                                                                gs_timeDataArray,
                                                                true,  // source clock
                                                                1.0e6, // source clock sample rate hz
                                                                MeasWaitReadingDelay,   // delay sec
                                                                SYNCBUS_LINE_DISABLED,
                                                                DCTM_CONNECTION_A_NUM,
                                                                progFundFreq,
                                                                10 ); // utp_average

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            // (3) Compute DSP to determine harmonic gains&phases ( No Notch Filter )
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // (4) Remember the Source Harmonic Phases
                            double dcOffset = pACInstrument->GetDC();
                            double HarmonicMags1[numHarms] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                            pACInstrument->GetHarmonicMagnitudesArray( (double*)(&HarmonicMags1), numHarms, 1 );
                            double HarmonicPhases1[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            pACInstrument->GetHarmonicPhasesArray( (double*)(&HarmonicPhases1), numHarms );

                            // (5) Plot and Report
                            EV_String fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            pACInstrument->PlotFFT( false, false, false, false, plotBool, false, (fullDescription+"**TestChan InitialPhase**").getSafeString() );
                            EV_String reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                            //--------
                            // Datalog
                            //--------

                            // Data Log and Save Initial the Harmonic Phases
                            for( int harm=0; harm<9; harm++)
                            {
                                // Create parameter identifier strings
                                char paramSufix[100];
                                char descriptPrefix[200];
                               // Create parameter identifier strings
                                FillACSourceParameterStrings( paramSufix, descriptPrefix, acSrcFreqEnum, harm+1,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                                // Define Parameter -------------------2-----------Harmonic Gains Relative-----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHGI, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHGI, parameterRangeNum, paramSufix,descriptPrefix ); 

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( 2.0*HarmonicMags1[harm], EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                            }
                            for( int harm=0; harm<9; harm++)
                            {
                                // Create parameter identifier strings
                                char paramSufix[100];
                                char descriptPrefix[100];
                                FillACSourceParameterStrings( paramSufix, descriptPrefix, acSrcFreqEnum, harm+1,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                                // Define Parameter -------------------1-----------Harmonic Phases Initial-----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHPI, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHPI, parameterRangeNum, paramSufix,descriptPrefix ); 

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( HarmonicPhases1[harm], EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                            } // for harm
                            pDlog->BreakWhenSelected( "Initial Harmonic phase measurement Test Source Chan %i connected to Meter Chan %i\n Fundamental Freq set to %fkHz %f, Amplitudes set to %fVp, Harmonic Phases set to %frad\n", 
                                                      Test_ChanNum, DUT_ChanNum, ACNotchFreqs[notchEnum]/1000.0, harmAmpl, TestharmonicPhases[0] );

                            //------------------------------------------------
                            // Adjust Harmonic Phases to Zero for Test_ChanNum
                            //------------------------------------------------

                            // Define Parameter -------------------2-----------Harmonic Gains Relative-----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHPC, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHPC, parameterRangeNum, paramSufix,descriptPrefix ); 


                            // (6) Program the Test channel harmonic phases to minus the measured phase
                            for(int harm=0; harm<numHarms; harm++)
                            {
                                //DUTharmonicAmplitudes[harm] = HarmonicMags1[harm]; // null the mags;
                                TestharmonicPhases[harm] = -HarmonicPhases1[harm];   // null the phases;
                            }
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_1
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         DUTharmonicAmplitudes,
                                                         DUTharmonicPhases,
                                                         dcOffset, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_1
                                                       ); 

                            // (7) Measure Time Domain to see if Test channel phases are zero
                            MeasWaitReadingDelay = 0.010;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, 1, // msr range 1 = 0.16V
                                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                timeDataLen,
                                                                gs_timeDataArray,
                                                                true,  // source clock
                                                                sampleFreq, // source clock sample rate hz
                                                                MeasWaitReadingDelay,   // delay sec
                                                                SYNCBUS_LINE_DISABLED,
                                                                DCTM_CONNECTION_A_NUM,
                                                                0.0 );

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            // (8) Compute DSP to determine harmonic gains& zeroed phases
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // (9) Remember the Test Source Harmonic Gains & Phases
                            double HarmonicMags2[numHarms] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                            pACInstrument->GetHarmonicMagnitudesArray( (double*)(&HarmonicMags2), numHarms, 1 );
                            double HarmonicPhases2[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            pACInstrument->GetHarmonicPhasesArray( (double*)(&HarmonicPhases2), numHarms );

                            // (10) Plot and Report 
                            fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            pACInstrument->PlotFFT( false, false, false, false, plotBool, false, (fullDescription+"**TestChan AdjustZeroPhase**").getSafeString() );
                            reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                            //-------------------------------------------------------------------------------
                            // Compute the Notch Filter gains&phases ( With Notch Filter vs No Notch Filter )
                            //-------------------------------------------------------------------------------

                            //--------
                            // Datalog
                            //--------

                            for( int harm=0; harm<9; harm++)
                            {
                                // Create parameter identifier strings
                                char paramSufix[100];
                                char descriptPrefix[200];
                               // Create parameter identifier strings
                                FillACSourceParameterStrings( paramSufix, descriptPrefix, acSrcFreqEnum, harm+1,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                                // Define Parameter -------------------2-----------Harmonic Gains Relative-----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHGC, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHGC, parameterRangeNum, paramSufix,descriptPrefix ); 

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( 2.0*HarmonicMags2[harm], EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                            }
                            for( int harm=0; harm<9; harm++)
                            {
                                // Create parameter identifier strings
                                char paramSufix[100];
                                char descriptPrefix[100];
                                FillACSourceParameterStrings( paramSufix, descriptPrefix, acSrcFreqEnum, harm+1,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                                // Define Parameter -------------------2-----------Harmonic Phases Relative-----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_DHPC, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_PHPC, parameterRangeNum, paramSufix,descriptPrefix ); 

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( HarmonicPhases2[harm], EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                            } // for harm

                            pDlog->BreakWhenSelected( "Adjusted Harmonic phase measurement Test Source Chan %i connected to Meter Chan %i\n Fundamental Freq set to %fkHz\n", 
                                                      Test_ChanNum, DUT_ChanNum, ACNotchFreqs[notchEnum]/1000.0 );

                            //---------------------------------------------------
                            // Set All Source and DUT Amplitudes to Zero
                            //---------------------------------------------------

                            for(int harm=0; harm<numHarms; harm++)
                            {
                                TestharmonicAmplitudes[harm] = 0.0; // zero the mags
                                TestharmonicPhases[harm] = 0.0;     // zero the phases
                                DUTharmonicAmplitudes[harm] = 0.0;  // zero the mags
                                DUTharmonicPhases[harm] =  0.0;     // zero the phases
                            }
                            // (11) Set test source amplitude back to zero to instrument driver error and prevent hot switching
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_1
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         DUTharmonicAmplitudes,
                                                         DUTharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_1
                                                       ); 

                            // Stop the AC Source
                            pACInstrument->StopTestSource();
                            pACInstrument->StopDUTSource();

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for notchEnum

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    } // for parameterRangeNum

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                }// for  connEnum

            } // if isOK Connection
            else
            {
                // No need to indicate connection failed. This is done by the connection class.
            }
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
        }

        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ACSource_NotchFilter()
// Description:		Checks that the 1kHz and 10kHz notch filters are working 
//                  
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACSource_NotchFilter()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;     // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = true;    // true=pass from dlogF or dlogI between function
//    bool passBool = false;   // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
//    bool plotBool   = false; //PlotAndReport_Plot && PlotAndReport_ACSource_NotchFilter; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACSource_NotchFilter;
    EV_String fileNameBase = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char plotLegend[DCTM_INFO_STRING_LEN] = "";
    char paramDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_NotchFilter", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD )
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();

        // Check that the ACTM Rider Board is Present
        if( actm_present==1 )
        {
            // this test only works for DUT slot = Test slot ( Notch filter in Test slot )
            DUT_SlotNum = Test_SlotNum;

            // Test Source channel with 2 meter channels
            for( int dutMeterIndex=0; dutMeterIndex<=1; dutMeterIndex++)
            {
                if( (Extend_ACSource_NotchFilter==false )&&( dutMeterIndex==1) )
                    continue;

                // Select a DUT channel that connects through the Notch Filter and the Direction
                switch( Test_ChanNum)
                {
                case 1: 
                    DUT_ChanNum=3+dutMeterIndex;
                    break;
                case 2: 
                    DUT_ChanNum=4-dutMeterIndex;
                    break;
                case 3: 
                    DUT_ChanNum=1+dutMeterIndex;
                    break;
                case 4: 
                    DUT_ChanNum=2-dutMeterIndex;
                    break;
                default: 
                    DUT_ChanNum=3;
                    break;
                }

                // Initialize
                isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

                // Make Connections ( No Notch - Connections to the mini-ABusses )
                isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_NOTCH_TEST);
                isOK = pConnections->ConnectAC( DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_NOTCH_DUT);
                if( isOK == true )
                {
                    // Test Differential output mode for now TODO: Maybe test all output connections 
                    for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<=DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                    {
                        // Set the output configuration mode for each connection
                        DCTM_ASRC_CONFIG outEnum;
                        switch(connEnum)
                        {
                        case DCTM_ASRC_CONN_DIFF:
                            outEnum = DCTM_ASRC_CONFIG_DIFF;
                            break;
                        case DCTM_ASRC_CONN_PSEUDO_DIFF:
                            outEnum = DCTM_ASRC_CONFIG_PSEUDO_DIFF;
                            break;
                        default:
                            outEnum = DCTM_ASRC_CONFIG_DIFF;
                            break;
                        }

                        // Just checking one range now TODO: Test all Ranges?
                        for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                        {
                            parameterRangeNum=(int)rangeEnum+1;
                            rangeString = "";
                            rangeString.concatSprintf( "Range%d", parameterRangeNum );

                            // Only execute selected ranges
                            if( IsUserSelectedRange( parameterRangeNum )==false )
                            {
                                if( outEnum==DCTM_ASRC_CONFIG_DIFF) // print once only
                                    dlogF.printf("*** Test performed on %s only. ***\n", rangeString.getSafeString() );
                                continue;
                            }
							if(g_sysPhx)
							{		
								PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
								PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
							}

                            // Test all Notch Frequencies
                            for( DCTM_ASRC_NOTCH notchEnum=DCTM_ASRC_NOTCH_1KHZ; notchEnum<=DCTM_ASRC_NOTCH_10KHZ/*<DCTM_ASRC_NOTCH_NUM*/ ; notchEnum = DCTM_ASRC_NOTCH(notchEnum+1) ) //TODO: use both notch filters
                            {
                                double progFundFreq = ACNotchFreqs[notchEnum];

                                // Create parameter identifier strings
                                char paramSufix[100]="";
                                char descriptSuffix[200]="";
                                char descriptSuffixMsrRng1[200]="";
                                // Create parameter identifier strings
                                snprintf( descriptSuffix, sizeof(descriptSuffix), ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );

                                //----------------------
                                // With NO Notch Filter
                                //----------------------

                                // Define Parameter -------------------1a-----------Notch Bypass Meas Vp-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1QB:DCTM_SPEC_CK_AS_D2QB), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1QB:DCTM_SPEC_CK_AS_P2QB), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                EV_String fullFcDescription = pDlog->Parameter_Description;
                                //fullFcDescription.concatSprintf( "%s", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                                // (1) Connect ( No Notch Filter )
                                // After first time, reconnect connect between mini-ABusses
                                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_NOTCH_ABUSSES);//TODO: Remove
                                // After first time, Disconnect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_BYPASS ); 
								pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( No Notch Filter)
                                double cmOffset = 0.0;
                                double progFundAmplitude = 0.80*ACSrcRngMaxV[parameterRangeNum];
                                const int  numHarms = 9;
                                double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                                double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                                //double progFundAmplitude = 0.0; // Set fundamental amplitude to 0.0V
                                //const int  numHarms = 9;
                                //double harmAmpl = 0.1 * ACSrcRngMaxV[parameterRangeNum];  // actual amplitudes are 1/156
                                //if( harmAmpl>0.08*100.0 ) harmAmpl=0.080*100.0;
                                //double harmPhase =  0.0;
                                //double TestharmonicAmplitudes[numHarms] = { harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl,harmAmpl};
                                //double TestharmonicPhases[numHarms] = {harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase,harmPhase};
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              progFundAmplitude, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_1,
                                                              cmOffset
                                                            ); 
                                double DUTharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                                double DUTharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                             progFundFreq, // Fundamental Frequency hz
                                                             0.0, // Fundamental Amplitude V
                                                             0.0, // Fundamental Phase Deg
                                                             numHarms,
                                                             DUTharmonicAmplitudes,
                                                             DUTharmonicPhases,
                                                             0.0, // Offset
                                                             outEnum, // Output Config Mode,
                                                             SYNCBUS_LINE_1,
                                                             cmOffset
                                                           ); 

								if (!g_sysPhx)
									pDctmDriver->WaitmSec(10);

                                //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
								if (g_sysPhx){
									PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
									pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
								}else {
									tester->TriggerSyncBus( Test_SlotNum, SYNCBUS_LINE_1);
									pDctmDriver->WaitmSec(100);
								}
                                // (3) Measure Time Domain ( No Notch Filter )

                                double utp = 0.1;
                                double sampleFreq = 768e3;
                                unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                                unsigned int   freqDataLen = timeDataLen/2; 
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
                                double binFreq = sampleFreq/(double)timeDataLen;
                                //double fundBin = progFundFreq/binFreq; 
                                int fundBin = (int)(progFundFreq/binFreq+0.5);
                                if(false) // UserSelected_FactoryTestMode==true)
                                {
                                    dlogF.printf("\n%s, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f, binFreq=%f, fundBin=%i \n", 
                                                 rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen, cycles, binFreq, fundBin  ); 
                                }


                                double MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL DCTM_AMSR_CONFIG_PSEUDO_DIFF
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    progFundFreq );

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( No Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases
                                double noFilterFundPhase = pACInstrument->GetPhase(); // radians
                                double noFilterFundMag = pACInstrument->GetAmplitude();

                                // (6) Plot and Report
                                pACInstrument->PlotFFT( false, Plot_AC_SourceNotchFilterFFT, false, false, false, false, (fullFcDescription+"**Bypass**").getSafeString() );
                                EV_String reportFileName = "";
                                reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                                pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

//                                double maxSpur = pACInstrument->GetMaxSpur();
//                                int maxSpurBin = pACInstrument->GetMaxSpurBin();
//                                double maxSpurFreq = (double)maxSpurBin/utp;
                                double thd     = pACInstrument->GetTHD();
//                                double thdn    = pACInstrument->GetTHDNoise();
//                                double snr     = pACInstrument->GetSNR();
//                                double sinad   = pACInstrument->GetSINAD();
//                                double sfdr   = pACInstrument->GetSFDR();
//                                double audioNoise = pACInstrument->GetAudioNoise()*1.0e6; // uVrms

                                //--------
                                // Datalog
                                //--------
                                // Define Parameter -------------------1a-----------Notch Bypass Meas Vp-----------

                                // Datalog Notch Phase
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( noFilterFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test SrcCh%d, MtrCh%d, Bypassed Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, DUT_ChanNum, progFundFreq/1000.0, progFundAmplitude );


                                //----------------------
                                // With Notch Filter
                                //----------------------

                                // Define Parameter -------------------1b-----------Notch Depth Meas Vp-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1QD:DCTM_SPEC_CK_AS_D2QD), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1QD:DCTM_SPEC_CK_AS_P2QD), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                fullFcDescription = pDlog->Parameter_Description;
                                //fullFcDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                                // (1) Connect ( With Notch Filter )
                                // Connect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, notchEnum  );///*notchEnum 
								pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( With Notch Filter)
                                // Already Done    

                                // (3) Measure Time Domain ( With Notch Filter )
                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL DCTM_AMSR_CONFIG_PSEUDO_DIFF
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    progFundFreq );


                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( With Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases ( With Notch Filter )
                                double withFilterFundPhase = pACInstrument->GetPhase(); // radians
                                double withFilterFundMag = pACInstrument->GetAmplitude();

                                //--------
                                // Datalog
                                //--------
                                // Define Parameter -------------------1b-----------Notch Depth Meas Vp-----------

                                // Datalog  Depth Meas Vp
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( withFilterFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                //-------------------------------------------------------------------------------
                                // Perform FFT Averaging - fftAvgNum number of averages
                                //-------------------------------------------------------------------------------

                                // (3) Measure Time Domain ( With Notch Filter )
                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 1; // msr range 1 = 0.16V

                                utp = 0.1;
                                bool useSrcClock=false;
                                if( useSrcClock==true )
                                {
                                    timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                                }
                                else
                                {
                                    double fMsrMax = 1.0e6;
                                    double nMsrMax = fMsrMax*utp;
                                    sampleFreq = progFundFreq / (progFundFreq*utp+1.0) * nMsrMax;
                                    timeDataLen = (int)(nMsrMax);   
                                }                                            
                                freqDataLen = timeDataLen/2;              

//                                int binFreqIdx;
                                int fftIdx = 0;
                                int fftAvgNum = 9;

                                //-------------------------------------------------------------------------------
                                // FFT Averaging with time UTP Average
                                //-------------------------------------------------------------------------------

                                // (4) Compute DSP to determine harmonic gains&phases ( With Notch Filter )
                                for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                {
                                    measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 1 = 0.16V
                                                                        DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL DCTM_AMSR_CONFIG_PSEUDO_DIFF
                                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                        timeDataLen,
                                                                        gs_timeDataArray,
                                                                        useSrcClock,  // source clock
                                                                        sampleFreq, // source clock sample rate hz
                                                                        MeasWaitReadingDelay,   // delay sec
                                                                        SYNCBUS_LINE_DISABLED,
                                                                        DCTM_CONNECTION_A_NUM,
                                                                        progFundFreq,
                                                                                  16 ); // utp_average


                                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                    rtnBool &= measBool;

                                    // Post process the TimeArray
                                    pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                    // Copy array
                                    for (unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                    {
                                        fFreqMagAvgDataArray[binFreqIdx][fftIdx] = gs_freqMagDataArray[binFreqIdx]; 
                                    }
                                    // pDlog->BreakWhenSelected( "DSP Measurement Made with DUT Null Meter" );

                                    // Check each time through the loop to determine if the user has pressed Reset
                                    if( HasUserRequestedReset()==true ) break;
                                } // for(int fftIdx

                                // Average each frequency bin of every FFT capture together
                                for (unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                {
                                    gs_freqMagDataArray[binFreqIdx]= 0;
                                    for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                    {
                                        gs_freqMagDataArray[binFreqIdx] += fFreqMagAvgDataArray[binFreqIdx][fftIdx]; 
                                    }
                                    // average the bin
                                    gs_freqMagDataArray[binFreqIdx] /= fftAvgNum; 
                                }

                                // Update Averaged frequency data
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen, true  );

                                // (5) Remember the Source Gain ( With Notch Filter )
                                double withFilterFundMagRng1 = pACInstrument->GetAmplitude();

                                snprintf( descriptSuffixMsrRng1, sizeof(descriptSuffixMsrRng1), ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );
                                snprintf( readingDescription, sizeof(readingDescription),"%ikHzNotch Depth@Fc%sRng4", int(ACNotchFreqs[notchEnum]/1000.0), descriptSuffixMsrRng1 );

                                // Define Parameter -------------------1bb-----------Notch Depth Meas Vp range1 used for plot descripion only-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1QD:DCTM_SPEC_CK_AS_D2QD), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1QD:DCTM_SPEC_CK_AS_P2QD), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true ); 

                                fullFcDescription = pDlog->Parameter_Description;

                                // (7) Correct for Notch gain curve -- harmonics 2-5 are compensated here.
                                CorrectHarmForNotch(  notchEnum, fundBin, gs_freqMagDataArray, freqDataLen);

                                // (8) Update DSP to determine harmonic gains&phases ( With Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen, true  );


                                // Compute distortion products
                                double dbNull = 20 * log10( withFilterFundMagRng1 / noFilterFundMag);
                                thd                     = pACInstrument->GetTHD() + dbNull;
                                double fullthd          = pACInstrument->GetFullTHD() + dbNull;
                                double fullsfdrUTP      = pACInstrument->GetFullSFDR() - dbNull;
                                double noharmsfdrUTP    = pACInstrument->GetNonHarmonicSFDR() - dbNull;

                                double HarmMags[numHarms] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                                pACInstrument->GetHarmonicMagnitudesArray( (double*)(&HarmMags), numHarms, 1 );

                                //-------------------------------------------------------------------------------
                                // FFT Averaging without time UTP Average
                                //-------------------------------------------------------------------------------

                                // (4) Compute DSP to determine harmonic gains&phases ( With Notch Filter )
                                for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                {
                                    measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 1 = 0.16V
                                                                        DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL DCTM_AMSR_CONFIG_PSEUDO_DIFF
                                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                        timeDataLen,
                                                                        gs_timeDataArray,
                                                                        useSrcClock,  // source clock
                                                                        sampleFreq, // source clock sample rate hz
                                                                        MeasWaitReadingDelay,   // delay sec
                                                                        SYNCBUS_LINE_DISABLED,
                                                                        DCTM_CONNECTION_A_NUM,
                                                                        progFundFreq,
                                                                                  1 ); // utp_average


                                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                    rtnBool &= measBool;

                                    // Post process the TimeArray
                                    pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                    // Copy array
                                    for ( unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                    {
                                        fFreqMagAvgDataArray[binFreqIdx][fftIdx] = gs_freqMagDataArray[binFreqIdx]; 
                                    }
                                    //pDlog->BreakWhenSelected( "DSP Measurement Made with DUT Null Meter" );

                                    // Check each time through the loop to determine if the user has pressed Reset
                                    if( HasUserRequestedReset()==true ) break;
                                } // for(int fftIdx

                                // Average each frequency bin of every FFT capture together
                                for ( unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                {
                                    gs_freqMagDataArray[binFreqIdx]= 0;
                                    for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                    {
                                        gs_freqMagDataArray[binFreqIdx] += fFreqMagAvgDataArray[binFreqIdx][fftIdx]; 
                                    }
                                    // average the bin
                                    gs_freqMagDataArray[binFreqIdx] /= fftAvgNum; 
                                }

                                // Update Averaged frequency data
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen, true  );

                                // (7) Correct for Notch gain curve -- harmonics 2-5 are compensated here.
                                CorrectHarmForNotch(  notchEnum, fundBin, gs_freqMagDataArray, freqDataLen);

                                // (8) Update DSP to determine harmonic gains&phases ( With Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen, true  );

                                // (9) Plot and Report ( With Notch Filter)
                                pACInstrument->PlotFFT( false, Plot_AC_SourceNotchFilterFFT, false, false, false, false, (fullFcDescription+"**Notch**").getSafeString() );

                                // Compute harmonic and non-harmonic SFDR without time UTP averageing
                                double maxFullSpur      = pACInstrument->GetFullMaxSpur();
                                int maxFullSpurBin      = pACInstrument->GetFullMaxSpurBin();
                                double maxFullSpurFreq  = (double)maxFullSpurBin/utp;
                                double fullsfdr         = ((maxFullSpurBin*binFreq) > 200000.0) ? fullsfdrUTP : (pACInstrument->GetFullSFDR()- dbNull);
                                double maxNoHarmSpur      = pACInstrument->GetNonHarmonicMaxSpur();
                                int maxNoHarmSpurBin      = pACInstrument->GetNonHarmonicMaxSpurBin();
                                double maxNoHarmSpurFreq  = (double)maxNoHarmSpurBin/utp;
                                double noharmsfdr         = ((maxNoHarmSpurBin*binFreq) > 200000.0) ? noharmsfdrUTP : (pACInstrument->GetNonHarmonicSFDR()- dbNull);

                                //-------------------------------------------------------------------------------
                                // Compute the Notch Filter gains&phases ( With Notch Filter vs No Notch Filter )
                                //-------------------------------------------------------------------------------

                                // Calculate Relative Mags and Phases
                                double relativeNotchFundMag = withFilterFundMag / noFilterFundMag;
                                double relativeNotchFundPhase = withFilterFundPhase - noFilterFundPhase;

                                //--------
                                // Datalog
                                //--------

                                // Define Parameter -------------------1-----------Notch Gain-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1QG:DCTM_SPEC_CK_AS_D2QG), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1QG:DCTM_SPEC_CK_AS_P2QG), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // Datalog Notch Gain
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------2-----------Notch Phase-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1QP:DCTM_SPEC_CK_AS_D2QP), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1QP:DCTM_SPEC_CK_AS_P2QP), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 
                                // Datalog Notch Phase
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundPhase, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter ------------------3-------------SFDR---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_DSFDR1:DCTM_SPEC_CK_ASM_DSFDR2), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_PSFDR1:DCTM_SPEC_CK_ASM_PSFDR2), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true ); 

                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"spur" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxFullSpur, FloatFormat, paramDescription, parameterRangeNum, 0.0, "Vp", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                                rtnBool &= dlgBool;
                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"bin" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( (double)maxFullSpurBin, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "bin", -(double)freqDataLen, (double)freqDataLen, readingDescription,"", 2);
                                rtnBool &= dlgBool;
                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"freq" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxFullSpurFreq, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "Hz", -sampleFreq, sampleFreq, readingDescription,"", 2);
                                rtnBool &= dlgBool;

                                // Dlog Parameter
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullsfdr, withFilterFundMagRng1, /*Null*/false, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Define Parameter ------------------3a-------------SFDR---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_DSFDR1X:DCTM_SPEC_CK_ASM_DSFDR2X), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_PSFDR1X:DCTM_SPEC_CK_ASM_PSFDR2X), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true ); 

                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"spurX" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxNoHarmSpur, FloatFormat, paramDescription, parameterRangeNum, 0.0, "Vp", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                                rtnBool &= dlgBool;
                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"binX" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( (double)maxNoHarmSpurBin, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "bin", -(double)freqDataLen, (double)freqDataLen, readingDescription,"", 2);
                                rtnBool &= dlgBool;
                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"freqX" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxNoHarmSpurFreq, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "Hz", -sampleFreq, sampleFreq, readingDescription,"", 2);
                                rtnBool &= dlgBool;

                                // Dlog Parameter
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( noharmsfdr, withFilterFundMagRng1, /*Null*/false, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------4-------------THD---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_DTHD1:DCTM_SPEC_CK_ASM_DTHD2), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_PTHD1:DCTM_SPEC_CK_ASM_PTHD2), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true ); 

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( thd, withFilterFundMagRng1,/*ErrorsRSS*/false, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------4a-------------THD---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_DTHD1F:DCTM_SPEC_CK_ASM_DTHD2F), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_ASM_PTHD1F:DCTM_SPEC_CK_ASM_PTHD2F), parameterRangeNum, paramSufix,descriptSuffixMsrRng1, /*selectDescriptSuffix*/true ); 

                                // Define Parameter ------------------------------Harmonic Mags-----------
                                for( int harm=0; harm<9; harm++)
                                {
                                    // Create parameter identifier strings 
                                    snprintf( paramDescription, sizeof(paramDescription),"harm%i", harm+2 );
                                    snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );

                                    dlgBool = pDlog->DataLogReadingAndBreakOnFail( HarmMags[harm], FloatFormat, paramDescription, 0, 0.0, "Vp", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                                    rtnBool &= dlgBool;

                                }

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullthd, withFilterFundMagRng1,/*ErrorsRSS*/false, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test Source Chan %i After %.1fKHz Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, ACNotchFreqs[notchEnum]/1000.0, progFundFreq/1000.0, progFundAmplitude );

                                if( UseTestTool==true && UserSelected_FactoryTestMode==true ) dlogF.printf("\n");

                                // Stop the AC Sources
                                pACInstrument->StopTestSource();
                                pACInstrument->StopDUTSource();


                                //-----------------------------------------------------------------------------------------
                                // Test at Fc = 1/2 Notch Filter Center Freq gains&phases ( With Notch Filter vs No Notch Filter )
                                //-----------------------------------------------------------------------------------------

                                progFundFreq = ACNotchFreqs[notchEnum]/2.0;

                                // Create parameter identifier strings
                                //snprintf( descriptSuffix, sizeof(descriptSuffix), ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );

                                // Define Parameter -------------------1-----------Notch Gain-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q1G:DCTM_SPEC_CK_AS_D2Q1G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q1G:DCTM_SPEC_CK_AS_P2Q1G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                EV_String fullDescription ="";
                                fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                                //----------------------
                                // With NO Notch Filter
                                //----------------------

                                // (1) Connect ( No Notch Filter )
                                // After first time, reconnect connect between mini-ABusses
                                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_NOTCH_ABUSSES);//TODO: Remove
                                // After first time, Disconnect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_BYPASS ); 
								pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( No Notch Filter)
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              progFundAmplitude, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_1,
                                                              cmOffset
                                                            ); 
                                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                             progFundFreq, // Fundamental Frequency hz
                                                             0.0, // Fundamental Amplitude V
                                                             0.0, // Fundamental Phase Deg
                                                             numHarms,
                                                             DUTharmonicAmplitudes,
                                                             DUTharmonicPhases,
                                                             0.0, // Offset
                                                             outEnum, // Output Config Mode,
                                                             SYNCBUS_LINE_1,
                                                             cmOffset
                                                           ); 

								if (!g_sysPhx)
									pDctmDriver->WaitmSec(10);
                                //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
								if (g_sysPhx){
									PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
									pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
								}else{
									tester->TriggerSyncBus( Test_SlotNum, SYNCBUS_LINE_1);
									pDctmDriver->WaitmSec(50);
								}

                                // (3) Measure Time Domain ( No Notch Filter )

                                utp = 0.01;
                                sampleFreq = 768e3;
                                timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                                freqDataLen = timeDataLen/2; 
                                cycles = timeDataLen*progFundFreq/sampleFreq;
                                binFreq = sampleFreq/(double)timeDataLen;
                                fundBin = (int)(progFundFreq/binFreq+0.5);
                                if(false) // UserSelected_FactoryTestMode==true)
                                {
                                    dlogF.printf("\n%s, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                                 rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                                }


                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    0.0 );

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( No Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases
                                noFilterFundPhase = pACInstrument->GetPhase(); // radians
                                noFilterFundMag = pACInstrument->GetAmplitude();

                                snprintf( readingDescription, sizeof(readingDescription),"%ikHzNotch Bypass@Fc/2%sRng4", int(ACNotchFreqs[notchEnum]/1000.0), descriptSuffixMsrRng1 );
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    dlgBool = pDlog->DataLogReadingAndBreakOnFail( noFilterFundMag, FloatFormat, "meas1", parameterRangeNum, 0.0, "Vp", 2.0*progFundAmplitude-0.6,+2.0*progFundAmplitude+0.6, readingDescription,"", 4);
                                else
                                    dlgBool = pDlog->DataLogReadingAndBreakOnFail( noFilterFundMag, FloatFormat, "meas1", parameterRangeNum, 0.0, "Vp", progFundAmplitude-0.6,+progFundAmplitude+0.6, readingDescription,"", 4);
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test Source Chan %i Bypassed Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude );

                                //----------------------
                                // With Notch Filter
                                //----------------------

                                // Define Parameter -------------------1b-----------Notch Depth Meas Vp-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q1D:DCTM_SPEC_CK_AS_D2Q1D), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q1D:DCTM_SPEC_CK_AS_P2Q1D), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // (1) Connect ( With Notch Filter )
                                // Connect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, notchEnum  );///*notchEnum 
								pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( With Notch Filter)
                                // Already Done    

                                // (3) Measure Time Domain ( With Notch Filter )
                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    0.0 );


                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( With Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases ( With Notch Filter )
                                withFilterFundPhase = pACInstrument->GetPhase(); // radians
                                withFilterFundMag = pACInstrument->GetAmplitude();

                                //-------------------------------------------------------------------------------
                                // Compute the Notch Filter gains&phases ( With Notch Filter vs No Notch Filter )
                                //-------------------------------------------------------------------------------

                                // Calculate Relative Mags and Phases
                                relativeNotchFundMag = withFilterFundMag / noFilterFundMag;
                                relativeNotchFundPhase = withFilterFundPhase - noFilterFundPhase;

                                //--------
                                // Datalog
                                //--------

                                // Datalog  Depth Meas Vp
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( withFilterFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------1-----------Notch Gain-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q1G:DCTM_SPEC_CK_AS_D2Q1G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q1G:DCTM_SPEC_CK_AS_P2Q1G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // Datalog Notch Gain
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------2-----------Notch Phase-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q1P:DCTM_SPEC_CK_AS_D2Q1P), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q1P:DCTM_SPEC_CK_AS_P2Q1P), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // Datalog Notch Phase
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundPhase, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test Source Chan %i After %.1fKHz Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, ACNotchFreqs[notchEnum]/1000.0, progFundFreq/1000.0, progFundAmplitude );

                                // Stop the AC Sources
                                pACInstrument->StopTestSource();
                                pACInstrument->StopDUTSource();



                                //-----------------------------------------------------------------------------------------
                                // Test at Fc = 2x Notch Filter Center Freq gains&phases ( With Notch Filter vs No Notch Filter )
                                //-----------------------------------------------------------------------------------------

                                progFundFreq = ACNotchFreqs[notchEnum]*2.0;

                                // Define Parameter -------------------1-----------Notch Gain-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q2G:DCTM_SPEC_CK_AS_D2Q2G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q2G:DCTM_SPEC_CK_AS_P2Q2G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                fullDescription ="";
                                fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                                //----------------------
                                // With NO Notch Filter
                                //----------------------

                                // (1) Connect ( No Notch Filter )
                                // After first time, reconnect connect between mini-ABusses
                                //isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_NOTCH_ABUSSES);//TODO: Remove
                                // After first time, Disconnect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_BYPASS ); 
								pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( No Notch Filter)
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              progFundAmplitude, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_1
                                                            ); 
                                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                             progFundFreq, // Fundamental Frequency hz
                                                             0.0, // Fundamental Amplitude V
                                                             0.0, // Fundamental Phase Deg
                                                             numHarms,
                                                             DUTharmonicAmplitudes,
                                                             DUTharmonicPhases,
                                                             0.0, // Offset
                                                             outEnum, // Output Config Mode,
                                                             SYNCBUS_LINE_1
                                                           ); 

								if (!g_sysPhx)
									pDctmDriver->WaitmSec(10);
								//pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
								if (g_sysPhx){
									PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
									pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
								}else{
									tester->TriggerSyncBus( Test_SlotNum, SYNCBUS_LINE_1);
									pDctmDriver->WaitmSec(50);
								}
                                // (3) Measure Time Domain ( No Notch Filter )

                                utp = 0.01;
                                sampleFreq = 768e3;
                                timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                                freqDataLen = timeDataLen/2; 
                                cycles = timeDataLen*progFundFreq/sampleFreq;
                                binFreq = sampleFreq/(double)timeDataLen;
                                fundBin = (int)(progFundFreq/binFreq+0.5);
                                if(false) // UserSelected_FactoryTestMode==true)
                                {
                                    dlogF.printf("\n%s, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                                 rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                                }


                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    0.0 );

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( No Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases
                                noFilterFundPhase = pACInstrument->GetPhase(); // radians
                                noFilterFundMag = pACInstrument->GetAmplitude();

                                snprintf( readingDescription, sizeof(readingDescription),"%ikHzNotch Bypass@2Fc%sRng4", int(ACNotchFreqs[notchEnum]/1000.0), descriptSuffixMsrRng1 );
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    dlgBool = pDlog->DataLogReadingAndBreakOnFail( noFilterFundMag, FloatFormat, "meas1", parameterRangeNum, 0.0, "Vp", 2.0*progFundAmplitude-0.6,+2.0*progFundAmplitude+0.6, readingDescription,"", 4);
                                else
                                    dlgBool = pDlog->DataLogReadingAndBreakOnFail( noFilterFundMag, FloatFormat, "meas1", parameterRangeNum, 0.0, "Vp", progFundAmplitude-0.6,+progFundAmplitude+0.6, readingDescription,"", 4);
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test Source Chan %i Bypassed Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude );

                                //----------------------
                                // With Notch Filter
                                //----------------------

                                // Define Parameter -------------------1c-----------Notch Depth Meas Vp-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q2D:DCTM_SPEC_CK_AS_D2Q2D), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q2D:DCTM_SPEC_CK_AS_P2Q2D), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // (1) Connect ( With Notch Filter )
                                // Connect the Notch Filter 
                                isOK = pDctmDriver->SetACSrcFilter( Test_SlotNum, notchEnum  );///*notchEnum 
								pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                                // (2) Program the DUT channel at Notch Center Frequency with harmonics ( With Notch Filter)
                                // Already Done    

                                // (3) Measure Time Domain ( With Notch Filter )
                                MeasWaitReadingDelay = 0.01;
                                measRangeNum = 3; // msr range 3 = 16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    gs_timeDataArray,
                                                                    true,  // source clock
                                                                    1.0e6, // source clock sample rate hz
                                                                    MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,
                                                                    0.0 );


                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (4) Compute DSP to determine harmonic gains&phases ( With Notch Filter )
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (5) Remember the Source Gain & Phases ( With Notch Filter )
                                withFilterFundPhase = pACInstrument->GetPhase(); // radians
                                withFilterFundMag = pACInstrument->GetAmplitude();

                                //-------------------------------------------------------------------------------
                                // Compute the Notch Filter gains&phases ( With Notch Filter vs No Notch Filter )
                                //-------------------------------------------------------------------------------

                                // Calculate Relative Mags and Phases
                                relativeNotchFundMag = withFilterFundMag / noFilterFundMag;
                                relativeNotchFundPhase = withFilterFundPhase - noFilterFundPhase;

                                //--------
                                // Datalog
                                //--------

                                // Datalog  Depth Meas Vp
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( withFilterFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------1-----------Notch Gain-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q2G:DCTM_SPEC_CK_AS_D2Q2G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q2G:DCTM_SPEC_CK_AS_P2Q2G), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // Datalog Notch Gain
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------2-----------Notch Phase-----------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_D1Q2P:DCTM_SPEC_CK_AS_D2Q2P), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, (notchEnum==DCTM_ASRC_NOTCH_1KHZ?DCTM_SPEC_CK_AS_P1Q2P:DCTM_SPEC_CK_AS_P2Q2P), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                                // Datalog Notch Phase
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeNotchFundPhase, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Test Source Chan %i After %.1fKHz Notch Filter, Test Freq %.1f KHz, Amplitude set to %.2f Vp", Test_ChanNum, ACNotchFreqs[notchEnum]/1000.0, progFundFreq/1000.0, progFundAmplitude );

                                // Stop the AC Sources
                                pACInstrument->StopTestSource();
                                pACInstrument->StopDUTSource();


                                // (7) Plot Mag vs Frequency with Notch

                                if( Plot_AC_SourceNotchFilterFreqResponse == true)
                                {
                                    progFundFreq = ACNotchFreqs[notchEnum];
                                    double startTone = progFundFreq/10.0;
                                    double stopTone = progFundFreq*10.0;
                                    double stepFreq = startTone;    // frequency increment Hz
                                    int arrayDataLen = (int)((stopTone - startTone)/stepFreq + 0.0001);
                                    double *phaseArray;
                                    double *magArray;
                                    double fundTestMag;
                                    phaseArray = new double[arrayDataLen];
                                    magArray = new double[arrayDataLen];

                                    utp = 0.01;
                                    sampleFreq = 768e3;
                                    double testTone = startTone;
                                    for( int arrayIdx=0;  arrayIdx < arrayDataLen; arrayIdx++)
                                    {
                                        timeDataLen = pACInstrument->CalcDataLen( testTone, sampleFreq, utp ) ;
                                        freqDataLen = timeDataLen/2; 

                                        // Set the AC Sources frequency
                                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                                      testTone, // Fundamental Frequency hz
                                                                      progFundAmplitude, // Fundamental Amplitude V
                                                                      0.0, // Fundamental Phase Deg
                                                                      numHarms,
                                                                      TestharmonicAmplitudes,
                                                                      TestharmonicPhases,
                                                                      0.0, // Offset
                                                                      outEnum,// Output Config Mode
                                                                      SYNCBUS_LINE_DISABLED
                                                                    ); 
                                        pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                                     testTone, // Fundamental Frequency hz
                                                                     0.0, // Fundamental Amplitude V
                                                                     0.0, // Fundamental Phase Deg
                                                                     numHarms,
                                                                     DUTharmonicAmplitudes,
                                                                     DUTharmonicPhases,
                                                                     0.0, // Offset
                                                                     outEnum, // Output Config Mode,
                                                                     SYNCBUS_LINE_DISABLED
                                                                   ); 

										if (!g_sysPhx)
											pDctmDriver->WaitmSec(10);
                                        pDctmDriver->SetACSrcFrequency( Test_SlotNum, Test_ChanNum, testTone, 1, DCTM_ASRC_DAC_SINE, true); // need to force it beyond the 50kHz driver limit
                                        pDctmDriver->StartACSrc( Test_SlotNum, Test_ChanNum);

										pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                                        double MeasWaitReadingDelay = 0.01;
                                        measRangeNum = 3; // msr range 3 = 16V
                                        measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                            DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                            DCTM_AMSR_FILTER_BYPASS, // useFilter DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                                            timeDataLen,
                                                                            gs_timeDataArray,
                                                                            true,  // source clock
                                                                            1.0e6, // source clock sample rate hz
                                                                            MeasWaitReadingDelay,   // delay sec
                                                                            SYNCBUS_LINE_DISABLED,
                                                                            DCTM_CONNECTION_A_NUM,
                                                                            testTone,
                                                                            16 ); // utp average

                                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                        // Compute DSP to determine gains&phases 
                                        pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                        // Remember the Source Gain & Phases
                                        phaseArray[arrayIdx] = pACInstrument->GetPhase(); // radians
                                        fundTestMag = pACInstrument->GetAmplitude();
                                        magArray[arrayIdx] = 20.0*log10(fundTestMag/noFilterFundMag); // relative fundamental mag

                                        cycles = timeDataLen*testTone/sampleFreq;
                                        binFreq = sampleFreq/(double)timeDataLen;
                                        fundBin = (int)(testTone/binFreq+0.5);
                                        if(false) // UserSelected_FactoryTestMode==true)
                                        {
                                            dlogF.printf("%s, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f, amplitude=%f, phase=%f \n", 
                                                         rangeString.getSafeString(), progFundAmplitude, testTone, utp, timeDataLen, freqDataLen,  cycles, magArray[arrayIdx], phaseArray[arrayIdx] ); 
                                        }
                                        // Stop the AC Sources
                                        pACInstrument->StopTestSource();
                                        pACInstrument->StopDUTSource();

                                        testTone = testTone + stepFreq;   // increment frequency

                                        // Check each time through the loop to determine if the user has pressed Reset
                                        if( HasUserRequestedReset()==true ) break;
                                    } // for arrayIdx

                                    EV_String plotDescription ="";
                                    char xAxisDescription[100];

                                    snprintf( xAxisDescription, sizeof(xAxisDescription), "Freq x%dHz", int(stepFreq) );

                                    snprintf( fileNameString, sizeof(fileNameString), "/tmp/ACSource_NotchFilter%dHzCh%dPhaseFreqSweep.dat", int(progFundFreq), Test_ChanNum );
                                    pPlot->SaveData( (char*)fileNameString, phaseArray, arrayDataLen );
                                    plotDescription = fullFcDescription+"**NotchPhaseFreqSweep**";
                                    pPlot->PlotData( false, fileNameString, plotDescription.getSafeString(), xAxisDescription,0, arrayDataLen, false, "Radians", -3.15, +3.15, false, "phase" );

                                    snprintf( fileNameString, sizeof(fileNameString), "/tmp/ACSource_NotchFilter%dHzCh%dMagFreqSweep.dat", int(progFundFreq), Test_ChanNum );
                                    pPlot->SaveData( (char*)fileNameString, magArray, arrayDataLen );
                                    plotDescription = fullFcDescription+"**NotchMagFreqSweep**";
                                    pPlot->PlotData( true, fileNameString, plotDescription.getSafeString(), xAxisDescription,1, arrayDataLen, true, "dBc", -60, +1.0, true, "gain magnitude" );

                                    delete [] phaseArray;
                                    delete [] magArray;
                                } // if( Plot_AC_SourceNotchFilterFreqResponse

                                // (8) Set test source amplitude back to zero to prevent instrument driver error message, also prevent hot switching
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              0.0, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_1
                                                            ); 
                                // Stop the AC Source
                                pACInstrument->StopTestSource();
                                pACInstrument->StopDUTSource();

                                // Check each time through the loop to determine if the user has pressed Reset
                                if( HasUserRequestedReset()==true ) break;
                            } // for notchEnum

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for parameterRangeNum

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    }// for  connEnum

                } // if isOK Connection
                else
                {
                    // No need to indicate connection failed. This is done by the connection class.
                }
            } // for( dutMeterIndex=

        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
        }

        // Return the Board to the Init Condition and remove all AC and DC connections
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}

//------------------------------------------------------------------------------
// Method: 			ACSource_LowPassFilter()
// Description:		Checks that the 340kHz low pass filter is working 
//                  using the DCTM
// Preconditions:	
// Inputs:
// Return:          Pass/Fail
// Notes:
//-----------------------------------------------------------------------------
bool dctm_ck::ACSource_LowPassFilter()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
//    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool   = Plot_AC_Source_LowPassFilterFreqResponse; //PlotAndReport_Plot && PlotAndReport_ACSource_LowPassFilter; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACSource_LowPassFilter;
    EV_String fileNameBase = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";
//    char plotLegend[DCTM_INFO_STRING_LEN] = "";
//    char paramDescription[DCTM_INFO_STRING_LEN] = "";
    char fileNameString[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_LowPassFilter", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */)
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Check that the ACTM Rider Board is Present
        if( actm_present==1 )
        {
            // this test only works for DUT slot = Test slot ( LowPass filter in Test slot )
            DUT_SlotNum = Test_SlotNum;

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            // Make Connections 
            isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_LOWPASSFILTER);
            if( isOK == true )
            {
                // Test all Ranges TODO: do we need all ranges?
                for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1))
                {
                    parameterRangeNum=(int)rangeEnum+1;
                    rangeString = "";
                    rangeString.concatSprintf( "Range%d", parameterRangeNum );

                    // Only execute selected ranges
                    //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                    // Test Pass Filter Frequencies
                    double progFundFreq = 1e3;

                    // Create parameter identifier strings
//                    char paramSufix[100];
//                    char descriptPrefix[200];
                   // Create parameter identifier strings

                    // Define Flt Parameter -------------------1---Meas1-------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_FLM1, parameterRangeNum, "","", /*selectDescriptSuffix*/true );

                    EV_String fullDescription ="";
                    fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                    //------------------------------
                    // Before 3dB Filter Attenuation
                    //------------------------------

                    // (2) Program the channel at frequency before 3dB 
                    double progFundAmplitude = 0.50*ACSrcRngMaxV[parameterRangeNum];
                    const int  numHarms = 9;
                    double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  progFundFreq, // Fundamental Frequency hz
                                                  progFundAmplitude, // Fundamental Amplitude V
                                                  0.0, // Fundamental Phase Deg
                                                  numHarms,
                                                  TestharmonicAmplitudes,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,// Output Config Mode
                                                  SYNCBUS_LINE_DISABLED
                                                ); 
					pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                    // (3) Measure Time Domain 

                    double MeasWaitReadingDelay = 0.010;
                    double utp = 0.01;
                    double sampleFreq = 1e6;
                    unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                    unsigned int   freqDataLen = timeDataLen/2; 
                    double cycles = timeDataLen*progFundFreq/sampleFreq;
                    double binFreq = sampleFreq/(double)timeDataLen;
                    int fundBin = int(progFundFreq/binFreq+0.5); 
                    if( UserSelected_FactoryTestMode==true)
                    {
                        dlogF.printf("\n%s, Test Direct Source Spectrum Before 3dB Filter Attenuation, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                     rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                    }


                    measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3, // msr range 3 = 16V
                                                        DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                        timeDataLen,
                                                        gs_timeDataArray,
                                                        false,  // source clock
                                                        1.0e6, // source clock sample rate hz
                                                        MeasWaitReadingDelay,   // delay sec
                                                        SYNCBUS_LINE_DISABLED,
                                                        DCTM_CONNECTION_A_NUM,
                                                        0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    // (4) Compute DSP to determine gain before 3dB
                    pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );
                    //Magfft( timeDataLen, false, gs_timeDataArray, gs_freqMagDataArray );

                    // (5) Remember the Source Gain
                    //double beforeFilterPoleMag = gs_freqMagDataArray[fundBin]; //pACInstrument->GetAmplitude();
                    double beforeFilterPoleMag = pACInstrument->GetAmplitude();

                    // (6) Plot and Report
                    pACInstrument->PlotFFT( false, false, false, false, false, false, (fullDescription+"**Bypass**").getSafeString() );
                    EV_String reportFileName = "";
                    reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                    pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                    //snprintf( readingDescription, sizeof(readingDescription), "%s meas Vp ","Before 3dB Filter Attenuation" );
                    //pDlog->DataLogReadingAndBreakOnFail( beforeFilterPoleMag,"meas1 ", 2.0*progFundAmplitude, 0.6, readingDescription, 4);

                    //--------
                    // Datalog
                    //--------

                    // Datalog LowPass Gain
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( beforeFilterPoleMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                    rtnBool &= dlgBool;

                    pDlog->BreakWhenSelected( " Before 3dB Filter Attenuation,\n ACSource Ch%i, Freq = %.1fkHz, Amplitude = %fVp,\n ACMeter Ch%i measured %fVp\n", 
                                              Test_ChanNum, progFundFreq/1000.0, progFundAmplitude, Test_ChanNum, beforeFilterPoleMag );

                    // Stop the AC Source
                    pACInstrument->StopTestSource();
 

                    //----------------------
                    // Test freq at 3dB down
                    //----------------------

                    // Define Flt Parameter -------------------2---Meas2-------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_FLM2, parameterRangeNum, "","", /*selectDescriptSuffix*/true );

                    // (2) Program the 3dB frequency 59kHz
                    progFundFreq = 59e3;
                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  1e3, // Fundamental Frequency hz
                                                  progFundAmplitude, // Fundamental Amplitude V
                                                  0.0, // Fundamental Phase Deg
                                                  numHarms,
                                                  TestharmonicAmplitudes,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,// Output Config Mode
                                                  SYNCBUS_LINE_DISABLED
                                                );
                    pDctmDriver->SetACSrcFrequency( Test_SlotNum, Test_ChanNum, progFundFreq, 1, DCTM_ASRC_DAC_SINE, true); // need to force it beyond the 50kHz driver limit
                    pDctmDriver->StartACSrc( Test_SlotNum, Test_ChanNum);

					pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                    // (3) Measure Time Domain ( With LowPass Filter )

                    timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                    freqDataLen = timeDataLen/2; 
                    binFreq = sampleFreq/(double)timeDataLen;
                    fundBin = int(progFundFreq/binFreq+0.5); 
                    if( UserSelected_FactoryTestMode==true)
                    {
                        dlogF.printf("\n%s, Test Direct Source Spectrum At 3dB Filter Attenuation, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                     rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                    }

                    measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3, // msr range 1 = 0.16V
                                                        DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_LOWPASS_200KHZ DCTM_AMSR_FILTER_BYPASS
                                                        timeDataLen,
                                                        gs_timeDataArray,
                                                        false,  // source clock
                                                        1.0e6, // source clock sample rate hz
                                                        MeasWaitReadingDelay,   // delay sec
                                                        SYNCBUS_LINE_DISABLED,
                                                        DCTM_CONNECTION_A_NUM,
                                                        0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    // (4) Compute DSP to determine harmonic gains at 3dB down
                    //pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );
                    Magfft( timeDataLen, false, gs_timeDataArray, gs_freqMagDataArray );

                    // (5) Remember the Source Gain
                    double atPoleFilterMag = gs_freqMagDataArray[fundBin]; //pACInstrument->GetAmplitude(); 

                    // (6) Plot and Report ( With LowPass Filter)
                    pACInstrument->PlotFFT( false, false, false, false, false, false, (fullDescription+"**LowPass**").getSafeString() );
                    reportFileName = "";
                    reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                    pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                    //sprintf( readingDescription,"%s meas Vp ","At 3dB Filter Attenuation" );
                    //pDlog->DataLogReadingAndBreakOnFail( atPoleFilterMag,"meas2 ", 2.0*0.7071*progFundAmplitude, 0.6, readingDescription, 2);
                    //pDlog->DataLogReadingAndBreakOnFail( atPoleFilterMag,"meas2 ", 0.7071*beforeFilterPoleMag, 0.114*0.7071*beforeFilterPoleMag, readingDescription, 4);

                    //-------------------------------------------------------------------------------
                    // Compute the LowPass Filter gains&phases ( With LowPass Filter vs No LowPass Filter )
                    //-------------------------------------------------------------------------------

                    // Calculate Relative Mags
                    double relativeFundMag3dB = atPoleFilterMag / beforeFilterPoleMag;

                    //--------
                    // Datalog
                    //--------

                    // Datalog LowPass Gain
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( atPoleFilterMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                    rtnBool &= dlgBool;

                    pDlog->BreakWhenSelected( " At 3dB Filter Attenuation,\n ACSource Ch%i, Freq = %.1fkHz, Amplitude = %fVp,\n ACMeter Ch%i measured %fVp\n", 
                                              Test_ChanNum, progFundFreq/1000.0, progFundAmplitude, Test_ChanNum, atPoleFilterMag );

                    // Stop the AC Sources
                    pACInstrument->StopTestSource();


                    //----------------------
                    // Test freq at 6dB down
                    //----------------------

                    // Define Flt Parameter -------------------3---Meas3-------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_FLM3, parameterRangeNum, "","", /*selectDescriptSuffix*/true );

                    // (2) Program the 6dB frequency 64.9kHz
                    progFundFreq = 64.9e3;
                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  1e3, // Fundamental Frequency hz
                                                  progFundAmplitude, // Fundamental Amplitude V
                                                  0.0, // Fundamental Phase Deg
                                                  numHarms,
                                                  TestharmonicAmplitudes,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,// Output Config Mode
                                                  SYNCBUS_LINE_DISABLED
                                                );
                    pDctmDriver->SetACSrcFrequency( Test_SlotNum, Test_ChanNum, progFundFreq, 1, DCTM_ASRC_DAC_SINE, true); // need to force it beyond the 50kHz driver limit
                    pDctmDriver->StartACSrc( Test_SlotNum, Test_ChanNum);

					pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                    // (3) Measure Time Domain ( With LowPass Filter )

                    timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                    freqDataLen = timeDataLen/2; 
                    binFreq = sampleFreq/(double)timeDataLen;
                    fundBin = int(progFundFreq/binFreq+0.5); 
                    if( UserSelected_FactoryTestMode==true)
                    {
                        dlogF.printf("\n%s, Test Direct Source Spectrum At 6dB Filter Attenuation, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                     rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                    }

                    measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3, // msr range 1 = 0.16V
                                                        DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                        DCTM_AMSR_FILTER_BYPASS, // useFilter
                                                        timeDataLen,
                                                        gs_timeDataArray,
                                                        false,  // source clock
                                                        1.0e6, // source clock sample rate hz
                                                        MeasWaitReadingDelay,   // delay sec
                                                        SYNCBUS_LINE_DISABLED,
                                                        DCTM_CONNECTION_A_NUM,
                                                        0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    // (4) Compute DSP to determine harmonic gains at 3dB down
                    //pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );
                    Magfft( timeDataLen, false, gs_timeDataArray, gs_freqMagDataArray );

                    // (5) Remember the Source Gain
                    double at6dBFilterMag = gs_freqMagDataArray[fundBin]; //pACInstrument->GetAmplitude(); 

                    // (6) Plot and Report ( With LowPass Filter)
                    pACInstrument->PlotFFT( false, false, false, false, false, false, (fullDescription+"**LowPass**").getSafeString() );
                    reportFileName = "";
                    reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                    pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                   // sprintf( readingDescription,"%s meas Vp ","At 6dB Filter Attenuation" );
                    //pDlog->DataLogReadingAndBreakOnFail( atPoleFilterMag,"meas2 ", 2.0*0.7071*progFundAmplitude, 0.6, readingDescription, 2);
                    //pDlog->DataLogReadingAndBreakOnFail( at6dBFilterMag,"meas3 ", 0.5*beforeFilterPoleMag, 0.114*0.5*beforeFilterPoleMag, readingDescription, 4);

                    //-------------------------------------------------------------------------------
                    // Compute the LowPass Filter gains&phases ( With LowPass Filter vs No LowPass Filter )
                    //-------------------------------------------------------------------------------

                    // Calculate Relative Mags
                    double relativeFundMag6dB = at6dBFilterMag / beforeFilterPoleMag;

                    //--------
                    // Datalog
                    //--------

                    // Datalog LowPass Vp
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( at6dBFilterMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                    rtnBool &= dlgBool;


                    // Define Flt Parameter -------------------4---Gain1-------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_FLG1, parameterRangeNum, "","", /*selectDescriptSuffix*/true );

                    // Datalog LowPass Gain
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeFundMag3dB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                    rtnBool &= dlgBool;

                    // Define Flt Parameter -------------------5---Gain2-------------------
                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AS_FLG2, parameterRangeNum, "","", /*selectDescriptSuffix*/true );

                    // Datalog LowPass Gain
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( relativeFundMag6dB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                    rtnBool &= dlgBool;

                    pDlog->BreakWhenSelected( " At 6dB Filter Attenuation,\n ACSource Ch%i, Freq = %.1fkHz, Amplitude = %fVp,\n ACMeter Ch%i measured %fVp\n", 
                                              Test_ChanNum, progFundFreq/1000.0, progFundAmplitude, Test_ChanNum, at6dBFilterMag );

                    // Stop the AC Sources
                    pACInstrument->StopTestSource();


                    // (7) Plot Mag vs Frequency with LowPass

                    if( plotBool==true )
                    {
                        double startTone = 100;
                        double stopTone = 70e3;
                        double stepFreq = 100;    // frequency increment Hz
                        int arrayDataLen = (int)((stopTone - startTone)/stepFreq + 0.0001);
                        double *phaseArray;
                        double *magArray;
                        double progSweepFundAmplitude = 0.50*ACSrcRngMaxV[parameterRangeNum];
                        double measStartFundAmplitude = 0.50*ACSrcRngMaxV[parameterRangeNum];
                        phaseArray = new double[arrayDataLen];
                        magArray = new double[arrayDataLen];

                        utp = 0.01;
                        sampleFreq = 1e6;
                        progFundFreq = startTone;
                        for( int arrayIdx=0;  arrayIdx < arrayDataLen; arrayIdx++)
                        {
                            timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            freqDataLen = timeDataLen/2; 
                            binFreq = sampleFreq/(double)timeDataLen;
                            fundBin = int(progFundFreq/binFreq+0.5); 

                            // Set the AC Sources frequency
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          1e3, // Fundamental Frequency hz
                                                          progSweepFundAmplitude, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          DCTM_ASRC_CONFIG_DIFF,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED
                                                        ); 

                            pDctmDriver->SetACSrcFrequency( Test_SlotNum, Test_ChanNum, progFundFreq, 1, DCTM_ASRC_DAC_SINE, true); // need to force it beyond the 50kHz driver limit
                            pDctmDriver->StartACSrc( Test_SlotNum, Test_ChanNum);

							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                            measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_BYPASS, // useFilter DCTM_AMSR_FILTER_LOWPASS_200KHZ
                                                                timeDataLen,
                                                                gs_timeDataArray,
                                                                false,  // source clock
                                                                1.0e6, // source clock sample rate hz
                                                                MeasWaitReadingDelay,   // delay sec
                                                                SYNCBUS_LINE_DISABLED,
                                                                DCTM_CONNECTION_A_NUM,
                                                                0.0 );

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");


                            // Compute DSP to determine gains 
                            Magfft( timeDataLen, false, gs_timeDataArray, gs_freqMagDataArray );

                            //pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // Remember the Source Gain
                            magArray[arrayIdx] = gs_freqMagDataArray[fundBin];// pACInstrument->GetAmplitude();
                            if( arrayIdx == 0) measStartFundAmplitude = magArray[0];
                            magArray[arrayIdx] /= measStartFundAmplitude;  // normalize to the programmed amplitude

                            if( UserSelected_FactoryTestMode==true)
                            {
                                dlogF.printf("%s, progSweepFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f, meas %fVp, gain=%f \n", 
                                             rangeString.getSafeString(), progSweepFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles, gs_freqMagDataArray[fundBin], magArray[arrayIdx] ); 
                            }
                            // Stop the AC Sources
                            pACInstrument->StopTestSource();

                            progFundFreq = progFundFreq + stepFreq;   // increment frequency

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for arrayIdx

                        EV_String plotDescription ="";

                        sprintf( fileNameString, "/tmp/ACSource_LowPassFilterGainFreqSweep.dat");
                        pPlot->SaveData( (char*)fileNameString, magArray, arrayDataLen );
                        plotDescription = fullDescription+"**LowPassFreqSweep**";
                        pPlot->PlotData( true, fileNameString, plotDescription.getSafeString(), "Frequency (x100Hz)",1, arrayDataLen, true, "Gain (0.97 to 1.02)", 0.97, +1.02, true, "gain" );

                        delete [] phaseArray;
                        delete [] magArray;
                    } // if( Plot_AC_SourceLowPassFilterFreqSweep

                    // (8) Set test source amplitude back to zero to prevent instrument driver error message, also prevent hot switching
                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                  1e3, // Fundamental Frequency hz
                                                  0.0, // Fundamental Amplitude V
                                                  0.0, // Fundamental Phase Deg
                                                  numHarms,
                                                  TestharmonicAmplitudes,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,// Output Config Mode
                                                  SYNCBUS_LINE_DISABLED
                                                ); 
                    // Stop the AC Source
                    pACInstrument->StopTestSource();

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                } // for parameterRangeNum

            } // if isOK Connection
            else
            {
                // No need to indicate connection failed. This is done by the connection class.
            }
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
        }

        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }
        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );

}

bool dctm_ck::ACSource_SyncBus()
{
  bool rtnBool;
  double ovi_voltage;
  int sync_bus_line;
  char msg1[128];
  UINT oviChannel;

  rtnBool = true;

  if (actm_present == 0)
    return(rtnBool);

  pDlog -> DefineTest((char *) "ACSource_SyncBus", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if ( IsUserSelectedTest() )
  {
    // set up AC source to trigger on a SYNC bus line
    // and measure the output of the AC source through
    // the ABUS using the OVI

    pDlog -> DataLogTestTitle();
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
        pConnections->disconnect_hclb_AllBus();
    switch ( ConnectionMode )
    {
        case BACKPLANE_MODE :
        case BACKPLANEHCLB_MODE :
            oviChannel = OVI_CHAN5;
            break;
        case ONBOARD_MODE :
        default:
            oviChannel = OVI_CHAN1;
            break;
    }
int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
//int pmu_chan1 = pmu_chan + 1;

    if (Test_ChanNum == 1 || Test_ChanNum == 2)
    {
      // test the AC source SYNC bus trigger for channels 1 and 2
      // using OVI1

      sync_bus_line = 0;
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force(Test_SlotNum, oviChannel);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, ( DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB));
              break;
          case ONBOARD_MODE :
          default:
              if(g_sysPhx){
              
                g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
                SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
                SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

                PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
                PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);

                g_pmu->close_local_ground_sense( Test_SlotNum);
                //Use cal bus: Close K7 AB1_HPMH_N 
                pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH );
              }
              else{
                //pOviDriver -> ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
                //g_pmu->connect_force( Test_SlotNum, pmu_chan);
                g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
                PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
                //g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
                //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
                g_pmu->close_local_ground_sense( Test_SlotNum);
                pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_AB12);
              }
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13));
              
              break;
      }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 0.0, 0.0, 0.0, 1.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

      do
      {
        pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE) sync_bus_line);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        //ovi_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
        g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
        g_pmu->measure(Test_SlotNum, pmu_chan, &ovi_voltage);
        snprintf((char *) &msg1[0], sizeof(msg1), "ACSRC_SYNCBUS_LINE_%d", (sync_bus_line + 1));
        pDlog -> DefineParameter((const char *) &msg1[0], 0, 0.0, "V", between, -0.1, 0.1, "ACSRC before SYNC BUS trigger", "");
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_voltage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        pDlog->BreakWhenSelected("SyncLine %d\nAC Source set to 0V\nOVI Measure = %.4f.\n",(sync_bus_line + 1),ovi_voltage );
        //pDlog -> BreakWhenSelected(&msg1[0]);
        //pSbaDriver -> SyncBusCPUTrigger(SbaSlot, (SYNCBUS_LINE) sync_bus_line);
		if(g_sysPhx)
		{		
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
		}

		if (g_sysPhx)
			PhxXAdapterUtils::generateEvant(Test_SlotNum,(0x1 << sync_bus_line));
		 else
        	tester->TriggerSyncBus( Test_SlotNum, (SYNCBUS_LINE)(sync_bus_line) );
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        //ovi_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
        g_pmu->measure(Test_SlotNum, pmu_chan, &ovi_voltage);
        pDlog -> DefineParameter((const char *) &msg1[0], 0, 1.0, "V", between, 0.9, 1.1, "ACSRC after SYNC BUS trigger", "");
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_voltage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        //pDlog -> BreakWhenSelected(&msg1[0]);
        pDlog->BreakWhenSelected("SyncLine %d\nAC Source set to 1V\nOVI Measure = %.4f.\n",(sync_bus_line + 1),ovi_voltage );

        pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
        sync_bus_line++;
      } while (sync_bus_line != 8);

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, ( DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx)
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH );
          
          else
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_AB12);
          
          pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13));
              break;
      }
      
      if(g_sysPhx){
        g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
        SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8
      }
      else{
        //pOviDriver -> Disconnect(OviSlot, oviChannel);
        g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????
        g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
        g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
       }
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
    }

    else if (Test_ChanNum == 3 || Test_ChanNum == 4)
    {
      // test the AC source SYNC bus trigger for channels 3 and 4
      // using OVI2

      sync_bus_line = 0;
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel1, OVI_LOCAL);
              g_pmu->connect_force( Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8
              PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
              PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);

              g_pmu->close_local_ground_sense( Test_SlotNum);
              ///pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH) );
              //Use cal bus: Close	AB3_HPMH_N  
              pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH );
          }
          else{
          
              //pOviDriver -> ConnectAnalog(OviSlot, oviChannel1, OVI_LOCAL);
              //g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan1, 3); // close analog bus relays
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
//              g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan1, 4);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              //pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_AB34);
              pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH) );
          }
      pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13));
      
              break;
      }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 0.0, 0.0, 0.0, 1.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);

      do
      {
        pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum, (SYNCBUS_LINE) sync_bus_line);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
        //ovi_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
        g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 16.0);
        g_pmu->measure(Test_SlotNum, pmu_chan, &ovi_voltage);
        snprintf((char *) &msg1[0], sizeof(msg1), "ACSRC_SYNCBUS_LINE_%d", (sync_bus_line + 1));
        pDlog -> DefineParameter((const char *) &msg1[0], 0, 0.0, "V", between, -0.1, 0.1, "ACSRC before SYNC BUS trigger", "");
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_voltage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        //pDlog -> BreakWhenSelected(&msg1[0]);
        pDlog->BreakWhenSelected("SyncLine %d\nAC Source set to 0V\nOVI Measure = %.4f.\n",(sync_bus_line + 1),ovi_voltage );
        //pSbaDriver -> SyncBusCPUTrigger(SbaSlot, (SYNCBUS_LINE) sync_bus_line);
		if(g_sysPhx)
		{		
			PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
			PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
		}

		if (g_sysPhx)
			PhxXAdapterUtils::generateEvant(Test_SlotNum,(0x1 << sync_bus_line));
		else
        	tester->TriggerSyncBus( Test_SlotNum, (SYNCBUS_LINE)(sync_bus_line) );
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

        //ovi_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
        g_pmu->measure(Test_SlotNum, pmu_chan, &ovi_voltage);
        pDlog -> DefineParameter((const char *) &msg1[0], 0, 1.0, "V", between, 0.9, 1.1, "ACSRC after SYNC BUS trigger", "");
        rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_voltage, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
        //pDlog -> BreakWhenSelected(&msg1[0]);
        pDlog->BreakWhenSelected("SyncLine %d\nAC Source set to 1V\nOVI Measure = %.4f.\n",(sync_bus_line + 1),ovi_voltage );
        pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
        sync_bus_line++;
      } while (sync_bus_line != 8);

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, ( DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB));
              break;
          case ONBOARD_MODE :
          default:
          if (g_sysPhx)
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH );
          else
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_AB34);
            
      pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_AB13));
              break;
      }
      
      if (g_sysPhx){
        g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
        SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8 
      }
      else{
        //pOviDriver -> Disconnect(OviSlot, oviChannel1);
        g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????   
        g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
        //g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan1, 4); 
      }
       
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
    }

    // Return the Board to the Init Condition and remove all AC and DC connections
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
        pConnections->disconnect_hclb_AllBus();
    pDctmDriver->SetDefault( Test_SlotNum);
	pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

    // Reconnect THCTL to SyncBus
    if(g_sysPhx)
    {
        PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
        PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
    }

    pDlog -> DataLogTestEnd(rtnBool);
  }


  return(rtnBool);
}

bool dctm_ck::ACSource_OutputImpedance()
{
  bool rtnBool;
  double 	open_circuit_voltage; 
  double	ovi_voltage = 0.0; 
  double	output_impedance;
//  UINT oviChannel, oviChannel1;
  int measAvgNum = 100; // number of measurements to average

  rtnBool = true;

  if (actm_present == 0)
    return(rtnBool);

  pDlog -> DefineTest((char *) "ACSource_OutputImpedance", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if ( IsUserSelectedTest() )
  {
    // set up AC source to output 0 volts, use the OVI
    // to source 10 mA and measure the voltage using
    // the OVI. ZO = ovi_voltage / 10 mA. Both OUTP
    // and OUTN are tested

    pDlog -> DataLogTestTitle();
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
        pConnections->disconnect_hclb_AllBus();
    switch ( ConnectionMode )
    {
        case BACKPLANE_MODE :
        case BACKPLANEHCLB_MODE :
            //oviChannel = OVI_CHAN5;
            //oviChannel1 = OVI_CHAN5;
            break;
        case ONBOARD_MODE :
        default:
            //oviChannel = OVI_CHAN1;
            //oviChannel1 = OVI_CHAN2;
            break;
    }

    int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;

    if (Test_ChanNum == 1 || Test_ChanNum == 2)
    {
      // test the ACSRC OUTP output impedance using OVI1

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force( Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, ( DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

              g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

	      PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
	      PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);

              ///Use cal bus: Close	AB1_HPMH_N 	AB2_HPML_N  
              pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML 
              |  DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
          }
          else{
              //pOviDriver -> ConnectAnalog(OviSlot, oviChannel, OVI_REMOTE);
              //g_pmu->connect_force( Test_SlotNum, pmu_chan);
              g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
              g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
			  PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
          }
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FH_DUT |
                                                                    DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
              break;
      }

      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 0.0, 0.0, 0.0, 0.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
      //open_circuit_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
      //TODO add Measure mode
      g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 1.0);
      g_pmu->measure(Test_SlotNum, pmu_chan, &open_circuit_voltage);
      //pOviDriver -> SetCurrent(OviSlot, oviChannel, 0.01, 1.0, -1.0, OVI_RANGE_50MA);
      g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceCurrent);
      //pOviDriver -> GateOn(OviSlot, oviChannel);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

      // Average OVI measurements to improve Cpk
      ovi_voltage = 0;
      double oviV = 0.0;
      for( int measNum=1; measNum<=measAvgNum; measNum++)
      {
          //ovi_voltage += pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
          g_pmu->measure(Test_SlotNum, pmu_chan, &oviV);
          ovi_voltage += oviV;
          pDctmDriver->WaitWithSlotWrite(10, Test_SlotNum);
      }
      ovi_voltage /= measAvgNum;

      //pOviDriver -> GateOff(OviSlot, oviChannel);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceVoltage);

      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      output_impedance = ((ovi_voltage - open_circuit_voltage) / 0.01);
      pDlog -> DefineParameter("ASRC_OUTP_ZO", 0, 0.0, "OHM", between, -12.0, +12.0, "ACSRC OUTP, Output Impedance", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(output_impedance, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTP, Output Impedance measurements made with %s and AC Source set to 0V.\n NoLoadV measured %.8fV with 0mA,\n LoadV measured %fV with 10.0mA and 1V clamp.\n %s",
                                  "OVI_CHAN1", open_circuit_voltage, ovi_voltage, "output_impedance = ((LoadV - NoLoadV)/0.01)");
      pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FH_DUT);

      // test the ACSRC OUTN output impedance using OVI1

      pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FL_DUT);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
      //open_circuit_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
      g_pmu->measure(Test_SlotNum, pmu_chan, &open_circuit_voltage);
      //pOviDriver -> SetCurrent(OviSlot, oviChannel, 0.01, 1.0, -1.0, OVI_RANGE_50MA);
      g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceCurrent);
      //pOviDriver -> GateOn(OviSlot, oviChannel);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

      // Average OVI measurements to improve Cpk
      ovi_voltage = 0;
      oviV = 0.0;
      for( int measNum=1; measNum<=measAvgNum; measNum++)
      {
          //ovi_voltage += pOviDriver -> MeasureVoltage(OviSlot, oviChannel);
          g_pmu->measure(Test_SlotNum, pmu_chan, &oviV);
          ovi_voltage += oviV;
           pDctmDriver->WaitWithSlotWrite(10, Test_SlotNum);
      }
      ovi_voltage /= measAvgNum;

      //pOviDriver -> GateOff(OviSlot, oviChannel);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceVoltage);
      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      output_impedance = ((ovi_voltage - open_circuit_voltage) / 0.01);
      pDlog -> DefineParameter("ASRC_OUTN_ZO", 0, 0.0, "OHM", between, -12.0, +12.0, "ACSRC OUTN, Output Impedance", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(output_impedance, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTN, Output Impedance measurements made with %s and AC Source set to 0V.\n NoLoadV measured %.8fV with 0mA,\n LoadV measured %fV with 10.0mA and 1V clamp.\n %s",
                                  "OVI_CHAN1", open_circuit_voltage, ovi_voltage, "output_impedance = ((LoadV - NoLoadV)/0.01)");
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
			  g_pmu->open_local_ground_sense( Test_SlotNum);
			  g_pmu->disconnect_force( Test_SlotNum, pmu_chan);
              break;
          case ONBOARD_MODE :
          default:
            if(g_sysPhx){

              pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML  
              | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));

	      PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);

	      g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
              SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8 
            }
            else{
          
              pDctmDriver -> DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
	      PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
	      g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
	      g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
            }
              break;
      }
#if 0
      //pOviDriver -> Disconnect(OviSlot, oviChannel);
      g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????      
      g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
      g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
	  PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
#endif
    }

    else if (Test_ChanNum == 3 || Test_ChanNum == 4)
    {
      // test the ACSRC OUTP output impedance using OVI2

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel1, OVI_LOCAL);
              g_pmu->connect_force( Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);

            g_pmu->close_local_ground_sense( Test_SlotNum);
            
            //Use cal bus: Close	AB4_HPML_N	AB3_HPMH_N 
              pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);

          }
          else{
            //pOviDriver -> ConnectAnalog(OviSlot, oviChannel1, OVI_REMOTE);
            g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
            g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            //g_pmu->connect_force( Test_SlotNum, pmu_chan);
            //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense( Test_SlotNum);
            //pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB4_HPML| DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
          }
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FH_DUT |
                                                                    DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
              break;
      }
      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 0.0, 0.0, 0.0, 0.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
      //open_circuit_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
      g_pmu->set_measure_mode_voltage( Test_SlotNum, pmu_chan, 1.0);
      g_pmu->measure(Test_SlotNum, pmu_chan, &open_circuit_voltage);
      //pOviDriver -> SetCurrent(OviSlot, oviChannel1, 0.01, 1.0, -1.0, OVI_RANGE_50MA);
      g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceCurrent);
      //pOviDriver -> GateOn(OviSlot, oviChannel1);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

      // Average OVI measurements to improve Cpk
      ovi_voltage = 0;
      double oviV =0.0;
      for( int measNum=1; measNum<=measAvgNum; measNum++)
      {
          //ovi_voltage += pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
          g_pmu->measure(Test_SlotNum, pmu_chan, &oviV);
          ovi_voltage += oviV;
           pDctmDriver->WaitWithSlotWrite(10, Test_SlotNum);
      }
      ovi_voltage /= measAvgNum;

      //pOviDriver -> GateOff(OviSlot, oviChannel1);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceVoltage);

      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      output_impedance = ((ovi_voltage - open_circuit_voltage) / 0.01);
      pDlog -> DefineParameter("ASRC_OUTP_ZO", 0, 0.0, "OHM", between, -12.0, +12.0, "ACSRC OUTP, Output Impedance", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(output_impedance, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTP, Output Impedance measurements made with %s and AC Source set to 0V.\n NoLoadV measured %.8fV with 0mA,\n LoadV measured %fV with 10.0mA and 1V clamp.\n %s",
                                  "OVI_CHAN2", open_circuit_voltage, ovi_voltage, "output_impedance = ((LoadV - NoLoadV)/0.01)");
      pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FH_DUT);

      // test the ACSRC OUTN output impedance using OVI2

      pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FL_DUT);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
      //open_circuit_voltage = pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
      g_pmu->measure(Test_SlotNum, pmu_chan, &open_circuit_voltage);
      //pOviDriver -> SetCurrent(OviSlot, oviChannel1, 0.01, 1.0, -1.0, OVI_RANGE_50MA);
      g_pmu->force( Test_SlotNum, pmu_chan, 1.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceCurrent);
      //pOviDriver -> GateOn(OviSlot, oviChannel1);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

      // Average OVI measurements to improve Cpk
      ovi_voltage = 0;
      oviV = 0.0;
      for( int measNum=1; measNum<=measAvgNum; measNum++)
      {
          //ovi_voltage += pOviDriver -> MeasureVoltage(OviSlot, oviChannel1);
          g_pmu->measure(Test_SlotNum, pmu_chan, &oviV);
          ovi_voltage += oviV;
           pDctmDriver->WaitWithSlotWrite(10, Test_SlotNum);
      }
      ovi_voltage /= measAvgNum;

      //pOviDriver -> GateOff(OviSlot, oviChannel1);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      g_pmu->force( Test_SlotNum, pmu_chan, 0.0, 1.0, 0.01, 50.0e-3, DcvPmu::ForceVoltage);

      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      output_impedance = ((ovi_voltage - open_circuit_voltage) / 0.01);
      pDlog -> DefineParameter("ASRC_OUTN_ZO", 0, 0.0, "OHM", between, -12.0, +12.0, "ACSRC OUTN, Output Impedance", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(output_impedance, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTN, Output Impedance measurements made with %s and AC Source set to 0V.\n NoLoadV measured %.8fV with 0mA,\n LoadV measured %fV with 10.0mA and 1V clamp.\n %s",
                                  "OVI_CHAN2", open_circuit_voltage, ovi_voltage, "output_impedance = ((LoadV - NoLoadV)/0.01)");
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
      g_pmu->open_local_ground_sense( Test_SlotNum);
      g_pmu->disconnect_force( Test_SlotNum, pmu_chan);
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH 
            | DCTM_DC_CONN_RELAY_BRD_AB4_HPML | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));

	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);

	    g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8 
          }
          else{
          
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
			PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
			g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
			g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
          }
              break;
      }
#if 0
      //pOviDriver -> Disconnect(OviSlot, oviChannel1);
      g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????  
      g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 3); // close analog bus relays
	  if(!g_sysPhx)
		  g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 4);
	  PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
#endif
    }

    if ( ConnectionMode == BACKPLANEHCLB_MODE )
        pConnections->disconnect_hclb_AllBus();
	pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
    pDlog -> DataLogTestEnd(rtnBool);
  }

  return(rtnBool);
}

bool dctm_ck::ACSource_ShortCircuitCurrent()
{
  bool rtnBool = true;
  double ovi_current;
//  UINT oviChannel, oviChannel1;

  if (actm_present == 0)
    return(rtnBool);

  pDlog -> DefineTest((char *) "ACSource_ShortCircuitCurrent", (char *) "912-1166-00F00", Test_SlotNum, Test_ChanNum, (char *) "_CHX", (char *) "_CH");

  if ( IsUserSelectedTest() )
  {
    // set up AC source to output 1 volt, set the OVI
    // to 0 volts and measure the current using the OVI.
    // OUTP and OUTN are tested separately

    pDlog -> DataLogTestTitle();
    if ( ConnectionMode == BACKPLANEHCLB_MODE )
	{
        pConnections->disconnect_hclb_AllBus();
	}
    switch ( ConnectionMode )
    {
        case BACKPLANE_MODE :
        case BACKPLANEHCLB_MODE :
            //oviChannel = OVI_CHAN5;
            //oviChannel1 = OVI_CHAN5;
            break;
        case ONBOARD_MODE :
        default:
            //oviChannel = OVI_CHAN1;
            //oviChannel1 = OVI_CHAN2;
            break;
    }

    int pmu_chan = g_pmu->get_pmu_info()->first_channel_num;
	g_pmu->init(Test_SlotNum);

//    int pmu_chan1 = pmu_chan + 1;

    if (Test_ChanNum == 1 || Test_ChanNum == 2)
    {


      // Set the AC initial conditions
      pDctmDriver->SetACDefault( Test_SlotNum, Test_ChanNum );
      DctmSetACSrcRange( Test_SlotNum, Test_ChanNum , 11.0, NULL, true);

      // test the ACSRC OUTP short circuit current using OVI1
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel, OVI_LOCAL);
              g_pmu->connect_force( Test_SlotNum, pmu_chan);
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, ( DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            g_pmu->close_local_ground_sense( Test_SlotNum);

            //Use cal bus: Close	AB1_HPMH_N  
            pDctmDriver -> ConnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
          }
          else{
          
            //pOviDriver -> ConnectAnalog(OviSlot, oviChannel, OVI_LOCAL);
            //g_pmu->connect_force( Test_SlotNum, pmu_chan);
            g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
            g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
			PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense( Test_SlotNum);
            pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
          }
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FH_DUT |
                                                                    DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
              break;
      }
	pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test 
      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, 0.0, 0.0, 3.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //pOviDriver -> SetVoltage(OviSlot, oviChannel, 0.0, 1.0, -1.0);
      g_pmu->force(Test_SlotNum, pmu_chan, 0.0, 12.0, 1.0, 1.0, DcvPmu::ForceVoltage);
      //pOviDriver -> GateOn(OviSlot, oviChannel);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //ovi_current = pOviDriver -> MeasureCurrent(OviSlot, oviChannel);

	  if (!g_sysPhx){
		  g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.1 );
	  }else{
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RLF_BLF", true); // K21
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RHF_BHF", true); // K20
			SYSTEMDIAG.SetRelay(thctl_slot, "S_RES_VMTR_N", true);//
			//SYSTEMDIAG.SetRelay(thctl_slot, "R_BLF_GND", true); //K27
			SYSTEMDIAG.SetRelay(thctl_slot, "O_MHF_BHF_N", false); //K5
			SYSTEMDIAG.SetReferenceResistorMux(thctl_slot,REF_RESISTOR_10_OHM);
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);
	  }

      g_pmu->measure( Test_SlotNum, pmu_chan, &ovi_current);
	  if (g_sysPhx)
		  ovi_current = ovi_current/10;
      //pOviDriver -> GateOff(OviSlot, oviChannel);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      pDlog -> DefineParameter("AS_ISCP", 0, (g_sysPhx)?0.045:-0.045, "A", between, (g_sysPhx)?0.025:-0.075, (g_sysPhx)?0.075:-0.025,  "ACSRC OUTP Output, Short Circuit Current", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_current, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTP, Short Circuit Current measurement made with OVI_CHAN1 set to 0Vdc\n and AC Source set to 3Vdc.\n" );
      pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FH_DUT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the ACSRC OUTN short circuit current using OVI1

      pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FL_DUT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //pOviDriver -> SetVoltage(OviSlot, oviChannel, 0.0, 1.0, -1.0);
      g_pmu->force(Test_SlotNum, pmu_chan, 0.0, 12.0, 1.0, 1.0, DcvPmu::ForceVoltage);
      //pOviDriver -> GateOn(OviSlot, oviChannel);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //ovi_current = pOviDriver -> MeasureCurrent(OviSlot, oviChannel);
	  if (!g_sysPhx)	  
		  g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.1 );
	  else 
		  g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);

      g_pmu->measure( Test_SlotNum, pmu_chan, &ovi_current);
	  if (g_sysPhx)
		  ovi_current = ovi_current/10;
      //pOviDriver -> GateOff(OviSlot, oviChannel);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);

	  if (g_sysPhx){
		SYSTEMDIAG.SetRelay(thctl_slot, "R_RLF_BLF", false); // K21
		SYSTEMDIAG.SetRelay(thctl_slot, "R_RHF_BHF", false); // K20
		SYSTEMDIAG.SetRelay(thctl_slot, "S_RES_VMTR_N", false);//
		//SYSTEMDIAG.SetRelay(thctl_slot, "R_BLF_GND", true); //K27
		SYSTEMDIAG.SetRelay(thctl_slot, "O_MHF_BHF_N", true); //K5
		SYSTEMDIAG.SetReferenceResistorMux(thctl_slot,REF_RESISTOR_HIZ);
	  }

      pDlog -> DefineParameter("AS_ISCN", 0, (g_sysPhx)?-0.045:0.045, "A", between, (g_sysPhx)?-0.075:0.025, (g_sysPhx)?-0.025:0.075, "ACSRC OUTN Output, Short Circuit Current", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_current, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTN, Short Circuit Current measurement made with OVI_CHAN1 set to 0Vdc\n and AC Source set to 3Vdc.\n");

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
			  g_pmu->open_local_ground_sense( Test_SlotNum);
			  g_pmu->disconnect_force( Test_SlotNum, pmu_chan);
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB1_AB2);
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));

	    g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8

	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
	    g_pmu->open_local_ground_sense( Test_SlotNum);
          }
          else{
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_AB2));
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB1 | DCTM_AC_CONN_BRD_AB2 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
	    g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
	    g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);  
	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
          }            
			  g_pmu->open_local_ground_sense( Test_SlotNum);
              break;
      }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

#if 0
      //pOviDriver -> Disconnect(OviSlot, oviChannel);
      g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????      
      g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
      g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);  
	  PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
#endif
    }

    else if (Test_ChanNum == 3 || Test_ChanNum == 4)
    {
        // Set the AC initial conditions
        pDctmDriver->SetACDefault( Test_SlotNum, Test_ChanNum );
        DctmSetACSrcRange( Test_SlotNum, Test_ChanNum , 11.0, NULL, true);

        // test the ACSRC OUTP short circuit current using OVI2

      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              //pOviDriver -> Connect(OviSlot, oviChannel1, OVI_LOCAL);
              //g_pmu->connect_force( Test_SlotNum, pmu_chan1);   
              g_pmu->connect_force( Test_SlotNum, pmu_chan);   
              //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
              g_pmu->close_local_ground_sense( Test_SlotNum);
              pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FH_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false,false,false);
            g_pmu->close_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_BLF_N", false); //open K27
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", true); //close K8

	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, true);
            //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense( Test_SlotNum);

            //Use cal bus: Close	AB3_HPMH_N 
            pDctmDriver -> ConnectDC(Test_SlotNum, 1,  DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
          }
          else{
            //pOviDriver -> ConnectAnalog(OviSlot, oviChannel1, OVI_LOCAL);
            //g_pmu->connect_force( Test_SlotNum, pmu_chan1);   
            //g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan1, 3); // close analog bus relays
            //g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan1, 4);
            g_pmu->close_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
            g_pmu->close_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);
	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, true,true, true, true);
            //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_CLOSE);
            g_pmu->close_local_ground_sense( Test_SlotNum);
            //pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            pDctmDriver -> ConnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB1_AB12 | DCTM_DC_CONN_RELAY_BRD_AB2_AB12 | DCTM_DC_CONN_RELAY_BRD_AB1_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB2_HPML | DCTM_DC_CONN_RELAY_BRD_AB4_HPML| DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
          }
            
              pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FH_DUT |
                                                                    DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
              break;
      }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
      pDctmDriver -> SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 0.0, 0.0, 0.0, 3.0);
      pDctmDriver -> SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //pOviDriver -> SetVoltage(OviSlot, oviChannel1, 0.0, 1.0, -1.0);
      g_pmu->force(Test_SlotNum, pmu_chan, 0.0, 12.0, 1.0, 1.0, DcvPmu::ForceVoltage);
      //pOviDriver -> GateOn(OviSlot, oviChannel1);
      //g_pmu->gate_on( Test_SlotNum, pmu_chan1);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //ovi_current = pOviDriver -> MeasureCurrent(OviSlot, oviChannel1);
      //g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan1, 5.0e-3);
	  if (!g_sysPhx){
		  g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.1 );
	  }else{
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RLF_BLF", true); // K21
			SYSTEMDIAG.SetRelay(thctl_slot, "R_RHF_BHF", true); // K20
			SYSTEMDIAG.SetRelay(thctl_slot, "S_RES_VMTR_N", true);//
			//SYSTEMDIAG.SetRelay(thctl_slot, "R_BLF_GND", true); //K27
			SYSTEMDIAG.SetRelay(thctl_slot, "O_MHF_BHF_N", false); //K5
			SYSTEMDIAG.SetReferenceResistorMux(thctl_slot,REF_RESISTOR_10_OHM);
			g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);
	  }
      //g_pmu->measure( Test_SlotNum, pmu_chan1, &ovi_current);
      g_pmu->measure( Test_SlotNum, pmu_chan, &ovi_current);
	  if (g_sysPhx)
		  ovi_current = ovi_current/10;
      //pOviDriver -> GateOff(OviSlot, oviChannel1);
      //g_pmu->gate_off( Test_SlotNum, pmu_chan1);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);
      pDlog -> DefineParameter("AS_ISCPP", 0, (g_sysPhx)?0.045:-0.045, "A", between,  (g_sysPhx)?0.025:-0.075, (g_sysPhx)?0.075:-0.025, "ACSRC OUTP Output, Short Circuit Current", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_current, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTP, Short Circuit Current measurement made with OVI_CHAN2 set to 0Vdc\n and AC Source set to 3Vdc.\n");
      pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FH_DUT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);

      // test the ACSRC OUTN short circuit current using OVI2

      pDctmDriver -> ConnectAC(Test_SlotNum, Test_ChanNum, DCTM_AC_CONN_FL_DUT);
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
      pDctmDriver -> StartACSrc(Test_SlotNum, Test_ChanNum);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //pOviDriver -> SetVoltage(OviSlot, oviChannel1, 0.0, 1.0, -1.0);
      g_pmu->force(Test_SlotNum, pmu_chan, 0.0, 12.0, 1.0, 1.0, DcvPmu::ForceVoltage);
      //pOviDriver -> GateOn(OviSlot, oviChannel1);
      //g_pmu->gate_on( Test_SlotNum, pmu_chan1);
      g_pmu->gate_on( Test_SlotNum, pmu_chan);
		pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
      //ovi_current = pOviDriver -> MeasureCurrent(OviSlot, oviChannel1);
      //g_pmu->measure( Test_SlotNum, pmu_chan1, &ovi_current);
	  if (!g_sysPhx)
		  g_pmu->set_measure_mode_current( Test_SlotNum, pmu_chan, 0.1 );
	  else 
		  g_pmu->set_measure_mode_voltage(Test_SlotNum, pmu_chan, 16.0);

      g_pmu->measure( Test_SlotNum, pmu_chan, &ovi_current);
	  if (g_sysPhx)
		  ovi_current = ovi_current/10;
      //pOviDriver -> GateOff(OviSlot, oviChannel1);
      //g_pmu->gate_off( Test_SlotNum, pmu_chan1);
      g_pmu->gate_off( Test_SlotNum, pmu_chan);
      pDctmDriver -> StopACSrc(Test_SlotNum, Test_ChanNum);

	  if (g_sysPhx){
		SYSTEMDIAG.SetRelay(thctl_slot, "R_RLF_BLF", false); // K21
		SYSTEMDIAG.SetRelay(thctl_slot, "R_RHF_BHF", false); // K20
		SYSTEMDIAG.SetRelay(thctl_slot, "S_RES_VMTR_N", false);//
		//SYSTEMDIAG.SetRelay(thctl_slot, "R_BLF_GND", true); //K27
		SYSTEMDIAG.SetRelay(thctl_slot, "O_MHF_BHF_N", true); //K5
		SYSTEMDIAG.SetReferenceResistorMux(thctl_slot,REF_RESISTOR_HIZ);
	  }

      pDlog -> DefineParameter("AS_ISCP", 0, (g_sysPhx)?-0.045:0.045, "A", between, (g_sysPhx)?-0.075:0.025, (g_sysPhx)?-0.025:0.075, "ACSRC OUTN Output, Short Circuit Current", "");
      rtnBool &= pDlog -> DataLogParameterAndBreakOnFail(ovi_current, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO);
      pDlog -> BreakWhenSelected("ACSRC OUTP, Short Circuit Current measurement made with OVI_CHAN2 set to 0Vdc\n and AC Source set to 3Vdc.\n");
      switch ( ConnectionMode )
      {
          case BACKPLANE_MODE :
          case BACKPLANEHCLB_MODE :
              pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
              pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_FL_DUT | DCTM_AC_CONN_FH_FHB | DCTM_AC_CONN_FL_FLB));
			  g_pmu->open_local_ground_sense( Test_SlotNum);
			  g_pmu->disconnect_force( Test_SlotNum, pmu_chan);
              break;
          case ONBOARD_MODE :
          default:
          if(g_sysPhx){

            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, DCTM_DC_CONN_RELAY_BRD_AB3_HPMH | DCTM_DC_CONN_RELAY_BRD_AB3_AB4);
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
	    g_pmu->open_relay_cal_bus(Test_SlotNum, pmu_chan);
            SYSTEMDIAG.SetRelay(thctl_slot, "O_MLF_GND_N", false); //open K8

	    PhxXAdapterUtils::controlXAdapterCalRelays(Test_SlotNum, false);
          }
          else{     
            pDctmDriver -> DisconnectDC(Test_SlotNum, 1, (DCTM_DC_CONN_RELAY_BRD_AB3_AB34 | DCTM_DC_CONN_RELAY_BRD_AB4_AB34 | DCTM_DC_CONN_RELAY_BRD_AB3_AB4));
            pDctmDriver -> DisconnectAC(Test_SlotNum, Test_ChanNum, (DCTM_AC_CONN_BRD_AB3 | DCTM_AC_CONN_BRD_AB4 | DCTM_AC_CONN_FL_DUT |
                                                                       DCTM_AC_CONN_FH_AB13 | DCTM_AC_CONN_FL_AB24));
	    g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
	    g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);  
	    PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
          }
			  g_pmu->open_local_ground_sense( Test_SlotNum);
              break;
      }
		pDctmDriver->WaitWithSlotWrite(1000 * 25, Test_SlotNum);
#if 0
      //pOviDriver -> Disconnect(OviSlot, oviChannel1);
      //g_pmu->disconnect_force( Test_SlotNum, pmu_chan1); //?????????????????????????????????????????????????????????????????????   
      g_pmu->disconnect_force( Test_SlotNum, pmu_chan); //?????????????????????????????????????????????????????????????????????   
      //g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan1, 3); // close analog bus relays
      //g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan1, 4);   
      g_pmu->open_relay_analog_bus_hi(Test_SlotNum, pmu_chan, 1); // close analog bus relays
      g_pmu->open_relay_analog_bus_lo(Test_SlotNum, pmu_chan, 2);   
	  PhxXAdapterUtils::controlXAdapterAbusRelays(Test_SlotNum, false,false, false, false);
      //pOviDriver -> ConnectLocalGroundSense(OviSlot, OVI_RELAY_OPEN);
      g_pmu->open_local_ground_sense( Test_SlotNum);
#endif
    }

    if ( ConnectionMode == BACKPLANEHCLB_MODE )
        pConnections->disconnect_hclb_AllBus();
    pDlog -> DataLogTestEnd(rtnBool);
  }

  return(rtnBool);
}



void dctm_ck::FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, 
                                             DCTM_ASRC_FREQ freqEnum, 
                                             int harmNum,   // 1 is the first harmonic after the fundamental (ie...second harmonic)
                                             /*DCTM_ASRC_AMPL*/ int amplEnum, 
                                             DCTM_ASRC_DIRECTION directEnum, 
                                             DCTM_ASRC_NOTCH notchEnum, 
                                             DCTM_ASRC_CONN connEnum )
{
    // DCTM_ASRC_CONN_DIFF,    DCTM_ASRC_CONN_PSEUDO_DIFF,    DCTM_ASRC_CONN_NUM
    char connPrefix[DCTM_ASRC_CONN_NUM+1][10] =    { "Diff,", "Pse,",  ""};   
    char connSufix[DCTM_ASRC_CONN_NUM+1] [2]  =    { "D",     "P",     ""};

    //   DCTM_ASRC_NOTCH_1KHZ,  DCTM_ASRC_NOTCH_10KHZ,  DCTM_ASRC_NOTCH_NUM
    char notchPrefix[DCTM_ASRC_NOTCH_NUM+1][15] =   { "Notch1Khz,", "Notch10Khz,", ""};  
    char notchSufix[DCTM_ASRC_NOTCH_NUM+1][2]   =   { "1",     "2",      ""};

    //   DCTM_ASRC_DIRECTION_12_34, DCTM_ASRC_DIRECTION_34_12, DCTM_ASRC_DIRECTION_NUM
    char directPrefix[DCTM_ASRC_DIRECTION_NUM+1][15]   = {  "Forward,", "Reverse,", ""}; 
    char directSufix[DCTM_ASRC_DIRECTION_NUM+1][2]    = {  "F",        "R",        ""};

    // DCTM_ASRC_AMPL_20,  DCTM_ASRC_AMPL_40,  DCTM_ASRC_AMPL_60,  DCTM_ASRC_AMPL_80,  DCTM_ASRC_AMPL_100,  DCTM_ASRC_AMPL_NUM
    char amplPrefix[DCTM_ASRC_AMPL_NUM+1][10] = {  "20%RV,", "40%RV,", "60%RV,", "80%RV,", "100%RV,"  ""}; 
    char amplSufix[DCTM_ASRC_AMPL_NUM+1][2]    = {  "1",    "2",    "3",     "4",   "5",    ""};

    // 1..9  0 means no harmonics
    char harmPrefix[10][10] = {  "", "Harm1,", "Harm2,", "Harm3,", "Harm4,", "Harm5,", "Harm6,", "Harm7,", "Harm8,", "Harm9,"}; 
    char harmSufix[10][2]   = {  "", "1",      "2",      "3",      "4",      "5",      "6",      "7",      "8",      "9"};

    // DCTM_ASRC_FREQ_DC, DCTM_ASRC_FREQ_1KHZ, DCTM_ASRC_FREQ_3KHZ, DCTM_ASRC_FREQ_7_5KHZ, DCTM_ASRC_FREQ_10KHZ, DCTM_ASRC_FREQ_30KHZ, DCTM_ASRC_FREQ_75KHZ, DCTM_ASRC_FREQ_NUM
    char freqPrefix[DCTM_ASRC_FREQ_NUM+1][10] = {  "0.01Khz,", "1Khz,", "3Khz,", "7.5Khz,", "10Khz,", "30Khz,", "75Khz,", ""}; 
    char freqSufix[DCTM_ASRC_FREQ_NUM+1][2]   = {  "0",     "1",     "2",     "3",        "4",      "5",      "6" ,     ""};

    sprintf( paramSufix, "_%s%s%s%s%s%s",  connSufix[(int)connEnum], notchSufix[(int)notchEnum], directSufix[(int)directEnum], amplSufix[(int)amplEnum], harmSufix[harmNum], freqSufix[(int)freqEnum] );
    sprintf( descriptPrefix, "%s%s%s%s%s%s", freqPrefix[(int)freqEnum] , harmPrefix[harmNum], amplPrefix[(int)amplEnum], directPrefix[(int)directEnum], notchPrefix[(int)notchEnum], connPrefix[(int)connEnum]  );
}


