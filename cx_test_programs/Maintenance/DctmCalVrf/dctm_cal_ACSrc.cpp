//-----------------------------------------------------------------------------
//
//  Module : dctm_cal_ACSrc.cxx
//  Purpose: AC Source Tests for dctm_cal
//
//-----------------------------------------------------------------------------

#include "dctm_cal.hxx"
#include "dctm_lib.hxx"         // For hvlb_switch_on()
#include "PhxXAdapterUtils.h"
#include "dmm/diag/DMMDiag.h"

using UTL::DMMDIAG;
using UTL::SYSTEMDIAG;

extern bool g_sysPhx;


using namespace DCV;

// File Scope 
static      const unsigned int                 fMaxtimeDataLen = 2000000;
static      double                              fTimeDataArray[ fMaxtimeDataLen ];
static      const unsigned int                 fMaxfreqDataLen = fMaxtimeDataLen/2; 
static      double                              fFreqMagDataArray[ fMaxfreqDataLen ];
static      double                              fFreqPhaseDataArray[ fMaxfreqDataLen ];
static      const  unsigned int                fMaxFFTAvgNum = 16;
static      double                              fFreqMagAvgDataArray[ fMaxfreqDataLen ][ fMaxFFTAvgNum ];


// Notch Amplitude Variable(for cal only)
enum DCTM_ASRC_AMPL
{
    DCTM_ASRC_AMPL_20,
    DCTM_ASRC_AMPL_40,
    DCTM_ASRC_AMPL_60,
    DCTM_ASRC_AMPL_80,
    DCTM_ASRC_AMPL_100,
    DCTM_ASRC_AMPL_NUM
};

bool dctm_cal::ACSource_MainDACAmplitude()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4; 
    EV_String rangeString = "";
    bool isOK = true;
    bool plotBool   = PlotAndReport_Plot && PlotAndReport_ACSource_MainDACAmplitude;
    bool reportBool = PlotAndReport_Report && PlotAndReport_ACSource_MainDACAmplitude;
    EV_String fileNameBase = "";                         
    EV_String fullDescription ="";
    EV_String reportFileName = "";
    int phaseWrapCount = 0;
    const int  numHarms = 9;
    double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double prevPhaseVal = M_PI;
    double VHpRms = 0.0;
    double VHpPk = 0.0;
    double expectedVrms = 0.0;
    double utp = 0.1;
    double sampleFreq = 768e3;
    unsigned int timeDataLen = 0 ;
    unsigned int   freqDataLen = 0; 
    double MeasWaitReadingDelay = 0.0;
    double phaseVal = 0.0;                                                                       
    double phaseFactor = 0.0;
    double gainFactor = 1.0;
    double gainErr = 0.0;
    double magValue = 0.0;
    double ACMsrHPAdjust = 1.0;

    bool useAllHP = false;
    bool useLimitMultiplier =false;

if( DebugACSrcBitMask==65536 ) { useAllHP = true;  dlogF.printf(" useAllHP=%i\n", useAllHP); }

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_MainDACAmplitude", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if( (IsUserSelectedTest()==true) /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD*/ )
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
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

        // Check that the ACTM Rider Board is Present
        if( IsActmPresent==true )
        {
            // Get ready to test
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );

            // Make Connections

            isOK &= pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CV_MAINDAC_TEST,
                                              DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CV_MAINDAC_DUT);
			// TODO Solve in /vobs/src/diags/x_series/dctm/test_methods/dctm_dcv_connections.cxx
            isOK &= pACInstrument->ConnectACTestDvm( DCTM_CONNECT_DVM_AC_DIFF );

            if( isOK )
            {
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_NUM; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                {
                    // Only execute selected connections
                    if( Selected_ConnNum!=0  && (int)connEnum+1!=Selected_ConnNum ) continue;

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
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        // Set up HP3458A for the AC to measure max range voltage
                        MeterManConfigure3458AVoltageRMSAC( METER_BOX_GPIB_ADDR, ACSrcRngMaxV[parameterRangeNum], /*doReset*/false, /*nplc*/10.0, /*displayDigits*/6);

                        // Test all Frequencies
                        //for( DCTM_ASRC_FREQ freqEnum=DCTM_ASRC_FREQ_DC; freqEnum<DCTM_ASRC_FREQ_NUM; freqEnum = DCTM_ASRC_FREQ(freqEnum+1) )
                        phaseWrapCount = 0;  // initialize
                        prevPhaseVal = M_PI; // initialize
                        ACMsrHPAdjust = 1.0; // default in case
                        for( int freqNum=1; freqNum<=NUM_ACSRC_FREQS; freqNum++)
                        {
                            // Only execute selected Frequencies 
                            if( Selected_FreqNum!=0 && freqNum!=Selected_FreqNum ) continue;

                            int freqIndex = freqNum-1;
                            double progFundFreq = ACSrcResponseFreqs[freqNum];
                            if( ProgramMode==CAL_MODE)
                            {
                                 progFundFreq = ACSrcResponseFreqs[freqNum];
                                 pDctmCalibration->SetACSrcFrequency( freqIndex, progFundFreq );
                            }
                            else // VERIFY_MODE
                            {
                                progFundFreq = ACSrcResponseFreqs[freqNum]-500.0;
                            }

if( DebugACSrcBitMask>0 ) dlogF.printf( "\n");                          // places blank line at the top of the frequency loop
if( DebugACSrcBitMask&1 ) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);  // Place these around drive calls to trace what the driver is doing 
if( DebugACSrcBitMask&1 ) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);        // Place these around drive calls to trace what the driver is doing

                            // Create parameter identifier strings
                            char paramSufix[200];
                            char descriptPrefix[200];
                            FillACSourceParameterStrings( paramSufix, descriptPrefix, freqNum, 0,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                            // Define Parameter -------------------1-------------MainDACGain---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMG, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 100.0 );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMG, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 100.0 );

                            fileNameBase = "";
                            fileNameBase.concatSprintf( "/tmp/%s_S%iC%i_%s", zStartTestTimeStr, Test_SlotNum, Test_ChanNum, pDlog->Parameter_Name.getSafeString() );
                            fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i,%s", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum, zStartTestTimeStr );

                            // (A) Program Sources
                            double progFundAmplitude = (5.0/11.0)*ACSrcRngMaxV[parameterRangeNum];
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          progFundAmplitude, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // Offset
                                                          outEnum, // Output Config Mode,
                                                          SYNCBUS_LINE_1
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
                                                         SYNCBUS_LINE_1
                                                       );  
							pDctmDriver->WaitmSec(10);
							//pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							if(!g_sysPhx){
                            	g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
							}else {
								PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
								PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
								PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
							}


							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                            // (B) Measure the VHpRms = TestSrc AC RMS voltage with the HP3458A and calculate VHpPk = sqrt(2.0) * VHpRms.
                            // ONLY AT 1KHZ ?
                            if( (useAllHP==true) || (freqNum==1) )
                            {
 //                               printf( "DCVDebug:  MEASURING WITH HP3458A\n");

                                // MeterManConfigure3458AVoltageRMSAC( METER_BOX_GPIB_ADDR, ACSrcRngMaxV[parameterRangeNum], /*doReset*/false, /*nplc*/10, /*displayDigits*/8);
#if 0 //Remove all direct references to the HP3458 meter 
                                VHpRms = pMeterManDriver->Measure3458A( METER_BOX_GPIB_ADDR );
#endif
								//g_dcv_meter->make_meter_measurement(VHpRms);
								VHpRms = DMMDIAG.Measure(Dmm_Pin, VHpRms);

                                VHpPk = VHpRms * sqrt(2.0);
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    expectedVrms = 0.70710678*2.0*progFundAmplitude;
                                else
                                    expectedVrms = 0.70710678*progFundAmplitude; 
                                rtnBool &= pDlog->DataLogReadingAndBreakOnFail(VHpRms, FloatFormat, "DmmVrms", parameterRangeNum, expectedVrms, "Vrms", expectedVrms*0.8, expectedVrms*1.2,"","",4);
                                pDlog->BreakWhenSelected( "Test Source Chan %i is Set to %f KHz %f Vp\n DUT Measured with DMM = %f Vrms, %f Vp.", Test_ChanNum, progFundFreq, progFundAmplitude, VHpRms, sqrt(2.0)*VHpRms );

                                // Disconnect HP3458A from ABus.
								// TODO Solve in /vobs/src/diags/x_series/dctm/test_methods/dctm_dcv_connections.cxx
                                pACInstrument->DisconnectACTestDvm();

                            } // end if( freqNum==1 )

                            // (C) Measure with DUT ACMsr ( by the way set DUT source to 0 amplitude and same freq as Test source )
                            utp = 0.01;
                            sampleFreq = 768e3;
                            timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true)
                             {
                                 double cycles = timeDataLen*progFundFreq/sampleFreq;
//                                 double binFreq = sampleFreq/(double)timeDataLen;
//                                 double fundBin = progFundFreq/binFreq; 
                                 dlogF.printf( "  \tFactoryMode: [Direct Meas Mag&Phase] FactoryMode: progFundFreq=%f,progFundAmplitude=%f,utp=%f,timeDataLen=%i,freqDataLen=%i,cycles=%f,TestChan=%i, DUTChan=%i \n", 
                                               progFundFreq, progFundAmplitude,   utp,   timeDataLen,   freqDataLen,   cycles, Test_ChanNum, DUT_ChanNum ); 
                            }
                            MeasWaitReadingDelay = 0.01;
                            int msrRangeNum = 3;
                            //if( parameterRangeNum==1) msrRangeNum=2;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, msrRangeNum, 
                                                               DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                               DCTM_AMSR_FILTER_BYPASS, // useFilter
                                                               timeDataLen,
                                                               fTimeDataArray,
                                                               true,  // source clock
                                                               1.0e6, // source clock sample rate hz
                                                               MeasWaitReadingDelay,   // delay sec
                                                               SYNCBUS_LINE_DISABLED,
                                                               DCTM_CONNECTION_A_NUM,
                                                               progFundFreq);                                                              

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen, 0.0, 0.0, 0.0, 0.0, true  );

                            // (D) Calculate the Phase Factor of the fundamental.
                            phaseVal = pACInstrument->GetPhase(); // radians wrapped                                                                       
                            if( phaseVal>prevPhaseVal )
                            {
                                phaseWrapCount++; 
                            }
                            phaseFactor = phaseVal - phaseWrapCount*2.0*M_PI;  // radians unwrapped
                            prevPhaseVal = phaseVal; 

                            // (E) Determine ACMsr to HP Adjustment Factor and the Fundamental Magnitude Value
                            // ONLY AT 1KHZ ?
                            magValue = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(magValue, FloatFormat, "DspVp",  parameterRangeNum, expectedVrms*sqrt(2.0), "Vp", expectedVrms*sqrt(2.0)*0.8, expectedVrms*sqrt(2.0)*1.2,"","",4);
                            pDlog->BreakWhenSelected( "%i Samples Captured using Source Clock and DSP Performed", timeDataLen );

                            if( (useAllHP==true) || (freqNum==1) )
                            {
                                // Use the HP3458A measurement and calculate adjustment factor for later ACMsr values
                                //printf( "DCVDebug:  USE HP VALUE AND CALCULATING HP3458A ADJUSTMENT FACTOR\n");
                                ACMsrHPAdjust = VHpPk/magValue;
                                magValue = VHpPk;
//dlogF.printf( "Adjust Value  = %f\n",ACMsrHPAdjust );
                            }
                            else
                            {
                                // Use the ACMsr value scaled by the HP adjustment valued determined earlier at 1KHz in CalMode
                                if( ProgramMode==CAL_MODE) 
                                {
                                    //printf( "DCVDebug:  USE ACMSR MAG ADJUSTED BY HP3458A ADJUSTMENT FACTOR\n");
                                    magValue *= ACMsrHPAdjust;
                                }
                                else
                                {
                                    // In Verify Mode the ACMsr is calibrated so no adjustment is necessary
                                    //printf( "DCVDebug:  USE CALIBRATED ACMSR MAG\n");                                }
                                }
                            }

                            // (F) Calculate the Gain Factor.
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                gainFactor = magValue/2.0/(progFundAmplitude); // ratio 
                            else
                                gainFactor = magValue/(progFundAmplitude); // ratio 
                            gainErr = 20.0*log10( gainFactor );  // db


                            // (G) Dlog Gain Parameter 
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(ACMsrHPAdjust, FloatFormat, "adjDsp", parameterRangeNum, 1.0, "", +0.8, +1.2, "", "", 5);  
                                                                  
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(gainFactor, FloatFormat, "gain", parameterRangeNum, 1.0, "", +0.8, +1.2, "", "", 5); 

                            rtnBool &= pDlog->DataLogParameterAndBreakOnFail( gainErr, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat

                            if( ProgramMode==CAL_MODE )
                            {
                                // Define and Dlog Gain Cal Factor 
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMGF, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMGF, parameterRangeNum, paramSufix,descriptPrefix );
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainFactor, FloatFormat, 6); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Save Gain Cal Factor
                                pDctmCalibration->SetACSrcGain (Test_ChanNum, rangeEnum, connEnum, freqIndex, gainFactor);
                            }

                            // Define Parameter -------------------2-------------MainDACPhase---------                       
