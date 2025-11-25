#include "RFSourceVerify.h"
#include "RFTrace.h"
#include "RFCommon.h"


extern StringS NHSerialNumbersStr;

BoolS RFSourceAccuracy(PinML& srcPins, PinML& msrPins, const StringS& srcSpecFile, IntS specNum, IntS rfNum, IntS lvlNum, BoolS EnablePlots)
{
    BoolS boolRtn = true;

    ////////////////////
    // Get Source Spec
    ////////////////////

    SrcSpecList srcSpecList;
    boolRtn &= GetNHSourceSpec(srcSpecFile, srcSpecList);
    APP_TRACE("srcSpecList.size()", srcSpecList.size())
    if( boolRtn == false )
    {
        IntS specSize = srcSpecList.size();
        ERR.ReportError(ERR_INTERNAL, "Source Spec File is Empty, size = ", specSize, SITE_1, UTL_VOID);
    }
    ////////////////////
    // Source Accuracy
    ////////////////////

    // Loop through Spec List
    for( IntS specIndex = 0; specIndex < srcSpecList.size(); ++specIndex )
    {
        // Skip all but selected SpecNum
        if( specNum != 0  && specNum != specIndex + 1 )
        {
            APP_TRACE("Skipping specIndex", specIndex)
            continue;
        }
        APP_TRACE("specIndex", specIndex)
        SrcSpecStruct srcSpecStruct = srcSpecList[specIndex];

        ////////////////////////////////////////////////////////////////////////
        // Get the RFFrequencies, RFLevels and decode SrcSpec
        ////////////////////////////////////////////////////////////////////////

        // NH Version4 Source Verify frequencies
        FloatS minPwrSensorLvl = -50.0; // minimum level (dBm) to measure with power sensor
        FloatS1D rfFreqsS1D;
        GetRFSrcFreqs(srcSpecStruct, rfFreqsS1D);
        IntS numRFFreqs = rfFreqsS1D.GetSize();
        APP_TRACE("rfFreqsS1D", rfFreqsS1D)

        FloatS1D rfLevelsS1D;
        IntS numRFLevels = GetRFSrcLevels(srcSpecStruct, rfLevelsS1D);
        APP_TRACE("rfLevelsS1D", rfLevelsS1D)

        FloatS digSamples = srcSpecStruct.digSamples;
        FloatS digRate = srcSpecStruct.digRate;
        DSPFilterTypeS digFltType = DSP_FILTER_BYPASS;
        switch( srcSpecStruct.digFltType )
        {
           case 'B':
               digFltType = DSP_FILTER_BYPASS; break;      // < All instruments
           case 'L':
               digFltType = DSP_FILTER_LOW_PASS; break;    // < HR & HSB (AWG) - Resolves to fixed filter using freq from SetFilter()
           case 'P':
               digFltType = DSP_FILTER_BANDPASS; break;    // < HR (AWG)       - Corresponds to a single fixed filter
           case 'N':
               digFltType = DSP_FILTER_NOISE; break;       // < HR (AWG/DIG)   - Corresponds to a single fixed filter
           case 'R':
               digFltType = DSP_FILTER_BAND_REJECT; break; // < HR (DIG)       - Resolves to fixed filter using freq from SetFilter()
           default:
               digFltType = DSP_FILTER_BYPASS; break;
        }
        FloatS digFltFreq = srcSpecStruct.digFltFreq;
        RFPrecisionS digPrecision = RF_HIGH_PRECISION;
        if( srcSpecStruct.digPrecision == 'L' )
        {
            digPrecision = RF_LOW_PRECISION;
        }
        FloatS digAvgs = srcSpecStruct.digAvgs;
        RFAverageModeS digAvgMode = RF_AVERAGE_UTP;
        if( srcSpecStruct.digPrecision == 'P' )
        {
            digAvgMode = RF_AVERAGE_POWER;
        }
        IntS  digLoops = srcSpecStruct.digLoops;
        BoolS digLowSample = srcSpecStruct.digLowSample;
        BoolS digSyncDDC = srcSpecStruct.digSyncDDC;
        BoolS digUTPSync = srcSpecStruct.digUTPSync;
        RFMeasureModeS msrRfMode = RF_SCALAR;
        switch( srcSpecStruct.msrRfMode )
        {
           case 'B':
               msrRfMode = RF_SCALAR; break;
           case 'L':
               msrRfMode = RF_INCIDENT; break;
           case 'P':
               msrRfMode = RF_REFLECTED; break;
           case 'N':
               msrRfMode = RF_LOOPBACK; break;
           default:
               msrRfMode = RF_SCALAR; break;
        }
        RFFilterTypeS msrIfFltType = RF_FILTER_NONE;
        switch( srcSpecStruct.msrIfFltType )
        {
           case 'P':
               msrIfFltType = RF_FILTER_BAND_PASS; break;
           case 'L':
               msrIfFltType = RF_FILTER_LOW_PASS; break;
           default:
               msrIfFltType = RF_FILTER_NONE; break;
        }
        FloatS msrIfFltFreq = srcSpecStruct.msrIfFltFreq;
        FloatS  msrIfDplxFreq = srcSpecStruct.msrIfDplxFreq;
        RFPerformanceS msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY;
        switch( srcSpecStruct.msrPerformMode )
        {
           case 'L':
               msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY; break; //< High linearity, best for tones and narrow bandwidth modulation standards
           case 'S':
               msrPerformMode = RF_PERFORMANCE_HIGH_SNR; break;       //< High signal-to-noise ratio, best for wide bandwidth modulation standards
           default:
               msrPerformMode = RF_PERFORMANCE_HIGH_LINEARITY; break;
        }
        RFSyncModeS msrSyncMode = RF_SYNC_MODE_SYNCHRONOUS;
        if( srcSpecStruct.msrSyncMode == 'A' )
        {
            msrSyncMode = RF_SYNC_MODE_ASYNCHRONOUS;
        }
        IntS msrRfHarm = srcSpecStruct.msrRfHarm;

        /////////////////////
        // Setup for Plotting
        /////////////////////
        IntS plotRfNum  = numRFFreqs;  if( rfNum != 0 )
            plotRfNum = rfNum;
        IntS plotLvlNum = numRFLevels; if( lvlNum != 0 )
            plotLvlNum = lvlNum;
        FloatS1D plotRFFreqsData(numRFFreqs);
        FloatS1D plotRFLevelsData(numRFLevels);
        FloatS1D plotRFFreqsLimitMax(numRFFreqs, srcSpecStruct.tolerance);
        FloatS1D plotRFFreqsLimitMin(numRFFreqs, -srcSpecStruct.tolerance);
        FloatS1D plotRFLevelsLimitMax(numRFLevels, srcSpecStruct.tolerance);
        FloatS1D plotRFLevelsLimitMin(numRFLevels, -srcSpecStruct.tolerance);
        ArrayOfFloatS1D plotRFFreqsArrayOfS1D(srcPins.GetNumPins(), plotRFFreqsData);

        ArrayOfFloatS1D plotRFFreqsLimitMaxArrayOfS1D(numRFLevels, plotRFFreqsLimitMax);
        ArrayOfFloatS1D plotRFFreqsLimitMinArrayOfS1D(numRFLevels, plotRFFreqsLimitMin);
        Array2DOfFloatS1D plotRFFreqsArray2DOfS1D(numRFLevels, plotRFFreqsArrayOfS1D);
        BoolS limitsPlotted = false;

        ////////////////////
        // Loop through Pins
        ////////////////////
        for( IntS pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex )
        {
            APP_TRACE("pinIndex", pinIndex)

            PinM srcPin = srcPins[pinIndex];
            PinM msrPin = msrPins[pinIndex];

            // Define RF Setups
            RF.DefineSetup("SetupSrcMsr", srcPin, RF_SOURCE_CW);;
            RF.DefineSetup("SetupSrcMsr", msrPin, RF_MEASURE);
            RF.ResolveSetup("SetupSrcMsr");
            if( RFDIAG.GetSetupResolved() == false )
                ERR.ReportError(ERR_INTERNAL, "RF Source Setup did not resolve.", UTL_VOID, SITE_1, msrPin);
            RF.SelectSetup("SetupSrcMsr");

            //////////////////////////////
            // Loop through RF frequencies
            //////////////////////////////
            for( IntS rfFreqIndex = 0; rfFreqIndex < numRFFreqs; ++rfFreqIndex )
            {
                // Skip all but selected rfNum
                if( rfNum != 0  && rfNum != rfFreqIndex + 1 )
                {
                    APP_TRACE("Skipping rfFreqIndex", rfFreqIndex)
                    continue;
                }
                APP_TRACE("rfFreqIndex", rfFreqIndex)
                APP_TRACE("rfFreqsS1D[rfFreqIndex]", rfFreqsS1D[rfFreqIndex])
                FloatS rfFreq = rfFreqsS1D[rfFreqIndex];

                //////////////////////
                // Measure offset beteen Autocal power meter and NH measure
                //////////////////////
                FloatM pwrSenRdgM = 0.0;
                FloatS nhMsrOffsetS = 0.0;
                FloatS msrSrcPwrS = 0.0;
                FloatS srcToMsrCableCFS = 0.0;    // Src to Msr Pin Loadboard CF
                FloatS srcCableCFS = 0.0;
                FloatS msrCableCF = 0.0;
                FloatS cableCalFactor = 0.0;
                FloatS pwrSenRdgS = 0.0;
                FloatM1D lbCF;

                    // Set Source to lowest RF level that the power meter can handle and frequency
                    FloatS srcMsrOffsetLevel = -50.0;
                    APP_TRACE("SetSource", srcMsrOffsetLevel)
                    RF.SetSource(srcPin, srcMsrOffsetLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
                    RF.SetSourceLevelOffset (srcPin, 0.0);

                    // Connect srcPin to AutoCalLoadBoard power sensor and mesaure
                    RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);
                    TIME.Wait(5e-3);
                    RF.MeasureAutoCalLoadBoardPower(srcPin, srcMsrOffsetLevel, rfFreq, pwrSenRdgM, srcMsrOffsetLevel);
                    APP_TRACE("RF.MeasureAutoCalLoadBoardPower", pwrSenRdgM[SITE_1])
                    pwrSenRdgS = pwrSenRdgM[SITE_1];

                    // Then measure with the NH by connecting srcPin to msrPin through AutoCalLoadBoard
                    RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
                    TIME.Wait(5e-3);
                    RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, rfFreq, lbCF, UTL_VOID);
                    srcToMsrCableCFS = MATH.Log(FloatS(lbCF[SITE_1][2] * lbCF[SITE_1][2] + lbCF[SITE_1][3] * lbCF[SITE_1][3] + 1e-21)) * 10.0;

                    IntM srcChan = srcPin.GetSlotChannel();
                    IntM msrChan = msrPin.GetSlotChannel();
                    srcCableCFS = GetCableLoss(srcChan[SITE_1], rfFreq);
                    msrCableCF = GetCableLoss(msrChan[SITE_1], rfFreq); 
                    
                    srcToMsrCableCFS += srcCableCFS + msrCableCF;

                    // Setup to Measure
                    if( !SYS.TesterSimulated() )
                    {
                        NHSetMeasure(msrPin, msrRfMode, srcMsrOffsetLevel, rfFreq, 1e3, digAvgs, digAvgMode, msrPerformMode, msrSyncMode, false);
                        RF.Prepare();
                        // Debug Delay
                        if(DebugMeasDelay>1.0e-9)
                        {
                            TIME.Wait(DebugMeasDelay);
                        }
                        RF.StartMeasure(msrPin);
                    }

                    // Read Actual Measurement
                    FloatM NHRdgM;
                    if( !SYS.TesterSimulated() )
                    {
                        //RF.SetTimeout( 100e-3 );
                        //BoolM rf_timeout = RF.Wait( msrPin );
                        NHRdgM = NHReadPower(msrPin);
                        msrSrcPwrS = NHRdgM[SITE_1];
                    }
                    APP_TRACE("RF.ReadPower", msrSrcPwrS)

                    nhMsrOffsetS = (pwrSenRdgS-srcCableCFS) - (msrSrcPwrS-srcToMsrCableCFS);
                    APP_TRACE("pwrSenRdgS", pwrSenRdgS)
                    APP_TRACE("srcCableCFS", srcCableCFS)
                    APP_TRACE("msrSrcPwrS", msrSrcPwrS)
                    APP_TRACE("srcToMsrCableCFS", srcToMsrCableCFS)
                    APP_TRACE("nhMsrOffsetS", nhMsrOffsetS)


                //////////////////////
                // Loop through levels
                //////////////////////
                for( IntS rfLevelIndex = 0; rfLevelIndex < numRFLevels; ++rfLevelIndex )
                {
                    // Skip all but selected lvlNum
                    if( lvlNum != 0  && lvlNum != rfLevelIndex + 1 )
                    {
                        APP_TRACE("Skipping rfLevelIndex", rfLevelIndex)
                        continue;
                    }
                    APP_TRACE("rfLevelIndex", rfLevelIndex)
                    APP_TRACE("rfLevelsS1D[rfLevelIndex]", rfLevelsS1D[rfLevelIndex])

                    //////////////////////////////
                    // Make Autocal Connection
                    //////////////////////////////

                    // Measure src pin at freq and level
                    FloatS srcLevel = rfLevelsS1D[rfLevelIndex];
                    FloatS srcRFAcc = 0.0;

                    bool usePowerSensor = (srcLevel >= minPwrSensorLvl);
                    if( usePowerSensor )
                    {
                        // Set Source to ideal RF level and frequency
                        APP_TRACE("SetSource", srcLevel)
                        RF.SetSource(srcPin, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
                        RF.SetSourceLevelOffset (srcPin, 0.0);

                        // Connect srcPin to AutoCalLoadBoard power sensor and mesaure
                        RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);
                        TIME.Wait(5e-3);
                        FloatM lbPower;
                        RF.MeasureAutoCalLoadBoardPower(srcPin, srcLevel, rfFreq, lbPower, srcLevel);
                        APP_TRACE("RF.MeasureAutoCalLoadBoardPower", lbPower[SITE_1])

                        // Compute the measurement error
                        msrSrcPwrS = lbPower[SITE_1];
						cableCalFactor = GetCableLoss(srcChan[SITE_1], rfFreq); 
						APP_TRACE("Source Cable Loss", cableCalFactor)
						srcRFAcc = srcLevel - (msrSrcPwrS - cableCalFactor);

                    }
                    else // Measure using NH digitizer
                    {
                        // Set Source to ideal RF level and frequency
                        APP_TRACE("SetSource", srcLevel)
                        RF.SetSource(srcPin, srcLevel, rfFreq, RF_PERFORMANCE_HIGH_SNR);
                        RF.SetSourceLevelOffset (srcPin, 0.0);

                        // Connect srcPin to msrPin through AutoCalLoadBoard
                        RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU);
                        TIME.Wait(5e-3);

                        // Set Measure
                        if( !SYS.TesterSimulated() )
                            NHSetMeasure(msrPin, msrRfMode, srcLevel, rfFreq, 1e3, digAvgs, digAvgMode, msrPerformMode, msrSyncMode, false);

                        // Set Measure
                        //APP_TRACE("", 0)
                        //APP_TRACE("msrPin", msrPin)
                        //APP_TRACE("msrRfMode", msrRfMode)
                        //APP_TRACE("srcLevel", srcLevel)
                        //APP_TRACE("rfFreq", rfFreq)
                        //APP_TRACE("msrPerformMode", msrPerformMode)
                        //APP_TRACE("msrSyncMode", msrSyncMode)
                        //APP_TRACE("RF.SetMeasure", 0)

                        // Prepare
                        APP_TRACE("RF.Prepare", 0)
                        if( !SYS.TesterSimulated() )
                            RF.Prepare();

                        // Trace
                        if( RFTrace )
                        {
                            APP_TRACE("RF.Dump", 0)
                            for( UnsignedS brick = 1; brick <= RFDIAG.GetNumBricks(); ++brick  ) RFDIAG.Dump(brick);
                        }

                        // Debug Delay
                        if(DebugMeasDelay>1.0e-9)
                        {
                            TIME.Wait(DebugMeasDelay);
                        }

                        // Trigger
                        APP_TRACE("RF.StartMeasure", 0)
                        if( !SYS.TesterSimulated() )
                            RF.StartMeasure(msrPin);

                        // Read Actual Measurement
                        FloatM RdgM;
                        if( !SYS.TesterSimulated() )
                        {
                            //RF.SetTimeout( 100e-3 );
                            //BoolM rf_timeout = RF.Wait( msrPin );
                            RdgM = NHReadPower(msrPin);
                            msrSrcPwrS = RdgM[SITE_1];
                        }
                        else
                        {
                            msrSrcPwrS = rfLevelsS1D[rfLevelIndex];
                        }
                        APP_TRACE("RF.ReadPower", 0)

                        FloatM1D lbCalf;
                        FloatM1D simCalf(4, 0);
                        simCalf[SITE_1][2] = 1.0;
                        if( !SYS.TesterSimulated() ) // TODO: fix RF.ReadAutoCalLoadBoardFactors?
                        {
                            RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, rfFreq, lbCalf, UTL_VOID);
                            srcToMsrCableCFS = MATH.Log(FloatS(lbCalf[SITE_1][2] * lbCalf[SITE_1][2] + lbCalf[SITE_1][3] * lbCalf[SITE_1][3] + 1e-21)) * 10.0;

                            IntM srcChan = srcPin.GetSlotChannel();
                            IntM msrChan = msrPin.GetSlotChannel();
                            cableCalFactor = GetCableLoss(srcChan[SITE_1], rfFreq) + GetCableLoss(msrChan[SITE_1], rfFreq); 
                            srcToMsrCableCFS += cableCalFactor;
                        }

                        // Compute the measurement error
                        APP_TRACE("srcLevel", srcLevel)
                        APP_TRACE("msrSrcPwrS", msrSrcPwrS)
                        APP_TRACE("srcToMsrCableCFS", srcToMsrCableCFS)
                        srcRFAcc = srcLevel - (msrSrcPwrS - srcToMsrCableCFS) - nhMsrOffsetS;

                    } // else // Measure using NH digitizer

                    // Datalog with unique TestID for freq and level
                    FloatS tolerance = 0.75;
                    tolerance = srcSpecStruct.tolerance;
                    FloatS loLimit = -tolerance;
                    FloatS hiLimit = tolerance;
                    IntS minorID =  GetMinorID(srcSpecStruct, specIndex, rfFreqIndex, rfLevelIndex);

                    StringS dlogString = GetDlogString(specIndex, srcSpecStruct, rfFreqIndex, rfFreq, rfLevelIndex, srcLevel, usePowerSensor);

                    APP_TRACE("DLOG.Value", 0)
                    if( SYS.TesterSimulated() ) srcRFAcc = 0.0;
                    TMResultM testResultM = DLOG.Value(srcPin, srcRFAcc, loLimit, hiLimit, "", dlogString, UTL_VOID, UTL_VOID, minorID, ER_PASS, true);
                    TMResultS testResultS = testResultM[SITE_1];
                    if( testResultS != TM_PASS )
                        boolRtn = false;  // TODO: change return to be TMResultS

                    // Expanded Datalog
                    if( ExpandedDatalog || (testResultS!=TM_PASS) )
                    {
                        std::cout << "\t\tSourceLevel   = " << srcLevel << std::endl;
                        std::cout << "\t\tSrcToMsrCF    = " << srcToMsrCableCFS << std::endl;
                        std::cout << "\t\tMsrSrcPwr     = " << msrSrcPwrS << std::endl;
                        std::cout << "\t\tSrcRFAccuracy = " << srcRFAcc << std::endl;
                    }

                    // Save plot data
                    APP_TRACE("Save plot data", 0)
                    plotRFFreqsLimitMaxArrayOfS1D[rfLevelIndex][rfFreqIndex] = hiLimit;
                    plotRFFreqsLimitMinArrayOfS1D[rfLevelIndex][rfFreqIndex] = loLimit;
                    plotRFFreqsArray2DOfS1D[rfLevelIndex][pinIndex][rfFreqIndex] = srcRFAcc;

                } // for( IntS rfLevelIndex
                DLOG.Text("");
            } // for( IntS rfFreqIndex

        } // for( int pinIndex

        if( 1 ) //EnablePlots )
        {
            for( IntS rfLevelIndex = 0; rfLevelIndex < numRFLevels; ++rfLevelIndex )
            {
                // Skip all but selected lvlNum
                if( lvlNum != 0  && lvlNum != rfLevelIndex + 1 )
                {
                    continue;
                }
                StringS plotFileName = StringS("SrcAcc_RF_PlotFile_Spec") + (specIndex+1).GetText() + StringS("_LV") + IntS(rfLevelIndex+1).GetText() + StringS("_SN") + NHSerialNumbersStr;
                StringS plotTitle = StringS("Spec") + (specIndex + 1).GetText() + StringS(" Src Accuracy RF Frequencies (")
                   + FloatS(srcSpecStruct.rfFreqMin).GetText() + StringS("Hz to ") + FloatS(srcSpecStruct.rfFreqMax).GetText() + StringS("Hz") + (srcSpecStruct.useFreqFile ? ")" :  + StringS(" by ") + FloatS(srcSpecStruct.rfFreqStep).GetText() + StringS("Hz) "))
                   + StringS(" LV") + (rfLevelIndex+1).GetText() + StringS("(") + ((FloatS)rfLevelsS1D[rfLevelIndex]).GetText() + StringS("dBm)")
                   + StringS((rfLevelsS1D[rfLevelIndex]) >= minPwrSensorLvl ? "PowerSensor" : "NHReadPower" );

                PlotXYArrayOfFloatS1D(
                   plotRFFreqsArray2DOfS1D[rfLevelIndex],           // the plot ArrayOfFloatS1D
                   plotRFFreqsLimitMaxArrayOfS1D[rfLevelIndex],     // the plot LimitsMax array
                   plotRFFreqsLimitMinArrayOfS1D[rfLevelIndex],     // the plot LimitsMin array
                   plotFileName,                                    // plotFileName,
                   plotTitle,                                       // plotTitle,
                   srcPins,                                         // pin names are used for series labels
                   StringS("Freq (Hz)"),                            // X-axis Label,
                   StringS("Error (dB)"),                           // Y-axis Label,
                   rfFreqsS1D,                                      // X-axis data test points ( rfFreqsS1D, rfLevelsS1D)
                   1.0,                                              // X-axis scale multiplier
                   EnablePlots
                   );

            } // for( IntS rfLevelIndex

        } // if( EnablePlots )

    } // for( int specIndex

    ////////////////////
    // Disconnect Accuracy
    ////////////////////
    APP_TRACE("Disconnect Accuracy", 0)

    // Display the Key to the Datalog Description
    if( ExpandedDatalog )
    {
        DLOG.Text("DATALOG DESCRIPTION KEY:");
        DLOG.Text("         SrcRFAcc:");
        DLOG.Text("         SPEC");
        DLOG.Text("         <spec line number from SrcSpecFile>");
        DLOG.Text("         RF");
        DLOG.Text("         <rfFreqNum>");
        DLOG.Text("         <rfFreq>Hz");
        DLOG.Text("         LV");
        DLOG.Text("         <srcLevelNum>");
        DLOG.Text("         <srcLevel>dBm");
        DLOG.Text("         IF");
        DLOG.Text("         <msrIffreqNum>");
        DLOG.Text("         <msrIffreq LO offset>Hz");
        DLOG.Text("         <msrRfMode>      //S=Scalar I=Incident R=Reflected L=Loopback");
        DLOG.Text("         <msrIfFltType>   // L=lowpass B=bandpass H=highpass");
        DLOG.Text("         <msrIfFltFreq>Hz");
        DLOG.Text("         <msrIfDplxFreq>Hz// 0=Not Applicable");
        DLOG.Text("         <msrPerformMode> // H=High S=SNR");
        DLOG.Text("         <msrSyncMode>    // S=Sync A=Async");
        DLOG.Text("         <msrRfHarm>");
        DLOG.Text("         <digSamples>");
        DLOG.Text("         <digFltType>     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject");
        DLOG.Text("         <digFltFreq>");
        DLOG.Text("         <digPrecision>   // H=High L=Low");
        DLOG.Text("         <digAvgs>");
        DLOG.Text("         <digAvgMode>;    // U=UTP P=Power");
        DLOG.Text("         <digLoops>");
        DLOG.Text("         <digLowSample>   // 1=True 0=False");
        DLOG.Text("         <digSyncDDC>     // 1=True 0=False");
        DLOG.Text("         <digUTPSync>     // 1=True 0=False");
        DLOG.Text("    Typical Description:");
        DLOG.Text("    SrcRFAcc: SPEC1 RF3 1e+08Hz LV1 -70dBm IF1 4.998e+06Hz S L 5e+07Hz 0Hz S Harm1 2.4576e+07Hz 4096 L 2e+08 H 16 U 1 0 0 0");
    }


		//Park the source at a frequency that is not used by any other measurement in the verify to avoid leakage issues. 
		for( IntS pinIndex = 0; pinIndex < srcPins.GetNumPins(); ++pinIndex )
        {
            APP_TRACE("pinIndex", pinIndex)

            PinM srcPin = srcPins[pinIndex];
             // Define RF Setups
            RF.DefineSetup("SetupSrcMsr", srcPin, RF_SOURCE_CW);;
            RF.ResolveSetup("SetupSrcMsr");
            
            RF.SelectSetup("SetupSrcMsr");
            
            RF.SetSource(srcPin, -120.0,  345.6789e6);

            
            
		}


    return boolRtn;
}




