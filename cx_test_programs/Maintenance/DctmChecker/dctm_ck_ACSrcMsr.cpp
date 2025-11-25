//-----------------------------------------------------------------------------
//
//  Module : dctm_ck_ACSrcMsr.cxx
//  Purpose: AC Source&Measure Tests for dctm_ck class
//
//-----------------------------------------------------------------------------

// IMPORT LIBRARIES ************************************************************

#include "fftw/dspMeasurement.h"
#include "dctm_ck.h"  

using namespace DCV;

// Large Arrays
// File Scope 
static double gs_timeDataArray[ 2000000 ];
static double gs_freqMagDataArray[ 1000000 ];
static double gs_freqPhaseDataArray[ 1000000 ];
static double gs_freqMagAvgDataArray[ 1000000 ][ 16 /*MaxFFTAvgNum*/];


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


bool dctm_ck::ACLoopBack_SamplingRates()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;     // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false;    // true=pass from dlogF or dlogI between function
//    bool passBool = false;   // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
//    bool plotBool   = Plot_AC_LoopBack_NullMode; //PlotAndReport_Plot && PlotAndReport_ACLoopBack_NullMode; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACLoopBack_NullMode;
    EV_String fileNameBase = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACLoopBack_SamplingRates", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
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
            switch( Test_ChanNum)
            {
            case 1: 
                DUT_ChanNum=2;
                break;
            case 2: 
                DUT_ChanNum=1;
                break;
            case 3: 
                DUT_ChanNum=4;
                break;
            case 4: 
                DUT_ChanNum=3;
                break;
            default: 
                DUT_ChanNum=2;
                break;
            }

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            // Make Connections to the adjacent channel
            //pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
            //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
            isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_TEST,
                                             DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_DUT);
            //isOK=true; //TODO: Remove
            if( isOK == true )
            {
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum+1) )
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

                    // Test all Ranges TODO: just checking one range now
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        double sampleRateTestArray[2] = {500e3,1e6};

                        // Test -10 to +10 Common Mode Voltage
                        for( int sampleRateTestNum=0; sampleRateTestNum<=1; sampleRateTestNum++ ) 
                        {
                            // Set the common mode offset
                            double  cmOffset = 0.0;

                            // Program the frequecy to the notch frequency
                            double progFundFreq = 1e3; //TODO: Remove ACSrcFreqs[acSrcFreqEnum];

                            // Create parameter identifier strings
                            char paramSufix[100]="";
                            char descriptSuffix[200]="";
                            // Create parameter identifier strings
                            sprintf( descriptSuffix, ",%.0fKSamples/sec,Msr%iRng%i,Src%i", sampleRateTestArray[sampleRateTestNum]/1000.0, DUT_ChanNum, measRangeNum, Test_ChanNum );
                            //sprintf( descriptSuffix, "Src%i,Msr%i,%.0fkHz,", Test_ChanNum, DUT_ChanNum, sampleRateTestArray[sampleRateTestNum]/1000.0 );
                            sprintf( paramSufix, "_%i", sampleRateTestNum+1 );

                            // Define Parameter -------------------2----------- Test Source Direct Gain -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSRG, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSRG, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 


                            //------------------------------------------------------
                            // Measure Test Source Fundamental Phase using DUT Meter
                            //------------------------------------------------------

                            // (1) Program the Test channel to the Fundamental Frequency with harmonics set to 0 degrees
                            double progFundAmplitude = 0.5*ACSrcRngMaxV[parameterRangeNum];
                            double expectedAmplitude = progFundAmplitude;
                            if( connEnum==DCTM_ASRC_CONN_DIFF ) // TODO: measuring wrt GND
                                expectedAmplitude *= 2.0;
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
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                          cmOffset
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1 SYNCBUS_LINE_DISABLED
                                                         cmOffset
                                                       ); 
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum); // Wait for Source Filter to settle from change in frequency


                            // (2) Measure with DUT Meter set to Direct 

                            double utp = 0.010;
                            double sampleFreq = sampleRateTestArray[sampleRateTestNum];
                            unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            unsigned int   freqDataLen = timeDataLen/2; 
                            double cycles = timeDataLen*progFundFreq/sampleFreq;