if( DebugACSrcBitMask&16384 ) // sets Verify phase limit to 6.30 rads ... ignore phase hop
{
    useLimitMultiplier  = ( ProgramMode==CAL_MODE || ProgramMode==VERIFY_MODE );
}
else
{
    useLimitMultiplier= ( ProgramMode==CAL_MODE ); 
}

                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMP, parameterRangeNum, paramSufix,descriptPrefix, useLimitMultiplier, 630.0 );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMP, parameterRangeNum, paramSufix,descriptPrefix, useLimitMultiplier, 630.0 );

                            // Dlog Phase Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( phaseVal, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            if( ProgramMode==CAL_MODE )
                            {
                                // Define and Dlog Phase Cal Factor 
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMPF, parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMPF, parameterRangeNum, paramSufix,descriptPrefix );
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( phaseFactor, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Save Cal Factor
                                pDctmCalibration->SetACSrcPhase(Test_ChanNum, rangeEnum, connEnum, freqIndex, phaseFactor);
                            }
                            pDlog->BreakWhenSelected( "DUT Measured with Dsp = %f Vrms, %f Vp.", magValue/sqrt(2.0), magValue );

                            pACInstrument->PlotFFT( plotBool, false, false, false, false, false, fullDescription.getSafeString() ); //"ACSrc_MainDACAmplitude Phase" );

                           reportFileName = "";
                           reportFileName.concatSprintf( "%s.txt", fileNameBase.getSafeString() );
                           pACInstrument->ReportDSP( reportBool, PlotAndReport_Verbose , reportFileName.getSafeString()  ); //"/tmp/Report_ACSrc_MainDACAmpl.txt" );

                            ////////////////////////////////////
                            // Check Cal'd Mag and Phase
                            ////////////////////////////////////

                            if( (ProgramMode==CAL_MODE) )   // && (UserSelected_FactoryTestMode==true) could be applied to speed up Cal
                            {

                                // Reprogram the source with the adjusted phase and amplitude
                                double adjustedAmplitude = progFundAmplitude / gainFactor;
                                double adjustedPhase = -pACInstrument->GetPhase();
                                pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                              progFundFreq, // Fundamental Frequency hz
                                                              adjustedAmplitude, // Fundamental Amplitude V
                                                              adjustedPhase, // Fundamental Phase Deg
                                                              numHarms,
                                                              TestharmonicAmplitudes,
                                                              TestharmonicPhases,
                                                              0.0, // Offset
                                                              outEnum, // Output Config Mode,
                                                              SYNCBUS_LINE_1
                                                            );
                                // Measure the adjusted Source
                                double MeasWaitReadingDelay = 0.01;
                                measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, msrRangeNum, 
                                                                   DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                   DCTM_AMSR_FILTER_BYPASS, // no Filter
                                                                   timeDataLen,
                                                                   fTimeDataArray,
                                                                   true,  // source clock
                                                                   1.0e6, // source clock sample rate hz
                                                                   MeasWaitReadingDelay,   // delay sec
                                                                   SYNCBUS_LINE_DISABLED,
                                                                   DCTM_CONNECTION_A_NUM,
                                                                   progFundFreq);

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;
    
                                pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen, 0.0, 0.0, 0.0, 0.0, true   );
    
                                //3) Calculate Cal's fundamental mag and phase.
                                // Meas value
                                double calPhase = pACInstrument->GetPhase(); // radians
                                double calMag = pACInstrument->GetAmplitude();
                                calMag *=ACMsrHPAdjust;
                                // Meas value
                                double calGainFactor; 
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    calGainFactor = calMag/2.0/(progFundAmplitude); // ratio 
                                else
                                    calGainFactor = calMag/(progFundAmplitude); // ratio 
                                double calGainErr    = 20.0*log10( calGainFactor );  // db

                                // Define Parameter -------------------1Cal'd-------------MainDACGain---------
                                EV_String calSufix = paramSufix; calSufix += "C";
                                EV_String calPrefix = "Cal'd,";  calPrefix += descriptPrefix;
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMG, parameterRangeNum, calSufix.getSafeString(), calPrefix.getSafeString(), ProgramMode==CAL_MODE, 0.2 ); // cal to 5 times better than spec
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMG, parameterRangeNum, calSufix.getSafeString(), calPrefix.getSafeString(), ProgramMode==CAL_MODE, 0.2  );
                                // Dlog Parameter 
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( calGainErr, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                                // Define Parameter -------------------2Cal'd-------------MainDACPhase---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DMP, parameterRangeNum, calSufix,calPrefix, ProgramMode==CAL_MODE, 1.0 );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PMP, parameterRangeNum, calSufix,calPrefix, ProgramMode==CAL_MODE, 1.0 );
                                // Dlog Parameter
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( calPhase, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;

                            } //if( ProgramMode==CAL_MODE
                            pDlog->BreakWhenSelected( "%i Samples Captured using Source Clock and DSP Performed", timeDataLen );

                            pACInstrument->PlotFFT( plotBool, false, false, false, false, false, (fullDescription+"_adj").getSafeString() ); //"ACSrc_MainDACAmplitude Phase" );

                            reportFileName = "";
                            reportFileName.concatSprintf( "%s_adj.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, PlotAndReport_Verbose , reportFileName.getSafeString()  ); //"/tmp/Report_ACSrc_MainDACAmpl.txt" );

                            //if( UseTestTool==true && UserSelected_FactoryTestMode==true ) dlogF.printf( "\n"); // improve readability by adding a blank line between frequencies

                            ////////////////////////////////////
                            // End of Check
                            ////////////////////////////////////

                            // 4) Reconnect HP3458A to ABus.
                            if( (useAllHP==true) || (freqNum>=NUM_ACSRC_FREQS)  )
								// TODO Solve in /vobs/src/diags/x_series/dctm/test_methods/dctm_dcv_connections.cxx
                                pACInstrument->ConnectACTestDvm( DCTM_CONNECT_DVM_AC_DIFF);

                            // Set test source amplitude back to zero to instrument driver error and prevent hot switching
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

							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                            isOK &= pACInstrument->StopDUTSource();
                            isOK &= pACInstrument->StopTestSource();

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } //freqNum

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    } // for parameterRangeNum

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                }// for connEnum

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
		//Disconnect DVM
		//g_dcv_meter->DisconnectDVM(Test_SlotNum);
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
        // Reconnect THCTL to SyncBus
        if(g_sysPhx)
        {
            PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x02000000);
            PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0x88888888);
        }

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
} //dctm_cal::ACSource_MainDACAmplitude()


bool dctm_cal::ACSource_DiffOffset()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
    bool isOK = false;
    double ACSourceRanges[4] = {1.375, 2.75, 5.5,11.0};
    double hP3458A_Range =0.100;
    double NPLC =1.0;
    // Create parameter identifier strings
    char paramSufix[100];
    char descriptPrefix[100];
    double m1,/*m2,*/OffsetVal =0;
    double dataLogLimitMultiplier;



    unsigned long long ACSourceToAbus =
    DCTM_AC_CONN_FH_AB13            |
    DCTM_AC_CONN_FL_AB24            |
    DCTM_AC_CONN_BRD_AB1            |   
    DCTM_AC_CONN_BRD_AB2            ;


//    unsigned long long ACSourceToAbus12L =
//    DCTM_AC_CONN_BRD_AB12           |
//    DCTM_AC_CONN_FL_AB24            |
//    DCTM_AC_CONN_BRD_AB1            ;


//    unsigned long long HPMeterToAbus34 =
//    DCTM_CONN_RELAY_BRD_AB3_HPMH    |
//    DCTM_CONN_RELAY_BRD_AB4_HPML    |
//    DCTM_CONN_RELAY_BRD_3458A_FH    |
//    DCTM_CONN_RELAY_BRD_3458A_FL    |
//    DCTM_CONN_RELAY_BRD_HPML_GND    ;


//    unsigned long long ACSourceToAbus34H =
//    DCTM_AC_CONN_FH_AB13            |
//    DCTM_AC_CONN_BRD_AB3            ;