BoolS GetNHSourceSpec(const StringS& srcSpecFile, SrcSpecList& srcSpecList)
{
    BoolS boolRtn = true;

    SrcSpecStruct defaultSpec;

    defaultSpec.rfFreqMin = 80.0e6;
    defaultSpec.rfFreqMax = 100.0e6;
    defaultSpec.rfFreqStep = 10.0e6;
    defaultSpec.useFreqFile = 0;
    defaultSpec.srcLvlMin = -70.0;
    defaultSpec.srcLvlMax = 5.0;
    defaultSpec.srcLvlStep = 3.0;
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
    defaultSpec.digPrecision = 'H';    // H=High S=SNR
    defaultSpec.digAvgs = 16;
    defaultSpec.digAvgMode = 'U';
    defaultSpec.digLoops = 1;
    defaultSpec.digLowSample = 0;
    defaultSpec.digSyncDDC = 0;
    defaultSpec.digUTPSync = 0;
    defaultSpec.tolerance = 0.75;


    // Temp development assignment
    //specList.push_back( defaultSpec );

    IntS numSpecs = ReadSrcSpecFile(srcSpecFile, srcSpecList);
    if( numSpecs < 1 )
    {
        boolRtn = false;
    }

    // Open SpecFile and Read into SpecList

    return boolRtn;
}