//                            double binFreq = sampleFreq/(double)timeDataLen;
//                            double fundBin = progFundFreq/binFreq; 
                            if( UserSelected_FactoryTestMode==true)
                            {
                                dlogF.printf("\n%s, progCommonModeOffset=%f progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                             rangeString.getSafeString(), cmOffset, progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                            }


                            double MeasWaitReadingDelay = 0.010;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                timeDataLen,
                                                                gs_timeDataArray,
                                                                false,  // source clock
                                                                sampleFreq, // source clock sample rate hz
                                                                MeasWaitReadingDelay,   // delay sec
                                                                SYNCBUS_LINE_DISABLED,
                                                                DCTM_CONNECTION_A_NUM,
                                                                progFundFreq );

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            // Save time capture data for processing later
                            //char buf[200]="";
                            //snprintf(buf, sizeof(buf), "/tmp/ACLoopBack_SamplingRates_TimeData_Ch%iRng%iSR%i.dat", Test_ChanNum, parameterRangeNum, int(sampleFreq/1000.0) );
                            //pPlot->SaveData( (char*)buf, gs_timeDataArray, timeDataLen );

                            // (3) Compute DSP to determine fundamental gain&phase 
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );


                            // (4) Remember the Test Source fundamental mag, & phase
                            double directTestMag = pACInstrument->GetAmplitude();
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestMag, "ampl",expectedAmplitude, 0.1*expectedAmplitude,"Vp", 2);
                            double directTestPhase = pACInstrument->GetPhase();
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestPhase, "phase",0.0, 3.1416,"rad", 2);
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestPhase, DecimalFormat, "phase", 0/*parameterRangeNum*/, 0.0, "rad", -6*M_PI, +6*M_PI, "","", 2);

                            //--------
                            // Datalog
                            //--------

                            // Datalog Parameter -------------------1----------- Test Source Direct Gain -----------
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directTestMag, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;


                            // Define Parameter -------------------2----------- Test Source Direct Phase -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSRP, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSRP, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directTestPhase, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected( " Vary the AC meter sample rate and check the measured amplitude is within the spec limits\n AC Source Chan %i, FundFreq = %.0fkHz\n Measured amplitude = %fVp, phase = %f rad, expectedAmplitude = %f\n AC Meter Ch%i, Rng%i, SampleRate = %.0fkSamples/sec\n",
                                                        Test_ChanNum, progFundFreq/1000.0, directTestMag, directTestPhase, expectedAmplitude, DUT_ChanNum, measRangeNum, sampleFreq/1000.0 );

                            // (5) Plot and Report
                            EV_String fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            pACInstrument->PlotFFT( false, false, false, false, false, false, (fullDescription+"**TestChan DirectMeas**").getSafeString() );
                            EV_String reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );


                            // (12) Set test source amplitude back to zero to instrument driver error and prevent hot switching
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                          0.0  // cmOffset
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                         0.0    // cmOffset
                                                       ); 

                            // Stop the AC Source
                            pACInstrument->StopTestSource();
                            pACInstrument->StopDUTSource();

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for sampleRateTestNum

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

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}


bool dctm_ck::ACLoopBack_NullMode()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;     // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false;    // true=pass from dlogF or dlogI between function
//    bool passBool = false;   // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool   = Plot_AC_LoopBack_NullMode; //PlotAndReport_Plot && PlotAndReport_ACLoopBack_NullMode; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACLoopBack_NullModen;
    EV_String fileNameBase = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACLoopBack_NullMode", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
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
            switch( Test_ChanNum)
            {
            case 1: 
                DUT_ChanNum=2;
                break;
            case 2: 
                DUT_ChanNum=1;
                break;
            case 3: 
                DUT_ChanNum=4;
                break;
            case 4: 
                DUT_ChanNum=3;
                break;
            default: 
                DUT_ChanNum=2;
                break;
            }

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);
            // pDctmDriver->SetDefault( Test_SlotNum);

            // Make Connections to the adjacent channel
            //pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
            //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
            isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_TEST,
                                             DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_DUT);
			pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

            //isOK=true; //TODO: Remove
            if( isOK == true )
            {
                // Test all output connections 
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

                    // Test all Ranges TODO: just checking one range now
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        // Test 1kHz for now. TODO: Test all DCTM_ASRC_FREQ Frequencies
                        for( DCTM_ASRC_FREQ acSrcFreqEnum=DCTM_ASRC_FREQ_1KHZ; acSrcFreqEnum<=DCTM_ASRC_FREQ_1KHZ/*<=DCTM_ASRC_FREQ_75KHZ*/ ; acSrcFreqEnum = DCTM_ASRC_FREQ(acSrcFreqEnum + 1) ) //TODO: use both notch filters
                        {
                            // Program the frequecy to the notch frequency
                            double progFundFreq = 1e3; //TODO: Remove ACSrcFreqs[acSrcFreqEnum];

                            // Create parameter identifier strings
                            char paramSufix[100]="";
                            char descriptSuffix[200]="";

                            //------------------------------------------------------
                            // Measure Null Source Fundamental Phase using DUT Meter
                            //------------------------------------------------------
                            
                            // (1) Program the DUT channel at to the Notch Center Frequency with harmonics set to 0 degrees ( No Notch Filter)
                            double progNullFundAmplitude = 1.0;
                            double expectedNullAmplitude = progNullFundAmplitude;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                expectedNullAmplitude *= 2.0;
                            const int  numHarms = 9;
                            double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};

                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                        );

                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         1.1*progNullFundAmplitude, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                       ); 

                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum); // Wait for Source Filter to settle from change in frequency

                            // (2) Measure with DUT Meter set to Null 

                            double utp = 0.010;
                            double sampleFreq = 768e3;
                            unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            unsigned int   freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true)
                            {
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
//                                double binFreq = sampleFreq/(double)timeDataLen;
//                                double fundBin = progFundFreq/binFreq; 
                                dlogF.printf("\n%s, First Null Source Mag&Phase, progNullFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                             rangeString.getSafeString(), progNullFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                            }


                            double MeasWaitReadingDelay = 0.10;
                            measRangeNum = 3;  // msr range 3 = 16V
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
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

                            // (3) Compute DSP to determine fundamental gain&phase 
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // (4) Remember the Test Source fundamental offset, mag, & phase
                            double nullSrcMag = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullSrcMag, FloatFormat, "nullSrcMag", parameterRangeNum, expectedNullAmplitude,"Vp", 0.9*expectedNullAmplitude, 1.1*expectedNullAmplitude, "","", 4 );
                            double nullSrcPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullSrcPhase,FloatFormat, "nullSrcPhase", parameterRangeNum, 0.0, "rad", -6*M_PI, +6*M_PI, "","", 4);

                            pDlog->BreakWhenSelected( "First: Measure Null ACSource Fundamental Phase = %f rad using Null ACMeter\n  Chan %i Freq set to %f kHz, Amplitude set to %fVp",
                                                       nullSrcPhase, DUT_ChanNum, progFundFreq/1000.0, progNullFundAmplitude );

                            //------------------------------------------------------
                            // Measure Test Source Fundamental Phase using DUT Meter
                            //------------------------------------------------------

                            // (1) Program the Test channel to the Notch Center Frequency with harmonics set to 0 degrees ( No Notch Filter)
                            double progFundAmplitude = 0.50*ACSrcRngMaxV[parameterRangeNum];
                            double expectedAmplitude = progFundAmplitude;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                expectedAmplitude *= 2.0;
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          progFundAmplitude, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                       ); 
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum); // Wait for Source Filter to settle from change in frequency


                            // (2) Measure with DUT Meter set to Direct 

                            MeasWaitReadingDelay = 0.10;
                            measRangeNum = 3;  // msr range 3 = 16V
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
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

                            // (3) Compute DSP to determine fundamental gain&phase 
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // (4) Remember the Test Source fundamental mag, & phase
                            double directSrcMag = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directSrcMag, FloatFormat, "directSrcMag", parameterRangeNum, expectedAmplitude,"Vp", 0.9*expectedAmplitude, 1.1*expectedAmplitude, "","", 4 );
                            double directSrcPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directSrcPhase, FloatFormat, "directSrcPhase", parameterRangeNum, 0.0, "rad", -6*M_PI, +6*M_PI, "","", 4);

                            //--------
                            // Datalog
                            //--------

                            // Create parameter identifier strings
                            sprintf( descriptSuffix, ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );

                            // Define Parameter -------------------1----------- Test Source Direct Gain -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSGD, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSGD, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            // Datalog Parameter -------------------1----------- Test Source Direct Gain -----------
                            EV_String plotDescription ="";
                            plotDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directSrcMag/expectedAmplitude, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------2----------- Test Source Direct Phase -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSPD, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSPD, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directSrcPhase, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected( "Second: Measure ACSource Ch%i, Amplitude = %fVp ,Phase = %f rad,\n using ACMeter Ch%i, Rng%i,\n  Test Source Chan Freq set to %.1f kHz", 
                                                      Test_ChanNum, directSrcMag, directSrcPhase, DUT_ChanNum, measRangeNum, progFundFreq/1000.0 );

                            // (5) Plot and Report
                            pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, (plotDescription+"**TestChan InitialMeas**").getSafeString() );
                            EV_String reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                            //-----------------------------------------------------
                            // Set DUT Source 180 deg out of Phase with Test Source
                            //-----------------------------------------------------

                            //------------------------------ Test Source Null Gain -----------
                            // (6) Program the DUT Source phase to 180 deg out of TestChan phase
                            double nullingAmplitude = 1.10*directSrcMag;
                            nullingAmplitude /= (nullSrcMag/progNullFundAmplitude);  
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         nullingAmplitude, // Fundamental Amplitude V
                                                         (directSrcPhase-nullSrcPhase+M_PI), // 180 deg out of phase with Test Fundamental Phase 
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, //dcOffset, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                       ); 
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum); // Wait for Source Filter to settle from change in frequency

                            utp = 0.10;
                            sampleFreq = 1e6;
                            timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true)
                            {
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
                                double binFreq = sampleFreq/(double)timeDataLen;
                                double fundBin = progFundFreq/binFreq; 
                                dlogF.printf("\n%s, Program Nulling Amplitude&Phase, nullingAmplitude=%f, nullSrcPhase=%f, directSrcMag=%f, directSrcPhase=%f, directSrcPhase-nullSrcPhase+M_PI=%f, cycles=%f, binFreq=%f, fundBin=%f\n", 
                                             rangeString.getSafeString(), nullingAmplitude, nullSrcPhase, directSrcMag, directSrcPhase, directSrcPhase-nullSrcPhase+M_PI, cycles, binFreq, fundBin ); 
                            }

                           // Capture and perform FFT fftAvgNum number of times