//    unsigned long long ACSourceToAbus34L =
//    DCTM_AC_CONN_BRD_AB34           |
//    DCTM_AC_CONN_FL_AB24            |
//    DCTM_AC_CONN_BRD_AB3            ;

    // Only use this connection
    unsigned long long ACSourceToDUTHclb =
    DCTM_AC_CONN_FH_FHB            |
    DCTM_AC_CONN_FL_FLB;



    if ( ProgramMode==CAL_MODE )
        dataLogLimitMultiplier = 1.0;
    else
        dataLogLimitMultiplier =0.01;


    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_DiffOffset", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if( (IsUserSelectedTest()==true) /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */)
    {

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

        // Check that the ACTM Rider Board is Present
        if( IsActmPresent==true )
        {
            // Make Connections
            //  isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CV_DIFFOFF_TEST,
            //                                  DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CV_DIFFOFF_DUT);

            isOK=true; //TODO: Remove
            if( isOK )
            {
                // Test all Ranges
                for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
                {


                    parameterRangeNum=(int)rangeEnum+1;
                    rangeString = "";
                    rangeString.concatSprintf( "Range%d", parameterRangeNum );
                    //set to init state
                    pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
                    // Only execute selected ranges
                    if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                    //set the source range
                    pDctmDriver->SetACSrcRange (Test_SlotNum,Test_ChanNum,ACSourceRanges[rangeEnum]*0.9);
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,0.0);

#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,hP3458A_Range, false,NPLC, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
					Set_Meter_Config_Voltage_DC(hP3458A_Range, false,NPLC, 9);

                    //Make Connections
                    switch ( ConnectionMode ) 
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDUTHclb);
                            break;
                        case ONBOARD_MODE: 
                        default:
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus);
                            break;
                    }
					// TODO Solve in /vobs/src/diags/x_series/dctm/test_methods/dctm_dcv_connections.cxx
                    pConnections->ConnectACDvm(Test_SlotNum,Test_ChanNum, DCTM_CONNECT_DVM_AC_DIFF);


                    // Test all output connections 
                    for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_NUM; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                    {
                        // Only execute selected connections
                        if( Selected_ConnNum!=0  && (int)connEnum+1!=Selected_ConnNum ) continue;

                        // Define Parameter -------------------1-----------DiffOffset-----------
                        if( connEnum==DCTM_ASRC_CONN_DIFF )
                        {

                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DDO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier);
                            pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
                        }
                        else
                        {
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PDO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                            pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_PSEUDO_DIFF);
                        }
                        //Test at each frequency
                        for( int freqNum=0; freqNum<=NUM_ACSRC_FREQS; freqNum++)
                        {
                            // Only execute selected Frequencies 
                            if( Selected_FreqNum!=0 && freqNum!=Selected_FreqNum ) continue;

                            int freqIndex = freqNum;

                            double progFundFreq = ACSrcResponseFreqs[freqNum];
                            
                            //VFY Driver program needs a change of offset to process it
                            //pDctmDriver->SetACSrcFundamental (Test_SlotNum,Test_ChanNum,ACSrcFreqs[freqNum], 0.0,0.0, 0.5);
                            pDctmDriver->SetACSrcFundamental (Test_SlotNum, Test_ChanNum, progFundFreq, ACSourceRanges[int(rangeEnum)]*.75, 0.0, 0.5);

                            FillACSourceParameterStrings( paramSufix, descriptPrefix, freqIndex, 0,  5, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, connEnum  );
                            //Define Parameter -------------------1-----------DiffOffset-----------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DDO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PDO, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                       
                            if(freqNum == 1)
                                pDctmDriver->SetACSrcFundamental (Test_SlotNum, Test_ChanNum, 0.0, 0.0,0.0,0.0);
                            else
                               pDctmDriver->SetACSrcFundamental (Test_SlotNum, Test_ChanNum, progFundFreq, 0.0, 0.0, 0.0);
                               //pDctmDriver->SetACSrcFundamental (Test_SlotNum,Test_ChanNum, ACSrcFreqs[freqNum],ACSourceRanges[rangeEnum]*0.9, 0.0,0.0);

                            pDctmDriver->StartACSrc (Test_SlotNum,Test_ChanNum);

							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                            m1 =pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
							//g_dcv_meter->make_meter_measurement(m1);
							m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(m1, "OutOff",0.0, 0.01,"Vp");

                            if (connEnum == DCTM_ASRC_CONN_DIFF)
                                OffsetVal =(m1)/2.0;
                            else
                                OffsetVal =(m1)/1.0;
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(OffsetVal, "DacOff",0.0, 0.01,"Vp");

                          //  if( DebugACSrcBitMask>0) 
                          //      dlogF.printf("m1 =%fV     m2 = %fV    Offset = %fV\n",m1,OffsetVal);

                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( OffsetVal, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            if( ProgramMode==CAL_MODE )
                            {
                                // Define and Dlog Cal Factor 
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DDOF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                                else
                                    pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PDOF, parameterRangeNum, paramSufix,descriptPrefix,true,dataLogLimitMultiplier );
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( OffsetVal, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;
                                //Save Offset Cal Factor
                                pDctmCalibration->SetACSrcOffset (Test_ChanNum, rangeEnum, connEnum,freqIndex,OffsetVal);
                            }//end if cal mode
                            pDlog->BreakWhenSelected("Source Set to %fHz\tand %fV\n",progFundFreq,ACSourceRanges[int(rangeEnum)]*.75);

                        }   //end of freq loop
                        // Check each time through the loop to determine if the user has pressed Reset

                        if( HasUserRequestedReset()==true ) break;

                    } // for connEnum

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;

                }// for parameterRangeNum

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
		//TODO check for xseries
		if(g_sysPhx)
			PhxXAdapterUtils::controlDVMRelays(Test_SlotNum,false);
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum );
        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )


    return( rtnBool );
}

bool dctm_cal::ACSource_ComModeDAC()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
    double m1,m2,m3,m4,gainVal,gainValError,testVoltage,OffsetVal=0;
	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;

//    double ACSourceRanges[4] = {0.6875, 1.375, 2.75, 5.5};


    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_ComModeDAC", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if( (IsUserSelectedTest()==true) /* && ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ )
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Check that the ACTM Rider Board is Present
        if( IsActmPresent==true )
        {
            //setup Hp3458A to read DC 10 volt range;
#if 0 //Remove all direct references to the HP3458 meter 
            pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,10, false, 1, 9 );  // 10V range, don't reset, 10 NPLC,display digits
#endif
			Set_Meter_Config_Voltage_DC(10, false, 1, 9);



            // Test all Ranges
            for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
            {
                parameterRangeNum=(int)rangeEnum+1;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                // Only execute selected ranges
                if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_NUM; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                {
                    // Only execute selected connections
                    if( Selected_ConnNum!=0  && (int)connEnum+1!=Selected_ConnNum ) continue;

                    pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);
                    // Create parameter identifier strings
                    char paramSufix[100];
                    char descriptPrefix[100];
                    FillACSourceParameterStrings( paramSufix, descriptPrefix, DCTM_ASRC_FREQ_NUM, 0,  (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, connEnum  );
                    sprintf( paramSufix, "");
                    //sprintf( descriptPrefix, "Out%i,", (int)connEnum);

                    // Define Parameter -------------------1---------------ComModeGain-------
                    //Diff mode
                    if( connEnum==DCTM_ASRC_CONN_DIFF)
                    {
                        pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCG, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 300 );
                    }
                    //Pseudo mode
                    else
                    {
                        pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_PSEUDO_DIFF);
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCG, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 300 );
                    }


                    unsigned long long HPMeterToAbus12 =
                    DCTM_CONN_RELAY_BRD_AB1_HPMH    |
                    DCTM_CONN_RELAY_BRD_AB2_HPML    |
					DCTM_CONN_RELAY_BRD_3458A_FH    |
                    DCTM_CONN_RELAY_BRD_3458A_FL    |
                    DCTM_CONN_RELAY_BRD_HPML_GND    ;


                    unsigned long long ACSourceToAbus12H =
                    DCTM_AC_CONN_FH_AB13            |
                    DCTM_AC_CONN_BRD_AB1            ;


                    unsigned long long ACSourceToAbus12L =
                    DCTM_AC_CONN_BRD_AB12           |
                    DCTM_AC_CONN_FL_AB24            |
                    DCTM_AC_CONN_BRD_AB1            ;


                    unsigned long long HPMeterToAbus34 =
                    DCTM_CONN_RELAY_BRD_AB3_HPMH    |
                    DCTM_CONN_RELAY_BRD_AB4_HPML    |
					DCTM_CONN_RELAY_BRD_3458A_FH    |
                    DCTM_CONN_RELAY_BRD_3458A_FL    |
                    DCTM_CONN_RELAY_BRD_HPML_GND    ;


                    unsigned long long ACSourceToAbus34H =
                    DCTM_AC_CONN_FH_AB13            |
                    DCTM_AC_CONN_BRD_AB3            ;

                    unsigned long long ACSourceToAbus34L =
                    DCTM_AC_CONN_BRD_AB34           |
                    DCTM_AC_CONN_FL_AB24            |
                    DCTM_AC_CONN_BRD_AB3            ;

                    unsigned long long ACSourceToDutHHclb =
                    DCTM_AC_CONN_FH_FHB;
                    unsigned long long ACSourceToDutLHclb =
                    DCTM_AC_CONN_FL_FLB;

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

                    //Make Connections
                    switch ( ConnectionMode )
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            // T-F-T
                            pConnections->connect_hclb_ACMeasureBus(Test_SlotNum,Test_ChanNum);
                            hclb_switch_on(HCLB_SEL_DZA);
                            pConnections->connect_hclb_MeasureDZPath(Test_SlotNum, Test_ChanNum); 
                            pConnections->ConnectHclbACDvm(Test_SlotNum,Test_ChanNum,DCTM_CONNECT_DVM_AC_DIFF_HI);
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutHHclb);
                            break;
                        case ONBOARD_MODE:
                        default:
                            if(Test_ChanNum <3)
                            {
								if (!g_sysPhx) {
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus12);
								} else 
								{
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus12 & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus12H);
                            }
                            else
                            {
								if (!g_sysPhx) {
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus34);
								} else 
								{
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus34 & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus34H);
                            }
                           break;
                    }

                    testVoltage = 5.5;
                    pDctmDriver->SetACSrcRange (Test_SlotNum,Test_ChanNum,ACSrcRngMaxV[parameterRangeNum]*0.9);

                    //positive side
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,testVoltage);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "pos+", testVoltage, 0.1*testVoltage, "Vdc" );
                    pDlog->BreakWhenSelected("Common Mode Source set to %fV\n",testVoltage);

                    //negetive side
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,-testVoltage);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m2);
					m2 = DMMDIAG.Measure(Dmm_Pin, m2);

                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "pos-", -testVoltage, 0.1*-testVoltage, "Vdc"  );
                    pDlog->BreakWhenSelected("Common Mode Source set to %fV\n",-testVoltage);

                    switch ( ConnectionMode )
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            pDctmDriver->DisconnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutHHclb);
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutLHclb);
                            break;
                        case ONBOARD_MODE:
                        default:
                            if(Test_ChanNum <3)
                            {
                                pDctmDriver->DisconnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus12H);
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus12L);
                            }
                            else
                            {
                                pDctmDriver->DisconnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus34H);
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus34L);
                            }
                           break;
                    }

                    //positive side
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,testVoltage);

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m3 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m3);
					m3 = DMMDIAG.Measure(Dmm_Pin, m3);


                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, "neg+", testVoltage, 0.1*testVoltage, "Vdc"  );
                    pDlog->BreakWhenSelected("Common Mode Source set to %fV\n",testVoltage);

                    //negetive side
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,-testVoltage);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m4 = pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m4);
					m4 = DMMDIAG.Measure(Dmm_Pin, m4);


                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m4, "neg-", -testVoltage, 0.1*-testVoltage, "Vdc"  );
                    gainVal = ((m1+m3)-(m2+m4))/(4*testVoltage);
                    gainValError = (1.0-gainVal)*1e6;  //ppm gain error
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainValError, FloatFormat, 6);

                    if( ProgramMode==CAL_MODE )
                    {
                        // Define and Dlog Cal Factor 
                        if( connEnum==DCTM_ASRC_CONN_DIFF )
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCGF, parameterRangeNum, paramSufix,descriptPrefix );
                        else
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCGF, parameterRangeNum, paramSufix,descriptPrefix );
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainVal, FloatFormat, 8); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;

                        // Save Offset Cal Factor
                        pDctmCalibration->SetACSrcOffsetGain(Test_ChanNum, rangeEnum, connEnum, gainVal);
                    }
                    pDlog->BreakWhenSelected("Common Mode Source set to %fV\n",-testVoltage);

                    // Define Parameter -------------------2------------ComModOffset----------
                    if( connEnum==DCTM_ASRC_CONN_DIFF )
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCO, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 300.0 );
                    else
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCO, parameterRangeNum, paramSufix,descriptPrefix, ProgramMode==CAL_MODE, 300.0 );

                    //Perform the Test Sequence
                    switch ( ConnectionMode )
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            pDctmDriver->DisconnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutLHclb);
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutHHclb);
     			    pConnections->ConnectHclbACDvm(Test_SlotNum,Test_ChanNum,DCTM_CONNECT_DVM_AC_DIFF_LO);
                            break;
                        case ONBOARD_MODE:
                        default:
                            break;
                    }

                    testVoltage =0.0;
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,testVoltage);
					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m1);
					m1 = DMMDIAG.Measure(Dmm_Pin, m1);


                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, "meas+", testVoltage, 0.10, "Vdc"  );

                    switch ( ConnectionMode )
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            pDctmDriver->DisconnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutHHclb);
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDutLHclb);
                            break;
                        case ONBOARD_MODE:
                        default:
                            if(Test_ChanNum <3)
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus12L);
                            else
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus34L);
                            break;
                    }

					pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m2);
					m2 = DMMDIAG.Measure(Dmm_Pin, m2);

                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, "meas-", -testVoltage, 0.10, "Vdc"  );;

                    OffsetVal = ((m1+m2)/2); // V
                    double OffsetFactor = OffsetVal; // V
 
                    // Dlog Parameter
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( OffsetVal, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    if( ProgramMode==CAL_MODE )
                    {
                        // Define and Dlog Cal Factor 
                        if( connEnum==DCTM_ASRC_CONN_DIFF )
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCOF, parameterRangeNum, paramSufix,descriptPrefix );
                        else
                            pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCOF, parameterRangeNum, paramSufix,descriptPrefix );
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( OffsetFactor, EngNotFormat, 6, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;
                        // Save Offset Cal Factor
                        pDctmCalibration->SetACSrcOffsetOffset(Test_ChanNum, rangeEnum, connEnum, OffsetFactor);
                    }//if cal mode
                    pDlog->BreakWhenSelected("Common Mode Source set to %fV\n",testVoltage);

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                } // for connEnum

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            }// for parameterRangeNum
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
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
        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );

        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )

    return( rtnBool );
} // dctm_cal::ACSource_ComModeDAC()