IntS GetRFSrcFreqs(SrcSpecStruct& srcSpecStruct, FloatS1D& rfFreqsS1D)
{
    IntS numRfFreqs = 1;
    if( (srcSpecStruct.rfFreqMax <= srcSpecStruct.rfFreqMin) || (srcSpecStruct.rfFreqMax == 0) || (srcSpecStruct.rfFreqStep == 0) )
    {
        // Just one frequency specified
        rfFreqsS1D.Resize(numRfFreqs, SV_CONTENT_LOSE);
        rfFreqsS1D[0] = srcSpecStruct.rfFreqMin;
    }
    else if( srcSpecStruct.useFreqFile)
    {
        IntS fileHandle = IO.Open("../DataFiles/FrequencyList.txt", "r");
        IntS errorNumber = IO.GetErrorNumber();
        if( fileHandle == 0 )
        {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file;" + IO.GetErrorText(errorNumber),
                            errorNumber, NO_SITES, UTL_VOID);}
        FloatS freq;
        int maxFreqs = 1000;
        FloatS1D freqS1D (1000);
        int fdx = 0;
        while( IO.Scan(fileHandle, "%f", freq) > 0 && fdx <= maxFreqs)
        {
            if( freq >= srcSpecStruct.rfFreqMin && freq <= srcSpecStruct.rfFreqMax )
            {
                freqS1D[fdx++] = freq;
            }
        }
        numRfFreqs = fdx;
        IO.Close(fileHandle);
        freqS1D.Resize(numRfFreqs, SV_CONTENT_KEEP);
        rfFreqsS1D = freqS1D;
    }
    else
    {
        // More than one frequency specified
        numRfFreqs = (srcSpecStruct.rfFreqMax - srcSpecStruct.rfFreqMin) / srcSpecStruct.rfFreqStep + 1;
        if( (srcSpecStruct.rfFreqMin + numRfFreqs * srcSpecStruct.rfFreqStep) < srcSpecStruct.rfFreqMax )
            ++numRfFreqs;
        rfFreqsS1D.Resize(numRfFreqs, SV_CONTENT_LOSE);
        int rfIndex = 0;
        for( double freq = srcSpecStruct.rfFreqMin; freq <= srcSpecStruct.rfFreqMax; freq += srcSpecStruct.rfFreqStep, ++rfIndex )
        {
            rfFreqsS1D[rfIndex] = freq;
        }
    }
    return (numRfFreqs);
}