//                            int binFreqIdx;
                            int fftIdx = 0;
                            int fftAvgNum = 9;

                            for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                            {
                                // (7) Measure with DUT Meter set to Null 
                                MeasWaitReadingDelay = 0.10;
                                measRangeNum = 1;  // msr range 1 = 0.16V
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 1 = 0.16V
                                                                        DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                        timeDataLen,
                                                                        gs_timeDataArray,
                                                                        false,  // source clock
                                                                        sampleFreq, // source clock sample rate hz
                                                                        MeasWaitReadingDelay,   // delay sec
                                                                        SYNCBUS_LINE_DISABLED,
                                                                        DCTM_CONNECTION_A_NUM,
                                                                        progFundFreq,
                                                                                  10 ); // utp_average
                                // Protect against overrange due to Gain mismatch or Range4 null amplitude 
                                if( measBool==false )
                                {
                                    measRangeNum = 2;  // msr range 2 = 1.6V
                                    measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 2 = 1.6V
                                                                        DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                        timeDataLen,
                                                                        gs_timeDataArray,
                                                                        false,  // source clock
                                                                        sampleFreq, // source clock sample rate hz
                                                                        MeasWaitReadingDelay,   // delay sec
                                                                        SYNCBUS_LINE_DISABLED,
                                                                        DCTM_CONNECTION_A_NUM,
                                                                        progFundFreq,
                                                                                  10 );// utp_average
                                }
                                rtnBool &= measBool;

                                // (8) Compute DSP to determine harmonic gains&phases 
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // Copy array
                                for (unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                {
                                    gs_freqMagAvgDataArray[binFreqIdx][fftIdx] = gs_freqMagDataArray[binFreqIdx]; 
                                }

                                // Check each time through the loop to determine if the user has pressed Reset
                                if( HasUserRequestedReset()==true ) break;
                            } // for(int fftIdx

                            // Average each frequency bin of every FFT capture together
                            for ( unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                            {
                                gs_freqMagDataArray[binFreqIdx]= 0;
                                for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                {
                                    gs_freqMagDataArray[binFreqIdx] += gs_freqMagAvgDataArray[binFreqIdx][fftIdx]; 
                                }

                                // average the bin
                                gs_freqMagDataArray[binFreqIdx] /= fftAvgNum; 
                            }

                            // Update Averaged frequency data
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen, true  );


                            // (9) Remember the Test Source Harmonic Gains & Phases
                            double expectedNulledAmplitude = expectedAmplitude/100.0; // Nulled amplitude should be -40dBc
                            double nulledMag = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nulledMag, FloatFormat, "nulledMag", parameterRangeNum, 0.0, "V", -expectedNulledAmplitude, +expectedNulledAmplitude, "","", 4 );
                            double nulledPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nulledPhase, FloatFormat, "nulledPhase", parameterRangeNum, 0.0, "rad", -6*M_PI, +6*M_PI, "","", 4);

                            // Compute harmonic SFDR with time UTP averageing
                            double dbNull = 20 * log10( nulledMag/directSrcMag);
                            double maxFullSpur      = pACInstrument->GetFullMaxSpur();
                            int maxFullSpurBin      = pACInstrument->GetFullMaxSpurBin();
                            double maxFullSpurFreq  = (double)maxFullSpurBin/utp;
                            double fullsfdr         = pACInstrument->GetFullSFDR()- dbNull;

                            //--------
                            // Datalog
                            //--------

                            // Create parameter identifier strings
                            sprintf( descriptSuffix, ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );

                            // Define Parameter -------------------3----------- Test Source Null Gain -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSGN, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSGN, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( nulledMag/directSrcMag, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            plotDescription ="";
                            plotDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            // Define Parameter -------------------4----------- Test Source Null Phase -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DSPN, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PSPN, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( nulledPhase, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

 
                            // Define Parameter ------------------5-------------SFDR---------
                            pDlog->DataLogReadingAndBreakOnFail( maxFullSpur, FloatFormat, "spur", parameterRangeNum, 0.0, "Vp", -1000.0e-6,+1000.0e-6, "","", 9 );
                            rtnBool &= dlgBool;
                            pDlog->DataLogReadingAndBreakOnFail( (double)maxFullSpurBin, FloatFormat, "bin", parameterRangeNum, 0.0, "bin", -(double)freqDataLen, (double)freqDataLen, "","",4 );
                            rtnBool &= dlgBool;
                            pDlog->DataLogReadingAndBreakOnFail( maxFullSpurFreq, FloatFormat, "freq", parameterRangeNum, 0.0, "Hz", -sampleFreq, sampleFreq, "","", 4 );
                            rtnBool &= dlgBool;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, (true?DCTM_SPEC_CK_ASM_DSFDR1:DCTM_SPEC_CK_ASM_DSFDR2), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, (true?DCTM_SPEC_CK_ASM_PSFDR1:DCTM_SPEC_CK_ASM_PSFDR2), parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullsfdr, directSrcMag, /*ErrorsAdd*/6.0, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected( "Third: Null and Measure\n Program nulling ACSource Ch%i with Amplitude = %fVp and 180 deg out of phase,\n directSrcPhase-nullSrcPhase+M_PI = %f rad with ACSource Ch%i,\n Measure nulled ACSource Amplitude = %fVp, Phase = %f rad, with ACMeter Ch%i Rng%i\n Source Freq set to %.1f kHz", 
                                                       DUT_ChanNum, nullingAmplitude, directSrcPhase-nullSrcPhase+M_PI, Test_ChanNum, nulledMag, nulledPhase, DUT_ChanNum, measRangeNum, progFundFreq/1000.0 );


                            // (11) Plot and Report 
                            pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, (plotDescription+"**TestChan Null**").getSafeString() );
                            reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                            // (12) Set test source amplitude back to zero to instrument driver error and prevent hot switching
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                       ); 

                            // Stop the AC Source
                            pACInstrument->StopTestSource();
                            pACInstrument->StopDUTSource();

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for acSrcFreqEnum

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

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}
bool dctm_ck::ACLoopBack_ComModeSource()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;     // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false;    // true=pass from dlogF or dlogI between function
//    bool passBool = false;   // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    int measRangeNum = 3;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool   = Plot_AC_LoopBack_NullMode; //PlotAndReport_Plot && PlotAndReport_ACLoopBack_NullMode; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACLoopBack_NullMode;
    EV_String fileNameBase = "";
