//-----------------------------------------------------------------------------
//
//  Module : dctm_cal_ACSrcMsr.cxx
//  Purpose: AC Source&Measure Tests for dctm_cal
//
//-----------------------------------------------------------------------------

#include "dctm_cal.hxx"
#include "AppsLib/MathUtilLib/mathConstants.h"
#include <new>                  // Required for nothrow new

using namespace DCV;

double TestDebugArray[2000000];

// File Scope 
static      const unsigned int                 fMaxtimeDataLen = 2000000;
static      double                              fTimeDataArray[ fMaxtimeDataLen ];
static      const unsigned int                 fMaxfreqDataLen = fMaxtimeDataLen/2; 
static      double                              fFreqMagDataArray[ fMaxfreqDataLen ];
static      double                              fFreqPhaseDataArray[ fMaxfreqDataLen ];

// Example :
// 
// Set DUT Source
// Make Direct Mode Measurement ( with ALt Clock )
// Calculate Amplitude and Phase
// Set Null Test Source
// Make Null Mode Meausurement ( With Programmable Clock )
// Calculate Spectral Content
// Report and Plot Spectral Characteristics
// 
// 
bool dctm_cal::ACInstrument()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
//    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
//    int parameterRangeMax = 4; 
    EV_String rangeString = "";
    bool isOK = false;


    STISTATUS stiStat = STISTATUS_OK;


    // Perform the test on Test_Slot and Test_Chan is test is selected
    pDlog->DefineTest( "ACInstrument", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests
    if( (Enable_ACInstrument==true) && IsActmPresent==true && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD )
    {

        // Dlog Header
        pDlog->DataLogTestTitle();

        // Make the AC Instrument connections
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
        if(DebugACInstrumentBitMask==1) //Play
        {
            //   isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AM_CK_RANGES12,
            //                                    DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_RANGES_SINEDAC);
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);

            unsigned long long AcSourceConnects =      
            DCTM_AC_CONN_FH_AB13    |
            DCTM_AC_CONN_FL_AB24    ;

            unsigned long long AcMeasureConnects =      
            DCTM_AC_CONN_MH_AB24    |
            DCTM_AC_CONN_ML_AB13    ;

            pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum, AcMeasureConnects   );
            pDctmDriver->ConnectAC( DUT_SlotNum,  DUT_ChanNum, AcSourceConnects   );
            printf("hello1");
            isOK=true;
            if( isOK == true )
            {
                //for( parameterRangeNum=1; parameterRangeNum<=parameterRangeMax; parameterRangeNum++)
                //{
                //rangeString = "";
                //rangeString.concatSprintf( "Range%d", parameterRangeNum );

                // Define Flt Parameter -------------------1----------------------
                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CK_AM_CLP, 1, 0 ); // example using Spec Class


                //////////////////////////////////
                // Enter Test Condition Variables
                //////////////////////////////////
                int             DUT_Source_RngNum = 4;  // `0.6875, 1.375, 2.75, 5.5Vp
                int             Test_Source_RngNum = 4;
                int             Test_Meas_RngNum = 3;   // 80mv, 800mV, 8V

                double          SourcesFundamentalAmplitude = 5.0;
                double          SourcesFundamentalFrequency = 1.0e3;
                double          SourcesFundamentalPhase     = 0.0;

                const int       numOfHarmonics = 9;

                const int       lenMultiplier = 250;

                const unsigned int   timeDataLen = 768*lenMultiplier;
                double                timeDataArray[ timeDataLen ];
                const unsigned int   freqDataLen = timeDataLen/2; 
                double                freqMagDataArray[ freqDataLen ];
                double                freqPhaseDataArray[ freqDataLen ];

                double MeasWaitReadingDelay = 1.0e-6 * timeDataLen +0.010;

                bool            plotEnable = true;
                bool            reportEnable = true;
                bool            verboseEnable = false;

                dlogF.printf("TestSlot=%d\n",Test_SlotNum);
                dlogF.printf("DUTSlot =%d\n",DUT_SlotNum);

//                double magArray[10000];
//                double phaseArray[10000];


//////////////////////////////////////////////////////////////
// Not actually using Test source but needs to be programmed
//////////////////////////////////////////////////////////////

                pACInstrument->StopDUTSource();
                pACInstrument->StopTestSource();   // TODO: add StopSource(..) to SetDefault()???

                double TestharmonicAmplitudesV[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                double TestharmonicPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, Test_Source_RngNum, 
                                              SourcesFundamentalFrequency, // Fundamental Frequency hz
                                              SourcesFundamentalAmplitude, // Fundamental Amplitude V
                                              SourcesFundamentalPhase, // Fundamental Phase Deg
                                              numOfHarmonics,
                                              TestharmonicAmplitudesV,
                                              TestharmonicPhases,
                                              0.0, // Offset
                                              DCTM_ASRC_CONFIG_DIFF,
                                              SYNCBUS_LINE_1
                                            );      
                pDlog->BreakWhenSelected( "Test Source is Set" );

//pDctmDriver->SetDebug(DCTM_DEBUG_ON);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
//////////////////////////////////////////////////
// Measure harmonic Phases when programmed to zero
//////////////////////////////////////////////////

                double DUTharmonicMags1[numOfHarmonics] = {0.01,0.01,0.01,0.01,0.01,0.01,0.01,0.01,0.01};  //100uV harms
                double DUTharmonicPhases1[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, DUT_Source_RngNum, 
                                             SourcesFundamentalFrequency, // Fundamental Frequency hz
                                             0.0, // Fundamental Amplitude V
                                             SourcesFundamentalPhase, // Fundamental Phase Deg
                                             numOfHarmonics, //numOfHarmonics,
                                             DUTharmonicMags1, //DUTharmonicMagnitudes,
                                             DUTharmonicPhases1,
                                             0.0, // Offset
                                             DCTM_ASRC_CONFIG_DIFF,
                                             SYNCBUS_LINE_1
                                           );      
                //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
                g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);

                measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, Test_Meas_RngNum, 
                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                    timeDataLen,
                                                    timeDataArray,
                                                    true,  // source clock
                                                    1.0e6, // source clock sample rate hz
                                                    MeasWaitReadingDelay,   // delay sec
                                                    SYNCBUS_LINE_1,
                                                    DCTM_CONNECTION_A_NUM,
                                                    0.0 );

                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                rtnBool &= measBool;

                pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen  );
                pACInstrument->PlotFFT( plotEnable, "Get Cal Harmonic Phases" );
                pACInstrument->ReportDSP( reportEnable, verboseEnable ,"/tmp/DspReport1.txt" );
                pDlog->BreakWhenSelected( "DSP Report1 is Done" );

                // Remember the DUT Harmonic Cal Phases
                double DUTCalHarmoniclPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                pACInstrument->GetHarmonicPhasesArray( (double*)(&DUTCalHarmoniclPhases), numOfHarmonics );