IntS GetRFSrcLevels(SrcSpecStruct& srcSpecStruct, FloatS1D& levelsS1D)
{
    IntS numLevels = 1;
    if( (srcSpecStruct.srcLvlMax <= srcSpecStruct.srcLvlMin) || (srcSpecStruct.srcLvlStep == 0) )
    {
        // Just one level specified
        levelsS1D.Resize(numLevels, SV_CONTENT_LOSE);
        levelsS1D[0] = srcSpecStruct.srcLvlMin;
    }
    else
    {
        // More than one level specified
        numLevels = (srcSpecStruct.srcLvlMax - srcSpecStruct.srcLvlMin) / srcSpecStruct.srcLvlStep + 1; 
        if( (srcSpecStruct.srcLvlMin + numLevels * srcSpecStruct.srcLvlStep) < srcSpecStruct.srcLvlMax )
            ++numLevels;
        levelsS1D.Resize(numLevels, SV_CONTENT_LOSE);
        int lIndex = 0;
        for( double level = srcSpecStruct.srcLvlMin; level <= srcSpecStruct.srcLvlMax; level += srcSpecStruct.srcLvlStep, ++lIndex )
        {
            levelsS1D[lIndex] = level;
        }
    }
    return (numLevels);
}

IntS GetMinorID(SrcSpecStruct& srcSpecStruct, IntS& specIndex, IntS& rfFreqIndex, IntS& rfLevelIndex)
{
    IntS MinorID = 100000000 + (specIndex+1)*10000000 + (rfLevelIndex+1)*10000 + (rfFreqIndex+1)*1;

    return (MinorID);
}