//    char readingDescription[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACLoopBack_ComModeSource", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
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
            switch( Test_ChanNum)
            {
            case 1: 
                DUT_ChanNum=2;
                break;
            case 2: 
                DUT_ChanNum=1;
                break;
            case 3: 
                DUT_ChanNum=4;
                break;
            case 4: 
                DUT_ChanNum=3;
                break;
            default: 
                DUT_ChanNum=2;
                break;
            }

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            // Make Connections to the adjacent channel
            //pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
            //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
            isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_TEST,
                                             DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_DUT);
            //isOK=true; //TODO: Remove
            if( isOK == true )
            {
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum+1) )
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

                    // Test all Ranges TODO: just checking one range now
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_11V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        double cmvTestArray[2] = {-10.0,+10.0};

                        // Test -10 to +10 Common Mode Voltage
                        for( int cmvTestNum=0; cmvTestNum<=1; cmvTestNum++ ) 
                        {
                            // Set the common mode offset
                            double  cmOffset = cmvTestArray[cmvTestNum];

                            // Program the frequecy to the notch frequency
                            double progFundFreq = 1e3; //TODO: Remove ACSrcFreqs[acSrcFreqEnum];

                            // Create parameter identifier strings
                            char paramSufix[100]="";
                            char descriptSuffix[200]="";
                            // Create parameter identifier strings
                            sprintf( descriptSuffix, ",cmOffset = %.1fV,%.0fkHz,Msr%iRng%i,Src%i", cmOffset, progFundFreq/1000.0, DUT_ChanNum, measRangeNum, Test_ChanNum );

                            // Define Parameter -------------------1----------- Test Common Mode Voltage -----------
                            if( cmOffset >=0.0 )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_CMVP, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_CMVN, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            //------------------------------------------------------
                            // Measure Test Source Fundamental Phase using DUT Meter
                            //------------------------------------------------------

                            // (1) Program the Test channel to the Fundamental Frequency with harmonics set to 0 degrees
                            double progFundAmplitude = 0.5*ACSrcRngMaxV[parameterRangeNum];
//                            double expectedAmplitude = progFundAmplitude;
                            // if( connEnum==DCTM_ASRC_CONN_DIFF ) TODO: measuring wrt GND
                            //    expectedAmplitude *= 2.0;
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
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                          cmOffset
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1 SYNCBUS_LINE_DISABLED
                                                         cmOffset
                                                       ); 
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum); // Wait for Source Filter to settle from change in frequency

                            // (2) Measure with DUT Meter set to Direct 

                            double utp = 0.010;
                            double sampleFreq = 768e3;
                            unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            unsigned int   freqDataLen = timeDataLen/2; 
                            double cycles = timeDataLen*progFundFreq/sampleFreq;