/*

//////////////////////////
// Measure harmonic Phases
//////////////////////////

                double  DUTharmonicMags2[numOfHarmonics] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                double  DUTharmonicPhases2[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, DUT_Source_RngNum, 
                                             SourcesFundamentalFrequency, // Fundamental Frequency hz
                                             SourcesFundamentalAmplitude, // Fundamental Amplitude V
                                             SourcesFundamentalPhase, // Fundamental Phase Deg
                                             numOfHarmonics, //numOfHarmonics,
                                             DUTharmonicMags2,
                                             DUTharmonicPhases2,
                                             0.0, // Offset
                                             DCTM_ASRC_CONFIG_DIFF,
                                             SYNCBUS_LINE_1
                                           );      
				pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
                g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
                pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, Test_Meas_RngNum, 
                                                    DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                    timeDataLen,
                                                    timeDataArray,
                                                    true,  // source clock
                                                    1.0e6, // source clock sample rate hz
                                                    MeasWaitReadingDelay,   // delay sec
                                                    SYNCBUS_LINE_1,
                                                    DCTM_CONNECTION_A_NUM,
                                                    0.0 );
                pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen  );
                pACInstrument->PlotFFT( plotEnable, "Measure Phases" );
                pACInstrument->ReportDSP( reportEnable, verboseEnable ,"/tmp/DspReport2.txt" );
                pDlog->BreakWhenSelected( "DSP Report2 is Done" );

                // Remember the measure mag and amplitude
                double DUTMeasuredharmonicMagnitudes[numOfHarmonics] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                double DUTMeasuredHarmonicPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                pACInstrument->GetHarmonicMagnitudesArray( (double*)(&DUTMeasuredharmonicMagnitudes), numOfHarmonics );
                pACInstrument->GetHarmonicPhasesArray( (double*)(&DUTMeasuredHarmonicPhases), numOfHarmonics );


///////////////////////
// Adjust for harmonics
///////////////////////

                // Adjust the Phase to cancel
                double DUTAdjustedHarmonicPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0 };
                for( int nH=0; nH<numOfHarmonics; nH++)
                {
                    //Calculate Phase to cancel
                    DUTAdjustedHarmonicPhases[nH] = ( DUTMeasuredHarmonicPhases[nH] - DUTCalHarmoniclPhases[nH]) + 3.141592654;

                    if( DUTAdjustedHarmonicPhases[nH]>3.141592654 )
                    {
                        DUTAdjustedHarmonicPhases[nH] -= 2.0*3.141592654;
                    }
                    else
                    if( DUTAdjustedHarmonicPhases[nH]<-3.141592654 )
                    {
                        DUTAdjustedHarmonicPhases[nH] += 2.0*3.141592654;
                    }
                    if( DUTAdjustedHarmonicPhases[nH]>3.141592654 ||  DUTAdjustedHarmonicPhases[nH]<-3.141592654  )
                        DUTAdjustedHarmonicPhases[nH] = 0.0;
                    printf( "-DUTMeasuredHarmonicPhases[%i]=%f, -DUTCalHarmoniclPhases[%i]=%f, DUTAdjustedHarmonicPhases[%i]=%f\n", 
                            nH,-DUTMeasuredHarmonicPhases[nH],
                            nH,-DUTCalHarmoniclPhases[nH],
                            nH,DUTAdjustedHarmonicPhases[nH] );
                }
                    

//pDctmDriver->SetDebug(DCTM_DEBUG_ON);
                pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, DUT_Source_RngNum, 
                                          SourcesFundamentalFrequency, // Fundamental Frequency hz
                                          SourcesFundamentalAmplitude, // Fundamental Amplitude V
                                          SourcesFundamentalPhase,     // SourcesFundamentalPhase 
                                          numOfHarmonics,              // numOfHarmonics,
                                          DUTMeasuredharmonicMagnitudes,
                                          DUTAdjustedHarmonicPhases,
                                          0.0, // Offset
                                          DCTM_ASRC_CONFIG_DIFF,
                                          SYNCBUS_LINE_1
                                         );      
               pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, Test_Meas_RngNum, 
                                                DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                timeDataLen,
                                                timeDataArray,
                                                true,  // source clock
                                                1.0e6, // source clock sample rate hz
                                                MeasWaitReadingDelay,   // delay sec
                                                SYNCBUS_LINE_1,
                                                DCTM_CONNECTION_A_NUM,
                                                0.0 );
                pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen  );
                pACInstrument->PlotFFT( plotEnable, "Adjusted Phases" );
                pACInstrument->ReportDSP( reportEnable, verboseEnable ,"/tmp/DspReport2.txt" );
                pDlog->BreakWhenSelected( "DSP Report2 is Done" );
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

///////////////////////
// Done
///////////////////////
*/