StringS GetDlogString(IntS& specIndex, SrcSpecStruct& srcSpecStruct, IntS& rfFreqIndex, FloatS& rfFreq, IntS& rfLevelIndex, FloatS& srcLevel, bool& usePowerSensor)
{
    char zmsrRfMode[2] = { srcSpecStruct.msrRfMode, 0 };
    char zmsrIfFltType[2] = { srcSpecStruct.msrIfFltType, 0 };
    char zmsrSyncMode[2] = { srcSpecStruct.msrSyncMode, 0 };
    char zdigFltType[2] = { srcSpecStruct.digFltType, 0 };
    char zmsrPerformMode[2] = { srcSpecStruct.msrPerformMode, 0 };
    char zdigAvgMode[2] = { srcSpecStruct.digAvgMode, 0 };
    char zdigPrecision[2] = { srcSpecStruct.digPrecision, 0 };
    StringS dlogString;

    if( usePowerSensor )
    {
        dlogString = "SrcRFAcc: "
           + StringS("SPEC") + (specIndex + 1).GetText() + StringS(" ")
           + StringS("RF") + (rfFreqIndex + 1).GetText() + StringS(" ")
           + rfFreq.GetText() + StringS("Hz ")
           + StringS("LV") + (rfLevelIndex + 1).GetText() + StringS(" ")
           + srcLevel.GetText() + StringS("dBm ")
           + StringS("RF_AUTOCAL_POWER_SENSOR ");
    }
    else
    {
        dlogString = "SrcRFAcc: "
           + StringS("SPEC") + (specIndex + 1).GetText() + StringS(" ")
           + StringS("RF") + (rfFreqIndex + 1).GetText() + StringS(" ")
           + rfFreq.GetText() + StringS("Hz ")
           + StringS("LV") + (rfLevelIndex + 1).GetText() + StringS(" ")
           + srcLevel.GetText() + StringS("dBm ")
           + StringS("NHReadPower") + StringS(" ")
           + StringS(zmsrRfMode) + StringS(" ")
           + StringS(zmsrIfFltType) + StringS(" ")
           + FloatS(srcSpecStruct.msrIfFltFreq).GetText() + StringS("Hz ")
           + FloatS(srcSpecStruct.msrIfDplxFreq).GetText() + StringS("Hz ")
           + StringS(zmsrSyncMode) + StringS(" ")
           + FloatS(srcSpecStruct.digRate).GetText() + StringS("Hz ")
           + IntS(srcSpecStruct.digSamples).GetText() + StringS(" ")
           + StringS(zdigFltType) + StringS(" ")
           + FloatS(srcSpecStruct.digFltFreq).GetText() + StringS(" ")
           + StringS(zdigPrecision) + StringS(" ")
           + IntS(srcSpecStruct.digAvgs).GetText() + StringS(" ")
           + StringS(zdigAvgMode) + StringS(" ")
           + IntS(srcSpecStruct.digLoops).GetText() + StringS(" ")
           + BoolS(srcSpecStruct.digLowSample).GetText() + StringS(" ")
           + BoolS(srcSpecStruct.digSyncDDC).GetText() + StringS(" ")
           + BoolS(srcSpecStruct.digUTPSync).GetText() + StringS(" ");
    }
    return (dlogString);
}


