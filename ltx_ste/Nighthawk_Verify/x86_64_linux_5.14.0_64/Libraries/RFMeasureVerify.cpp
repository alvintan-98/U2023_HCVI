#include "RFMeasureVerify.h"
#include "RFTrace.h"
#include "rf_generator.h"
#include "RFCommon.h"


extern RFS::GENERATOR* RFGen;

// RF Variables Initialization
static float AlbConnectTime = 100.0e-3;

    BoolS RFMeasureAccuracy( PinML &msrPins, PinML &srcPins,  const StringS &measSpecFile, IntS specNum, IntS rfNum, IntS lvlNum, IntS ifNum, BoolS EnablePlots, FloatS2D &rfInCableCalfactors, FloatS (*fp_getGenToRFPinCalfactor)(PinML &measPin) )
    {
        BoolS boolRtn = true;

        ////////////////////
        // Open Autocal
        ////////////////////
        bool  autoCalLoadboardOpened = false;
        RFAutoCalTypeS lbType = RF.GetAutoCalLoadBoardType();
        RFAutoCalStatusS LBStatus = RF.OpenAutoCalLoadBoard(false);
        if( LBStatus != RF_AUTOCAL_OK )
        {
            printf("-------------------------------------------------------\n");
            printf("-----                                             -----\n");
            printf("----- REQUIRES RF32 AUTOCAL LOAD BOARD TO RUN     -----\n");
            printf("-----                                             -----\n");
            printf("-------------------------------------------------------\n");
            autoCalLoadboardOpened = false;
            DLOG.Text( "RF32 Loadboard Not Open\n" );
           //ERR.ReportError(ERR_INTERNAL, "REQUIRES AUTOCAL LOAD BOARD TO RUN");
        }
        else
        {
            // open loadboard
            autoCalLoadboardOpened = true;
            DLOG.Text( "RF32 Loadboard Open\n" );
        }
        

        ///////////////////////
        // RFInCableCalfactors 
        ///////////////////////
        // expecting FloatS2D rfInCableCalfactors(2,1000) to be passed in to function
        
        ////////////////////
        // Get Measure Spec
        ////////////////////

        MeasSpecList measSpecList;
        boolRtn &= GetNHMeasureSpec( measSpecFile, measSpecList );     
        APP_TRACE( "measSpecList.size()", measSpecList.size() )
        if( boolRtn==false)
        {
            IntS specSize = measSpecList.size();
            ERR.ReportError(ERR_INTERNAL, "Measure Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
        }
        ////////////////////
        // Measure Accuracy
        ////////////////////
        
        // Loop through Spec List
        for( IntS specIndex=0; specIndex<measSpecList.size(); ++specIndex )
        {
            // Skip all but selected SpecNum
            if( specNum!=0  && specNum!=specIndex+1 )
            {
                APP_TRACE( "Skipping specIndex", specIndex )
                continue;
            }
            APP_TRACE( "specIndex", specIndex )
            MeasSpecStruct measSpecStruct = measSpecList[specIndex];

            ////////////////////////////////////////////////////////////////////////
            // Get the RFFrequencies, RFLevels and IFFrequencies and decode MeasSpec
            ////////////////////////////////////////////////////////////////////////
 
            FloatS1D rfFreqsS1D;  
            IntS numRFFreqs = GetRFFreqs( measSpecStruct, rfFreqsS1D );
            APP_TRACE( "rfFreqsS1D", rfFreqsS1D )

            FloatS1D rfLevelsS1D; 
            IntS numRFLevels = GetRFLevels( measSpecStruct, rfLevelsS1D );
            APP_TRACE( "rfLevelsS1D", rfLevelsS1D )

            FloatS1D ifFreqsS1D;
            IntS numIFFreqs = GetIFFreqs( measSpecStruct, ifFreqsS1D );
            APP_TRACE( "ifFreqsS1D", ifFreqsS1D )
            
            IntS digSamples = measSpecStruct.digSamples;
            FloatS digRate = measSpecStruct.digRate;
            DSPFilterTypeS digFltType = DSP_FILTER_BYPASS;
            switch( measSpecStruct.digFltType)
            {
                case 'B': digFltType = DSP_FILTER_BYPASS; break;      // < All instruments
                case 'L': digFltType = DSP_FILTER_LOW_PASS; break;    // < HR & HSB (AWG) - Resolves to fixed filter using freq from SetFilter()
                case 'P': digFltType = DSP_FILTER_BANDPASS; break;    // < HR (AWG)       - Corresponds to a single fixed filter
                case 'N': digFltType = DSP_FILTER_NOISE; break;       // < HR (AWG/DIG)   - Corresponds to a single fixed filter
                case 'R': digFltType = DSP_FILTER_BAND_REJECT; break; // < HR (DIG)       - Resolves to fixed filter using freq from SetFilter()
                default:  digFltType = DSP_FILTER_BYPASS; break;
            }
            APP_TRACE( "digFltType", digFltType )

            FloatS digFltFreq = measSpecStruct.digFltFreq; 
            RFPrecisionS digPrecision = RF_HIGH_PRECISION;
            if( measSpecStruct.digPrecision == 'L')
            {
                digPrecision = RF_LOW_PRECISION;
            }
            APP_TRACE( "digPrecision", digPrecision )

            FloatS digAvgs = measSpecStruct.digAvgs;
            RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
            if( measSpecStruct.digAvgMode == 'P')
            {
                digAvgMode = RF_AVERAGE_POWER;
            }
            APP_TRACE( "digAvgMode", digAvgMode )

            IntS  digLoops = measSpecStruct.digLoops;
            BoolS digLowSample = measSpecStruct.digLowSample;
            BoolS digSyncDDC = measSpecStruct.digSyncDDC;
            BoolS digUTPSync = measSpecStruct.digUTPSync;
            RFMeasureModeS msrRfMode = RF_SCALAR;
            switch( measSpecStruct.msrRfMode)
            {
                case 'B': msrRfMode = RF_SCALAR; break;      
                case 'L': msrRfMode = RF_INCIDENT; break;    
                case 'P': msrRfMode = RF_REFLECTED; break;   
                case 'N': msrRfMode = RF_LOOPBACK; break;    
                default:  msrRfMode = RF_SCALAR; break;
            }
            APP_TRACE( "msrRfMode", msrRfMode )

            RFFilterTypeS msrIfFltType = RF_FILTER_NONE;
            switch( measSpecStruct.msrIfFltType)
            {
                case 'P': msrIfFltType = RF_FILTER_BAND_PASS; break;
                case 'L': msrIfFltType = RF_FILTER_LOW_PASS; break;
                default: msrIfFltType = RF_FILTER_NONE; break;
            }
            APP_TRACE( "msrIfFltType", msrIfFltType )

            FloatS msrIfFltFreq = measSpecStruct.msrIfFltFreq; 
            FloatS  msrIfDplxFreq = measSpecStruct.msrIfDplxFreq;
            RFPerformanceS msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY;
            switch( measSpecStruct.msrPerformMode)
            {
                case 'L': msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY; break; //< High linearity, best for tones and narrow bandwidth modulation standards
                case 'S': msrPerformMode = RF_PERFORMANCE_HIGH_SNR; break;       //< High signal-to-noise ratio, best for wide bandwidth modulation standards
                default: msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY; break;
            }
            APP_TRACE( "msrPerformMode", msrPerformMode )

            RFSyncModeS msrSyncMode = RF_SYNC_MODE_SYNCHRONOUS;
            if( measSpecStruct.msrSyncMode == 'A')
            {
                msrSyncMode = RF_SYNC_MODE_ASYNCHRONOUS;
            }
            APP_TRACE( "msrSyncMode", msrSyncMode )

            IntS msrRfHarm = measSpecStruct.msrRfHarm; 
            APP_TRACE( "msrRfHarm", msrRfHarm )

            /////////////////////
            // Setup for Plotting
            /////////////////////
#if NH_PLOT
            APP_TRACE( "Setup for Plotting - Started", "" )

            IntS plotRfNum  = numRFFreqs;  if( rfNum!=0 )  plotRfNum=rfNum;
            IntS plotLvlNum = numRFLevels; if( lvlNum!=0 ) plotLvlNum=lvlNum;
            IntS plotIfNum  = numIFFreqs;  if( ifNum!=0 )  plotIfNum=ifNum;
            GNUPlotSV plotR( StringS("MeasAcc_RF_PlotFile_Spec")+specIndex.GetText()+StringS("_LV")+plotLvlNum.GetText()+StringS("_IF")+plotIfNum.GetText(), 
                             StringS("Spec")+(specIndex+1).GetText()+StringS(" - Meas Accuracy - RF Frequencies (")
                             +FloatS(measSpecStruct.msrRfFreqMin).GetText()+StringS("Hz to ")+FloatS(measSpecStruct.msrRfFreqMax).GetText()+StringS("Hz by ")+FloatS(measSpecStruct.msrRfFreqStep).GetText()+StringS("Hz) ")
                             +StringS(" LV")+plotLvlNum.GetText()+StringS("(")+((FloatS)rfLevelsS1D[plotLvlNum-1]).GetText()+StringS("dBm)")
                             +StringS(" IF")+plotIfNum.GetText()+StringS("(")+((FloatS)ifFreqsS1D[plotIfNum-1]).GetText()+StringS("Hz)") 
                             );
            FloatS rIncrement = measSpecStruct.msrRfFreqStep;

            GNUPlotSV plotL( StringS("MeasAcc_Lvl_PlotFile_Spec")+specIndex.GetText()+StringS("_RF")+plotRfNum.GetText()+StringS("_IF")+plotIfNum.GetText(), 
                             StringS("Spec")+(specIndex+1).GetText()+StringS(" - Meas Accuracy - RF Levels (")
                             +FloatS(measSpecStruct.msrLvlMin).GetText()+StringS("dBm to ")+FloatS(measSpecStruct.msrLvlMax).GetText()+StringS("dBm by ")+FloatS(measSpecStruct.msrLvlStep).GetText()+StringS("dB) ")                             
                             +StringS(" at RF")+plotRfNum.GetText()+StringS("(")+((FloatS)rfFreqsS1D[plotRfNum-1]).GetText()+StringS("Hz)")
                             +StringS(" IF")+plotIfNum.GetText()+StringS("(")+((FloatS)ifFreqsS1D[plotIfNum-1]).GetText()+StringS("Hz)") 
                             );
            FloatS lIncrement = measSpecStruct.msrLvlStep;
            
            GNUPlotSV plotI( StringS("MeasAcc_IF_PlotFile_Spec")+specIndex.GetText()+StringS("_RF")+plotRfNum.GetText()+StringS("_LV")+plotLvlNum.GetText(), 
                             StringS("Spec")+(specIndex+1).GetText()+StringS(" - Meas Accuracy - IF Frequencies (")
                             +FloatS(measSpecStruct.msrIfFreqMin).GetText()+StringS("Hz to ")+FloatS(measSpecStruct.msrIfFreqMax).GetText()+StringS("Hz by ")+FloatS(measSpecStruct.msrIfFreqStep).GetText()+StringS("Hz) ")
                             +StringS(" at RF")+plotRfNum.GetText()+StringS("(")+((FloatS)rfFreqsS1D[plotRfNum-1]).GetText()+StringS("Hz)")
                             +StringS(" LV")+plotLvlNum.GetText()+StringS("(")+((FloatS)rfLevelsS1D[plotLvlNum-1]).GetText()+StringS("dBm)") 
                             );
            FloatS iIncrement = measSpecStruct.msrIfFreqStep;

            GNUPlotSV plotT("TimeDomainPlotFile", "Time Domain");
            GNUPlotSV plotF("FreqDomainPlotFile", "Freq Domain");
            plotR.SetPersist();
            plotL.SetPersist();
            plotI.SetPersist();
            plotT.SetPersist();
            plotF.SetPersist();

            plotR.SetGrid(true);
            plotL.SetGrid(true);
            plotI.SetGrid(true);
            plotT.SetGrid(true);
            plotF.SetGrid(true);

            FloatS1D plotRFFreqsData( numRFFreqs);
            FloatS1D plotRFLevelsData( numRFLevels);
            FloatS1D plotIFFreqsData( numIFFreqs);

            BoolS limitsPlotted = false;

            APP_TRACE( "Setup for Plotting - Done", "" )
#endif
            // Measure the Actual RFGenerator levels for all measSpec RF frequencies and levels
            FloatS ifFreq = ifFreqsS1D[0];
            FloatS2D measuredRFGenLevelsS2D = MeasureRFGenLevels( rfFreqsS1D, rfNum, rfLevelsS1D, lvlNum, msrPins[0], digSamples, digRate, ifFreq );
            APP_TRACE( "measuredRFGenLevelsS2D)", measuredRFGenLevelsS2D )
        
            ////////////////////
            // Loop through Pins
            ////////////////////
            for( IntS pinIndex=0; pinIndex<msrPins.GetNumPins(); ++pinIndex)
            {
                APP_TRACE( "pinIndex", pinIndex )

                PinM msrPin = msrPins[pinIndex];
                PinM srcPin = srcPins[pinIndex];

                // Define RF Setups
                RF.DefineSetup("SetupMsr", srcPin, RF_SOURCE_CW);;
                RF.DefineSetup("SetupMsr", msrPin, RF_MEASURE);
                RF.ResolveSetup("SetupMsr");
                if( RFDIAG.GetSetupResolved()==false ) 
                    ERR.ReportError(ERR_INTERNAL, "RF Measure Setup did not resolve.", UTL_VOID, SITE_1, msrPin);
                RF.SelectSetup( "SetupMsr" );

                // Connect RFGen to RFPin for Accuracy
                RF.ConnectAutoCalLoadBoard( msrPin, RF_AUTOCAL_EXTERNAL_SOURCE);  // TODO: does driver locate the correct ports on ALB?
     
                //////////////////////////////
                // Loop through RF frequencies
                //////////////////////////////
                for( IntS rfFreqIndex = 0; rfFreqIndex<numRFFreqs; ++rfFreqIndex )
                { 
                    // Skip all but selected rfNum
                    if( rfNum!=0  && rfNum!=rfFreqIndex+1 )
                    {
                        APP_TRACE( "Skipping rfFreqIndex", rfFreqIndex )
                        continue;
                    }                
                    APP_TRACE( "rfFreqIndex", rfFreqIndex )
                    APP_TRACE( "rfFreqsS1D[rfFreqIndex]", rfFreqsS1D[rfFreqIndex] )
                    FloatS msrRfFreq = rfFreqsS1D[rfFreqIndex];

                    //////////////////////
                    // Loop through levels
                    //////////////////////
                    for( IntS rfLevelIndex = 0; rfLevelIndex<numRFLevels; ++rfLevelIndex )
                    {
                        // Skip all but selected lvlNum
                        if( lvlNum!=0  && lvlNum!=rfLevelIndex+1 )
                        {
                            APP_TRACE( "Skipping rfLevelIndex", rfLevelIndex )
                            continue;
                        }
                        APP_TRACE( "rfLevelIndex", rfLevelIndex )
                        APP_TRACE( "rfLevelsS1D[rfLevelIndex]", rfLevelsS1D[rfLevelIndex] )
                        FloatS msrRfLevel = rfLevelsS1D[rfLevelIndex];
                        
                        // Set Source to ideal RF level and frequency
                        APP_TRACE( "SetSource", 0 )
                        if( !SYS.TesterSimulated() )
                        {
                            // SetSource to rfFreqsS1D[rfFreqIndex] rfLevelsS1D[rfLevelIndex]
                            RFGen->SetFrequencyAndLevel(rfFreqsS1D[rfFreqIndex], rfLevelsS1D[rfLevelIndex]+10.0/*10dB pad*/ );
                        }

                        //////////////////////////////
                        // Loop through IF frequencies
                        //////////////////////////////
                        for( IntS ifFreqIndex=0; ifFreqIndex<numIFFreqs; ++ifFreqIndex)
                        {
                            // Skip all but selected ifNum
                            if( ifNum!=0  && ifNum!=ifFreqIndex+1 )
                            {
                                APP_TRACE( "Skipping ifFreqIndex", ifFreqIndex )
                                continue;
                            }
                            APP_TRACE( "ifFreqIndex", ifFreqIndex )
                            APP_TRACE( "ifFreqsS1D[ifFreqIndex]", ifFreqsS1D[ifFreqIndex] )
                            FloatS msrIfFreq =  ifFreqsS1D[ifFreqIndex];
                                
                                // Set Digitizer
                                APP_TRACE( "", 0 )
                                APP_TRACE( "msrPin", msrPin )
                                APP_TRACE( "digRate", digRate )
                                APP_TRACE( "digSamples", digSamples )
                                APP_TRACE( "digFltType", digFltType )
                                APP_TRACE( "digFltFreq", digFltFreq )
                                APP_TRACE( "digPrecision", digPrecision )
                                APP_TRACE( "digAvgs", digAvgs )
                                APP_TRACE( "digAvgMode", digAvgMode )
                                APP_TRACE( "digLoops", digLoops )
                                APP_TRACE( "digLowSample", digLowSample )
                                APP_TRACE( "digSyncDDC", digSyncDDC )
                                APP_TRACE( "digUTPSync", digUTPSync )
                                APP_TRACE( "RF.SetDigitizer", 0 )
                                RF.SetDigitizer( msrPin, digRate, digSamples, digFltType, digFltFreq, digPrecision, digAvgs, digAvgMode, digLoops, digLowSample, digSyncDDC, digUTPSync);
                                 
                                // Set MeasureFloatM 
                                FloatM msrRfLevelM = msrRfLevel;
                                FloatM msrRfFreqM = msrRfFreq;
                                FloatM msrIfFreqM = msrIfFreq;
                                FloatM msrIfFltFreqM = msrIfFltFreq;
                                FloatM msrIfDplxFreqM = msrIfDplxFreq;
                                UnsignedS msrRfHarmS = msrRfHarm;
                                UnsignedM msrRfHarmM = msrRfHarmS;
                                APP_TRACE( "", 0 )
                                APP_TRACE( "msrPin", msrPin )
                                APP_TRACE( "msrRfMode", msrRfMode )
                                APP_TRACE( "msrRfLevelM", msrRfLevelM )
                                APP_TRACE( "msrRfFreqM", msrRfFreqM )
                                APP_TRACE( "msrIfFreqM", msrIfFreqM )
                                APP_TRACE( "msrIfFltType", msrIfFltType )
                                APP_TRACE( "msrIfFltFreqM", msrIfFltFreqM )
                                APP_TRACE( "msrIfDplxFreqM", msrIfDplxFreqM )
                                APP_TRACE( "msrPerformMode", msrPerformMode )
                                APP_TRACE( "msrSyncMode", msrSyncMode )
                                APP_TRACE( "msrRfHarmM", msrRfHarmM )
                                APP_TRACE( "RF.SetMeasureUser", 0 )
                             if( !SYS.TesterSimulated() )
                                {
                                   RF.SetMeasureUser( msrPin, msrRfMode, msrRfLevelM, msrRfFreqM, msrIfFreqM, msrIfFltType, msrIfFltFreqM, msrIfDplxFreqM, msrPerformMode, msrSyncMode, msrRfHarmM);
                                } 
                                
                                // Prepare
                                APP_TRACE( "RF.Prepare", 0 )
                                RF.Prepare();
                                
                                // Measure RFpin at freq and level
                                FloatS measRfIn = 0.0;

                                // Trace
                                if(RFTrace)
                                {
                                    APP_TRACE( "RF.Dump", 0 )
                                    for (UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  )
                                        RFDIAG.Dump(brick);
                                }

                                // Debug Delay
                                if(DebugMeasDelay>1.0e-9)
                                {
                                    TIME.Wait(DebugMeasDelay);
                                }

                                // Trigger
                                APP_TRACE( "RF.StartMeasure", 0 )
                                RF.StartMeasure(msrPin);
                                     
                                // Read Actually Measurement
                                FloatM RdgM;
                                FloatM simM(rfLevelsS1D[rfLevelIndex]); 
                                APP_TRACE( "RF.ReadPower", 0 )
                             if( !SYS.TesterSimulated() ) 
                                //RF.ReadPower( msrPin, RdgM, simM); 
                                RFReadPower( msrPin, RdgM, simM, digSamples, digRate, msrIfFreq );
                                measRfIn = RdgM[SITE_1];
                             if( SYS.TesterSimulated() )
                                measRfIn = rfLevelsS1D[rfLevelIndex];
                                
                                // Compute the Actual RFPin input level from the Actual Source level and Loadboard connection calfactors
                                FloatS actualGenOut = measuredRFGenLevelsS2D[rfLevelIndex][rfFreqIndex];

                                // RFGen to RFPin Loadboard Calfactor Callback;
                                FloatS GenOutToRfInCF = 0.0;
								FloatS cableCalFactor =0;
                                FloatM1D lbCalfM1D; 
                                FloatM1D simCalfM1D(4,0);
                                simCalfM1D[SITE_1][2] = 1.0;
                                msrRfFreqM = msrRfFreq;
                             if(!SYS.TesterSimulated() ) // TODO: fix RF.ReadAutoCalLoadBoardFactors?
                             {
                                    RF.ReadAutoCalLoadBoardFactors( msrPin, RF_AUTOCAL_EXTERNAL_SOURCE, msrRfFreqM, lbCalfM1D, simCalfM1D);
                                    GenOutToRfInCF = MATH.Log(FloatS(lbCalfM1D[SITE_1][2]*lbCalfM1D[SITE_1][2] + lbCalfM1D[SITE_1][3]*lbCalfM1D[SITE_1][3] + 1e-21)) * 10.0;
									IntM channel = msrPin.GetSlotChannel();
									cableCalFactor = GetCableLoss(channel[SITE_1], msrRfFreq); 
									GenOutToRfInCF += cableCalFactor;
                             }
                                /*
                                if( fp_getGenToRFPinCalfactor != NULL)
                                {
                                    APP_TRACE( "fp_getGenToRFPinCalfactor( msrPin)", 0 )
                                    GenOutToRfInCF = fp_getGenToRFPinCalfactor( msrPin);
                                }
                                */
                                FloatS actualRfIn = actualGenOut + GenOutToRfInCF;
                                
                                // Compute the measurement error
                                FloatS measRFAcc = measRfIn - actualRfIn;
                                
                                // Datalog with unique TestID for freq and level
                                FloatS loLimit = -measSpecStruct.tolerance;
                                FloatS hiLimit = +measSpecStruct.tolerance;
                                IntS minorID =  GetMinorID( measSpecStruct, rfFreqIndex, numRFFreqs, rfLevelIndex, numRFLevels, ifFreqIndex, numIFFreqs);    
                                
                                StringS dlogString = GetDlogString( specIndex, measSpecStruct, rfFreqIndex, msrRfFreq, rfLevelIndex, msrRfLevel, ifFreqIndex, msrIfFreq);
                         
                                APP_TRACE( "DLOG.Value", 0 )
                                TMResultM testResultM = DLOG.Value( msrPin, measRFAcc , loLimit , hiLimit ,"", dlogString , UTL_VOID , UTL_VOID , minorID ,ER_PASS,true );
                                TMResultS testResultS = testResultM[SITE_1];
                                if( testResultS != TM_PASS )
                                    boolRtn = false;  // TODO: change return to be TMResultS
                                    
                                // Expanded Datalog
                                if( ExpandedDatalog || (testResultS!=TM_PASS) )
                                {
                                    std::cout << "\t\tProgGenLevel  =" << msrRfLevel << std::endl;
                                    std::cout << "\t\tActualGenOut  =" << actualGenOut << std::endl;
                                    std::cout << "\t\tGenOutToRfInCF=" << GenOutToRfInCF << std::endl;
                                    std::cout << "\t\tActualRfIn    =" << actualRfIn << std::endl;
                                    std::cout << "\t\tMeasRFIn      =" << measRfIn << std::endl;
                                    std::cout << "\t\tRFInAccuracy  =" << measRFAcc << std::endl;
                                }
#if NH_PLOT                                
                                // Save plot data
                                APP_TRACE( "Save plot data", 0 )
                                if( (rfLevelIndex==plotLvlNum-1) && (ifFreqIndex==plotIfNum-1) ) 
                                    plotRFFreqsData[rfFreqIndex]=measRFAcc;
                                if( (rfFreqIndex==plotRfNum-1) && (ifFreqIndex==plotIfNum-1) ) 
                                    plotRFLevelsData[rfLevelIndex]=measRFAcc;
                                if( (rfFreqIndex==plotRfNum-1) && (rfLevelIndex==plotLvlNum-1) ) 
                                    plotIFFreqsData[ifFreqIndex]=measRFAcc;
#endif
                               
                            }
                     } // for( IntS rfLevelIndex
                     DLOG.Text( "" );
                 } // for( IntS rfFreqIndex
#if NH_PLOT
                // Plot Limits once, the first time
                if( !limitsPlotted && EnablePlots)
                {
                    FloatS1D plotRFFreqsLimitMax( numRFFreqs, measSpecStruct.tolerance);
                    FloatS1D plotRFFreqsLimitMin( numRFFreqs, -measSpecStruct.tolerance);
                    FloatS1D plotRFLevelsLimitMax( numRFLevels, measSpecStruct.tolerance);
                    FloatS1D plotRFLevelsLimitMin( numRFLevels, -measSpecStruct.tolerance);
                    FloatS1D plotIFFreqsLimitMax( numIFFreqs, measSpecStruct.tolerance);
                    FloatS1D plotIFFreqsLimitMin( numIFFreqs, -measSpecStruct.tolerance);
                    if(numRFFreqs>1) plotR.PlotYSeries( 0, plotRFFreqsLimitMax, rIncrement, "MaxLimit", "", true );
                    if(numRFFreqs>1)plotR.PlotYSeries( 0, plotRFFreqsLimitMin, rIncrement, "MinLimit", "", true );
                    if(numRFLevels>1)plotL.PlotYSeries( 0, plotRFFreqsLimitMax, lIncrement, "MaxLimit", "", true );
                    if(numRFLevels>1)plotL.PlotYSeries( 0, plotRFFreqsLimitMin, lIncrement, "MinLimit", "", true );
                    if(numIFFreqs>1)plotI.PlotYSeries( 0, plotRFFreqsLimitMax, iIncrement, "MaxLimit", "", true );
                    if(numIFFreqs>1)plotI.PlotYSeries( 0, plotRFFreqsLimitMin, iIncrement, "MinLimit", "", true );
                    limitsPlotted = true;
                }
                // Plot for each Pin
                StringS pinName = msrPin.GetName();
                if(EnablePlots && numRFFreqs>1) plotR.PlotYSeries( 0, plotRFFreqsData, rIncrement, pinName, "", true );
                if(EnablePlots && numRFLevels>1) plotL.PlotYSeries( 0, plotRFLevelsData, lIncrement, pinName, "", true );
                if(EnablePlots && numIFFreqs>1) plotI.PlotYSeries( 0, plotIFFreqsData, iIncrement, pinName, "", true );
                
#endif                
             } // for( int pinIndex 
#if 0             
             // Cleanup Plots
             plotR.Close();
             plotL.Close();
             plotI.Close();
             plotT.Close();
             plotF.Close();
#endif
         } // for( int specIndex
         
        ////////////////////
        // Disconnect Accuracy
        ////////////////////
        APP_TRACE( "Disconnect Accuracy", 0 )
        
        // Display the Key to the Datalog Description 
        if( ExpandedDatalog )
        {
            DLOG.Text( "DATALOG DESCRIPTION KEY:" );
            DLOG.Text( "         MeasRFAcc:" );
            DLOG.Text( "         SPEC" );
            DLOG.Text( "         <spec line number from MeasSpecFile>" );
            DLOG.Text( "         RF" );
            DLOG.Text( "         <msrRfFreqNum>" );
            DLOG.Text( "         <msrRfFreq>Hz" );
            DLOG.Text( "         LV" );
            DLOG.Text( "         <msrRfLevelNum>" );
            DLOG.Text( "         <msrRfLevel>dBm" );
            DLOG.Text( "         IF" );
            DLOG.Text( "         <msrIffreqNum>" );
            DLOG.Text( "         <msrIffreq LO offset>Hz" );
            DLOG.Text( "         <msrRfMode>      //S=Scalar I=Incident R=Reflected L=Loopback" );
            DLOG.Text( "         <msrIfFltType>   // L=lowpass B=bandpass H=highpass" );
            DLOG.Text( "         <msrIfFltFreq>Hz" );
            DLOG.Text( "         <msrIfDplxFreq>Hz// 0=Not Applicable" );
            DLOG.Text( "         <msrPerformMode> // H=High S=SNR" );
            DLOG.Text( "         <msrSyncMode>    // S=Sync A=Async" );
            DLOG.Text( "         <msrRfHarm>" );
            DLOG.Text( "         <digSamples>" );
            DLOG.Text( "         <digFltType>     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject" );
            DLOG.Text( "         <digFltFreq>" );
            DLOG.Text( "         <digPrecision>   // H=High L=Low" );
            DLOG.Text( "         <digAvgs>" );
            DLOG.Text( "         <digAvgMode>;    // U=UTP P=Power" );
            DLOG.Text( "         <digLoops>" );
            DLOG.Text( "         <digLowSample>   // 1=True 0=False" );
            DLOG.Text( "         <digSyncDDC>     // 1=True 0=False" );
            DLOG.Text( "         <digUTPSync>     // 1=True 0=False" );
            DLOG.Text( "    Typical Description:" );
            DLOG.Text( "    MeasRFAcc: SPEC1 RF3 1e+08Hz LV1 -70dBm IF1 4.998e+06Hz S L 5e+07Hz 0Hz S Harm1 2.4576e+07Hz 4096 L 2e+08 H 16 U 1 0 0 0" );
        }

        ////////////////////
        // Close Autocal
        ////////////////////
        if (autoCalLoadboardOpened)
        {
            RF.CloseAutoCalLoadBoard(false);
            autoCalLoadboardOpened = false;
        }

        return boolRtn;
    }
    
    
    
    
    BoolS GetNHMeasureSpec( const StringS &measSpecFile, MeasSpecList &measSpecList )
    {
        BoolS boolRtn = true;
        
        MeasSpecStruct defaultSpec;

        defaultSpec.msrRfFreqMin = 80.0e6;
        defaultSpec.msrRfFreqMax = 100.0e6;
        defaultSpec.msrRfFreqStep = 10.0e6;
        defaultSpec.msrLvlMin = -70.0;
        defaultSpec.msrLvlMax = 5.0;
        defaultSpec.msrLvlStep = 3.0;
        defaultSpec.msrIfFreqMin = 4.998e6;
        defaultSpec.msrIfFreqMax = 4.998e6;
        defaultSpec.msrIfFreqStep = 0;
        defaultSpec.msrRfMode = 'S';      // S=Scalar I=Incident R=Reflected L=Loopback
        defaultSpec.msrIfFltType = 'L';   // L=lowpass B=bandpass H=highpass
        defaultSpec.msrIfFltFreq = 200.0e6;
        defaultSpec.msrIfDplxFreq = 0.0e9;
        defaultSpec.msrPerformMode = 'L'; // L=Linearity S=SNR
        defaultSpec.msrSyncMode = 'S';
        defaultSpec.msrRfHarm = 1;
        defaultSpec.digRate = 24.576e6;
        defaultSpec.digSamples = 4096;
        defaultSpec.digFltType = 'L';     // L=lowpass B=bandpass H=highpass
        defaultSpec.digFltFreq = 200.0e6;
        defaultSpec.digPrecision= 'H';    // H=High S=SNR
        defaultSpec.digAvgs = 16;
        defaultSpec.digAvgMode = 'U';
        defaultSpec.digLoops = 1;
        defaultSpec.digLowSample = 0;
        defaultSpec.digSyncDDC = 0;
        defaultSpec.digUTPSync = 0;

        defaultSpec.tolerance = 0.75;
        
        // Temp development assignment
        //specList.push_back( defaultSpec );

        IntS numSpecs = ReadMeasSpecFile( measSpecFile, measSpecList );
        if( numSpecs<1)
        {
            boolRtn=false;
        }
        
        // Open SpecFile and Read into SpecList
                
        return boolRtn;
    }
    
IntS GetRFFreqs( MeasSpecStruct &measSpecStruct, FloatS1D &rfFreqsS1D )
{
    IntS numRfFreqs = 1;
    if( (measSpecStruct.msrRfFreqMax<=measSpecStruct.msrRfFreqMin) || (measSpecStruct.msrRfFreqMax==0) || (measSpecStruct.msrRfFreqStep==0) )
    {
        // Just one frequency specified
        rfFreqsS1D.Resize(numRfFreqs, SV_CONTENT_LOSE);
        rfFreqsS1D[0] = measSpecStruct.msrRfFreqMin;
    }
    else
    {
        // More than one frequency specified
        numRfFreqs = ( measSpecStruct.msrRfFreqMax - measSpecStruct.msrRfFreqMin ) / measSpecStruct.msrRfFreqStep + 1;
        if( (measSpecStruct.msrRfFreqMin + numRfFreqs * measSpecStruct.msrRfFreqStep) < measSpecStruct.msrRfFreqMax ) ++numRfFreqs;
        rfFreqsS1D.Resize(numRfFreqs, SV_CONTENT_LOSE);
        int rfIndex=0;
        for( double freq=measSpecStruct.msrRfFreqMin; freq<=measSpecStruct.msrRfFreqMax; freq+=measSpecStruct.msrRfFreqStep, ++rfIndex )
        {
            rfFreqsS1D[rfIndex] = freq;
        }
    }
    return( numRfFreqs );
}

IntS GetRFLevels( MeasSpecStruct &measSpecStruct, FloatS1D &levelsS1D )
{
    IntS numLevels = 1;
     if( (measSpecStruct.msrLvlMax<=measSpecStruct.msrLvlMin) || (measSpecStruct.msrLvlMax==0) || (measSpecStruct.msrLvlStep==0) )
    {
        // Just one level specified
        levelsS1D.Resize(numLevels, SV_CONTENT_LOSE);
        levelsS1D[0] = measSpecStruct.msrLvlMin;
    }
    else
    {
        // More than one level specified
        numLevels = ( measSpecStruct.msrLvlMax - measSpecStruct.msrLvlMin ) / measSpecStruct.msrLvlStep + 1;
        if( (measSpecStruct.msrLvlMin + numLevels * measSpecStruct.msrLvlStep) < measSpecStruct.msrLvlMax ) ++numLevels;
        levelsS1D.Resize(numLevels, SV_CONTENT_LOSE);
        int lIndex=0;
        for( double level=measSpecStruct.msrLvlMin; level<=measSpecStruct.msrLvlMax; level+=measSpecStruct.msrLvlStep, ++lIndex )
        {
            levelsS1D[lIndex] = level;
        }
    }
    return( numLevels );
}

IntS GetIFFreqs( MeasSpecStruct &measSpecStruct, FloatS1D &ifFreqsS1D )
{
    IntS numIfFreqs = 1;
    if( (measSpecStruct.msrIfFreqMax<=measSpecStruct.msrIfFreqMin) || (measSpecStruct.msrIfFreqMax==0) || (measSpecStruct.msrIfFreqStep==0) )
    {
        // Just one frequency specified
        ifFreqsS1D.Resize(numIfFreqs, SV_CONTENT_LOSE);
        ifFreqsS1D[0] = measSpecStruct.msrIfFreqMin;
    }
    else
    {
        // More than one frequency specified
        numIfFreqs = ( measSpecStruct.msrIfFreqMax - measSpecStruct.msrIfFreqMin ) / measSpecStruct.msrIfFreqStep + 1;
        if( (measSpecStruct.msrIfFreqMin + numIfFreqs * measSpecStruct.msrIfFreqStep) < measSpecStruct.msrIfFreqMax ) ++numIfFreqs;
        ifFreqsS1D.Resize(numIfFreqs, SV_CONTENT_LOSE);
        int ifIndex=0;
        for( double freq=measSpecStruct.msrIfFreqMin; freq<=measSpecStruct.msrIfFreqMax; freq+=measSpecStruct.msrIfFreqStep, ++ifIndex )
        {
            ifFreqsS1D[ifIndex] = freq;
        }
    }
    return( numIfFreqs );
}

FloatS2D MeasureRFGenLevels( FloatS1D &rfFreqsS1D, IntS& rfNum, FloatS1D &rfLevelsS1D, IntS lvlNum, PinM& RFPin, IntS& digSamples, FloatS& digRate, FloatS& msrIfFreq )
{
    static FloatS2D rfGenLevelsS2D;
    IntS numRfFreqs = rfFreqsS1D.GetSize();
    IntS numRfLevels = rfLevelsS1D.GetSize();
    rfGenLevelsS2D.Resize( numRfLevels, numRfFreqs, SV_CONTENT_LOSE );
    FloatS useRFPinLevel = -50.0;
    
    // Digitizer Arguments
    DSPFilterTypeS digFltType = DSP_FILTER_BYPASS;
    FloatS digFltFreq = 200.0e6;
    RFPrecisionS digPrecision = RF_HIGH_PRECISION;
    UnsignedS digAvgs = 16;
    RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
    UnsignedS digLoops = 1; 
    
    // SetMeasureUser Arguments
    RFMeasureModeS msrRfMode = RF_SCALAR;
    FloatM msrIfFreqM = msrIfFreq;
    RFFilterTypeS msrIfFltType = RF_FILTER_LOW_PASS;
    FloatM msrIfFltFreqM = 200.0e6;
    FloatM msrIfDplxFreqM = 200.0e6;
    RFPerformanceS msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY;
    RFSyncModeS msrSyncMode = RF_SYNC_MODE_SYNCHRONOUS;
    UnsignedM msrRfHarmM = 1;
            
    // Define RF Setups
    RF.DefineSetup("SetupMeasRFGen", RFPin, RF_MEASURE);
    RF.ResolveSetup("SetupMeasRFGen");
    if( RFDIAG.GetSetupResolved()==false ) 
       ERR.ReportError(ERR_INTERNAL, "RF Measure Setup in MeasureRFGenLevels() did not resolve.", UTL_VOID, SITE_1, RFPin);
    RF.SelectSetup( "SetupMeasRFGen" );
    
    std::cout << "Determining RF Generator Program Correction Values" << std::endl;
    
    // If any of the levels are <-50 measure at all frequencies with both PowerSensor and RFPin and save the difference as a calfactor
    FloatS1D CalFactorM50dBmS1D( numRfFreqs );
    if( rfLevelsS1D.AnyLess( useRFPinLevel) && !SYS.TesterSimulated() )
    {
        std::cout << "Digitizer Correction" << std::endl;
        std::cout << numRfFreqs;
        for( IntS fIndex=0; fIndex<numRfFreqs; ++fIndex )
        {
            // Skip all but selected rfNum
            if( rfNum != 0  && rfNum != fIndex + 1 )
            {
                APP_TRACE("Skipping fIndex", fIndex)
                continue;
            }
            APP_TRACE("fIndex", fIndex)
            APP_TRACE("rfFreqsS1D[fIndex]", rfFreqsS1D[fIndex])

            // Program RFGen at -50dBm at frequency
            RFGen->SetFrequencyAndLevel(rfFreqsS1D[fIndex], useRFPinLevel+10.0/*10dB pad*/ );
            
            // Connect and Measure with Power Sensor
            RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
            TIME.Wait(AlbConnectTime);
            FloatM pwrRdgM;
            FloatM rfLevelM = useRFPinLevel;
            FloatM rfFreqM = rfFreqsS1D[fIndex];
            RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", rfLevelM, rfFreqM, pwrRdgM, UTL_VOID);
            FloatS pwrSenRdg;
            if( SYS.TesterSimulated() )
                pwrSenRdg = useRFPinLevel; 
            else
                pwrSenRdg = pwrRdgM[SITE_1];
            
            // Connect and Measure with RFPin
            RF.ConnectAutoCalLoadBoard( RFPin, RF_AUTOCAL_EXTERNAL_SOURCE);
            TIME.Wait(AlbConnectTime);
      
            RF.SetDigitizer( RFPin, digRate, digSamples, digFltType, digFltFreq, digPrecision, digAvgs, digAvgMode, digLoops, false, false, false);
            
            FloatM msrRfLevelM = useRFPinLevel;
            FloatM msrRfFreqM = rfFreqsS1D[fIndex];
            RF.SetMeasureUser( RFPin, msrRfMode, msrRfLevelM, msrRfFreqM, msrIfFreqM, msrIfFltType, msrIfFltFreqM, msrIfDplxFreqM, msrPerformMode, msrSyncMode, msrRfHarmM);
            
            RF.Prepare();

            // Debug Delay
            if(DebugMeasDelay>1.0e-9)
            {
                TIME.Wait(DebugMeasDelay);
            }
            
            RF.StartMeasure(RFPin);
            
            FloatM rfPinRdgM;
            FloatM simM( useRFPinLevel); 
            FloatS msrIfFltFreq = 65.0e6;
            RFReadPower( RFPin, rfPinRdgM, simM, digSamples, digRate, msrIfFreq );
            FloatS rfPinRdg = rfPinRdgM[SITE_1];
            
            // Calculate the Difference
            FloatS CalFacM50dBm = rfPinRdg - pwrSenRdg;
            
            // Save Calfactor
            CalFactorM50dBmS1D[fIndex] = CalFacM50dBm;
            APP_TRACE( "fIndex", fIndex )
            APP_TRACE( "rfPinRdg", rfPinRdg )
            APP_TRACE( "pwrSenRdg", pwrSenRdg )
            APP_TRACE( "CalFacM50dBm", CalFacM50dBm )
            
            //std::cout << "." << std::flush;
            std::cout << "CalFacM50dBm at "  << rfFreqM << " Hz = " << CalFacM50dBm << " dB" << std::endl;
        }
    }
    std::cout << std::endl;
    std::cout << "Level Correction" << std::endl;
    std::cout << numRfFreqs*numRfLevels;
    
    // Measure all levels and frequencies using power sensor or rf pin
    for( IntS fIndex=0; fIndex<numRfFreqs; ++fIndex )
    {
        // Skip all but selected rfNum
        if( rfNum != 0  && rfNum != fIndex + 1 )
        {
            APP_TRACE("Skipping fIndex", fIndex)
            continue;
        }
        APP_TRACE("fIndex", fIndex)

        for( IntS lIndex=0; lIndex<numRfLevels; ++lIndex )
        {
            // Skip all but selected lvlNum
            if( lvlNum != 0  && lvlNum != lIndex + 1 )
            {
                APP_TRACE("Skipping lIndex", lIndex)
                continue;
            }
            APP_TRACE("lIndex", lIndex)

            // Measure Source with Powermeter at Frequency and Level
            if( SYS.TesterSimulated() )
            {
                // Simulated values is ideal program level
                rfGenLevelsS2D[lIndex][fIndex] = rfLevelsS1D[ lIndex ];
            }
            else
            {
                // Program RFGen to level at frequency
                RFGen->SetFrequencyAndLevel(rfFreqsS1D[fIndex], rfLevelsS1D[lIndex]+10.0/*10dB pad*/ );

                FloatS pwrRdg = 0.0;
                BoolS usePowerSensor = (rfLevelsS1D[lIndex] >= useRFPinLevel);
                if( usePowerSensor )
                {
                // Connect RFGen to Powermeter
                RF.ConnectAutoCalLoadBoard("Slot216_RF_1", RF_AUTOCAL_EXTERNAL_SOURCE_TO_POWER_SENSOR); //rf pin is only used to specify RFNH driver. Pin number is irrelevant as long as it is a valid RFNH pin
                    TIME.Wait(AlbConnectTime);

                // Read Powermeter 
                FloatM pwrRdgM;
                    FloatM rfLevelM = rfLevelsS1D[lIndex];
                    FloatM rfFreqM = rfFreqsS1D[fIndex];
                    RF.MeasureAutoCalLoadBoardPower("Slot216_RF_1", rfLevelM, rfFreqM, pwrRdgM, UTL_VOID);

                if( SYS.TesterSimulated() )
                     pwrRdg = rfLevelsS1D[lIndex ]; 
                else
                     pwrRdg = pwrRdgM[SITE_1];
                }
                else // use RFPIn
                {
                    // Connect RFGen to RFPin
                    RF.ConnectAutoCalLoadBoard( RFPin, RF_AUTOCAL_EXTERNAL_SOURCE);
                    TIME.Wait(AlbConnectTime);
                    
                    RF.SetDigitizer( RFPin, digRate, digSamples, digFltType, digFltFreq, digPrecision, digAvgs, digAvgMode, digLoops, false, false, false);
                    
                    FloatM msrRfLevelM = rfLevelsS1D[ lIndex ];
                    FloatM msrRfFreqM = rfFreqsS1D[fIndex];
                    RF.SetMeasureUser( RFPin, msrRfMode, msrRfLevelM, msrRfFreqM, msrIfFreqM, msrIfFltType, msrIfFltFreqM, msrIfDplxFreqM, msrPerformMode, msrSyncMode, msrRfHarmM);
                    
                    RF.Prepare();
                    
                    // Debug Delay
                    if(DebugMeasDelay>1.0e-9)
                    {
                        TIME.Wait(DebugMeasDelay);
                    }                    

                    RF.StartMeasure( RFPin);
                    
                    // Read Power at RFPin
                    FloatM pwrM;
                    FloatM simM( useRFPinLevel); 
                    RFReadPower( RFPin, pwrM, simM, digSamples, digRate, msrIfFreq );
                    pwrRdg = pwrM[SITE_1];
                    APP_TRACE( "pwrRdg", pwrRdg )
                    APP_TRACE( "CalFactorM50dBmS1D[fIndex]", CalFactorM50dBmS1D[fIndex] )
                    pwrRdg -= CalFactorM50dBmS1D[fIndex];
                }
                
                // get RFGen to Powermeter or RFPin Loadboar Correction Factor
                FloatS loadBoardCF = 0.0; // Power Sensor reading includes the loadboard correction and Digitizer is relative to that
                
                // Calculate the Actual Level
                FloatS actualLevel =  pwrRdg + loadBoardCF;
                APP_TRACE( "RFGen lIndex", lIndex )
                APP_TRACE( "RFGen fIndex", fIndex )
                APP_TRACE( "RFGen expectLevel", rfLevelsS1D[lIndex] )
                APP_TRACE( "RFGen actualLevel", actualLevel )
                
                // Place in return array
                rfGenLevelsS2D[ lIndex][fIndex] = actualLevel;
                
                //std::cout << "." << std::flush;
                std::cout << "RFGen actualLevel at " << rfLevelsS1D[ lIndex ] << " dBm " << rfFreqsS1D[fIndex] << " Hz = " << actualLevel << " dBm" << std::endl;
            }  
        }
    }
    std::cout << std::endl;

    return( rfGenLevelsS2D );
}

IntS GetMinorID( MeasSpecStruct &measSpecStruct, IntS &rfFreqIndex, IntS &numRFFreqs, IntS &rfLevelIndex, IntS &numRFLevels, IntS &ifFreqIndex, IntS &numIFFreqs)
{
    IntS ifFilterID = (measSpecStruct.msrIfFltType=='L')?0:(measSpecStruct.msrIfFltType=='H')?1:2;
    IntS digFilterID = (measSpecStruct.digFltType=='L')?4:(measSpecStruct.digFltType=='H')?8:16;
    IntS digModeID = (measSpecStruct.msrPerformMode=='L')?32:(measSpecStruct.msrPerformMode=='H')?64:128;    
    IntS MinorID = rfFreqIndex + numRFFreqs*rfLevelIndex + numRFFreqs*numRFLevels*ifFreqIndex + numRFFreqs*numRFLevels*numIFFreqs*(ifFilterID+digFilterID+digModeID);
  
    return( MinorID );
}


StringS GetDlogString( IntS &specIndex, MeasSpecStruct &measSpecStruct, IntS &rfFreqIndex, FloatS &msrRfFreq, IntS &rfLevelIndex, FloatS &msrRfLevel, IntS &ifFreqIndex, FloatS &msrIfFreq)
{
    char zmsrRfMode[2] = { measSpecStruct.msrRfMode, 0};
    char zmsrIfFltType[2] = { measSpecStruct.msrIfFltType, 0};
    char zmsrSyncMode[2] = { measSpecStruct.msrSyncMode, 0};
    char zdigFltType[2] = { measSpecStruct.digFltType, 0};
    char zmsrPerformMode[2] = { measSpecStruct.msrPerformMode, 0};
    char zdigAvgMode[2] = { measSpecStruct.digAvgMode, 0};
    char zdigPrecision[2] = { measSpecStruct.digPrecision, 0};
    
    StringS dlogString = "MeasRFAcc: " 
                          + StringS("SPEC")+(specIndex+1).GetText()+StringS(" ")
                          + StringS("RF")+(rfFreqIndex+1).GetText()+StringS(" ")
                          + msrRfFreq.GetText()+StringS("Hz ") 
                          + StringS("LV")+(rfLevelIndex+1).GetText()+StringS(" ")
                          + msrRfLevel.GetText()+StringS("dBm ") 
                          + StringS("IF")+(ifFreqIndex+1).GetText()+StringS(" ")
                          + msrIfFreq.GetText()+StringS("Hz ")
                          + StringS( zmsrRfMode) + StringS( " ")
                          + StringS( zmsrIfFltType) + StringS( " ")
                          + FloatS(measSpecStruct.msrIfFltFreq).GetText() + StringS( "Hz ")
                          + FloatS(measSpecStruct.msrIfDplxFreq).GetText() + StringS( "Hz ")
                          + StringS( zmsrSyncMode) + StringS( " ")
                          + StringS( "Harm") + IntS(measSpecStruct.msrRfHarm).GetText() + StringS( " ")
                          + FloatS(measSpecStruct.digRate).GetText() + StringS( "Hz ")
                          + IntS(measSpecStruct.digSamples).GetText() + StringS( " ")
                          + StringS( zdigFltType) + StringS( " ")
                          + FloatS(measSpecStruct.digFltFreq).GetText() + StringS( " ")
                          + StringS( zdigPrecision) + StringS( " ")
                          + IntS(measSpecStruct.digAvgs).GetText() + StringS( " ")
                          + StringS( zdigAvgMode) + StringS( " ")
                          + IntS(measSpecStruct.digLoops).GetText() + StringS( " ")
                          + BoolS(measSpecStruct.digLowSample).GetText() + StringS( " ")
                          + BoolS(measSpecStruct.digSyncDDC).GetText() + StringS( " ")
                          + BoolS(measSpecStruct.digUTPSync).GetText() + StringS( " ");
    return( dlogString );
}


std::vector<std::string> split_string(const std::string &st )
{ 
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop =st.size()-1; //This marks the last element of the string that we can use
    unsigned long string_start =0;
    
    comment_found = st.find("#");  //Find a comment on the line
    if(comment_found == std::string::npos)    //We didnt find a comment
    {
       // printf("            No Comment on line\n");
        string_stop = st.size(); 
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }
    
    if(string_start == string_stop) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return(tokens);  
    }
    const char* delims = ",";
    std::string no_comment_string = st.substr(string_start, string_stop-string_start);
    no_comment_string+="\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims );    
    while(delimiter_found != std::string::npos)
    {
       // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found-string_start));
       // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  +1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }
    
    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain. 
    unsigned num_tokens = tokens.size();
    for(int i = 0;i<num_tokens;i++)
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r " );    
        if(delimiter_found == std::string::npos)
        {
            tokens.erase (tokens.begin()+i);
            i--;
            num_tokens = tokens.size();
        }  
    }
    
    if(0)
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for(int i = 0;i<num_tokens;i++)
        {
            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return(tokens);
}


IntS ReadMeasSpecFile( const StringS &filename, MeasSpecList &measSpecList )
{
    int lineIndex   = 0;
    int lineNum     = lineIndex+1;
    int count       = 0;
    std::ifstream ifs(filename);
    std::string lineString;

    // Make sure the SpecList is empty
    measSpecList.clear();

    if( ifs.is_open() )
    {
        while( getline(ifs, lineString) )
	    {
            APP_TRACE( "lineString", lineString )
            std::vector<std::string> lineVector = split_string( lineString );
            int count = lineVector.size();

            // process spec lines
            if( count>0 && lineVector[0]!="#")
            {
                if( count == 28)
                {// Valid number of spec parameters on line to process

                    // process the spec line
                          MeasSpecStruct measSpecStruct;
                          
                          sscanf(lineVector[0].c_str(), "%lf", &measSpecStruct.msrRfFreqMin);  // Hz
                          sscanf(lineVector[1].c_str(), "%lf", &measSpecStruct.msrRfFreqMax);  // Hz
                          sscanf(lineVector[2].c_str(), "%lf", &measSpecStruct.msrRfFreqStep); // Hz
                          sscanf(lineVector[3].c_str(), "%lf", &measSpecStruct.msrLvlMin);     //dBm
                          sscanf(lineVector[4].c_str(), "%lf", &measSpecStruct.msrLvlMax);     //dBm
                          sscanf(lineVector[5].c_str(), "%lf", &measSpecStruct.msrLvlStep);    //dBm
                          sscanf(lineVector[6].c_str(), "%lf", &measSpecStruct.msrIfFreqMin);  // Hz
                          sscanf(lineVector[7].c_str(), "%lf", &measSpecStruct.msrIfFreqMax);  // Hz
                          sscanf(lineVector[8].c_str(), "%lf", &measSpecStruct.msrIfFreqStep); // Hz
                          sscanf(lineVector[9].c_str(), " %c", &measSpecStruct.msrRfMode);     // S=Scalar I=Incident R=Reflected L=Loopback
                          sscanf(lineVector[10].c_str(), " %c", &measSpecStruct.msrIfFltType);  // L=lowpass B=bandpass H=highpass
                          sscanf(lineVector[11].c_str(), "%lf", &measSpecStruct.msrIfFltFreq);  // Hz
                          sscanf(lineVector[12].c_str(), "%lf", &measSpecStruct.msrIfDplxFreq); // Hz
                          sscanf(lineVector[13].c_str(), " %c", &measSpecStruct.msrPerformMode);// L=Linearity S=SNR
                          sscanf(lineVector[14].c_str(), " %c", &measSpecStruct.msrSyncMode);   // S=Sync A=Async
                          sscanf(lineVector[15].c_str(), "%d", &measSpecStruct.msrRfHarm);      // N
                          sscanf(lineVector[16].c_str(), "%lf", &measSpecStruct.digRate);        // Hz
                          sscanf(lineVector[17].c_str(), "%d", &measSpecStruct.digSamples);      // N
                          sscanf(lineVector[18].c_str(), " %c", &measSpecStruct.digFltType);     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
                          sscanf(lineVector[19].c_str(), "%lf", &measSpecStruct.digFltFreq);     // Hz
                          sscanf(lineVector[20].c_str(), " %c", &measSpecStruct.digPrecision);   // H=High L=Low
                          sscanf(lineVector[21].c_str(), "%d", &measSpecStruct.digAvgs);         // N
                          sscanf(lineVector[22].c_str(), " %c", &measSpecStruct.digAvgMode);     // U=UTP P=Power
                          sscanf(lineVector[23].c_str(), "%d", &measSpecStruct.digLoops);        // N
                          sscanf(lineVector[24].c_str(), "%d", &measSpecStruct.digLowSample);    // 1=True 0=False
                          sscanf(lineVector[25].c_str(), "%d", &measSpecStruct.digSyncDDC);      // 1=True 0=False
                          sscanf(lineVector[26].c_str(), "%d", &measSpecStruct.digUTPSync);      // 1=True 0=False
                          sscanf(lineVector[27].c_str(), "%lf", &measSpecStruct.tolerance);      // dB
                          
                          // add each struct for each line to the list
                          measSpecList.push_back( measSpecStruct );
  
                }
                else
                {// Incorrect number of spec parameters
                    std::cout << "Incorrect number of spec parameters on line " << lineNum << "of Spec file " << filename << std::endl;
                }          
            } // if( count> 
            ++lineIndex;
            lineNum = lineIndex+1;      
        } // while( getline
    }
    else
    {
       std::cout << "Could not open file: " << filename << std::endl;
    }
  return( measSpecList.size() );
}

// RF.SetDigitizer( msrPin, digRate, digSamples, digFltType, digFltFreq, digPrecision, digAvgs, digAvgMode, digLoops, digLowSample, digSyncDDC, digUTPSync);
// RF.SetMeasureUser( msrPin, msrRfMode, (FloatM&)msrRfLevel, (FloatM&)msrRfFreq, (FloatM&)msrIfFreq, msrIfFltType, (FloatM&)msrIfFltFreq, (FloatM&)msrIfDplxFreq, msrPerformMode, msrSyncMode, (UnsignedM&)msrRfHarm);
                                
void RFReadPower(PinM& MsrPin, FloatM& pwrRdgM, FloatM& pwrSimM, IntS& digSamples, FloatS& digRate, FloatS& msrIfFreq )
{
    //IntS digSamples = (1024*32);
    //FloatM pwrRdgM;
    //FloatS digRate=102.4e6;
    //FloatS loOffset = -1.0*(digRate/digSamples)*MATH.Round(41e6 / (digRate/digSamples));

    // handle simulation
    if( SYS.TesterSimulated() ) 
    {
        pwrRdgM = pwrSimM;
        return;
    }
    
    FloatM1D rdDataM1D(digSamples);
    FloatM1D simDataM1D(digSamples);
   

    FloatS loOffset = msrIfFreq;
	  if( RFTrace) 
    {
        printf("   loOffset = %.2f\n", loOffset.GetScalarValue());
    }

    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (digRate/digSamples));
	  if( RFTrace)  
    {
        printf("   if_bin = %d\n", if_bin.GetScalarValue());
    }

    FloatM rfMsrCalFactorM;
    RF.ReadCalFactorsRF(MsrPin , rfMsrCalFactorM);
	  if( RFTrace)  
    { 
        std::cout << "rfMsrCalFactorM = " << rfMsrCalFactorM << std::endl;  
    }
    
    FloatM ifMsrCalFactorM;
    FloatM msrIfFreqM = msrIfFreq;
    RF.ReadCalFactorsIF(MsrPin , msrIfFreqM, ifMsrCalFactorM);
	  if( RFTrace)  
    { 
        std::cout << "ifMsrCalFactorM = " << ifMsrCalFactorM << std::endl;  
    }
    
    RF.ReadTimeDomain  (MsrPin , RF_DATA_RAW, rdDataM1D, simDataM1D );

    FloatM1D spectrumM1D(rdDataM1D.GetSize()/2+1);
    spectrumM1D = MATH.Sqrt((MATH.PowerFFT(rdDataM1D)+1e-18)/2.0);
    spectrumM1D = CONV.VoltsTodBm( spectrumM1D, 50.0 );
    if( RFTrace)
    { 
        FloatM rawRdgM = spectrumM1D [if_bin];
        std::cout << "rawRdgM = " << rawRdgM << std::endl;   
    }
    spectrumM1D += rfMsrCalFactorM + ifMsrCalFactorM;

    pwrRdgM = spectrumM1D [if_bin];
	  if( RFTrace) 
    { 
        std::cout << "pwrRdgM = " << pwrRdgM << std::endl;    
    }

    return;
}