/*
                // Meas value
                double dlogValue = 0.0;
                // Dlog Parameter
                dlgBool = pDlog->DataLogParameterAndBreakOnFail( dlogValue, DecimalFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                rtnBool &= dlgBool;
*/
                // Check each time through the loop to determine if the user has pressed Reset
                //if( HasUserRequestedReset()==true ) break;
                // }// for parameterRangeNum

            } // if( isOK == true )
        } // if DebugACInstrumentBitMask==1



/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// AC SOurce Amplitude and Phase Characterization
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        // 1) Sweep frequency to measure Main DAC phase
        // 2) Notch filter freq sweep
        if(DebugACInstrumentBitMask==2 ) //&& Test_ChanNum<=2)  
        {
//            double dvmArray[10000];
            double magArray[10000];
            double phaseArray[10000];

            // Make Test and DUT on the same board
            DUT_SlotNum = Test_SlotNum;

            // Make Test and DUT Channels on separate mini-busses
            switch( Test_ChanNum)
            {
            case 1: DUT_ChanNum=3;
                break;
            case 2: DUT_ChanNum=4;
                break;
            case 3: DUT_ChanNum=1;
                break;
            case 4: DUT_ChanNum=2;
                break;
            default: DUT_ChanNum=1;
                break;
            }
            dlogF.printf("TestSlot=%d\n",Test_SlotNum);
            dlogF.printf("DUTSlot =%d\n",DUT_SlotNum);

//pDctmDriver->SetDebug(DCTM_DEBUG_ON);
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
			pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);

            unsigned long long AcSourceConnects =      
            DCTM_AC_CONN_FH_AB13    |
            DCTM_AC_CONN_FL_AB24    ;

            unsigned long long AcMeasureConnects =      
            DCTM_AC_CONN_MH_AB24    |
            DCTM_AC_CONN_ML_AB13    ;

//            unsigned long long ACABusConnects =
//            DCTM_AC_CONN_BRD_AB1 |
//            DCTM_AC_CONN_BRD_AB2 |
//            DCTM_AC_CONN_BRD_AB3 |
//            DCTM_AC_CONN_BRD_AB4 ;

//            unsigned long long DCABusSourceConnects = 
//            DCTM_DC_CONN_RELAY_BRD_AB1_HPMH |
//            DCTM_DC_CONN_RELAY_BRD_AB2_HPML ;
//            unsigned long long DCABusMeasureConnects = 
//            DCTM_DC_CONN_RELAY_BRD_AB3_HPMH |
//            DCTM_DC_CONN_RELAY_BRD_AB4_HPML ;

            // Connect to ABusses
            pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum, AcSourceConnects );
            pDctmDriver->ConnectAC( DUT_SlotNum,  DUT_ChanNum, AcMeasureConnects);

//pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

            bool useNotchFilter = false;
            if( useNotchFilter == false )
            {
                //pDctmDriver->ConnectAC( Test_SlotNum,  DUT_ChanNum, ACABusConnects);
                //pDctmDriver->ConnectDC( Test_SlotNum,  Test_ChanNum, DCABusSourceConnects);
                //pDctmDriver->ConnectDC( DUT_SlotNum,   DUT_ChanNum,  DCABusMeasureConnects);
                pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_BYPASS ); //  DCTM_ASRC_NOTCH_1KHZ, DCTM_ASRC_NOTCH_10KHZ, DCTM_ASRC_NOTCH_NONE, DCTM_ASRC_NOTCH_BYPASS, DCTM_ASRC_NOTCH_NUM,  DCTM_ASRC_NOTCH_CAL_NUM = 2, // just for cal arrays

                }
            else
            {
                // Connect Notch Between Abusses
                pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_1KHZ ); //  DCTM_ASRC_NOTCH_1KHZ, DCTM_ASRC_NOTCH_10KHZ, DCTM_ASRC_NOTCH_NONE, DCTM_ASRC_NOTCH_BYPASS, DCTM_ASRC_NOTCH_NUM,  DCTM_ASRC_NOTCH_CAL_NUM = 2, // just for cal arrays
            }

            // Connect DVM
            //isOK &= pACInstrument->ConnectACTestDvm( DCTM_CONNECT_DVM_AC_DIFF );
            isOK=true;
            if( isOK == true )
            {

                //////////////////////////////////
                // Enter Test Condition Variables
                //////////////////////////////////
                int  DUT_Source_RngNum  = 4 ;  // ` 1.375, 2.75, 5.5, 11.0 Vp
                int  Test_Source_RngNum = 4 ;
                int  DUT_Meas_RngNum    = 3;   // 160mv, 1.6V, 16 Vp

                // Loop
                double utp = 0.010;
                int freqIndex = 0;
                double minFreq = 100.0;  // hertz
                double maxFreq = 50000.0; // hertz
                double incFreq =   1000.0;  // hertz
                double SourcesFundamentalAmplitude = 11.0;
                double SourcesFundamentalPhase     = 0.0;
                double sampleFreq = 768e3;
                for( double freq=minFreq; freq<=maxFreq; freq += incFreq)
                {
                    freqIndex++;  

                    //Set up Test and DUT sources to the same frequency
                    double SourcesFundamentalFrequency = freq;
                    unsigned int   timeDataLen = pACInstrument->CalcDataLen( SourcesFundamentalFrequency, sampleFreq, utp ) ;
                    unsigned int   freqDataLen = timeDataLen/2; 
                    const int numOfHarmonics = 9;
                    double TestharmonicAmplitudesV[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    double TestharmonicPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};

                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, Test_Source_RngNum, 
                                                  SourcesFundamentalFrequency, // Fundamental Frequency hz
                                                  SourcesFundamentalAmplitude, // Fundamental Amplitude V
                                                  SourcesFundamentalPhase, // Fundamental Phase Deg
                                                  numOfHarmonics,
                                                  TestharmonicAmplitudesV,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,
                                                  SYNCBUS_LINE_1,
                                                  0.0
                                                );      

                    double DUTharmonicMags1[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    double DUTharmonicPhases1[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, DUT_Source_RngNum, 
                                                 SourcesFundamentalFrequency, // Fundamental Frequency hz
                                                 0.0, // Fundamental Amplitude V
                                                 SourcesFundamentalPhase, // Fundamental Phase Deg
                                                 numOfHarmonics, //numOfHarmonics,
                                                 DUTharmonicMags1, //DUTharmonicMagnitudes,
                                                 DUTharmonicPhases1,
                                                 0.0, // Offset
                                                 DCTM_ASRC_CONFIG_DIFF,
                                                 SYNCBUS_LINE_1,
                                                 0.0
                                               ); 

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
                    g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
					pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
                    pDlog->BreakWhenSelected( "Test Source is Set to %f", SourcesFundamentalFrequency );

                    measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, DUT_Meas_RngNum, 
                                                       DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                       DCTM_AMSR_FILTER_BYPASS, //DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                       timeDataLen,
                                                       fTimeDataArray,
                                                       true,  // source clock
                                                       1.0e6, // source clock sample rate hz
                                                       0.01,   // delay sec
                                                       SYNCBUS_LINE_DISABLED, //SYNCBUS_LINE_1,
                                                       DCTM_CONNECTION_A_NUM,
                                                       0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen  );

                    pACInstrument->PlotFFT( false, false, false, false, false, false  , "Measure Phases" );

                    pACInstrument->ReportDSP( false, false ,"/tmp/ACInstrument_DspReport.txt" );

                    // Get Mag and Phase into Array
                    double mag = pACInstrument->GetAmplitude();
                    double phase = pACInstrument->GetPhase();
//double mag =0;
//double phase =0;
                    magArray[freqIndex-1]=mag;
                    phaseArray[freqIndex-1]=phase;

                    // Dataviewer
                    printf("Freq=%f,\tMag=%f,\tPhase=%f\n", freq, mag, phase );
                    
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    isOK = pACInstrument->StopDUTSource();
                    isOK = pACInstrument->StopTestSource();


                    if( HasUserRequestedReset()==true ) break;
                } // for freq

                if( HasUserRequestedReset()==true ) 
                    return( false )
                    ;
                // Plot Arrays
                bool plotEnable = true;

                double plotMagMax=1.01*2.0*SourcesFundamentalAmplitude;
                double plotMagMin= 0.7*2.0*SourcesFundamentalAmplitude;
                char plotDescription[DCTM_INFO_STRING_LEN] = "";
                pPlot->SaveData( (char*)"/tmp/MagVsFreq.dat", &magArray[0],freqIndex-1 );
                sprintf(  plotDescription, "MagVsFreq, Slot %i, Chan %i, Range %i", Test_SlotNum, Test_ChanNum, Test_Source_RngNum);
                pPlot->PlotData( plotEnable,"/tmp/MagVsFreq.dat", plotDescription, "Points",1, freqIndex-1, false, "Volts Peak", plotMagMin, plotMagMax, false, "Mag" );

                double maxPhase=0.0;
                for( int i=0; i<freqIndex;i++) {if( fabs(phaseArray[i])>maxPhase) maxPhase=fabs(phaseArray[i]); }              
                pPlot->SaveData( (char*)"/tmp/PhaseVsFreq10hzbin.dat", &phaseArray[0],freqIndex-1 );
                sprintf(  plotDescription, "PhaseVsFreq10hzbin, Slot%i,Chan%i,Range%i,Freq %f to %f incr %f Hz", Test_SlotNum, Test_ChanNum, Test_Source_RngNum, minFreq,maxFreq,incFreq);
                pPlot->PlotData( plotEnable,"/tmp/PhaseVsFreq10hzbin.dat", plotDescription, "Points",1, freqIndex-1, false, "Radians", -2.0*maxPhase, 2.0*maxPhase, false, "Phase" );

            } // isOK Connection

        } // if(DebugACInstrumentBitMask==2)








        if(DebugACInstrumentBitMask==3)
        {
            printf( "gnuplotscript Unit Test\n");

            // UnitTest out Gnuplot
            double MyArray[100];
            for( int i=0; i<100; i++ )
                MyArray[i] = (double)i;
            pPlot->SaveData( "MyArraySavedData.dat", MyArray, 100 );
            pPlot->PlotData(   true, "MyArraySavedData.dat",   "GraphTitle",    "XLabel",-1, +100,false, "YUnits", -100.0, +100.0, false, "UnitTest" );

        } // if(DebugACInstrumentBitMask==3)

        if(DebugACInstrumentBitMask==4)
        {
            printf( "DSP Unit Test\n");
#define C 1000
#define SL 768
#define PI 3.14159265358979323846264338
            const int L = C*SL;
//            double MagA[L/2];
//            double PhsA[L/2];
            EV_String DescStr = "";
            DescStr.concatSprintf( "TimeLen=%i\n", L);
            printf( "Time Len = %i\n", L);

            printf("trace0\n");


            /*
                       int i=0;
                       bool opps=false;
                       for( int c=0; c<C; c++)
                       {
                           for( int s=0; s<S; s++ )
                           {
                               i= c*S+s;
                               if(i>(L-1))
                                   {   i=L-1; if(opps==false) { printf("Opps\n");opps==true; }   }
                               TimeA[i] = sin( ((double)s/(double(S)))*2.0*PI );
                           }
           
                       }
           
                       printf( "Last Array Element = %i\n",i);
           
           
                       double LastVal = TimeA[L-1];
                       printf("trace1\n");
           
                       Magfft( L, false, TimeA, MagA );
                       printf("trace2\n");
           
                       pPlot->SaveData( "TimeA.dat", TimeA, L );
                       pPlot->PlotData(   true, "TimeA.dat",   "TimeA",    "X",1, L/10,false,    "Y", -10.0, +10.0, false, DescStr.getSafeString() );
                       pPlot->SaveData( "MagA.dat", MagA, L/2 );
                       pPlot->PlotData(   true, "MagA.dat",   "MagA",    "X",1, L/2/10,false,    "Y", 1.0e-12, +10.0, true, DescStr.getSafeString() );
                       printf("trace3\n");
           */
        } // if(DebugACInstrumentBitMask==4)


        // Large Array on stack Unit Test
        if(DebugACInstrumentBitMask==5)
        {
            printf( "Array Unit Test\n");

            const int L = 2000000;
            //double Array[L];
            double* Array = new (std::nothrow) double[L];

            if( Array!=NULL)
            {
                printf( "Allocated Len = %i\n", L);

                for( int i=0; i<L; i++)
                {
                    Array[i]=0.0;
                }
                printf( "Array Initialized\n");
            }
            else
            {
                printf( "Not Allocated\n");
            }

            delete [] Array;

            for( int i=0; i<2000000; i++)
            {
                TestDebugArray[i]=0.0;
            }
            printf( "TestDebugArray[0-1999999] Initialized\n");

        } // if(DebugACInstrumentBitMask==5)


        // SqrtSumSqs Unit Test
        if(DebugACInstrumentBitMask==6)
        {
            printf( "SqrtSumSqs Unit Test\n");

            bool isOK = pACInstrument->UT_SqrtSumSqs( 0 );

            printf( "SqrtSumSqs Unit Test %i\n", isOK);

        } // if(DebugACInstrumentBitMask==6)