// Verify Only 
/*******************************************************************************************************/
/*******************************************************************************************************/
/********                   ACSource_DiffAmplitudeImbalance                                     ********/
/********    Check the difference in magnitude between positive and negetive source outputs     ********/
/********                                                                                       ********/
/********             (1) Set source to full diff                                               ********/
/********             (2) Connect Positive Source to Positive Meter                             ********/
/********             (3) Measure amplitude of Positive source    = m1                          ********/
/********             (4) Connect Negetive Source to Positive Meter                             ********/
/********             (5) Measure amplitude of Negetive source    = m2                          ********/
/********             (6) Calculate diff =(m1-m2)/m2 * 1e6 ppm                                  ********/
/********             (7) Repeat (2) thru (6) for frequencies and ranges                        ********/
/********                                                                                       ********/
/********                                                                                       ********/
/*******************************************************************************************************/
/*******************************************************************************************************/
bool dctm_cal::ACSource_DiffAmplitudeImbalance()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";

    int  numHarms = 9;                           
    double TestharmonicAmplitudes[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double TestharmonicPhases[9] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
    double m1,m2,gainVal;
    const int timeDataArrayLen = 7680;
    double timeDataArray[timeDataArrayLen];
    const unsigned int   freqDataLen = int(timeDataArrayLen/2); 
    double                freqMagDataArray[ freqDataLen ];
    double                freqPhaseDataArray[ freqDataLen ];


    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_DiffAmplitudeImbalance", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests in Verify Mode
    if( (IsUserSelectedTest()==true) && /*ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD &&*/ ProgramMode==VERIFY_MODE )
    {
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        if( IsActmPresent==true )
        {
            // Get ready to test
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );
            // Test all Ranges


            DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V;

            //for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
            //{

                DctmDcvConnectACEnum mtr_connection;



                parameterRangeNum=(int)rangeEnum+1;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );
                double progFundAmplitude = ACSrcRngMaxV[parameterRangeNum]/2;
                // Only execute selected ranges
                //if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                    // Test all Frequencies
                    for( int freqNum=1; freqNum<=NUM_ACSRC_FREQS; freqNum++)
                    {
                        // Only execute selected Frequencies 
                        if( Selected_FreqNum!=0 && freqNum!=Selected_FreqNum ) continue;

//                        int freqIndex=(int)freqNum-1;

                        double progFundFreq = ACSrcResponseFreqs[freqNum];

                        switch ( ConnectionMode )
                        {
                            case BACKPLANE_MODE:
                            case BACKPLANEHCLB_MODE:
                                // P-Src -> P-Msr
                                mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEP_MTRP12;
                                break;
                            case ONBOARD_MODE:
                            default:
                                if (Test_ChanNum < 3)
                                    mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEP_MTRP12;
                                else
                                    mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEP_MTRP34;
                                break;
                        }



                        // Create parameter identifier strings
                        char paramSufix[100];
                        char descriptPrefix[100];
                        FillACSourceParameterStrings( paramSufix, descriptPrefix, freqNum, 0, (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_DIFF  );
                        // Define Parameter -------------------1----------------------
                        if (progFundFreq == 1.0e3) { // For 1kHz frequency selects other ranges
                          pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DGI1, parameterRangeNum, paramSufix,descriptPrefix );
                        } else {
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DGI, parameterRangeNum, paramSufix,descriptPrefix );
                        }
                        
                        pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                      progFundFreq, // Fundamental Frequency hz
                                                      progFundAmplitude, // Fundamental Amplitude V
                                                      0.0, // Fundamental Phase Deg
                                                      numHarms,
                                                      TestharmonicAmplitudes,
                                                      TestharmonicPhases,
                                                      0.0, // Offset
                                                      DCTM_ASRC_CONFIG_DIFF, // Output Config Mode,
                                                      SYNCBUS_LINE_DISABLED,                   
                                                      0.0                               //cm offset
                                                    );

						pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);
                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3,
                                                        DCTM_AMSR_CONFIG_SE_POS_LOCAL,
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ,
                                                        timeDataArrayLen/*timelen*/, 
                                                        timeDataArray, 
                                                        true/*srcclk*/,
                                                        1.0e6,
                                                        0.1/*delay*/,
                                                        SYNCBUS_LINE_DISABLED,
                                                        mtr_connection,//DCTM_CONNECTION_A_NUM,
                                                        progFundFreq
                                                      );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;


                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen);
                        m1 = 2.0*pACInstrument->GetAmplitude();

						pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                        pDlog->BreakWhenSelected("Audio Meter connected to Audio Source single ended positive.\nSource set to %fkHz\t %fV\n ACMeter Amplitude m1=%fVp", progFundFreq/1000.0, progFundAmplitude, m1);

                        pConnections->DisconnectAC(Test_SlotNum, Test_ChanNum,mtr_connection);

                        switch ( ConnectionMode )
                        {
                            case BACKPLANE_MODE:
                            case BACKPLANEHCLB_MODE:
                                // N-Src -> P-Msr
                                mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEN_MTRP12;
                                pConnections->connect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
                                break;
                            case ONBOARD_MODE:
                            default:
                                if (Test_ChanNum < 3)
                                    mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEN_MTRP12;
                                else
                                    mtr_connection = DCTM_CONNECTION_AM_CV_SRC_SEN_MTRP34;
                                break;
                        }

                        measBool = pACInstrument->GetTestMeasureArray( Test_SlotNum, Test_ChanNum, 3,
                                                        DCTM_AMSR_CONFIG_SE_POS_LOCAL,
                                                        DCTM_AMSR_FILTER_LOWPASS_200KHZ,
                                                        timeDataArrayLen/*timelen*/, 
                                                        timeDataArray, 
                                                        true/*srcclk*/,
                                                        1.0e6,
                                                        0.1/*delay*/,
                                                        SYNCBUS_LINE_DISABLED,
                                                        mtr_connection,//DCTM_CONNECTION_A_NUM,
                                                        progFundFreq
                                                      );

                        if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                        rtnBool &= measBool;

                        pACInstrument->DSP( freqMagDataArray, freqPhaseDataArray, freqDataLen);
                        m2 = 2.0*pACInstrument->GetAmplitude();

                        //Calc Difference
                        gainVal = ((m1-m2)/(2.0*m1))*1e6;
                        // Dlog Parameter
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( gainVal, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;

                        pDlog->BreakWhenSelected("Audio Meter connected to Audio Source single ended negative.\nSource set to %fkHz\t %fV\n ACMeter Amplitude m1=%fVp", progFundFreq/1000.0, progFundAmplitude, m2);

                        pACInstrument->StopTestSource();
                        pConnections->DisconnectAC(Test_SlotNum, Test_ChanNum,mtr_connection);
                        switch ( ConnectionMode )
                        {
                            case BACKPLANE_MODE:
                            case BACKPLANEHCLB_MODE:
                                pConnections->disconnect_hclb_ACLoadBus(Test_SlotNum, Test_ChanNum);
                                break;
                            case ONBOARD_MODE:
                            default:
                                break;
                        }

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    }


                //}// for parameterRangeNum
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

