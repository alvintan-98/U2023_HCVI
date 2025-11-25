/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckFilters.cpp
//
// Purpose: Checks the ADCs sample rates on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "REDDRAGONCheckTestIDRegistry.h"      // for localRegistry[]

using namespace DCV;



void REDDRAGONDIGHBCheckFilters::InitParams() // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    AddCharParameter("SelectedFilter", "0=All Filters, 1 = ByPass, 2 = 150MHz, 3 = 300MHz.", IntS(0));
    AddCharParameter("SelectedDigOption", "0=All DigOptions, Num = DigOption 1-6.", IntS(0));
    AddCharParameter("EnableFilterPlots", "TRUE=Enable Plotting.", BoolS(false));
}

void REDDRAGONDIGHBCheckFilters::TaskSetup() // Hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckFilters::TaskSetup", "EXIT");
	TaskPass = false;
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void REDDRAGONDIGHBCheckFilters::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false)
    {
        REDDRAGON_TRACE("REDDRAGONDIGHBCheckFilters::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("DIGHBCheckFilters");

    if(!REDDRAGONBase::IsDIGHB)
    {
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
            UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
            if (slot != -1)
            {
                if(!isBrickSelected(brickNum))
                    continue;
                
                StringS dlogMessage;
                dlogMessage = "DSP is not DIGHB. Skipping.";
                TaskPass &= DCV::GenericDlog::DLogPassMessage(slot, 0/*chan*/, 0/*testId*/, dlogMessage, "");
            }
        }
        return;
    }

    double          refPower;
    double          openPower;
    FloatS  		expected = 0.0;
    FloatS          loTol;
    FloatS          hiTol;
    FloatS  		loLimit;
    FloatS  		hiLimit;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 1e9;    // source frequency
    FloatS          srcLevel = 0.0; //-10.0;   // source level in dBm MSB mux input
    StringS         commentString = "";
    int             numDigits = 3;
    PinM            rfPin;
    PinML           rfPinML = "ALL_RED_DRAGON";
    RFGeneratorM1D  GeneratorID;

    double LOOffset = 1.11e6; //1.101e6;

    // Get Characterization Parameters
    GetCharParameters();

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

    TestedDigChanSet.clear();
    const unsigned int MAX_DIG_OPTIONS = 6;
    unsigned int numDig = 0;
    for( int brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        if(!isBrickSelected(brickNum))
            continue;

        //if(brickNum == 1) 
        //    rfPinML = IsDMDx ? "Slot20_RF_1+Slot20_RF_3+Slot20_RF_5+Slot20_RF_7+Slot20_RF_9+Slot20_RF_11+Slot20_RF_13+Slot20_RF_15" 
        //                     : "Slot228_RF_1+Slot228_RF_3+Slot228_RF_5+Slot228_RF_7+Slot228_RF_9+Slot228_RF_11+Slot228_RF_13+Slot228_RF_15";
        //else // brickNum == 2
        //    rfPinML = IsDMDx ? "Slot21_RF_2+Slot21_RF_4+Slot21_RF_6+Slot21_RF_8+Slot21_RF_10+Slot21_RF_12+Slot21_RF_14+Slot21_RF_16" 
        //                     : "Slot229_RF_2+Slot229_RF_4+Slot229_RF_6+Slot229_RF_8+Slot229_RF_10+Slot229_RF_12+Slot229_RF_14+Slot229_RF_16";

        // Check validity pin group
        if(rfPinML.ValidGroup() == false) throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

        // Loop through the digitizer options
        for( UnsignedS digOption = 1; digOption <= MAX_DIG_OPTIONS; ++digOption )
        {
            // allow for skipping non-selected digitizer option
            if(SelectedDigOption != 0 && (SelectedDigOption != digOption)) continue;

            REDDRAGON_TRACE("digOption = ",  digOption)

            for( int portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
            {
                rfPin = rfPinML[portModuleNum - 1];
                StringS rfPinS = rfPin.GetName();
                //cout << "\t\trfPinML name = " << rfPinS << endl;

                RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW, RF_DEFAULT_MODE);
                RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                RFDIAG.ResolveSetup("MySetup");

                if(RFDIAG.GetSetupResolved())
                {
                    UnsignedS ch, coaxIndex; // digitizer channel number, A or B coax index
                    if(GetDigitizerInfo(rfPin, digInfoString, ch, coaxIndex))
                    {
                        if(!IsDigChanTested(digInfoString))
                        {
                            numDig++;
                            if(ReddragonTrace) cout << "numDig = " << numDig << ", " << digInfoString << endl;
                        }
                    }
                }

            } // for PortModule
        } // for digOption

    } // for brickNum

    //--------------------------------------------------------------------------------------------------------
    // DIGHB Filters Test.
    //--------------------------------------------------------------------------------------------------------
    const unsigned int NUM_FREQS = 5;
    const unsigned int NUM_FILTERS = 3;
    double numSteps = 50.0;
    struct filterTest
    {
        StringS			nameStr;
        DSPFilterTypeS	filter;
        double			LOOffsetArray[NUM_FREQS];  // FC, FLL, FL, FH, & FHH
        StringS			freqPosStr[NUM_FREQS];     // FC, FLL, FL, FH, & FHH
    }
    filterTest[NUM_FILTERS] =
    {
        { "DIGHB_FILTER_BYPASS",            DSP_FILTER_BYPASS,   { 150.0e6,   20.0e6,  100.0e6,  200.0e6,  400.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
        { "DIGHB_FILTER_BANDPASS_150MHz",   DSP_FILTER_BANDPASS, { 150.0e6,   84.0e6,   97.0e6,  188.0e6,  215.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
        { "DIGHB_FILTER_BANDPASS_300MHz",   DSP_FILTER_BANDPASS, { 300.0e6,  170.0e6,  200.0e6,  400.0e6,  450.0e6 },   { "FC", "FLL", "FL", "FH", "FHH" } },
    };
    for( int filterIdx = 0; filterIdx < NUM_FILTERS; ++filterIdx )
    {
        // allow for skipping non-selected filters
        if(SelectedFilter != 0 && (SelectedFilter != (filterIdx + 1))) continue;

        // Get task test frequency parameters from xml if they exist and replace in LOOffsetArray
        for( int fposIdx = 1; fposIdx < NUM_FREQS; ++fposIdx )
        {
            FloatS testFreq = 0.0;
            if(GetTaskParameter(filterTest[filterIdx].nameStr + StringS("_") + filterTest[filterIdx].freqPosStr[fposIdx] + StringS("_Freq"), testFreq, testFreq))
            {
                filterTest[filterIdx].LOOffsetArray[fposIdx] = testFreq;
            }

        }
        DSPFilterTypeS filterType = filterTest[filterIdx].filter;
        double filterFreq = filterTest[filterIdx].LOOffsetArray[0];
        double startFreq = EnableFilterPlots ? 5e6 : filterTest[filterIdx].LOOffsetArray[1];
        double stopFreq  = EnableFilterPlots ? 100e6 + filterTest[filterIdx].LOOffsetArray[NUM_FREQS - 1] : filterTest[filterIdx].LOOffsetArray[NUM_FREQS - 1];
//		double stepFreq  = (filterTest[filterIdx].LOOffsetArray[NUM_FREQS-1] - filterTest[filterIdx].LOOffsetArray[1]) / numSteps;
        double stepFreq  = (stopFreq - startFreq) / numSteps;
        int numFreqs = (
                        EnableFilterPlots
                        ? ((stopFreq - startFreq + stepFreq) / stepFreq)
                        : (sizeof(filterTest[filterIdx].LOOffsetArray) / sizeof(filterTest[filterIdx].LOOffsetArray[0]))
                        );
        FloatS1D LOOffsetS1D(numFreqs);
        if(EnableFilterPlots)
        {
            int freqIdx = 0;
            for( double freq = startFreq; freq < stopFreq; freq += stepFreq )
            {
                LOOffsetS1D[freqIdx++] = freq;
            }
        }
        else
        {
            LOOffsetS1D = filterTest[filterIdx].LOOffsetArray;
        }
        int plotArrayWidth = numDig + 3;    // 0=Xaxis, 1..6 digOptions, 7=LoLimit, 8=HiLimits
        int plotArrayLength = numFreqs;
        double plotArrayEmptyVal = 0.0;
        FloatS2D plotArray(plotArrayWidth, plotArrayLength, plotArrayEmptyVal);
        plotArray[0] = LOOffsetS1D;
        StringS1D seriesSuffixArray(numDig + 1); // index = 0 is not used

        int digIdx = 0;
        TestedDigChanSet.clear();
        for( int brickNum = 1; brickNum <= 2; ++brickNum )
        {
            if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
                continue;
            if(!isBrickSelected(brickNum))
                continue;

            if(brickNum == 1) rfPinML = "RED_DRAGON_1+RED_DRAGON_3+RED_DRAGON_5+RED_DRAGON_7";
            else // brickNum == 2
                rfPinML = "RED_DRAGON_2+RED_DRAGON_4+RED_DRAGON_6+RED_DRAGON_8";

            // Check validity pin group
            if(rfPinML.ValidGroup() == false) throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

            // Loop through the digitizer options
            for( UnsignedS digOption = 1; digOption <= MAX_DIG_OPTIONS; ++digOption )
            {
                // allow for skipping non-selected digitizer option
                if(SelectedDigOption != 0 && (SelectedDigOption != digOption)) continue;

                REDDRAGON_TRACE("digOption = ",  digOption)

                for( int portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
                {
                    rfPin = rfPinML[portModuleNum - 1];
                    StringS rfPinS = rfPin.GetName();
                    //cout << "\t\trfPinML name = " << rfPinS << endl;

                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW, RF_DEFAULT_MODE);
                    RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digOption);
                    RFDIAG.ResolveSetup("MySetup");
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

                    if(RFDIAG.GetSetupResolved())
                    {
                        GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                        REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)

                        UnsignedS ch, coaxIndex; // digitizer channel number, A or B coax index
                        if(GetDigitizerInfo(rfPin, digInfoString, ch, coaxIndex))
                        {
                            if(!IsDigChanTested(digInfoString))
                            {
                                digIdx++;

                                seriesSuffixArray[digIdx] = digInfoString; // index = 0 is not used
                                PinML digpins = RFDIAG.GetDIGPins(rfPin);
                                REDDRAGON_TRACE("\tdigpins = ",  digpins)

                                DSP.Initialize(RFDIAG.GetDIGPins(rfPin));
                                TIME.Wait(DigitizerDelay);

                                FloatM refPower(0.0);
                                for( int freqIdx = 0; freqIdx < numFreqs; ++freqIdx )
                                {
                                    // setup the RF source and measure
                                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                                    RFDIAG.SetSource(rfPin, RF_SRC_PATH_19, srcLevel, frequency);
                                    RFDIAG.SetMeasureUser(
                                       rfPin,
                                       RF_RCV_PATH_INC_6DB_THRU_THRU,
                                       RF_INCIDENT,
                                       srcLevel,
                                       frequency,
                                       LOOffsetS1D[freqIdx],
                                       RF_FILTER_LOW_PASS, 200.0e6, 200.0e6);

                                    // Set port module IF to use bypass path by flipping PortModule IF switches
                                    RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U5);
                                    RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U88);
                                    //RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U89);
                                    //RFDIAG.SetLO(brickNum, portModuleNum, frequency+LOOffsetS1D[freqIdx], 25.0, RF_PORT_SRC_MODE_A);
                                    if(!using_sim) TIME.Wait(SourceDelay);

                                    //FloatS1D timeData;
                                    FloatS sampleRate(384e6);
                                    FloatM power = MeasurePower(rfPin, LOOffsetS1D[freqIdx], sampleRate, filterType, filterFreq);

                                    // Unset port module IF bypass path by flipping PortModule IF switches again
                                    RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U5);
                                    RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U88);
                                    //RFDIAG.FlipPortSwitches(brickNum, portModuleNum, RF_PORT_U89);
                                    //RFDIAG.SetLO(brickNum, portModuleNum, frequency+LOOffsetS1D[freqIdx], 3.1, RF_PORT_SRC_MODE_A);
                                    if(!using_sim) TIME.Wait(SourceDelay);

                                    if(LOOffsetS1D[freqIdx] == filterFreq) // The reference level is taken at the filter center frequency
                                        refPower = power; // set reference power to power measured by in band frequency

                                    // Dlog
                                    testID = (filterIdx + 1) * 1000 + (freqIdx + 1) * 100;
                                    if(EnableFilterPlots)
                                    {
                                        int posIdx = 0;
                                        if(LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[0])
                                        {
                                            posIdx = 0;
                                        }
                                        if(LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[2])
                                        {
                                            posIdx = 2;
                                        }
                                        if(LOOffsetS1D[freqIdx] == filterTest[filterIdx].LOOffsetArray[3])
                                        {
                                            posIdx = 3;
                                        }
                                        if(LOOffsetS1D[freqIdx] < filterTest[filterIdx].LOOffsetArray[2])
                                        {
                                            posIdx = 1;
                                        }
                                        if(LOOffsetS1D[freqIdx] > filterTest[filterIdx].LOOffsetArray[3])
                                        {
                                            posIdx = 4;
                                        }
                                        expected = srcLevel;
                                        loLimit = -120.0;
                                        hiLimit = 0.0;
                                        plotArray[digIdx][freqIdx] = power[SITE_1];
                                        plotArray[plotArrayWidth - 2][freqIdx] = loLimit;
                                        plotArray[plotArrayWidth - 1][freqIdx] = hiLimit;
                                        IO.Print(commentString, "%s, %s %iMHz, digOption%i %s ", filterTest[filterIdx].nameStr, filterTest[filterIdx].freqPosStr[posIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), digOption, digInfoString);
                                        TaskPass &= pDatalogger->DLog(testID, rfPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                                    }
                                    else
                                    {
                                        GetTaskLimits(filterTest[filterIdx].nameStr + StringS("_") + filterTest[filterIdx].freqPosStr[freqIdx], expected, loTol, hiTol, expected, loTol, hiTol);
                                        loLimit = expected + loTol;
                                        hiLimit = expected + hiTol;
                                        DLOG_UNIT_ENUM dlogUnit = freqIdx == 0 ? DLOG_UNIT_DBM : DLOG_UNIT_DB; // corner and out of band frequencies measured in dB
                                        if(freqIdx == 0)
                                        {
                                            IO.Print(commentString, "Power PassBand %s %iMHz, %s, digOption%i %s ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), filterTest[filterIdx].nameStr, digOption, digInfoString);
                                        }
                                        else
                                        {
                                            power = refPower - power; // subtract power measured for corner and out of band frequencies from reference power measured in pass band
                                            IO.Print(commentString, "Attenuation %s %iMHz, %s, digOption%i %s ", filterTest[filterIdx].freqPosStr[freqIdx], (UnsignedS)(LOOffsetS1D[freqIdx] / 1e6), filterTest[filterIdx].nameStr, digOption, digInfoString);
                                        }
                                        if(using_sim) power[SITE_1] = expected;
                                        TaskPass &= pDatalogger->DLog(testID, rfPin, power[SITE_1], expected, loLimit, hiLimit, DLOG_SCALE_NONE, dlogUnit, commentString, numDigits);
                                    }

                                } // for (int freqIdx

                                // Set source to a low level
                                RF.SetSource(rfPin, -100.0, frequency);
                                if(!using_sim) TIME.Wait(SourceDelay);
                            } // if (!IsDigChanTested
                        }
                        else
                        {
                            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
                            pDatalogger->DLogFailMessage((int)slotNum, 0, 0, digInfoString, "");
                            pDatalogger->DLogTestMessage(0, "\t\t\t*** Please check configuration file.\n");
                        } // if( GetDigitizerInfo(rfPin, digInfoString)
                    } // if RFDIAG.GetSetupResolved()

                    // sets up the port to a known state (port terminated, bypass amplifiers, and filters)
                    RFDIAG.ResetPort(brickNum, portModuleNum);
                    if(!using_sim) TIME.Wait(DigitizerDelay);
                } // for PortModule

            } // for digOption

            RF.Initialize(RF_INITIALIZE_PARTIAL);
            if(!using_sim) TIME.Wait(3e-3);
        } // for brickNum

        if(EnableFilterPlots)
        {
            PlotFloatS2DArray(plotArray, plotArrayWidth, plotArrayLength, plotArrayEmptyVal,
                              filterTest[filterIdx].nameStr,   // plotFileName,
                              filterTest[filterIdx].nameStr,                                   // plotTitle,
                              StringS("IF LOOffset Frequency (Hz)"),                           // XLabel,
                              StringS("Level (dBm)"),                                          // YLabel,
                              TesterNameString + StringS(" (dBm vs Hz)"),                      // Series Description
                              StringS(""),                                                     // SeriesPrefix,
                              true,                                                            // ShowGrid,
                              0,                                                               // LinesPointsStyle
                              seriesSuffixArray,                                               // SeriesSuffixArray,
                              true                                                             // enablePlot,
                              );
        }


    } // for (int filterIdx
}