printf("bitmask = %d\n",DebugACInstrumentBitMask);

        // Phase hopping test
        if(DebugACInstrumentBitMask==7)
        {


//            int  numHarms = 9;                           
//            double TestharmonicAmplitudes[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
//            double TestharmonicPhases[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
//            double m1,m2,gainVal;
            const int timeDataArrayLen = 7680;
            double timeDataArray[timeDataArrayLen];
//            double freqdomainarray[timeDataArrayLen/2];
//            float floatArray[timeDataArrayLen];

            const unsigned int   freqDataLen = int(timeDataArrayLen/2); 
            double                magarray[ freqDataLen ];
            double                phasearray[ freqDataLen ];
            double phase;
            bool overrange[4]; 

//            double meterArrayValues[3]={0.07,0.7,7.0};



            pConnections->DisconnectACAll();
            pConnections->DisconnectDCAll();
            pDctmDriver->StopACSrc( Test_SlotNum, Test_ChanNum );

//            double progFundAmplitude = ACSrcRngMaxV[parameterRangeNum]/2;
/*      
            switch ( Test_ChanNum)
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
                DUT_ChanNum=1;
                break;
            }
*/
            unsigned long long    ACTestConnection = 
            DCTM_AC_CONN_FH_AB13 | 
            DCTM_AC_CONN_FL_AB24 |
            DCTM_AC_CONN_ML_AB13 | 
            DCTM_AC_CONN_MH_AB24;


//            unsigned long long   ACDUTConnection = 0;
            //  DCTM_AC_CONN_FH_AB13 | 
            // DCTM_AC_CONN_FL_AB24;

            pDctmDriver->StopACSrc( Test_SlotNum, Test_ChanNum );
            //pDctmDriver->StopACSrc( Test_SlotNum, DUT_ChanNum );

//            double FunAmp=7.0;
            double frequency = 1000.0;

            // Set the test source  
            pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
            pDctmDriver->SetACSrcRange(Test_SlotNum, Test_ChanNum,7.0 );
            pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
            //  pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1000.0, FunAmp, 0.0, 0.0);

            // pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1 );

            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
            //g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);

            const int numofloops =100;
            const int numofFreqs = 3;
            double phaseresultarray[numofloops];

            for ( int x  = 0; x < numofloops; x++ )
            {
                for ( int n  = 1; n < numofFreqs; n++ ) //will do 1 less than numoffreqs
                {
                    pDctmDriver->StopACSrc( Test_SlotNum, Test_ChanNum );
                    double FunAmp=7.0;
                    frequency = n*10000.0;




					//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    // Set the test sourc
						//    pDctmDriver->SetACSrcOffset(Test_SlotNum, Test_ChanNum, 0.0);
						//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
						//pDctmDriver->SetACSrcConfiguration(Test_SlotNum, Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
						//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
						//pDctmDriver->SetACSrcRange(Test_SlotNum, Test_ChanNum,7.0 );
						//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, frequency, FunAmp, 0.0, 0.0);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
						//	pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                    pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum, SYNCBUS_LINE_1 );
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
						//pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
                    g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    // Set AC measure Range
                    pDctmDriver->SetACMsrRange (Test_SlotNum, Test_ChanNum,7.0);
                    // Make Configuration Connections
                    pDctmDriver->SetACMsrConfiguration(Test_SlotNum, Test_ChanNum,DCTM_AMSR_CONFIG_DIFF);
                    pDctmDriver->ConnectAC(Test_SlotNum, Test_ChanNum, ACTestConnection);
                    pDctmDriver->SetACMsrClock (Test_SlotNum, Test_ChanNum, DCTM_AMSR_CLOCK_SOURCE);
                    pDctmDriver->SetACMsrCapture(Test_SlotNum, Test_ChanNum, timeDataArrayLen,frequency,1 );//slot,chan,samples,Test Frequency,utp_average
                    pDctmDriver->StartACMsr (Test_SlotNum, Test_ChanNum,  SYNCBUS_LINE_DISABLED);    
                    stiStat=pDctmDriver->ReadACMsrCapture (Test_SlotNum, Test_ChanNum, &timeDataArray[0],1.0, &overrange[0]);

                    if ( stiStat==STISTATUS_WARNING)
                    {
                        dlogF.printf("Fail: STISTATUS_WARNING");
                        rtnBool=false;
                    }
                    else if ( stiStat==STISTATUS_ERROR)
                    {
                        dlogF.printf("Fail: STISTATUS_ERROR");
                        rtnBool=false;
                    }

                    //check the meter over range flag
                    for (short flag = 0 ; flag < 2 ; flag++)
                    {
                        if (overrange[flag])
                        {
                            dlogF.printf("Internal Measure Error: Fail: Meter Capture Over Range. flag = %d\n",flag);
                            rtnBool=false;    
                        }
                    }

                    //plot time domain array
                    bool plotEnable =false;  
                    if (n ==1)//only plot the first one 
                        if (plotEnable ==true)
                        {
                            char plotDescription[DCTM_INFO_STRING_LEN] = "";
                            pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &timeDataArray[0],timeDataArrayLen );
                            sprintf(plotDescription, "AC Spectrum, Slot %i, Chan %i, Frequency %f", Test_SlotNum, Test_ChanNum,frequency);
                            pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, timeDataArrayLen, false, "Volts", - 20, 20, false, "Meter voltage" );
                        }

                    double offset =0.0;
                    for ( int m = 0;m < timeDataArrayLen; m++)
                        offset = timeDataArray[m] + offset; 
                    offset = offset/timeDataArrayLen;     

                    for ( int m = 0;m < timeDataArrayLen; m++)
                        timeDataArray[m]= timeDataArray[m] - offset; 

                    //get bin number
                    int funBin = int(frequency/(768000.0/timeDataArrayLen));

                    Magfft (timeDataArrayLen,false,  timeDataArray ,magarray);
                    double amp =  magarray[funBin];  
                    PhaseResponse (timeDataArrayLen, timeDataArray ,phasearray, /*unWrap*/false);   
                    phase = phasearray[funBin] ;

                    printf("Loop %d\t,frequency\t,%.4f\tphase\t,%.15f\t,amp\t,%.15f\n",x,frequency,phase,amp);
                    if ( HasUserRequestedReset()==true ) break;

                }//number of freqs
                phaseresultarray[x] = phase;
                //plot time domain array
                bool plotEnable =false;          
                if (plotEnable ==true)
                {
                    char plotDescription[DCTM_INFO_STRING_LEN] = "";
                    pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &phaseresultarray[0],numofFreqs );
                    sprintf(plotDescription, "AC Spectrum, Slot %i, Chan %i, Loop number  %d", Test_SlotNum, Test_ChanNum,x  );
                    pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, numofFreqs, false, "phase", - 0.01, 0.01, false, "Meter voltage" );
                }

                if ( HasUserRequestedReset()==true ) break;
            }//number of tests
            //plot time domain array
            bool plotEnable =true;          
            if (plotEnable ==true)
            {
                char plotDescription[DCTM_INFO_STRING_LEN] = "";
                pPlot->SaveData( (char*)"/tmp/ACRangeCk.dat", &phaseresultarray[0],numofloops );
                sprintf(plotDescription, "AC Spectrum, Slot %i, Chan %i, Loop number  %d", Test_SlotNum, Test_ChanNum,0  );
                pPlot->PlotData( true,"/tmp/ACRangeCk.dat", plotDescription, "Points",1, numofloops, false, "phase", - 0.1, 0.1, false, "Meter voltage" );
            }

            // Check each time through the loop to determine if the user has pressed Reset            
        }// Phase hopping test
        




        // 
        if(DebugACInstrumentBitMask==8)
        {
        } // BitMask = 8

        // 
        if(DebugACInstrumentBitMask==9)
        {
        } // BitMask = 9


        // datalog uV and ppm
        if(DebugACInstrumentBitMask==10)
        {
            pDlog->DefineTest( "ACSource_MainDACAmplitude", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );
            pDlog->DataLogTestTitle();

            double mynumber = 0.000123;
            int myprecision = 6;

            for( int i=1; i<=8; i++)
            {
                mynumber *=  ((double)i)*10.0;

            // PPM

            pDlog->DefineParameter( "ppm", 0, 0.0, between, -.1, +.1, "ppm", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat


            pDlog->DefineParameter( "PPM", 0, 0.0, between, -.1, +.1, "PPM", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            pDlog->DefineParameter( "xppm", 0, 0.0, between, -.1, +.1, "xppm", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            pDlog->DefineParameter( "P", 0, 0.0, between, -.1, +.1, "P", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat


            // uV

            pDlog->DefineParameter( "uV", 0,  0.0, between, -.1, +.1, "uV", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            pDlog->DefineParameter( "UV", 0,  0.0, between, -.1, +.1, "UV", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            pDlog->DefineParameter( "V", 0,  0.0, between, -.1, +.1, "PPM", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

            pDlog->DefineParameter( "xuV", 0, 0.0, between, -.1, +.1, "xuV", "DecimalFormat, HexFormat, FloatFormat or EngNotFormat","");
            pDlog->DataLogParameterAndBreakOnFail( mynumber, DecimalFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, FloatFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            pDlog->DataLogParameterAndBreakOnFail( mynumber, EngNotFormat, myprecision); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat


            }



            pDlog->DataLogTestEnd(rtnBool);



        } // BitMask = 10


        // BoardInit Hop???
        if(DebugACInstrumentBitMask==11 ) //&& Test_ChanNum<=2)  
        {
//            double dvmArray[10000];
            double deltaMagArray[10000];

            // Make Test and DUT on the same board
            DUT_SlotNum = Test_SlotNum;

            // Make Test and DUT Channels on separate mini-busses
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
            dlogF.printf("TestSlot=%d\n",Test_SlotNum);
            dlogF.printf("DUTSlot =%d\n",DUT_SlotNum);

           unsigned long long AcSourceConnects =      
            DCTM_AC_CONN_FH_AB13    |
            DCTM_AC_CONN_FL_AB24    ;

            unsigned long long AcMeasureConnects =      
            DCTM_AC_CONN_MH_AB24    |
            DCTM_AC_CONN_ML_AB13    ;

//            unsigned long long ACABusConnects =
//            DCTM_AC_CONN_BRD_AB1 |
//            DCTM_AC_CONN_BRD_AB2 |
//            DCTM_AC_CONN_BRD_AB3 |
//            DCTM_AC_CONN_BRD_AB4 ;

//            unsigned long long DCABusSourceConnects = 
//            DCTM_DC_CONN_RELAY_BRD_AB1_HPMH |
//            DCTM_DC_CONN_RELAY_BRD_AB2_HPML ;
//            unsigned long long DCABusMeasureConnects = 
//            DCTM_DC_CONN_RELAY_BRD_AB3_HPMH |
//            DCTM_DC_CONN_RELAY_BRD_AB4_HPML ;


//pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
//pDctmDriver->SetDebug(DCTM_DEBUG_OFF);



            // Connect DVM
            //isOK &= pACInstrument->ConnectACTestDvm( DCTM_CONNECT_DVM_AC_DIFF );
            isOK=true;
            if( isOK == true )
            {

                //////////////////////////////////
                // Enter Test Condition Variables
                //////////////////////////////////
                int  DUT_Source_RngNum  = 4 ;  // ` 1.375, 2.75, 5.5, 11.0 Vp
                int  Test_Source_RngNum = 4 ;
                int  DUT_Meas_RngNum    = 3;   // 160mv, 1.6V, 16 Vp

                // Loop
                double utp = 0.010;
//                int freqIndex = 0;
//                double minFreq = 100.0;  // hertz
//                double maxFreq = 50000.0; // hertz
//                double incFreq =   1000.0;  // hertz
                double SourcesFundamentalAmplitude = 11.0;
                double SourcesFundamentalPhase     = 0.0;
                double sampleFreq = 768e3;

                int maxLoop = 1000; // .1sec*1000=100sec < 2Mins
                double freq = 50000.0;

                double firstMag = 0.0;
                double firstPhase = 0.0;
                for( int loop=1; loop<=maxLoop; loop++ )
                {
                   // Initialize every time  
                   pDctmDriver->BoardInit(Test_SlotNum, TRMDCalServoSetPoint);                   //printf("BoardInitStatus=%i\n" ,stiStat);
                   pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum);  //printf("SetDefaultStatus=%i\n", boolStat);
					pDctmDriver->WaitWithSlotWrite(1000 * 5, Test_SlotNum);

                   // Connect to ABusses
                   pDctmDriver->ConnectAC( Test_SlotNum, Test_ChanNum, AcSourceConnects );
                   pDctmDriver->ConnectAC( DUT_SlotNum,  DUT_ChanNum, AcMeasureConnects);

                   //pDctmDriver->SetACSrcFilter( Test_SlotNum, DCTM_ASRC_NOTCH_BYPASS ); //  DCTM_ASRC_NOTCH_1KHZ, DCTM_ASRC_NOTCH_10KHZ, DCTM_ASRC_NOTCH_NONE, DCTM_ASRC_NOTCH_BYPASS, DCTM_ASRC_NOTCH_NUM,  DCTM_ASRC_NOTCH_CAL_NUM = 2, // just for cal arrays


                    //Set up Test and DUT sources to the same frequency
                    double SourcesFundamentalFrequency = freq;
                    unsigned int   timeDataLen = pACInstrument->CalcDataLen( SourcesFundamentalFrequency, sampleFreq, utp ) ;
                    unsigned int   freqDataLen = timeDataLen/2; 
                    const int numOfHarmonics = 9;
                    double TestharmonicAmplitudesV[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    double TestharmonicPhases[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};

                    pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, Test_Source_RngNum, 
                                                  SourcesFundamentalFrequency, // Fundamental Frequency hz
                                                  SourcesFundamentalAmplitude, // Fundamental Amplitude V
                                                  SourcesFundamentalPhase, // Fundamental Phase Deg
                                                  numOfHarmonics,
                                                  TestharmonicAmplitudesV,
                                                  TestharmonicPhases,
                                                  0.0, // Offset
                                                  DCTM_ASRC_CONFIG_DIFF,
                                                  SYNCBUS_LINE_1,
                                                  0.0
                                                );      

                    double DUTharmonicMags1[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    double DUTharmonicPhases1[numOfHarmonics] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                    pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, DUT_Source_RngNum, 
                                                 SourcesFundamentalFrequency, // Fundamental Frequency hz
                                                 0.0, // Fundamental Amplitude V
                                                 SourcesFundamentalPhase, // Fundamental Phase Deg
                                                 numOfHarmonics, //numOfHarmonics,
                                                 DUTharmonicMags1, //DUTharmonicMagnitudes,
                                                 DUTharmonicPhases1,
                                                 0.0, // Offset
                                                 DCTM_ASRC_CONFIG_DIFF,
                                                 SYNCBUS_LINE_1,
                                                 0.0
                                               ); 

					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);
                    //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
                    g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                    pDlog->BreakWhenSelected( "Test Source is Set to %f", SourcesFundamentalFrequency );

                    measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, DUT_Meas_RngNum, 
                                                       DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                       DCTM_AMSR_FILTER_BYPASS, //DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                       timeDataLen,
                                                       fTimeDataArray,
                                                       true,  // source clock
                                                       1.0e6, // source clock sample rate hz
                                                       0.01,   // delay sec
                                                       SYNCBUS_LINE_DISABLED, //SYNCBUS_LINE_1,
                                                       DCTM_CONNECTION_A_NUM,
                                                       0.0 );

                    if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                    rtnBool &= measBool;

                    pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen  );

                    // Get Mag and Phase into Array
                    double mag = pACInstrument->GetAmplitude();
                    double phase = pACInstrument->GetPhase();

                    // remember values and deltas
                    if( loop==1)
                    {
                        firstMag = mag;
                        firstPhase = phase;
                    }
                    else
                    {
                        deltaMagArray[loop-2]=mag-firstMag;
                    }

                    // Dataviewer
                    printf("loop=%i,\tfirstMag=%f,\tfirstPhase=%f,\tMag=%f,\tPhase=%f, \tDeltaMag=%f, \tDeltaPhase=%f\n", loop, firstMag,firstPhase,mag, phase, mag-firstMag, phase-firstPhase );

                   
                    isOK = pACInstrument->StopDUTSource();
                    isOK = pACInstrument->StopTestSource();
					pDctmDriver->WaitWithSlotWrite(1000 * 1, Test_SlotNum);

                    if( HasUserRequestedReset()==true ) break;
                } // for freq

                if( HasUserRequestedReset()==true ) 
                    return( false );

                // Plot Arrays
                bool plotEnable = true;

                double plotMagMax=+0.01;
                double plotMagMin= -0.01;
                char plotDescription[DCTM_INFO_STRING_LEN] = "";
                pPlot->SaveData( (char*)"/tmp/DelatMag.dat", &deltaMagArray[0],maxLoop-1 );
                sprintf(  plotDescription, "DelatMag, Slot %i, Chan %i, Range %i,Freq=%f Hz", Test_SlotNum, Test_ChanNum, Test_Source_RngNum, freq);
                pPlot->PlotData( plotEnable,"/tmp/DelatMag.dat", plotDescription, "loop",1, maxLoop-1, false, "delta Vp", plotMagMin, plotMagMax, false, "deltaMag" );

                double maxPhase=0.001;             
                sprintf(  plotDescription, "deltaPhaseArray, Slot=%i,Chan=%i,Range=%i,Freq=%f Hz", Test_SlotNum, Test_ChanNum, Test_Source_RngNum, freq);
                pPlot->PlotData( plotEnable,"/tmp/deltaPhaseArray.dat", plotDescription, "loop",1, maxLoop-1, false, "Radians", -maxPhase, +maxPhase, false, "deltaPhase" );

            } // isOK Connection

        } // if(DebugACInstrumentBitMask==11)


        pDlog->DataLogTestEnd(rtnBool);
    } // end if( IsUserSelectedTest() )


    //pACInstrument->StopTestSource( );


    pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
    //pDctmDriver->SetACDefault(Test_SlotNum, Test_ChanNum);
    //pConnections->DisconnectACAll();
    //pConnections->DisconnectDCAll();

    // Return the Board to the Init Condition
    //  pDctmDriver->SetDefault( ... );

    return( rtnBool );
}