bool dctm_cal::ACSource_Spectrum()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool measBool = true;    // Used to check the return of the get measure status
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
    bool isOK = false;
    bool plotBool = PlotAndReport_Plot && PlotAndReport_ACSource_Spectrum;
    bool reportBool=PlotAndReport_Report && PlotAndReport_ACSource_Spectrum;;
    EV_String fileNameBase = "";
    EV_String fullDescription ="";
    EV_String reportFileName = "";
    char readingDescription[DCTM_INFO_STRING_LEN] = "";
    char paramDescription[DCTM_INFO_STRING_LEN] = "";
    double progFundAmplitude = 0.0;
    double progFundFreq = 1000.0;
    double utp = 0.10;
    double sampleFreq = 768e3;
    unsigned int timeDataLen = 0 ;
    unsigned int freqDataLen = 0; 
    double fundamentalAmp = 0.0;
    double expectAmplitude = 0.0;
    double progNullFundAmplitude = 0.0;
    double expectedNullAmplitude = 0.0;
    double fundamentalPhase = 0.0;
    double diffOffset = 0.0;
    double cmOffset = 0.0;
    double MeasWaitReadingDelay = 0.0;
    const int  numHarms = 9;
    double nullDutMag = 0.0;
    double nullDutPhase = 0.0;

    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_Spectrum", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests in Verify Mode
    if( (IsUserSelectedTest()==true) /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD */ && ProgramMode==VERIFY_MODE )
    {
        // Indicate that data logging has started
        pDlog->DataLogTestTitle();
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();

        // Check that the ACTM Rider Board is Present
        if( IsActmPresent==true )
        {
            // Get ready to test
            pACInstrument->SetDefault( Test_SlotNum, DUT_SlotNum );

            // Make Connections
            isOK = pACInstrument->ConnectAC( Test_SlotNum, Test_ChanNum, DCTM_CONNECTION_AS_CV_DIRECT_SPECTRUM_TEST,
                                             DUT_SlotNum,   DUT_ChanNum, DCTM_CONNECTION_AS_CV_DIRECT_SPECTRUM_DUT);
 
            if( isOK )
            {
                //if( ( DebugACSrcBitMask&512) || ( Enable_Include_Skirt_ACSource_Spectrum == true ) )// Indicate that Not Ignoring Fundamental Skirt Bins is enabled in SqrtSumSqs
                    //dlogF.printf("DCV_Debug: Fundamental Skirt bins Not Being Ignored!!!\n");

                //if( DebugACSrcBitMask&128) // Indicate that Saving FFT data of every nulled AC Source is enabled
                    //dlogF.printf("DCV_Debug: Saving FFT data for every nulled AC Source!!!\n");

                //if( ( DebugACSrcBitMask&131072 ) || ( Enable_FFT_Average_ACSource_Spectrum == true) ) // Indicate that FFT averaging is enabled
                    //dlogF.printf("DCV_Debug: FFT averaging is enabled!!!\n");

                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_NUM; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                {
                    // Only execute selected connections
                    if( Selected_ConnNum!=0  && (int)connEnum+1!=Selected_ConnNum ) continue;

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
                    for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
                    {
                        parameterRangeNum=(int)rangeEnum+1;
                        rangeString = "";
                        rangeString.concatSprintf( "Range%d", parameterRangeNum );

                        // Only execute selected ranges
                        if( IsUserSelectedRange( parameterRangeNum )==false ) continue;

                        // Test all Frequencies
                        for( int freqNum=1; freqNum<=NUM_ACSRC_FREQS; freqNum++)
                        {
                            // Only execute selected Frequency 
                            if( Selected_FreqNum!=0 && freqNum!=Selected_FreqNum )
                                 continue;
                            // Skip all but 1K and 10K Hz
                            else if( Selected_FreqNum==0 && freqNum!=1 && freqNum!=4 ) 
                                 continue;

//                            int freqIndex = freqNum-1;

                            // Set the Test Fundamental Frequency
                            progFundFreq = ACSrcResponseFreqs[freqNum];

if( DebugACSrcBitMask>0 ) dlogF.printf( "\n");

                            // Create parameter identifier strings
                            char paramSufix[100];
                            char descriptPrefix[100];
                            FillACSourceParameterStrings( paramSufix, descriptPrefix, DCTM_ASRC_FREQ_NUM, 0, (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, DCTM_ASRC_CONN_NUM  );

                            // Define Parameter -------------------1-------------THD---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DTHD1:DCTM_SPEC_CV_AS_DTHD2), parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PTHD1:DCTM_SPEC_CV_AS_PTHD2), parameterRangeNum, paramSufix,descriptPrefix ); 

                            fileNameBase = "";
                            fileNameBase.concatSprintf( "/tmp/%s_S%iC%i_%s", zStartTestTimeStr, Test_SlotNum, Test_ChanNum, pDlog->Parameter_Name.getSafeString() );
                            fullDescription ="";
                            fullDescription.concatSprintf( "%s,Chan%i,Slot%i,%s", pDlog->Parameter_Description.getSafeString(),Test_ChanNum, Test_SlotNum, zStartTestTimeStr );

                            ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
                            // Perform the Test Sequence 
                            ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

                            double TestharmonicAmplitudes[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
                            double TestharmonicPhases[numHarms] = {0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0,0.0};
nullDutPhase = M_PI;
bool antiHopping= !(DebugACSrcBitMask&32768); // Turn Off Anti-Phase-Hopping extra DUT Null Source Phase Measurement
if( antiHopping  ) 
{
//dlogF.printf("DCVDebug: Measuring DUT Source (Null Fundamental Phase)\n"); 
                            //--------------------------------------------------------------------
                            // (A) Measure DUT Source (Null) Fundamental Phase using DUT Null Meter
                            //--------------------------------------------------------------------
                           
                            // (1a) Program the DUT channel at to the Notch Center Frequency with harmonics set to 0 degrees ( No Notch Filter)
                            progNullFundAmplitude = 1.0;
                            expectedNullAmplitude = progNullFundAmplitude;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                expectedNullAmplitude *= 2.0;
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          0.0, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          0.0, // diffOffset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_1,  //SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                          0.0  //cmOffset
                                                        );

                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         1.1*progNullFundAmplitude, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // difOffset
                                                         outEnum, // Output Config Mode,
                                                         SYNCBUS_LINE_1,  //SYNCBUS_LINE_DISABLED,  //SYNCBUS_LINE_1
                                                         0.0  // cmOffset
                                                       );
							pDctmDriver->WaitmSec(10);
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							if(g_sysPhx){
								PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
								PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
								PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
							} else {
								g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
							}
							pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);

                            // (2a) Measure with DUT Meter set to Null 
                            utp = 0.10;
                            sampleFreq = 768e3;
                            timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true && false )  // disable for readability
                            {
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
//                                double binFreq = sampleFreq/(double)timeDataLen;
//                               double fundBin = progFundFreq/binFreq; 
                                dlogF.printf( "\n\tFactoryMode: [Null Input Mag&Phase] progNullFundAmplitude=%f, progFundFreq=%f, utp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f \n", 
                                             rangeString.getSafeString(), progNullFundAmplitude, progFundFreq, utp, timeDataLen, freqDataLen,  cycles ); 
                            }


                            MeasWaitReadingDelay = 0.10;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum, 3, // msr range 3 = 16V
                                                                DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                DCTM_AMSR_FILTER_BYPASS,     // DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                timeDataLen,
                                                                fTimeDataArray,
                                                                true,  // source clock
                                                                1.0e6, // source clock sample rate hz
                                                                MeasWaitReadingDelay,   // delay sec
                                                                SYNCBUS_LINE_DISABLED,
                                                                DCTM_CONNECTION_A_NUM,
                                                                progFundFreq );

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen  );

                            // (4a) Remember the Test Source fundamental offset, mag, & phase
                            nullDutMag = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullDutMag, FloatFormat, "dutMag", parameterRangeNum, expectedNullAmplitude, "Vp", 0.8*expectedNullAmplitude, 1.2*expectedNullAmplitude, "","", 5);

                            nullDutPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullDutPhase, FloatFormat, "dutPhase", parameterRangeNum, 0.0, "rad", -2.0*M_PI, +2.0*M_PI, "","", 5);

                            pDlog->BreakWhenSelected( "First: Measure Null Source Fundamental Phase using DUT Meter\n  Chan %i Freq set to %f KHz, Amplitude set to %fVp", DUT_ChanNum, progFundFreq/1000.0, progNullFundAmplitude );
} // end if( DebugACSrcBitMask&32 == false ) 

                            //---------------------------------------------------
                            // (B) Determine Phase of Test Source using the DUT Meter 
                            //---------------------------------------------------

                            // 1b) Set Test Source
                           progFundAmplitude = (10.0/11.0)*ACSrcRngMaxV[parameterRangeNum];
                           diffOffset = 0.0;
                           cmOffset = 0.0;
if( DebugACSrcBitMask&32 ) progFundAmplitude /= 2.0;  // change ACSrc Spectrum test Amplitude ( 10Vp nominal)
if( DebugACSrcBitMask&64 ) progFundAmplitude /= 5.0;  // change ACSrc Spectrum test Amplitude ( 10Vp nominal) 
if( DebugACSrcBitMask&1048576 ) diffOffset = -(5.0/11.0)*ACSrcRngMaxV[parameterRangeNum];
if( DebugACSrcBitMask&8192 ) diffOffset = +(5.0/11.0)*ACSrcRngMaxV[parameterRangeNum];