std::vector<std::string> splitString(const std::string& st)
{
    std::vector<std::string> tokens;
    size_t comment_found = 0;
    size_t delimiter_found = 0;
    unsigned long string_stop = st.size() - 1; //This marks the last element of the string that we can use
    unsigned long string_start = 0;

    comment_found = st.find("#");  //Find a comment on the line
    if( comment_found == std::string::npos )    //We didnt find a comment
    {
        // printf("            No Comment on line\n");
        string_stop = st.size();
    }
    else
    {
        string_stop = comment_found;
        //  printf("        Comment found at: %u\n", string_stop);
    }

    if( string_start == string_stop ) //All comment line, just return nothing
    {
        //printf("        All Comment, returning\n");
        return (tokens);
    }
    const char *delims = ",";
    std::string no_comment_string = st.substr(string_start, string_stop - string_start);
    no_comment_string += "\n";
    // printf("%s\n", no_comment_string.c_str());
    delimiter_found = no_comment_string.find_first_of(delims);
    while( delimiter_found != std::string::npos )
    {
        // printf("        start %i   stop %i   delim loc %i\n", string_start, string_stop, delimiter_found);
        tokens.push_back(no_comment_string.substr(string_start, delimiter_found - string_start));
        // printf("            token = %s\n", tokens[tokens.size()-1].c_str());
        string_start =  delimiter_found  + 1;
        delimiter_found = no_comment_string.find_first_of(delims, string_start); // string_stop-string_start+1);
    }

    // Remove whitespace from the tokens vector
    // Any token that is entirely whitespace gets removed
    // Whitespace from individual tokens remain.
    unsigned num_tokens = tokens.size();
    for( int i = 0; i < num_tokens; i++ )
    {
        delimiter_found = tokens[i].find_first_not_of("\t\n\v\f\r ");
        if( delimiter_found == std::string::npos )
        {
            tokens.erase(tokens.begin() + i);
            i--;
            num_tokens = tokens.size();
        }
    }

    if( 0 )
    {
        //Debug print this stuff off
        num_tokens = tokens.size();
        for( int i = 0; i < num_tokens; i++ )
        {
            printf("           new token = %s\n", tokens[i].c_str());
        }
    }
    return (tokens);
}