//                            double binFreq = sampleFreq/(double)timeDataLen;
//                            double fundBin = progFundFreq/binFreq; 
                            if( UserSelected_FactoryTestMode==true)
                            {
                                dlogF.printf("\n%s, progCommonModeOffset=%f progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                             rangeString.getSafeString(), cmOffset, progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                            }


                            double MeasWaitReadingDelay = 0.010;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_SE_POS_LOCAL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL
                                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_BYPASS, DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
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

                            // (3) Compute DSP to determine fundamental gain&phase 
                            pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                            // (4) Remember the Test Source fundamental offset, mag, & phase
                            double cmo = ArrayAverage(gs_timeDataArray, timeDataLen);
                            //if( cmOffset >=0.0)
                                //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(cmo, "cmo",cmOffset, 0.1,"V", 2);
                            //else
                                //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(cmo, "cmo",cmOffset, -0.1,"V", 2);

                            double directTestMag = pACInstrument->GetAmplitude();
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestMag, "ampl",expectedAmplitude, 0.1*expectedAmplitude,"Vp", 2);
                            double directTestPhase = pACInstrument->GetPhase();
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestPhase, "phase",0.0, 3.1416,"rad", 2);
                            //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(directTestPhase, DecimalFormat, "phase", 0/*parameterRangeNum*/, 0.0, "rad", -6*M_PI, +6*M_PI, "","", 2);

                            //--------
                            // Datalog
                            //--------

                            // Datalog Parameter -------------------1----------- Test Common Mode Voltage -----------
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmo, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------2----------- Test Source Direct Gain -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DCMG, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PCMG, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directTestMag, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------3----------- Test Source Direct Phase -----------
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DCMP, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_PCMP, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true ); 

                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( directTestPhase, EngNotFormat, 3, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected( "Measure Test Source Fundamental Gain using AC Meter\n  Test Source Chan %i Freq = %.1fkHz, Amplitude = %.2fVp, CommonModeOffset = %.2fV", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude, cmOffset );

                            // (5) Plot and Report
                            EV_String fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum );

                            pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, (fullDescription+"**TestChan DirectMeas**").getSafeString() );
                            EV_String reportFileName = "";
                            reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );


                            // (12) Set test source amplitude back to zero to instrument driver error and prevent hot switching
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                          0.0  // cmOffset
                                                        ); 
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // Offset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                         0.0    // cmOffset
                                                       ); 

                            // Stop the AC Source
                            pACInstrument->StopTestSource();
                            pACInstrument->StopDUTSource();

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // for cmvTestNum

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

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}


bool dctm_ck::ACLoopBack_Spectrum()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int numChans = 4;                // number of channels on the board
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    int measRangeNum = 1;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool   = Plot_AC_LoopBack_Spectrum; //Plot_AC_LoopBack_Spectrum; 
    bool reportBool = false; //PlotAndReport_Report && PlotAndReport_ACLoopBack_NullModen;
    EV_String fileNameBase = "";
    char plotDescription[DCTM_INFO_STRING_LEN] = "";