if( DebugACSrcBitMask&1 ) pDctmDriver->SetDebug(DCTM_DEBUG_REGISTERS);  // Place these around drive calls to trace what the driver is doing
if( DebugACSrcBitMask&1 ) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);        // Place these around drive calls to trace what the driver is doing

                            //double harmAmpl = (5.0/11) * ACSrcRngMaxV[parameterRangeNum];  // actual amplitudes are 1/159
                            pACInstrument->SetTestSource( Test_SlotNum, Test_ChanNum, parameterRangeNum, 
                                                          progFundFreq, // Fundamental Frequency hz
                                                          progFundAmplitude, // Fundamental Amplitude V
                                                          0.0, // Fundamental Phase Deg
                                                          numHarms,
                                                          TestharmonicAmplitudes,
                                                          TestharmonicPhases,
                                                          diffOffset, // Offset
                                                          outEnum,// Output Config Mode
                                                          SYNCBUS_LINE_DISABLED,
                                                          cmOffset
                                                        );  
							pDctmDriver->WaitWithSlotWrite(1000 * 100, Test_SlotNum);
                            // 2a) Set DUT Source in sync with Test source with zero amplitude
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         0.0, // Fundamental Amplitude V
                                                         0.0, // Fundamental Phase Deg
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         0.0, // diffOffset
                                                         outEnum,// Output Config Mode
                                                         SYNCBUS_LINE_DISABLED,
                                                         0.0 // cmOffset
                                                       ); 

							pDctmDriver->WaitmSec(10);
                            //pSbaDriver->SyncBusCPUTrigger(Test_SlotNum,SYNCBUS_LINE_1);
							if(g_sysPhx){
								PhxXAdapterUtils::PhxWriteReg(0x204, Test_SlotNum, 0, 0x3000000);
								PhxXAdapterUtils::PhxWriteReg(0x130, Test_SlotNum, 1, 0xaaaaaaaa);
								PhxXAdapterUtils::PhxWriteReg(0xd8, Test_SlotNum, 1, 0x10001);
							} else {
								g_sync->syncBusCPUTrigger( Test_SlotNum, SYNCBUS_LINE_1);
							}
							pDctmDriver->WaitWithSlotWrite(1000 * 50, Test_SlotNum);
                            pDlog->BreakWhenSelected( "Test Source Chan %i is Set to %f KHz %f Vp", Test_ChanNum, progFundFreq, progFundAmplitude );

                            // 3b) Measure with DUT Meter
                            utp = 0.1;
                            sampleFreq = 768e3;
                            timeDataLen = pACInstrument->CalcDataLen( progFundFreq, sampleFreq, utp ) ;
                            freqDataLen = timeDataLen/2; 
                            if( UserSelected_FactoryTestMode==true  && false ) // disabled for readability
                            {
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
                                double binFreq = sampleFreq/(double)timeDataLen;
                                double fundBin = progFundFreq/binFreq; 
                                dlogF.printf( "  \tFactoryMode: [Direct Input Mag&Phase] progFundFreq=%f, progFundAmplitude=%f, diffOffset=%f, cmOffset=%futp=%f, timeDataLen=%i, freqDataLen=%i, cycles=%f, binFreq=%f, fundBin=%f \n", 
                                             progFundFreq, progFundAmplitude, diffOffset, cmOffset,  utp,   timeDataLen,   freqDataLen,   cycles, binFreq, fundBin ); 
                            }

                            MeasWaitReadingDelay = 0.010;
                            int msrRangeNum = 3;
                            if( parameterRangeNum==1) msrRangeNum=2;
                            measBool = pACInstrument->GetDUTMeasureArray( DUT_SlotNum, DUT_ChanNum,  msrRangeNum, // Range 3 = x1
                                                               DCTM_AMSR_CONFIG_DIFF,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                               DCTM_AMSR_FILTER_BYPASS, //DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                               timeDataLen,
                                                               fTimeDataArray,
                                                               true,  // source clock
                                                               1.0e6, // source clock sample rate hz
                                                               MeasWaitReadingDelay,   // delay sec
                                                               SYNCBUS_LINE_DISABLED,
                                                               DCTM_CONNECTION_A_NUM,
                                                               progFundFreq);

                            if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                            rtnBool &= measBool;

                            pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen  );
                            pDlog->BreakWhenSelected( "%i Samples Captured using Source Clock and DSP Performed", timeDataLen );

                            // 4b) Remember the Test Fundamental Phase
                            fundamentalAmp = pACInstrument->GetAmplitude();
                            expectAmplitude = 0.0;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                expectAmplitude = 2.0*progFundAmplitude;
                            else
                                expectAmplitude = progFundAmplitude;
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(fundamentalAmp, FloatFormat, "testMag", parameterRangeNum, expectAmplitude, "Vp", 0.8*expectAmplitude, 1.2*expectAmplitude,"","", 5);
                            fundamentalPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(fundamentalPhase, FloatFormat, "testPhase", parameterRangeNum, 0.0, "rad", -2.0*M_PI, +2.0*M_PI, "","", 5);

                            // 5b) Plot and Report
                            pACInstrument->PlotFFT( plotBool, plotBool, false, false, false, false, (fullDescription+"**Direct**").getSafeString() ); //"ACSrc_Spectrum_Phase" );
                            //pACInstrument->PlotFFT( plotBool, plotBool, plotBool, plotBool, plotBool, plotBool, (fullDescription+"**Direct**").getSafeString() ); //"Determine_ACSrc_Spectrum_Phase" );
                            reportFileName = "";
                            reportFileName.concatSprintf( "%s_Direct.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, PlotAndReport_Verbose , reportFileName.getSafeString() ); //"/tmp/Report_ACSrc_Spectrum_Phase.txt" );

                            //----------------------------------------------------
                            // (C) Adjust Phase of DUT Source to Match the Test Source
                            //----------------------------------------------------

                            // 1c) Set DUT Source 180deg out phase with Test source
                            double dutAdjustedPhase = fundamentalPhase - nullDutPhase + M_PI ;
                            pACInstrument->SetDUTSource( DUT_SlotNum, DUT_ChanNum, parameterRangeNum, 
                                                         progFundFreq, // Fundamental Frequency hz
                                                         1.10*progFundAmplitude, // Fundamental Amplitude V
                                                         //(0 - fundamentalPhase +4.795*M_PI/16.0 ), // 180 deg out of phase with Test Fundamental Phase 
                                                         //(0 + fundamentalPhase), //+M_PI , // 180 deg out of phase with Test Fundamental Phase 
                                                         dutAdjustedPhase, // 180 deg out of phase with Test Fundamental Phase 
                                                         numHarms,
                                                         TestharmonicAmplitudes,
                                                         TestharmonicPhases,
                                                         1.10*diffOffset, // Offset
                                                         outEnum,// Output Config Mode
                                                         SYNCBUS_LINE_DISABLED,
                                                         1.10*cmOffset
                                                       ); 
							pDctmDriver->WaitWithSlotWrite(1000 * 200, Test_SlotNum);

                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(dutAdjustedPhase, FloatFormat, "adjDUTPhase", parameterRangeNum, 0.0, "rad", -4.0*M_PI, +4.0*M_PI, "","", 5);
                            pDlog->BreakWhenSelected( "DUT Source is 180deg out of phase with Test Source" );

                            //-------------------------------------------------
                            // Measure the test Source using the DUT Null Meter
                            //-------------------------------------------------

                            // 1d) Measure with DUT Null Meter
                            utp = 0.1;
                            bool useSrcClock=true;
                            if( ( DebugACSrcBitMask&524288 ) || ( Enable_1MHz_MsrClock_ACSource_Spectrum == true) )
                                useSrcClock=false;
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
                            if( UserSelected_FactoryTestMode==true && false ) // disabled for readability
                            {                                            
                                double cycles = timeDataLen*progFundFreq/sampleFreq;
                                double binFreq = sampleFreq/(double)timeDataLen;
                                double fundBin = progFundFreq/binFreq; 
                                dlogF.printf( "  \tFactoryMode: [Null Meas Mag&Phase] progFundFreq=%f,sampleFreq=%f, progFundAmplitude=%f,utp=%f,timeDataLen=%i,freqDataLen=%i,cycles=%f, binFreq=%f, fundBin=%f \n", 
                                             progFundFreq, sampleFreq, progFundAmplitude,   utp,   timeDataLen,   freqDataLen,   cycles, binFreq, fundBin ); 
                            }

                           // Capture and perform FFT fftAvgNum number of times
//                            int binFreqIdx;
                            int fftIdx = 0;
                            int fftAvgNum = 1;
                            if( ( DebugACSrcBitMask&131072 ) || ( Enable_FFT_Average_ACSource_Spectrum == true) ) // FFT averaging is enabled
                                fftAvgNum = 9;
                            if( DebugACSrcBitMask&262144 )
                                fftAvgNum = fMaxFFTAvgNum;

                            for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                            {
                                measBool = pACInstrument->GetDUTMeasureArray(  DUT_SlotNum, DUT_ChanNum,  1, // x100 range1
                                                                               DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                               DCTM_AMSR_FILTER_LOWPASS_200KHZ, //DCTM_AMSR_FILTER_BYPASS,     // DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    fTimeDataArray,
                                                                    useSrcClock, //true,  // source clock
                                                                    sampleFreq, //1.0e6, // Msr clock sample rate hz
                                                                    0.1, //MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,  //Additional connections
                                                                    progFundFreq );         //fequency
                                if( (measBool==false) && (pACInstrument->WasLastCaptureOverRanged()==true) )
                                     measBool = pACInstrument->GetDUTMeasureArray(  DUT_SlotNum, DUT_ChanNum,  2, // x10 range2
                                                                    DCTM_AMSR_CONFIG_DIFF_NULL,  // DCTM_AMSR_CONFIG_DIFF DCTM_AMSR_CONFIG_DIFF_NULL
                                                                    DCTM_AMSR_FILTER_LOWPASS_200KHZ, //DCTM_AMSR_FILTER_BYPASS,     // DCTM_AMSR_FILTER_LOWPASS_200KHZ, // useFilter
                                                                    timeDataLen,
                                                                    fTimeDataArray,
                                                                    useSrcClock,  // source clock
                                                                    sampleFreq, //1.0e6, // Msr clock sample rate hz
                                                                    0.1, //MeasWaitReadingDelay,   // delay sec
                                                                    SYNCBUS_LINE_DISABLED,
                                                                    DCTM_CONNECTION_A_NUM,  //Additional connections
                                                                    progFundFreq );         //fequency

                                if(measBool==false) dlogF.printf("Fail: Meter Capture Over Range.\n");

                                rtnBool &= measBool;

                                // Post process the TimeArray
                                pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen  );

                                if( DebugACSrcBitMask&128) // Saving FFT data of every nulled AC Source is enabled
                                {
                                    char buf[200]="";
                                    if( connEnum == DCTM_ASRC_CONN_DIFF )
                                        snprintf(buf, sizeof(buf), "/tmp/ACSource_Spectrum_FreqDomain_S%iCh%iRng%iDiff%iKHz_fftNum%i_%s.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, int(progFundFreq/1000.0), fftIdx+1, zStartTestTimeStr );
                                    else
                                        snprintf(buf, sizeof(buf), "/tmp/ACSource_Spectrum_FreqDomain_S%iCh%iRng%iPseudo%iKHz_fftNum%i_%s.dat", Test_SlotNum, Test_ChanNum, parameterRangeNum, int(progFundFreq/1000.0), fftIdx+1, zStartTestTimeStr );
                                    pPlot->SaveData( (char*)buf, fFreqMagDataArray, freqDataLen );
                                }

                                // Copy array
                                for ( unsigned int binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                                {
                                    fFreqMagAvgDataArray[binFreqIdx][fftIdx] = fFreqMagDataArray[binFreqIdx]; 
                                }

                                // Check each time through the loop to determine if the user has pressed Reset
                                if( HasUserRequestedReset()==true ) break;
                            } // for(int fftIdx

                            // Average each frequency bin of every FFT capture together
                            for ( unsigned int  binFreqIdx = 0; binFreqIdx < freqDataLen; binFreqIdx++)
                            {
                                fFreqMagDataArray[binFreqIdx]= 0;
                                for(fftIdx = 0; fftIdx < fftAvgNum; fftIdx++ )
                                {
                                    fFreqMagDataArray[binFreqIdx] += fFreqMagAvgDataArray[binFreqIdx][fftIdx]; 
                                }

                                // average the bin
                                fFreqMagDataArray[binFreqIdx] /= fftAvgNum; 
                            }

                            // Update Averaged frequency data
                            pACInstrument->DSP( fFreqMagDataArray, fFreqPhaseDataArray, freqDataLen, true  );


                            double nullAmp = pACInstrument->GetAmplitude();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullAmp, FloatFormat, "nullMag",parameterRangeNum, 0.0, "Vp", -0.10, +0.10,"", "", 5);
                            double nullPhase = pACInstrument->GetPhase();
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(nullPhase, FloatFormat, "nullPhase", parameterRangeNum, 0.0, "rad", -2.0*M_PI, +2.0*M_PI, "","", 5);

                            double dbNull = 20 * log10( nullAmp/fundamentalAmp);
                            rtnBool &= pDlog->DataLogReadingAndBreakOnFail(dbNull, FloatFormat, "Null",parameterRangeNum, -60.0, "db", -200.0, -40.0,"", "", 3);


                            //--------------------
                            // (D) Compute Meas values
                            //--------------------
#if 0
                             if( UserSelected_FactoryTestMode==true  && false ) // disabled for readability
                             {
                                dlogF.printf( "  \tFactoryMode: [Null DSP] THD=%fdb, NoiseWide=%fVrms, NoiseAud=%fVrms, NoiseDensityAud=%fnVrms, SNR=%fdb, SINAD=%fdb, SFDR=%fdb\n",
                                               pACInstrument->GetTHD(), pACInstrument->GetWideNoise(), pACInstrument->GetAudioNoise(), 
                                               pACInstrument->GetAudioNoiseDensity()*1.0e9, pACInstrument->GetSNR(), pACInstrument->GetSINAD(), 
                                               pACInstrument->GetSFDR() );
                                dlogF.printf( "  \tFactoryMode: AudioNoiseBandwidth: LoFreq=%fhz, LoBin=%i, HiFreq=%fhz, HiBin=%i, WideNoiseBandwidth: LoFreq=%fhz, LoBin=%i, HiFreq=%fhz, HiBin=%i, binFreq%fhz\n",
                                               pACInstrument->GetAudioNoiseBWLoFreq(), pACInstrument->GetAudioNoiseBWLoBin(),
                                               pACInstrument->GetAudioNoiseBWHiFreq(), pACInstrument->GetAudioNoiseBWHiBin(), 
                                               pACInstrument->GetWideNoiseBWLoFreq(), pACInstrument->GetWideNoiseBWLoBin(),
                                               pACInstrument->GetWideNoiseBWHiFreq(), pACInstrument->GetWideNoiseBWHiBin(), 1.0/utp  ); 
                             }
#endif
//                            double thd               = pACInstrument->GetTHD() + dbNull;
                            double harmonicMags[numHarms] = {0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00,0.00};
                            pACInstrument->GetHarmonicMagnitudesArray( (double*)(&harmonicMags), numHarms ); 
//                            double harm1 = harmonicMags[0]; //Vp   note: 100 is scaling factor in GetHarmonicMagnitudesArray()
//                            double harm2 = harmonicMags[1]; //Vp   note: 100 is scaling factor in GetHarmonicMagnitudesArray()
//                            double harm3 = harmonicMags[2]; //Vp   note: 100 is scaling factor in GetHarmonicMagnitudesArray()
                        
                            double audioNoiseDensity = pACInstrument->GetAudioNoiseDensity(); // V/rhz
                            double audioNoise        = pACInstrument->GetAudioNoise(); // Vrms
                            double audioNoiseAweighted = pACInstrument->GetAudioNoiseAweighted();  // uVrms A Weighted                                                               // GetAudioNoiseAweighted
                            double wideNoise         = pACInstrument->GetWideNoise();  // Vrms
                            double fullNoise         = pACInstrument->GetFullNoise(); 

//                            double audioNoiseHarms = 1.0/sqrt(2.0)*pACInstrument->GetNoiseAndHarms(); // uVrms             
//                            double fullNoiseHarms = 1.0/sqrt(2.0)*pACInstrument->GetFullNoiseAndHarms(); // uVrms             
                            double thdn    = pACInstrument->GetTHDNoise() + dbNull;
                            double snr     = pACInstrument->GetSNR() - dbNull;
                            double fullsnr     = pACInstrument->GetFullSNR() - dbNull;
//                            double sinad   = pACInstrument->GetSINAD() - dbNull;
//                            double fullsinad   = pACInstrument->GetFullSINAD() - dbNull;
                            double maxSpurH = pACInstrument->GetHarmWindowMaxSpur();
                            int maxSpurBinH = pACInstrument->GetHarmWindowMaxSpurBin();
                            double maxSpurFreqH = (double)maxSpurBinH/utp;
                            double windowsfdr   = pACInstrument->GetHarmWindowSFDR() - dbNull;
//                            double fullsfdr   = pACInstrument->GetFullSFDR() - dbNull;

                            //--------
                            // (E) Datalog
                            //--------


                            // Dlog Parameter
#if (false)
                            // Define Parameter -------------------1-------------THD---------
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( harm1, FloatFormat, "harm1", 0, 0.0, "Vp", -1000.0e-6,+1000.0e-6, "","", 3);
                            rtnBool &= dlgBool;
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( harm2, FloatFormat, "harm2", 0, 0.0, "Vp", -1000.0e-6,+1000.0e-6, "","", 3);
                            rtnBool &= dlgBool;
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( harm3, FloatFormat, "harm3", 0, 0.0, "Vp", -1000.0e-6,+1000.0e-6, "","", 3);
                            rtnBool &= dlgBool;
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( thd, fundamentalAmp,/*ErrorsRSS*/6.0, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------5-------------SINAD---------
                            pDlog->DataLogReadingAndBreakOnFail( audioNoiseHarms, FloatFormat, "audionoiseharms", parameterRangeNum, 0.0, "Vrms", -1000.0e-6,+1000.0e-6, "","", 9);
                            rtnBool &= dlgBool;
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DSINAD1:DCTM_SPEC_CV_AS_DSINAD2), parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PSINAD1:DCTM_SPEC_CV_AS_PSINAD2), parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( sinad, fundamentalAmp, /*ErrorsRSS*/false, FloatFormat,2); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            if( Enable_Nyquist_SINAD_ACSource_Spectrum == true )  // SINAD to Nyquist
                            {
                                // Define Parameter -------------------5a-------------SINAD Nyquist---------
                                pDlog->DataLogReadingAndBreakOnFail( fullNoiseHarms, FloatFormat, "fullnoiseharms", parameterRangeNum, 0.0, "Vrms", -1000.0e-6,+1000.0e-6, "","", 8);
                                rtnBool &= dlgBool;
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DSINAD1F:DCTM_SPEC_CV_AS_DSINAD2F), parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PSINAD1F:DCTM_SPEC_CV_AS_PSINAD2F), parameterRangeNum, paramSufix,descriptPrefix ); 
                                // Dlog Parameter
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullsinad, fundamentalAmp, /*ErrorsRSS*/false, FloatFormat,2); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;
                            }