IntS ReadSrcSpecFile(const StringS& filename, SrcSpecList& srcSpecList)
{
    int lineIndex   = 0;
    int lineNum     = lineIndex + 1;
    int count       = 0;
    std::ifstream ifs(filename);
    std::string lineString;

    // Make sure the SpecList is empty
    srcSpecList.clear();

    if( ifs.is_open() )
    {
        while( getline(ifs, lineString) )
        {
            APP_TRACE("lineString", lineString)
            std::vector<std::string> lineVector = splitString(lineString);
            int count = lineVector.size();

            // process spec lines
            if( count > 0 && lineVector[0] != "#" )
            {
                if( count == 29 )
                { // Valid number of spec parameters on line to process

                    // process the spec line
                    SrcSpecStruct srcSpecStruct;

                    sscanf(lineVector[0].c_str(), "%lf", &srcSpecStruct.rfFreqMin);  // Hz
                    sscanf(lineVector[1].c_str(), "%lf", &srcSpecStruct.rfFreqMax);  // Hz
                    sscanf(lineVector[2].c_str(), "%lf", &srcSpecStruct.rfFreqStep); // Hz
                    sscanf(lineVector[3].c_str(), "%d", &srcSpecStruct.useFreqFile);      // 1=True 0=False
                    sscanf(lineVector[4].c_str(), "%lf", &srcSpecStruct.srcLvlMin);     //dBm
                    sscanf(lineVector[5].c_str(), "%lf", &srcSpecStruct.srcLvlMax);     //dBm
                    sscanf(lineVector[6].c_str(), "%lf", &srcSpecStruct.srcLvlStep);    //dBm
                    sscanf(lineVector[7].c_str(), "%lf", &srcSpecStruct.msrIfFreqMin);  // Hz
                    sscanf(lineVector[8].c_str(), "%lf", &srcSpecStruct.msrIfFreqMax);  // Hz
                    sscanf(lineVector[9].c_str(), "%lf", &srcSpecStruct.msrIfFreqStep); // Hz
                    sscanf(lineVector[10].c_str(), " %c", &srcSpecStruct.msrRfMode);     // S=Scalar I=Incident R=Reflected L=Loopback
                    sscanf(lineVector[11].c_str(), " %c", &srcSpecStruct.msrIfFltType);  // L=lowpass B=bandpass H=highpass
                    sscanf(lineVector[12].c_str(), "%lf", &srcSpecStruct.msrIfFltFreq);  // Hz
                    sscanf(lineVector[13].c_str(), "%lf", &srcSpecStruct.msrIfDplxFreq); // Hz
                    sscanf(lineVector[14].c_str(), " %c", &srcSpecStruct.msrPerformMode); // L=Linearity S=SNR
                    sscanf(lineVector[15].c_str(), " %c", &srcSpecStruct.msrSyncMode);   // S=Sync A=Async
                    sscanf(lineVector[16].c_str(), "%d", &srcSpecStruct.msrRfHarm);      // N
                    sscanf(lineVector[17].c_str(), "%lf", &srcSpecStruct.digRate);        // Hz
                    sscanf(lineVector[18].c_str(), "%d", &srcSpecStruct.digSamples);      // N
                    sscanf(lineVector[19].c_str(), " %c", &srcSpecStruct.digFltType);     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
                    sscanf(lineVector[20].c_str(), "%lf", &srcSpecStruct.digFltFreq);     // Hz
                    sscanf(lineVector[21].c_str(), " %c", &srcSpecStruct.digPrecision);   // H=High L=Low
                    sscanf(lineVector[22].c_str(), "%d", &srcSpecStruct.digAvgs);         // N
                    sscanf(lineVector[23].c_str(), " %c", &srcSpecStruct.digAvgMode);     // U=UTP P=Power
                    sscanf(lineVector[24].c_str(), "%d", &srcSpecStruct.digLoops);        // N
                    sscanf(lineVector[25].c_str(), "%d", &srcSpecStruct.digLowSample);    // 1=True 0=False
                    sscanf(lineVector[26].c_str(), "%d", &srcSpecStruct.digSyncDDC);      // 1=True 0=False
                    sscanf(lineVector[27].c_str(), "%d", &srcSpecStruct.digUTPSync);      // 1=True 0=False
                    sscanf(lineVector[28].c_str(), "%lf", &srcSpecStruct.tolerance);      // dB

                    // add each struct for each line to the list
                    srcSpecList.push_back(srcSpecStruct);

                }
                else
                { // Incorrect number of spec parameters
                    std::cout << "Incorrect number of spec parameters on line " << lineNum << "of Spec file " << filename << std::endl;
                }
            } // if( count>
            ++lineIndex;
            lineNum = lineIndex + 1;
        } // while( getline
    }
    else
    {
        std::cout << "Could not open file: " << filename << std::endl;
    }
    return (srcSpecList.size());
}