//    const unsigned int   maxtimeDataLen = 2000000;
//    double                gs_timeDataArray[ maxtimeDataLen ];
//    const unsigned int   maxfreqDataLen = maxtimeDataLen/2; 
//    double                gs_freqMagDataArray[ maxfreqDataLen ];
//    double                gs_freqPhaseDataArray[ maxfreqDataLen ];

    // Program the frequecy to 1kHz @ 0.0V amplitude
    double progFundFreq = 1e3;
    double progFundAmplitude = 0.0;
    const int  numHarms = 9;
    double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACLoopBack_Spectrum", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if ( IsUserSelectedTest() && actm_present==1 /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD*/ )
    {
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();

        // Check that the ACTM Rider Board is Present
        if( actm_present==1 )
        {
            // this test only works for DUT slot = Test slot 
            DUT_SlotNum = Test_SlotNum;

            // Initialize
            isOK = pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            //---------------------------------------------------------
            // Null Measure: Test Source Spectral Noise with Test Meter
            //---------------------------------------------------------

            if( isOK == true )
            {
                // Test all output connections TODO: enable for Diff mode, DCTM_ASRC_CONN_DIFF for now

                // Test all output connections TODO: enable for Diff mode, DCTM_ASRC_CONN_DIFF for now
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<=DCTM_ASRC_CONN_PSEUDO_DIFF; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                {
                    //if( (Extend_ACLoopBack_Spectrum==false )&&( connEnum==DCTM_ASRC_CONN_PSEUDO_DIFF) )
                    //    continue;
                    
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

                    // Test all Ranges
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        // Create parameter identifier strings
                        char paramSufix[100];
                        char descriptSuffix[200];

                        sprintf( paramSufix, "_%i%i", Test_ChanNum, Test_ChanNum );
                        sprintf( descriptSuffix, ",Msr%iRng%i,Src%i", Test_ChanNum, measRangeNum, Test_ChanNum );

                        // Define Parameter -------------------1----------- Test Source RMS Noise -----------
                        if( connEnum == DCTM_ASRC_CONN_DIFF )
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NDNW, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                        else
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NPNW, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                        //------------------------------------------------------
                        // Measure Test Source Spectral Noise using Null Meter
                        //------------------------------------------------------

                        // (1) Program the Test channel to the Notch Center Frequency with harmonics set to 0 degrees ( No Notch Filter)
                        double progFundAmplitude = 0.0;
                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                      progFundFreq, // Fundamental Frequency hz
                                                      progFundAmplitude, // Fundamental Amplitude V
                                                      0.0, // Fundamental Phase Deg
                                                      numHarms,
                                                      TestharmonicAmplitudes,
                                                      TestharmonicPhases,
                                                      0.0, // Offset
                                                      outEnum,// Output Config Mode
                                                      SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                    );

                        // (2) Measure with Test Meter set to Null mode

                        double MeasWaitReadingDelay = 0.10;
                        double utp = 0.1;
                        double sampleFreq = 1e6;
                        unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                        unsigned int   freqDataLen = timeDataLen/2; 
                        double cycles = timeDataLen*progFundFreq/sampleFreq;
                        double binFreq = sampleFreq/(double)timeDataLen;
                        int fundBin = int(progFundFreq/binFreq); 
                        if( UserSelected_FactoryTestMode==true)
                        {
                            dlogF.printf("\n%s, Test Direct Source Spectrum, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                         rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                        }

                        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
                            pConnections->connect_hclb_ACMeasureGndBus(Test_SlotNum, Test_ChanNum);

                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, measRangeNum, // msr range 3 = 16V
                                                           DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL 
                                                           DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS,
                                                           timeDataLen,
                                                           gs_timeDataArray,
                                                           false,  // source clock
                                                           sampleFreq, // source clock sample rate hz
                                                           MeasWaitReadingDelay,   // delay sec
                                                           SYNCBUS_LINE_DISABLED,
                                                           DCTM_CONNECTION_AM_CK_DIFF_NULL,
                                                           progFundFreq );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;


                        if ( ( ConnectionMode == BACKPLANE_MODE ) || ( ConnectionMode == BACKPLANEHCLB_MODE ) )
                            pConnections->disconnect_hclb_ACMeasureGndBus(Test_SlotNum, Test_ChanNum);

                        // (3) Compute DSP to determine fundamental gain&phase 
                        pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                        // (4) Calculate noise
                        // 10-200K noise test band
                        double startNoiseFreq=10.0;//hz
                        double stopNoiseFreq=200e3;//hz
                        int startNoiseFreqBin=int(startNoiseFreq/(sampleFreq/(double)timeDataLen));
                        int stopNoiseFreqBin=int(stopNoiseFreq/(sampleFreq/(double)timeDataLen));
                        ArrayRemoveDC( gs_timeDataArray, timeDataLen);
                        if( UserSelected_FactoryTestMode==true)
                        {
                            dlogF.printf("\n%s, Source Spectrum, startNoiseFreq=%f, startNoiseFreqBin=%i, stopNoiseFreq=%f, stopNoiseFreqBin=%i, fundBin=%i, binFreq=%f \n", 
                                         rangeString.getSafeString(), startNoiseFreq, startNoiseFreqBin, stopNoiseFreq, stopNoiseFreqBin, fundBin,  binFreq ); 
                        }

                        //double noiseRmsWB = Rms(timeDataLen,gs_timeDataArray)*1.0e6;     // calculate RMS noise  USING APPLIB
                        double noiseRmsWB = measureNoiseRms( timeDataLen, fundBin, gs_timeDataArray, startNoiseFreqBin, stopNoiseFreqBin); // calculate RMS noise USING APPLIB
                        //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(noiseRmsWB, DecimalFormat, "Null Meter & Source Noise",parameterRangeNum, 0.0, "uVrms", 0.0, +100.0,"", "", 2);

                        // 10-22K noise test band
                        startNoiseFreq=10.0;//hz
                        stopNoiseFreq=22e3;//hz
                        startNoiseFreqBin=int(startNoiseFreq/(sampleFreq/(double)timeDataLen));
                        stopNoiseFreqBin=int(stopNoiseFreq/(sampleFreq/(double)timeDataLen));
                        double noiseRmsAB = measureNoiseRms( timeDataLen, fundBin, gs_timeDataArray, startNoiseFreqBin, stopNoiseFreqBin); // calculate RMS noise USING APPLIB

                        // 10-22K noise density
                        double noiseDensity =noiseRmsAB/sqrt(fabs(stopNoiseFreq-startNoiseFreq));


                        // (5) Plot and Report
                        sprintf( plotDescription, "%s,sampleRate=%.1fMHz", pDlog->Parameter_Description.getSafeString(), sampleFreq/1e6);
                        pACInstrument->PlotFFT( false, plotBool, false, false, false, false, plotDescription);
                        EV_String reportFileName = "";
                        reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                        pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                        //--------
                        // Datalog
                        //--------

                        // Datalog Parameter -------------------1----------- Test Source RMS Wideband Noise -----------
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseRmsWB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                        rtnBool &= dlgBool;

                        // Define Parameter -------------------2----------- Test Source RMS Band 10-22kHz Noise -----------
                        if( connEnum == DCTM_ASRC_CONN_DIFF )
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NDNA, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                        else
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NPNA, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseRmsAB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                        rtnBool &= dlgBool;

                        // Define Parameter -------------------3----------- Test Source 10-22kHz Noise Density -----------
                        if( connEnum == DCTM_ASRC_CONN_DIFF )
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NDND, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                        else
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_NPND, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseDensity, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                        rtnBool &= dlgBool;

                        // Mark the Capture Time
                        char    zStartTestTimeStr[24];
                        time_t startTime;
                        time ( &startTime );
                        tm t;
                        struct tm* ptmStart = localtime_r ( &startTime, &t );
                        strftime( zStartTestTimeStr, sizeof(zStartTestTimeStr),"%Y%m%d%H%M", ptmStart);

                        // if there is a failure save the time data capture with time stamp
                        if(rtnBool==false)
                        {
                            char buf[200]="";
                            if( connEnum == DCTM_ASRC_CONN_DIFF )
                                snprintf(buf, sizeof(buf), "/tmp/ACLoopBack_Spectrum_TimeDataFail_S%iCh%iRng%iDiff_%s.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, zStartTestTimeStr );
                            else
                                snprintf(buf, sizeof(buf), "/tmp/ACLoopBack_Spectrum_TimeDataFail_S%iCh%iRng%iPseudo_%s.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, zStartTestTimeStr );
                            pPlot->SaveData( (char*)buf, gs_timeDataArray, timeDataLen );

                        }



                        pDlog->BreakWhenSelected( "Null Meter & Source Noise\n Test Source Chan %i Freq set to %f kHz, Amplitude set to %fVp", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude );

                        // (6) Return AC Meter to Reset state
                        pDctmDriver->SetACMsrConfiguration(Test_SlotNum, Test_ChanNum, DCTM_AMSR_CONFIG_RESET);

                        // (7) Set test source amplitude back to zero to instrument driver error and prevent hot switching
                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                      progFundFreq, // Fundamental Frequency hz
                                                      0.0, // Fundamental Amplitude V
                                                      0.0, // Fundamental Phase Deg
                                                      numHarms,
                                                      TestharmonicAmplitudes,
                                                      TestharmonicPhases,
                                                      0.0, // Offset
                                                      outEnum,// Output Config Mode
                                                      SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                    ); 
                        // Stop the AC Source
                        pACInstrument->StopTestSource();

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

            // Return the Board to the Init Condition and remove all AC and DC connections
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );


            //----------------------------------------------------------------
            // Direct Mode Measure: Test Source Spectral Noise using DUT Meter
            //----------------------------------------------------------------

            if( Extend_ACLoopBack_Spectrum==true)
            {
                // Loop through all DUT channels to check spectral noise across all Src and Msr connections
                for( DUT_ChanNum=1; DUT_ChanNum<=numChans; DUT_ChanNum++)
                {
                    //if( (Extend_ACLoopBack_Spectrum==false )&&( DUT_ChanNum!=Test_ChanNum) )
                    //    continue;

                    // Make Connections to the Test and DUT channels
                    //pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
                    //pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
                    isOK = pConnections->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_TEST,
                                                    DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CK_RANGES_SINEDAC_DUT);

                    if( isOK == true )
                    {
                        // Test all output connections TODO: enable for Diff mode, DCTM_ASRC_CONN_DIFF for now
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

                            // Test all Ranges
                            for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum-1) )
                            {
                                //if( (Extend_ACLoopBack_Spectrum==false )&&( connEnum==DCTM_ASRC_CONN_PSEUDO_DIFF) )
                                //    continue;

                                parameterRangeNum=(int)rangeEnum+1;
                                rangeString = "";
                                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                                // Only execute selected ranges
                                if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                                // Create parameter identifier strings
                                char paramSufix[100];
                                char descriptSuffix[200];

                                sprintf( paramSufix, "_%i%i", DUT_ChanNum, Test_ChanNum );
                                sprintf( descriptSuffix, ",Msr%iRng%i,Src%i", DUT_ChanNum, measRangeNum, Test_ChanNum );
                                // Define Parameter -------------------1----------- Test Source RMS Noise -----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DDNW, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DPNW, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                                //------------------------------------------------------
                                // Measure Test Source Spectral Noise using DUT Meter
                                //------------------------------------------------------

                                // (1) Program the Test channel to the Notch Center Frequency with harmonics set to 0 degrees ( No Notch Filter)
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              progFundAmplitude, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                            );

                                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                             progFundFreq, // Fundamental Frequency hz
                                                             0.0, // Fundamental Amplitude V
                                                             0.0, // Fundamental Phase Deg
                                                             numHarms,
                                                             TestharmonicAmplitudes,
                                                             TestharmonicPhases,
                                                             0.0, // Offset
                                                             outEnum, // Output Config Mode,
                                                             SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                           ); 


                                // (2) Measure with DUT Meter set to Direct mode

                                double MeasWaitReadingDelay = 0.10;
                                double utp = 0.1;
                                double sampleFreq = 1e6;
                                unsigned int timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                                unsigned int   freqDataLen = timeDataLen/2; 
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
                                double binFreq = sampleFreq/(double)timeDataLen;
                                int fundBin = int(progFundFreq/binFreq); 
                                if( UserSelected_FactoryTestMode==true)
                                {
                                    dlogF.printf("\n%s, Test Direct Source Spectrum, progFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                                 rangeString.getSafeString(), progFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                                }

                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, measRangeNum, // msr range 3 = 16V
                                                                   DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL DCTM_AMSR_CONFIG_SE_POS_LOCAL 
                                                                   DCTM_AMSR_FILTER_LOWPASS_200KHZ,     // DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter DCTM_AMSR_FILTER_BYPASS,
                                                                   timeDataLen,
                                                                   gs_timeDataArray,
                                                                   false,  // source clock
                                                                   sampleFreq, // source clock sample rate hz
                                                                   MeasWaitReadingDelay,   // delay sec
                                                                   SYNCBUS_LINE_DISABLED,
                                                                   DCTM_CONNECTION_A_NUM,
                                                                   progFundFreq );

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // (3) Compute DSP to determine fundamental gain&phase 
                                pACInstrument->DSP( gs_freqMagDataArray, gs_freqPhaseDataArray, freqDataLen  );

                                // (4) Calculate noise
                                // 10-200K noise test band
                                double startNoiseFreq=10.0;//hz
                                double stopNoiseFreq=200e3;//hz
                                int startNoiseFreqBin=int(startNoiseFreq/(sampleFreq/(double)timeDataLen));
                                int stopNoiseFreqBin=int(stopNoiseFreq/(sampleFreq/(double)timeDataLen));
                                ArrayRemoveDC( gs_timeDataArray, timeDataLen);
                                if( UserSelected_FactoryTestMode==true)
                                {
                                    dlogF.printf("\n%s, Source Spectrum, startNoiseFreq=%f, startNoiseFreqBin=%i, stopNoiseFreq=%f, stopNoiseFreqBin=%i, fundBin=%i, binFreq=%f \n", 
                                                 rangeString.getSafeString(), startNoiseFreq, startNoiseFreqBin, stopNoiseFreq, stopNoiseFreqBin, fundBin,  binFreq ); 
                                }
                                //double noiseRmsWB = Rms(timeDataLen,gs_timeDataArray)*1.0e6;     // calculate RMS noise  USING APPLIB
                                double noiseRmsWB = measureNoiseRms( timeDataLen, fundBin, gs_timeDataArray, startNoiseFreqBin, stopNoiseFreqBin); // calculate RMS noise USING APPLIB
                                //rtnBool &= pDlog->DataLogReadingAndBreakOnFail(noiseRmsWB, DecimalFormat, "Direct source noise",parameterRangeNum, 0.0, "uVrms", 0.0, +100.0,"", "", 2);

                                // 10-22K noise test band
                                startNoiseFreq=10.0;//hz
                                stopNoiseFreq=22e3;//hz
                                startNoiseFreqBin=int(startNoiseFreq/(sampleFreq/(double)timeDataLen));
                                stopNoiseFreqBin=int(stopNoiseFreq/(sampleFreq/(double)timeDataLen));
                                double noiseRmsAB = measureNoiseRms( timeDataLen, fundBin, gs_timeDataArray, startNoiseFreqBin, stopNoiseFreqBin); // calculate RMS noise USING APPLIB

                                // 10-22K noise density
                                double noiseDensity =noiseRmsAB/sqrt(fabs(stopNoiseFreq-startNoiseFreq));


                                // (5) Plot and Report
                                sprintf( plotDescription, "%s,sampleRate=%.0fKs", pDlog->Parameter_Description.getSafeString(), sampleFreq/1e3);
                                pACInstrument->PlotFFT( false, plotBool, false, false, false, false, plotDescription);
                                EV_String reportFileName = "";
                                reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                                pACInstrument->ReportDSP( reportBool, false /*PlotAndReport_Verbose*/ ,reportFileName );

                                //--------
                                // Datalog
                                //--------

                                // Datalog Parameter -------------------1----------- Test Source RMS Wideband Noise -----------
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseRmsWB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------2----------- Test Source RMS Band 10-22kHz Noise -----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DDNA, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DPNA, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseRmsAB, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------3----------- Test Source 10-22kHz Noise Density -----------
                                if( connEnum == DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DDND, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_ASM_DPND, parameterRangeNum, paramSufix,descriptSuffix, /*selectDescriptSuffix*/true );

                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( noiseDensity, EngNotFormat, 4, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat                                
                                rtnBool &= dlgBool;

                                pDlog->BreakWhenSelected( "Direct Meter & Source Noise\n Test Source Chan %i Freq set to %f kHz, Amplitude set to %fVp", Test_ChanNum, progFundFreq/1000.0, progFundAmplitude );


                                // (6) Return AC Meter to Reset state
                                pDctmDriver->SetACMsrConfiguration(DUT_SlotNum, DUT_ChanNum, DCTM_AMSR_CONFIG_RESET);

                                // (7) Set test source amplitude back to zero to prevent hot switching
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              0.0, // Fundamental Amplitude V
                                                              0.0, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum,// Output Config Mode
                                                              SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                            ); 
                                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                             progFundFreq, // Fundamental Frequency hz
                                                             0.0, // Fundamental Amplitude V
                                                             0.0, // Fundamental Phase Deg
                                                             numHarms,
                                                             TestharmonicAmplitudes,
                                                             TestharmonicPhases,
                                                             0.0, // Offset
                                                             outEnum, // Output Config Mode,
                                                             SYNCBUS_LINE_DISABLED  //SYNCBUS_LINE_1
                                                           ); 

                                // Stop the AC Source
                                pACInstrument->StopTestSource();
                                pACInstrument->StopDUTSource();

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

                    // Return the Board to the Init Condition and remove all AC and DC connections
                    pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );

                } // for( DUT_ChanNum=

            } // if( Extend_ACLoopBack_Spectrum=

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