#endif


if( DebugACSrcBitMask&16 )  // Enable Dlog of Noise Parameters for Debug
{
                            //// Define Parameter -------------------2-------------Noise---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DNF, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PNF, parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;


                            // Define Parameter -------------------2a-------------Noise Wide---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DNW, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PNW, parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( wideNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------2b-------------Noise Audio---------
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( audioNoise, FloatFormat, "noise", 0, 0.0, "Vrms", -1.0, +1.0, "Non-A-Weighted Rms Noise","", 3); 
                            rtnBool &= dlgBool;
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( audioNoiseAweighted, FloatFormat, "noiseAW", 0, 0.0, "Vrms", -1.0, +1.0, "A-Weighted Rms Noise","", 3); 
                            rtnBool &= dlgBool;

                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DNA, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PNA, parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( audioNoise, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------2c-------------Noise Density Audio---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DNAD, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PNAD, parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( audioNoiseDensity, EngNotFormat, 5, DCV::DLOG_SCALE_AUTO); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            // Define Parameter -------------------3-------------THDN---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DTHDN, parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PTHDN, parameterRangeNum, paramSufix,descriptPrefix ); 
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( thdn, fundamentalAmp, /*ErrorsRSS*/3.0, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;
} // end if( DebugACSrcBitMask&16 ) 




                            // Define Parameter -------------------4-------------SNR---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DSNR1:DCTM_SPEC_CV_AS_DSNR2), parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PSNR1:DCTM_SPEC_CV_AS_PSNR2), parameterRangeNum, paramSufix,descriptPrefix );

                            // Create parameter identifier strings 
                            snprintf( paramDescription, sizeof(paramDescription),"audionoise" );
                            snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( audioNoise, FloatFormat, paramDescription, parameterRangeNum, 0.0, "Vrms", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                            rtnBool &= dlgBool;
                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( snr, fundamentalAmp, /*ErrorsRSS*/false, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            if( Enable_Nyquist_SNR_ACSource_Spectrum == true )
                            {
                                // Define Parameter -------------------4a-------------SNR Nyquist---------
                                if( connEnum==DCTM_ASRC_CONN_DIFF )
                                    pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DSNR1F:DCTM_SPEC_CV_AS_DSNR2F), parameterRangeNum, paramSufix,descriptPrefix );
                                else
                                    pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PSNR1F:DCTM_SPEC_CV_AS_PSNR2F), parameterRangeNum, paramSufix,descriptPrefix );

                                // Create parameter identifier strings 
                                snprintf( paramDescription, sizeof(paramDescription),"fullnoise" );
                                snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                                dlgBool = pDlog->DataLogReadingAndBreakOnFail( fullNoise, FloatFormat, paramDescription, parameterRangeNum, 0.0, "Vrms", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                                rtnBool &= dlgBool;
                                // Dlog Parameter
                                dlgBool = pDlog->DataLogParameterAndBreakOnFail( fullsnr, fundamentalAmp, /*ErrorsRSS*/false, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                                rtnBool &= dlgBool;
                            }

                            // Define Parameter -------------------6-------------SFDR---------
                            if( connEnum==DCTM_ASRC_CONN_DIFF )
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_DSFDR1:DCTM_SPEC_CV_AS_DSFDR2), parameterRangeNum, paramSufix,descriptPrefix );
                            else
                                pACSpecs->DefineParameter(pDlog, (freqNum==1?DCTM_SPEC_CV_AS_PSFDR1:DCTM_SPEC_CV_AS_PSFDR2), parameterRangeNum, paramSufix,descriptPrefix ); 

                            // Create parameter identifier strings 
                            snprintf( paramDescription, sizeof(paramDescription),"spur" );
                            snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxSpurH, FloatFormat, paramDescription, parameterRangeNum, 0.0, "Vp", -1000.0e-6,+1000.0e-6, readingDescription,"", 9);
                            rtnBool &= dlgBool;
                            // Create parameter identifier strings 
                            snprintf( paramDescription, sizeof(paramDescription),"bin" );
                            snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( (double)maxSpurBinH, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "bin", 0.0,(double)freqDataLen, readingDescription,"", 2);
                            rtnBool &= dlgBool;
                            // Create parameter identifier strings 
                            snprintf( paramDescription, sizeof(paramDescription),"freq" );
                            snprintf( readingDescription, sizeof(readingDescription),"%s,%s", paramDescription, pDlog->Parameter_Description.getSafeString() );
                            dlgBool = pDlog->DataLogReadingAndBreakOnFail( maxSpurFreqH, EngNotFormat, paramDescription, parameterRangeNum, 0.0, "Hz", 0.0,sampleFreq/2.0, readingDescription,"", 2);
                            rtnBool &= dlgBool;

                            // Dlog Parameter
                            dlgBool = pDlog->DataLogParameterAndBreakOnFail( windowsfdr, fundamentalAmp, /*ErrorsRSS*/false, FloatFormat, 5); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                            rtnBool &= dlgBool;

                            pDlog->BreakWhenSelected( "DSP Measurement Made with DUT Null Meter" );




                            if( UseTestTool==true && UserSelected_FactoryTestMode==true ) dlogF.printf("\n");

                            // Plot and Report
                            //pACInstrument->PlotFFT( plotBool, plotBool, plotBool, plotBool, plotBool, plotBool, (fullDescription+"**Null**").getSafeString() ); //"ACSrc_Spectrum" );
                            pACInstrument->PlotFFT( plotBool, plotBool, false, plotBool, plotBool, false, (fullDescription+"**Null**").getSafeString() ); //"Determine_ACSrc_Spectrum" );
                            reportFileName = "";
                            reportFileName.concatSprintf( "%s_Null.txt", fileNameBase.getSafeString() );
                            pACInstrument->ReportDSP( reportBool, PlotAndReport_Verbose , reportFileName.getSafeString() ); //"/tmp/Report_ACSrc_Spectrum.txt" );

                            // Set test source amplitude back to zero to instrument driver error and prevent hot switching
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

							pDctmDriver->WaitmSec(10);
                            // Stop Sources
                            isOK &= pACInstrument->StopDUTSource();
                            isOK &= pACInstrument->StopTestSource();
							pDctmDriver->WaitWithSlotWrite(1000 * 10, Test_SlotNum);

                            // Check each time through the loop to determine if the user has pressed Reset
                            if( HasUserRequestedReset()==true ) break;
                        } // freqNum

                        // Check each time through the loop to determine if the user has pressed Reset
                        if( HasUserRequestedReset()==true ) break;
                    } // for connEnum

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                }// for parameterRangeNum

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


bool dctm_cal::ACSource_CMRR()
{
    DiagCriteriaFlt dlogF;
    DiagCriteriaFlt dlogI;
    bool rtnBool = true;  // AND the dlogBool result with this for each parameter
    bool dlgBool = false; // true=pass from dlogF or dlogI between function
//    bool passBool = false; // pass/fail test result
    int parameterRangeNum = 1;
//    int parameterRangeMax = 4;
    EV_String rangeString = "";
//    double ACSourceRanges[4] = {0.6875, 1.375, 2.75, 5.5};
    double m1,m2,m3,m4,m5,m6; //,testVoltage;
    int cmrrcode=0;
    double cmrr;
	unsigned int thctl_slot = (Test_SlotNum < 32) ? 30 : 62;

    unsigned long long HPMeterToAbus12 =
    DCTM_CONN_RELAY_BRD_AB1_HPMH    |
    DCTM_CONN_RELAY_BRD_AB2_HPML    |
    DCTM_CONN_RELAY_BRD_3458A_FH    |
    DCTM_CONN_RELAY_BRD_3458A_FL    ;
    unsigned long long HPMeterToAbus34 =
    DCTM_CONN_RELAY_BRD_AB3_HPMH    |
    DCTM_CONN_RELAY_BRD_AB4_HPML    |
    DCTM_CONN_RELAY_BRD_3458A_FH    |
    DCTM_CONN_RELAY_BRD_3458A_FL    ;
    unsigned long long ACSourceToAbus12 =
    DCTM_AC_CONN_FL_AB24            |
    DCTM_AC_CONN_FH_AB13            |
    DCTM_AC_CONN_BRD_AB1            |
    DCTM_AC_CONN_BRD_AB2            ;

    unsigned long long ACSourceToAbus34 =
    DCTM_AC_CONN_FL_AB24            |
    DCTM_AC_CONN_FH_AB13            |
    DCTM_AC_CONN_BRD_AB3            |
    DCTM_AC_CONN_BRD_AB4            ;

    unsigned long long ACSourceToDUTHclb =
    DCTM_AC_CONN_FL_FLB            |
    DCTM_AC_CONN_FH_FHB;           


    // Perform the test on Test_Slot and Test_Chan if test is selected
    pDlog->DefineTest( "ACSource_CMRR", "123456-001", Test_SlotNum, Test_ChanNum, "_CHX", "_CH" );

    // Only execute selected tests 
    if( (IsUserSelectedTest()==true) /*&& ConnectionMode==DCTM_DCV_CONNECTION_MODE_ONBOARD*/ )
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
        // Check that the ACTM Rider Board is Present
        if( IsActmPresent==true )
        {
            // Test all Ranges
            for( DCTM_ASRC_RANGE rangeEnum=DCTM_ASRC_RANGE_11V; rangeEnum>=DCTM_ASRC_RANGE_1_375V; rangeEnum = DCTM_ASRC_RANGE(rangeEnum - 1) )
            {
                pDctmDriver->SetDefault(Test_SlotNum,Test_ChanNum);

                parameterRangeNum=(int)rangeEnum+1;
                rangeString = "";
                rangeString.concatSprintf( "Range%d", parameterRangeNum );

                // Only execute selected ranges
                if( IsUserSelectedRange( parameterRangeNum )==false ) continue;
                // Test all output connections 
                for( DCTM_ASRC_CONN connEnum = DCTM_ASRC_CONN_DIFF; connEnum<DCTM_ASRC_CONN_NUM; connEnum = DCTM_ASRC_CONN(connEnum+1) )
                {
                    // Only execute selected connections
                    if( Selected_ConnNum!=0  && (int)connEnum+1!=Selected_ConnNum ) continue;

                    // Create parameter identifier strings
                    char paramSufix[100];
                    char descriptPrefix[100];
                    FillACSourceParameterStrings( paramSufix, descriptPrefix, DCTM_ASRC_FREQ_NUM, 0, (int)DCTM_ASRC_AMPL_NUM, DCTM_ASRC_DIRECTION_NUM, DCTM_ASRC_NOTCH_NUM, connEnum  );
                    //sprintf( paramSufix, "_%i",  (int)connEnum);
                    //sprintf( descriptPrefix, "Out%i,", (int)connEnum);

                    // Define Parameter -------------------1---------------CMRR Code-------                    
                    if( connEnum==DCTM_ASRC_CONN_DIFF)//Diff mode
                    {
                        pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_DIFF);
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCR, parameterRangeNum, paramSufix,descriptPrefix );
                    }
                    else //Pseudo mode
                    {
                        pDctmDriver->SetACSrcConfiguration (Test_SlotNum,Test_ChanNum, DCTM_ASRC_CONFIG_PSEUDO_DIFF);
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCR, parameterRangeNum, paramSufix,descriptPrefix );
                    }
                    //*******************************************************  
                    //*********       Perform the Test Sequence  ************
                    //*******************************************************                           
                    //Connect the Source output across the HP3458A                                                        

                    switch ( ConnectionMode ) 
                    {
                        case BACKPLANE_MODE:
                        case BACKPLANEHCLB_MODE:
                            pConnections->connect_hclb_ACMeasureBus(Test_SlotNum,Test_ChanNum);
							// TODO Solve in /vobs/src/diags/x_series/dctm/test_methods/dctm_dcv_connections.cxx
                            pConnections->ConnectHclbACDvm(Test_SlotNum,Test_ChanNum,DCTM_CONNECT_DVM_AC_DIFF);
                            pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToDUTHclb);
                            break;
                        case ONBOARD_MODE:
                        default:
                            if(Test_ChanNum <3)
                            {
								if (!g_sysPhx) {
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus12);
								} else 
								{
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus12 & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus12);
                            }
                            else
                            {
								if (!g_sysPhx) {
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus34);
								} else 
								{
									pDctmDriver->ConnectDC(Test_SlotNum,Test_ChanNum,HPMeterToAbus34 & ~(DCTM_CONN_RELAY_BRD_3458A_FH | DCTM_CONN_RELAY_BRD_3458A_FL));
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
                                pDctmDriver->ConnectAC(Test_SlotNum,Test_ChanNum,ACSourceToAbus34);
                            }
                            break;
                    }


                    pDctmDriver->SetACSrcRange (Test_SlotNum,Test_ChanNum,ACSrcRngMaxV[parameterRangeNum]*0.9);

                    //setup Hp3458A to read DC 0.10 volt range;