void REDDRAGONDIGHBCheckFilters::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);

}

void REDDRAGONDIGHBCheckFilters::UpdateCharParams() // Used to update Char parameters
{
    if(!GetDigSlots(DigHBHwType).any()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    // Get Characterization Parameters
    GetCharParameters();
}

FloatS REDDRAGONDIGHBCheckFilters::MeasurePower(PinM rfPin, FloatS LOOffset, FloatS sampleRate, DSPFilterTypeS filterType, FloatS filterFreq)
{
    if(ReddragonTrace) cout << "---------------------------MeasurePower( " << rfPin << ", LOOffset " <<  LOOffset << ", sampleRate " <<  sampleRate << ", filterType " <<  filterType << ", filterFreq " <<  filterFreq << ")----------------------- " << endl;
    int         numSamples = sampleRate / 10000;
    FloatM1D 	TimeDataM1D;
    FloatM1D 	FreqDataM1D;
    FloatM1D 	simTimeData;
    FloatM1D 	simFreqData;

    int sampleBin =  CalculateBin(numSamples, sampleRate, LOOffset);

    RF.SetDigitizer(rfPin, sampleRate, numSamples, filterType, filterFreq, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
    RF.Prepare();
    PinML digpins = RFDIAG.GetDIGPins(rfPin);
    if(ReddragonTrace) cout << "\t digpins" << digpins << "\t digpins[0]: " << digpins[0] << endl;
    if(!using_sim) TIME.Wait(SourceDelay);
    RF.StartMeasure(rfPin);
    if(!using_sim) TIME.Wait(SourceDelay);
    simTimeData = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
    RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, simTimeData);
    simFreqData = MATH.PowerFFT(TimeDataM1D);
    RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, simFreqData);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm

    if(!using_sim) TIME.Wait(SourceDelay);

    if(ReddragonTrace)
    {
        cout << "FreqDataM1D[" << sampleBin - 1 << "] = " << FreqDataM1D[SITE_1][sampleBin - 1] << endl;
        cout << "FreqDataM1D[" << sampleBin << "] = " << FreqDataM1D[SITE_1][sampleBin] << endl;
        cout << "FreqDataM1D[" << sampleBin + 1 << "] = " << FreqDataM1D[SITE_1][sampleBin + 1] << endl;
    }
    return FreqDataM1D[SITE_1][sampleBin];
}