void NHSetMeasure(  PinM            msrPin, 
                    RFMeasureModeS  mode, 
                    FloatM          maxLevel, 
                    FloatM          freq, 
                    FloatM          resBand, 
                    UnsignedS       averages, 
                    RFAverageModeS  avgMode,
                    RFPerformanceS  msrPerformMode, 
                    RFSyncModeS     syncMode,
                    BoolS           lowP)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
    FloatS if_filter=1.5 * MATH.Abs(loOffset);
    FloatS dig_filter=100e6;

    RF.SetMeasureUser( msrPin, mode, maxLevel, freq, loOffset, RF_FILTER_LOW_PASS, if_filter,
			                UTL_VOID, msrPerformMode, syncMode);

    if(lowP)
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_LOW_PRECISION, averages, avgMode, 1, false);
    else
        RF.SetDigitizer  ( msrPin, samplerate, ARY_SZ, dig_filter, RF_HIGH_PRECISION, averages, avgMode, 1, false);
}

FloatM NHReadPower(PinM MsrPin)
{
    //*** RF Source to Measure CW Loopback
    IntS ARY_SZ = (1024*32);
    FloatM1D rdData(ARY_SZ);
    FloatM1D simData(ARY_SZ);
    FloatM rf_msr_cf;
    FloatM power;

    FloatS samplerate=102.4e6;
    FloatS loOffset = -1.0*(samplerate/ARY_SZ)*MATH.Round(41e6 / (samplerate/ARY_SZ));
	//printf("   loOffset: %.2f\n", loOffset.GetScalarValue());
    IntS if_bin = MATH.Round(MATH.Abs(loOffset) / (samplerate/ARY_SZ));
	//printf("   if_bin: %d\n", if_bin.GetScalarValue());
    FloatM1D spectrum(rdData.GetSize()/2+1);

    RF.ReadCalFactorsRF(MsrPin , rf_msr_cf);

    FloatM ifMsrCalFactorM;
    FloatM msrIfFreqM = loOffset;
    RF.ReadCalFactorsIF(MsrPin , msrIfFreqM, ifMsrCalFactorM);

	//printf("rf_msr_cf: "); rf_msr_cf[SITE_1].Print();
    RF.ReadTimeDomain  (MsrPin , RF_DATA_RAW, rdData, simData );

    spectrum = MATH.Sqrt((MATH.PowerFFT(rdData)+1e-18)/2.0);
    spectrum = CONV.VoltsTodBm( spectrum, 50.0 ) + rf_msr_cf + ifMsrCalFactorM;

	//for (int i=if_bin-10; i<if_bin+10; i++)
	//{
	//	printf("bin %d: ",i); spectrum[i][SITE_1].Print();
	//}

    power = spectrum [if_bin];
	//printf("Power in bin: "); power[SITE_1].Print();
    return power;
}

#if 1
void PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& plotArrayOfS1D,    // the plot ArrayOfFloatS1D
   FloatS1D plotLimitsMaxS1D,          // the plot LimitsMax array
   FloatS1D plotLimitsMinS1D,          // the plot LimitsMin array
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   PinML& pins,                        // pin names are used for series labels
   const StringS& xLabel,              // X-axis Label,
   const StringS& yLabel,              // Y-axis Label,
   FloatS1D& xData,                    // X-axis data test points ( array of freqs, levels)
   FloatS xScaleFactor,                // X-axis scale multiplier
   const BoolS& enablePlots,
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{ 

    IntS xyDataIdx; // series plot index -- note that 0 index is the x-axis indices
    IntS ySize = 1; // keeps track of the number of series to plot
    ySize += 2; // add 2 more series for max and min limits
    IntS numPoints = plotArrayOfS1D[0].GetSize();

    // x-axis indices
    xData *= xScaleFactor;

    for( UnsignedS pinIdx = 0; pinIdx < plotArrayOfS1D.GetSize(); ++pinIdx )
    {
        ++ySize;    // keeps track of the number of series to plot
    }// for( UnsignedS pinIdx

    FloatS2D    currentXYdata(ySize,numPoints);  // XY plot series
    StringS1D   XYheader(ySize,"");
    xyDataIdx = 0;
    XYheader[xyDataIdx] = title; // seriesDescription;
    svRow2Column(xData,currentXYdata,xyDataIdx);
    XYheader[++xyDataIdx] = "MaxLimit"; 
    svRow2Column(plotLimitsMaxS1D,currentXYdata,xyDataIdx);
    XYheader[++xyDataIdx] = "MinLimit"; 
    svRow2Column(plotLimitsMinS1D,currentXYdata,xyDataIdx);
    for( UnsignedS pinIdx = 0; pinIdx < plotArrayOfS1D.GetSize(); ++pinIdx )
    {
        XYheader[++xyDataIdx] = pins[pinIdx].GetName();
        svRow2Column(plotArrayOfS1D[pinIdx],currentXYdata,xyDataIdx);
    }// for( UnsignedS pinIdx

    if( enablePlots )
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if( 0)//savePngBool )
            plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else
            plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid( showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata,XYheader,"", "", false, false);
        if( 0 )//savePngBool )
            plotSV.DoPlot("/tmp/NHVrfSrc_"+plotFileName+".png");
        else
            plotSV.DoPlot();
        plotSV.Close();
    }// if (EnablePlot)

//    if( EnableWriteTmpPlotFiles ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/NHVrfSrc_")+plotFileName+".txt");
    if( 1 ) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/NHVrfSrc_")+plotFileName+".txt");

} // PlotXY3DArrayOfFloatS1D()

#endif