#if 0 //Remove all direct references to the HP3458 meter 
                    pMeterManDriver->Configure3458AVoltageDC( METER_BOX_GPIB_ADDR,0.100, false, 1, 9 );  // 0.10V range, don't reset, 100 NPLC,display digits
#endif
					Set_Meter_Config_Voltage_DC(0.100, false, 1, 9);

					pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
                    pDctmDriver->SetACSrcFundamental(Test_SlotNum, Test_ChanNum, 1e3, 0.0, 0.0, 0.0);
                    pDctmDriver->StartACSrc(Test_SlotNum, Test_ChanNum );
					pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
                    //perform the Test
                    if( ProgramMode== CAL_MODE )
                    {
                        // Define Parameter -------------------1---------------CMRR Code-------                    
                        if( connEnum==DCTM_ASRC_CONN_DIFF )
                            pDlog->DefineParameter( (char*)"AS_DCRF",0, 0x8000, (char*)"code",between, 0x000F, 0xFFF0, (char*)"CF,Reject,ComMode,Diff,ACSrc", (char*)"");
                        else
                            pDlog->DefineParameter( (char*)"AS_PCRF",0, 0x8000, (char*)"code",between, 0x000F, 0xFFF0, (char*)"CF,Reject,ComMode,Pseudo,ACSrc", (char*)"");

                        //get slope at min CMRR Code
                        pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR,(unsigned short)0);
                        pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,-10.0);
						pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        m1=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						//g_dcv_meter->make_meter_measurement(m1);
						m1 = DMMDIAG.Measure(Dmm_Pin, m1);

                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m1, FloatFormat, "meas1", parameterRangeNum, 0.0, "V", -0.12, +0.12, "CMRR DAC Code = 0X000, CMV = -10V","", 4);
                        pDlog->BreakWhenSelected( "CMRR CAL DAC Code Set to 0X000. CM DAC Set to -10V. HP Read m1 = %.8fV",m1 );

                        pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,10.0);
						pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        m2=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						//g_dcv_meter->make_meter_measurement(m2);
						m2 = DMMDIAG.Measure(Dmm_Pin, m2);
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m2, FloatFormat, "meas2", parameterRangeNum, 0.0, "V", -0.12, +0.12, "CMRR DAC Code = 0X000, CMV = +10V","", 4);
                        pDlog->BreakWhenSelected( "CMRR CAL DAC Code Set to 0X000. CM DAC Set to 10V. HP Read m2 = %.8fV",m2 );

                        //get slope at max CMRR Code

                        pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR,(unsigned short)4095);
                        pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,-10.0);                        
						pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        m3=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						//g_dcv_meter->make_meter_measurement(m3);
						m3 = DMMDIAG.Measure(Dmm_Pin, m3);
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m3, FloatFormat, "meas3", parameterRangeNum, 0.0, "V", -0.12, +0.12, "CMRR DAC Code = 0XFFF, CMV = -10V","", 4);
                        pDlog->BreakWhenSelected( "CMRR CAL DAC Code Set to 0XFFF. CM DAC Set to -10V. HP Read m3 = %.8fV",m3 );

                        pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,10.0);
						pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                        m4=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
						//g_dcv_meter->make_meter_measurement(m4);
						m4 = DMMDIAG.Measure(Dmm_Pin, m4);
                        rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m4, FloatFormat, "meas4", parameterRangeNum, 0.0, "V", -0.12, +0.12, "CMRR DAC Code = 0XFFF, CMV = +10V","", 4);
                        //Calcaluate CMRR Code That Gives Slope = 0
                        cmrrcode = int( ((m1-m2)/((m1-m2)-(m3-m4))) * 4096.0 );
                        pDlog->BreakWhenSelected( "CMRR CAL DAC Code Set to 0XFFF. CM DAC Set to 10V. HP Read m4 = %.8fV\n Calculated CMRR Code= %d\n Calculation = int((m1-m2)/(((m1-m2)-(m3-m4))/4096))", m4, cmrrcode );

                        if (cmrrcode < 0)
                             cmrrcode = 0;

                        if (cmrrcode > 4096)
                             cmrrcode =4096;

                        pDctmDriver->SetACSrcDAC (Test_SlotNum,Test_ChanNum, DCTM_ASRC_DAC_CMRR,cmrrcode);

                        // Need to datalog as an integer for Cpk purposes
                        dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrrcode, HexFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                        rtnBool &= dlgBool;
                        // Save Offset Cal Factor
                        pDctmCalibration->SetACSrcCMRRCode(Test_ChanNum, rangeEnum, connEnum, cmrrcode);
                    }//End of Cal mode

                    // Define Parameter -------------------2---------------CMRR Error-------                    
                    // Dlog the CMRR Error
                    if( connEnum==DCTM_ASRC_CONN_DIFF)//Diff mode
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_DCR, parameterRangeNum, paramSufix,descriptPrefix );
                    else //Pseudo mode
                        pACSpecs->DefineParameter(pDlog, DCTM_SPEC_CV_AS_PCR, parameterRangeNum, paramSufix,descriptPrefix );

                    //verify Cmrr cal
                    //pDctmDriver->SetDebug(DCTM_DEBUG_ON);
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,-10.0);
                    pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
					pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m5=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m5);
					m5 = DMMDIAG.Measure(Dmm_Pin, m5);

                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m5, FloatFormat, "CMV1", parameterRangeNum, 0.0, "V", -0.12, +0.12, "Verify CMRR, CMV = -10V","", 4);

                    pDlog->BreakWhenSelected( "Verify CMRR. CM1 = -10V. HP Read = %.8fV",m5 );

                    //pDctmDriver->SetDebug(DCTM_DEBUG_ON);
                    pDctmDriver->SetACSrcOffset (Test_SlotNum,Test_ChanNum,10.0);
                    pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
					pDctmDriver->WaitWithSlotWrite(1000* 10, Test_SlotNum);
#if 0 //Remove all direct references to the HP3458 meter 
                    m6=pMeterManDriver->Measure3458A(METER_BOX_GPIB_ADDR);
#endif
					//g_dcv_meter->make_meter_measurement(m6);
					m6 = DMMDIAG.Measure(Dmm_Pin, m6);
                    rtnBool &= pDlog->DataLogReadingAndBreakOnFail( m6, FloatFormat, "CMV2", parameterRangeNum, 0.0, "V", -0.12, +0.12, "Verify CMRR, CMV = +10V","", 4);

                    cmrr  = (((m5-m6)/20.0)*1.0e6);

                    // Dlog the CMRR Error
                    dlgBool = pDlog->DataLogParameterAndBreakOnFail( cmrr, FloatFormat, 4); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
                    rtnBool &= dlgBool;

                    pDlog->BreakWhenSelected( "Verify CMRR. CMV2 = +10V. HP Read = %.8fV\n  Error =%f . Error Calculation =(((CMV1-CMV2)/20.0)*1.0e6)", m6, cmrr );

                    //ReadRegister (UINT slot, UINT pin, unsigned short address, unsigned short* value)
                    //unsigned short regValue;
                    //pDctmDriver->ReadRegister( Test_SlotNum, Test_ChanNum, (unsigned short)0x18B, &regValue );
                    //dlogF.printf( " slot=%d, pin=%d, CMRR code=%04X\n", Test_SlotNum, Test_ChanNum, regValue);


                    // Stop the source
                    pDctmDriver->StopACSrc(Test_SlotNum, Test_ChanNum);   

                    // Check each time through the loop to determine if the user has pressed Reset
                    if( HasUserRequestedReset()==true ) break;
                } // for connEnum

                // Check each time through the loop to determine if the user has pressed Reset
                if( HasUserRequestedReset()==true ) break;
            }// for parameterRangeNum
        } // if IsActmPresent
        else
        {
            dlogF.printf( "%s Not Tested: ACTM Rider Board Not Present.", Test_Name.getSafeString() );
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

        // Return the Board to the Init Condition and remove all AC and DC connections
        if ( ConnectionMode == BACKPLANEHCLB_MODE )
            pConnections->disconnect_hclb_AllBus();
        pACInstrument->SetDefault( Test_SlotNum, Test_SlotNum );



        pDlog->DataLogTestEnd(rtnBool);

    } // end if( IsUserSelectedTest() )
    return( rtnBool );
} // dctm_cal::ACSource_CMRR()










void dctm_cal::FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, 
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
    char notchPrefix[DCTM_ASRC_NOTCH_NUM+1][15] =   { "Notch1Hhz,", "Notch10Khz,", ""};  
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

void dctm_cal::FillACSourceParameterStrings( char* paramSufix, char* descriptPrefix, 
                                             int freqNum, 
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
    char notchPrefix[DCTM_ASRC_NOTCH_NUM+1][15] =   { "Notch1Hhz,", "Notch10Khz,", ""};  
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
    char freqPrefix[ACSRC_MAX_NUM_FREQS+1][10] = {  "0.01Khz,", 
                                                "1Khz,",    "3Khz,",    "7Khz,",    "10Khz,",   "15Khz,", 
                                                "20Khz,",   "25Khz,",    "30Khz,",    "35Khz,",   "40Khz,",
                                                "42Khz,",    "44Khz,",    "46Khz,",    "48Khz,",   "50Khz,", 
                                                "?Khz,",    "?Khz,",     "?Khz,",     "?Khz,",    "?Khz,",
                                                "?Khz,",    "?Khz,",     "?Khz,",     "?Khz,"  }; // TODO: populate from ACSrcFrequences array

    char freqSufix[ACSRC_MAX_NUM_FREQS+1][3]   = {  "0", 
                                                "1", "2", "3", "4", "5", 
                                                "6", "7", "8", "9", "10",
                                                "11", "12", "13", "14", "15",
                                                "16", "17", "18", "19", "20",
                                                "21", "22", "23", "24"   };

    sprintf( paramSufix, "_%s%s%s%s%s%s",  connSufix[(int)connEnum], notchSufix[(int)notchEnum], directSufix[(int)directEnum], amplSufix[(int)amplEnum], harmSufix[harmNum], freqSufix[freqNum] );
    sprintf( descriptPrefix, "%s%s%s%s%s%s", freqPrefix[freqNum] , harmPrefix[harmNum], amplPrefix[(int)amplEnum], directPrefix[(int)directEnum], notchPrefix[(int)notchEnum], connPrefix[(int)connEnum]  );
}