bool REDDRAGONDIGHBCheckFilters::GetDigitizerInfo(PinM rfPin, StringS& digInfoString, UnsignedS& channel, UnsignedS& coax)
{
    bool rtnBool = true;

    PinML digPin = RFDIAG.GetDIGPins(rfPin);
    utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
    utl_IPinMLIter ipinsIter = internal_pin.Begin();
    if(!ipinsIter.End())
    {
        StringS digpin = (*ipinsIter).GetPinName();
        REDDRAGON_TRACE("\tdigpin = ",  digpin)

        UnsignedS slot = (*ipinsIter).GetBoardSlot();
        channel = (*ipinsIter).GetBoardChannel();
        BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
        StringS coaxS = IsSysCoax ? "A" : "B";
        coax = IsSysCoax ? 0 : 1;
        if(slot > 128 || channel > 4)
        {
            IO.Print(digInfoString, "*** CONFIGURATION ERROR - Invalid Digitizer Slot %u Channel %u", slot, channel);
            rtnBool = false;
        }
        else
        {
            IO.Print(digInfoString, "DigSlot%uCh%u%s", slot, channel, coaxS);
            rtnBool = true;
        }
    }
    else
    {
        rtnBool = false;
    } //if( !ipinsIter.End())

    return( rtnBool );
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsDigChanTested - checks that the tested dig channels is in set, returns true if in set, otherwise adds the pair to the set of tested dig channels and returns false
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGONDIGHBCheckFilters::IsDigChanTested(const StringS& digInfoString)
{
    if(TestedDigChanSet.count(digInfoString) > 0)
    {
        return true; // tested pair is found in set
    }
    else
    {
        TestedDigChanSet.insert(digInfoString);   // insert dig channel to be tested
        return false;    // return false so that dig channel is tested
    }

} // IsDigChanTested

void REDDRAGONDIGHBCheckFilters::GetCharParameters()
{
    // SelectedFilter
    SelectedFilter = 0;
    if(!GetCharParameter("SelectedFilter", SelectedFilter)) cout << "Internal Error: Characaterization Parameter SelectedFilter not found" << endl;
    if(SelectedFilter < 0 || SelectedFilter > 3) SelectedFilter = 0;
    REDDRAGON_TRACE("SelectedFilter = ",  SelectedFilter)

    // SelectedDigOption
    SelectedDigOption = 0;
    if(!GetCharParameter("SelectedDigOption", SelectedDigOption)) cout << "Internal Error: Characaterization Parameter SelectedDigOption not found" << endl;
    if(SelectedDigOption < 0 || SelectedDigOption > 6) SelectedDigOption = 0;
    REDDRAGON_TRACE("SelectedDigOption = ",  SelectedDigOption)

    // EnablePlot
    EnableFilterPlots = false;
    if(!GetCharParameter("EnableFilterPlots", EnableFilterPlots))
    {
        cout << "Internal Error: Characaterization Parameter EnableFilterPlots not found" << endl;
    }
    REDDRAGON_TRACE("EnableFilterPlots = ",  EnableFilterPlots)

}

UDSTASK_CLASS(REDDRAGONDIGHBCheckFilters)

