/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: DIGHBCheckSamples.cpp
//
// Purpose: Checks the ADCs sample rates on HB board.
//
// History:
//   20140113 - David Goddard
//
//////////////////////////////////////////////////////////////////////////

#include "DIGHBCheck.h"
#include "RAVENCheckTestIDRegistry.h"      // for localRegistry[]
#include "DiagCommonSupport.h"          // for svRow2Column

using namespace DCV;



void RAVENDIGHBCheckSamples::InitParams() // Used to initialize Task data
{
    // if(!RFDIAG.IsHummingbird()) return; // RFDIAG.IsHummingbird() returns false at this point

    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedDigOption", "0=All DigOptions, Num = DigOption 1-2.", IntS(0));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
}

void RAVENDIGHBCheckSamples::TaskSetup() // Hardware setup
{
    if(!RFDIAG.IsHummingbird()) return;

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENDIGHBCheckSamples::DCVTaskExecute() // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("DIGHBCheckSamples");

    if(!RFDIAG.IsHummingbird()) return;


    double          power;
    double          refPower;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    int             testID;
    StringS         digInfoString;
    FloatS          frequency = 12e9;    // source frequency
    FloatS          level = -47.0;      // source level in dBm MSB mux input
    StringS         commentString = "";
    int             numDigits = 3;
    PinM            rfPin;
    PinML           rfPinML;
    RFGeneratorM1D  GeneratorID;

    double LOOffset = 1.11e6; //1.101e6;
    double sampleRates[] = {
        125e6,
        250e6,
        251e6,
        399e6,
        400e6
    }; // TBD add 400e6 for ADCHS in step 3

    // Get Characterization Parameters
    GetCharParameters();

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
    TestedDigChanSet.clear();

    int numBricks = RFDIAG.GetNumBricks();

//    for( int brickNum = 1; brickNum <= ; ++brickNum )
    for( int brickIndex = 0, ravenBrickNum = 3-numBricks; brickIndex < numBricks; ++ravenBrickNum, ++brickIndex )
    {
        if(ravenBrickNum == 1) 
            rfPinML = IsDMDx ? "Slot20_RF_1+Slot20_RF_3+Slot20_RF_5+Slot20_RF_7+Slot20_RF_9+Slot20_RF_11+Slot20_RF_13+Slot20_RF_15" 
                             : "Slot228_RF_1+Slot228_RF_3+Slot228_RF_5+Slot228_RF_7+Slot228_RF_9+Slot228_RF_11+Slot228_RF_13+Slot228_RF_15";
        else // ravenBrickNum == 2
            rfPinML = IsDMDx ? "Slot21_RF_2+Slot21_RF_4+Slot21_RF_6+Slot21_RF_8+Slot21_RF_10+Slot21_RF_12+Slot21_RF_14+Slot21_RF_16" 
                             : "Slot229_RF_2+Slot229_RF_4+Slot229_RF_6+Slot229_RF_8+Slot229_RF_10+Slot229_RF_12+Slot229_RF_14+Slot229_RF_16";

        // Check validity pin group
        if(rfPinML.ValidGroup() == false) throw TaskIncompleteException(rfPinML.GetName() + "  not valid");

        // Loop through the digitizer options
        for( IntS digitizerOption = 1; digitizerOption <= MAX_NUM_DIG_OPTIONS; ++digitizerOption )
        {
            // allow for skipping non-selected digitizer option
            if(SelectedDigOption != 0 && (SelectedDigOption != digitizerOption)) continue;

            if(RavenTrace) cout << "digitizerOption = " << digitizerOption << endl;
            IntS numPins = rfPinML.GetNumPins();
            if(RavenTrace) cout << "rfPinML = " << rfPinML << ", Number of Pins = " << numPins << endl;

            for( int portModuleNum = 1; portModuleNum <= 4; ++portModuleNum )
            {
            
                for( UnsignedS  portModulePortNum = 1; portModulePortNum <= 2; ++portModulePortNum )
                {
                    //get the RAVEN  port number based on brick port mod and port
                    //int portNumber = (ravenBrickNum - 1) + (portModuleNum - 1) * 2 + 1; // Raven EA
                    int portNumber = (ravenBrickNum - 1) + (portModuleNum - 1) * 2 + (portModulePortNum - 1) * 8 + 1; // RavenHVM
                    RAVEN_TRACE("numBricks ",  numBricks)
                    RAVEN_TRACE("brickIndex ",  brickIndex)
                    RAVEN_TRACE("ravenBrickNum ",  ravenBrickNum)
                    RAVEN_TRACE("portModuleNum ",  portModuleNum)
                    RAVEN_TRACE("portModulePortNum ",  portModulePortNum)
                    RAVEN_TRACE("portNumber ",  portNumber)
    
                    rfPin = rfPinML[portNumber/2 + portNumber%2 - 1];
                    RAVEN_TRACE("rfPin ",  rfPin)
    
                    testID = ravenBrickNum * 10000 + portNumber * 1000 + digitizerOption * 100;
    
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    RF.DefineSetup("MySetup", rfPin, RF_SOURCE_CW);
                    //RF.DefineSetup("MySetup", rfPin, RF_MEASURE);
                    //RF.ResolveSetup("MySetup");
                    RFDIAG.DefineSetup("MySetup", rfPin, RF_MEASURE, RF_DEFAULT_MODE, digitizerOption);
                    RFDIAG.ResolveSetup("MySetup");
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
    
                    if(RFDIAG.GetSetupResolved())
                    {
                        GeneratorID = RFDIAG.GetGeneratorID(rfPin);
                        if(RavenTrace) cout << "GeneratorID = " << GeneratorID << endl;
    
                        if(GetDigitizerInfoString(rfPin, digInfoString))
                        {
                            PinML digpins = RFDIAG.GetDIGPins(rfPin);
                            if(RavenTrace) cout << "\tdigpins = " << digpins << endl;
    
                            DSP.Initialize(RFDIAG.GetDIGPins(rfPin));
                            TIME.Wait(DigitizerDelay);
    
                            // Receive path variable
                            RFRcvPathS rfMeasurePath = RF_RCV_PATH_7;
    
                            // setup the RF source and measure
                            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                            RAVEN_TRACE("RFDIAG.SetSource(rfPin, RF_SRC_PATH_1, level, frequency);", "CALL")
                            RFDIAG.SetSource(rfPin, RF_SRC_PATH_1, level, frequency);
                            RAVEN_TRACE("RFDIAG.SetMeasureUser(rfPin, rfMeasurePath, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);", "CALL")
                            RFDIAG.SetMeasureUser(rfPin, rfMeasurePath, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 40.0e6, UTL_VOID);
                            //RFDIAG.SetMeasureUser(rfPin, rfMeasurePath, RF_INCIDENT, level, frequency, LOOffset, RF_FILTER_LOW_PASS, 1.0e6, 200.0e6);
                            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                            if(!using_sim) TIME.Wait(SourceDelay);
    
                            // digitize and measure with range of sample rates
                            for( int sampleRateIndex = 0; sampleRateIndex < sizeof(sampleRates) / sizeof(double); ++sampleRateIndex )
                            {
                                FloatS1D timeData;
                                DigitizeAndMeasurePower(rfPin, digitizerOption, sampleRates[sampleRateIndex], LOOffset, refPower, timeData);
    
                                if(RFDumpTrace) RFDIAG.Dump(ravenBrickNum);
                                // Datalog
                                GetTaskLimits("PortPower", expected, loTol, hiTol, expected, loTol, hiTol);
                                IO.Print(commentString, "sampleRate = %.0f MHz, %s, digOption%i, Brick%i, Gen%u, %.1f dBm, %.1f GHz", (FloatS)sampleRates[sampleRateIndex] / 1e6, digInfoString, digitizerOption, (UnsignedS)ravenBrickNum, (UnsignedS)GeneratorID[SITE_1][0], level, frequency / (FloatS)1e9);
                                TaskPass &= pDatalogger->DLog(testID++, rfPin, refPower, expected, expected + loTol, expected + hiTol, DLOG_SCALE_NONE, DLOG_UNIT_DBM, commentString, numDigits);
                            }
    
                            // Set source to a low level
                            //RF.SetSource(rfPin, -100.0, frequency);
                            //if(!using_sim) TIME.Wait(SourceDelay);
                            //if (!IsDigChanTested(digInfoString))
                            {
                            } // if (!IsDigChanTested
                        }
                        else
                        {
                            IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)ravenBrickNum);
                            pDatalogger->DLogFailMessage((int)slotNum, 0, 0, digInfoString, "");
                            pDatalogger->DLogTestMessage(0, "\t\t\t*** Please check configuration file.\n");
                        } // if( GetDigitizerInfoString(rfPin, digInfoString)
                    } // if RFDIAG.GetSetupResolved()
                    
                } // for( UnsignedS  portModulePortNum

                // sets up the port to a known state (port terminated, bypass amplifiers, and filters)
                RFDIAG.ResetPort(ravenBrickNum, portModuleNum);
                if(!using_sim) TIME.Wait(DigitizerDelay);
                
            } // for( int portModuleNum
        } // for digitizerOption

        if(!using_sim) RF.Initialize(RF_INITIALIZE_PARTIAL);
        if(!using_sim) TIME.Wait(3e-3);
    } // for ravenBrickNum

}


void RAVENDIGHBCheckSamples::TaskCleanup(bool is_reset) // Cleanup hardware setup
{
    if(!RFDIAG.IsHummingbird()) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(3e-3);

}

void RAVENDIGHBCheckSamples::UpdateCharParams() // Used to update Char parameters
{
    if(!RFDIAG.IsHummingbird()) return;

    // This function is called when the characterization parameters are modified and
    // should be used to validate the input values for the characterization parameters.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    // Get Characterization Parameters
    GetCharParameters();
}

void RAVENDIGHBCheckSamples::DigitizeAndMeasurePower(PinM rfPin, UnsignedS digitizerOption, double sampleRate, double LOOffset, double& power, FloatS1D& timeData)
{
    if(RavenTrace) cout << "---------------------------DigitizeAndMeasurePower( " << rfPin << ", digitizerOption " <<  digitizerOption << ", sampleRate " <<  sampleRate << ", LOOffset " <<  LOOffset << ", power " <<  power << ")----------------------- " << endl;
    FloatM1D    logdbm;
    int         bin = 111; //1101;
    int         numSamples = sampleRate / 10000; //1000;
    double      filterFreq = 50e6;
    FloatM1D 	TimeDataM1D;
    FloatM1D 	FreqDataM1D;
    FloatM1D 	simTimeData;
    FloatM1D 	simFreqData;


    RF.SetDigitizer(rfPin, sampleRate, numSamples, filterFreq, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, false);
    //RFDIAG.SetDebug(RF_DEBUG_OFF);
    RF.Prepare();
    if(!using_sim) TIME.Wait(SourceDelay);
    RF.StartMeasure(rfPin);
    if(!using_sim) TIME.Wait(SourceDelay);
    simTimeData = MATH.SineFrequency((FloatS)sampleRate, (UnsignedS)numSamples, 0.5, (FloatS)LOOffset, 0.0, false);
    RF.ReadTimeDomain(rfPin, RF_DATA_RAW, TimeDataM1D, simTimeData);
    simFreqData = MATH.PowerFFT(TimeDataM1D);
    RF.ReadFrequencyDomain(rfPin, RF_LOG_DBM, RF_DATA_RAW, FreqDataM1D, simFreqData);   // RF.ReadFrequencyDomain has the added offset (10log(1e-21)) to prevent a log answer to go lower than -210dBm
    timeData = TimeDataM1D[SITE_1];
    power = (double)FreqDataM1D[SITE_1][bin];
    UnsignedS rate = UnsignedS(sampleRate / 1e6);
    if(RFDumpTrace) WriteSVArray(FreqDataM1D[SITE_1], StringS("/tmp/RAVENDIGHBCheckSamples_rate_") + rate.GetText() + "MHz" + ".txt");
    if(RavenTrace)
    {
        cout << "FreqDataM1D[" << bin - 1 << "] = " << FreqDataM1D[SITE_1][bin - 1] << endl;
        cout << "FreqDataM1D[" << bin << "] = " << FreqDataM1D[SITE_1][bin] << endl;
        cout << "FreqDataM1D[" << bin + 1 << "] = " << FreqDataM1D[SITE_1][bin + 1] << endl;
    }

    bool is_nan = (power != power);
    if(RavenTrace) cout << "is_nan " << is_nan << endl;
    if(is_nan)
    {
        power = -999999.0; 
    }

}

bool RAVENDIGHBCheckSamples::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    RAVEN_TRACE("RAVENDIGHBCheckSamples::GetDigitizerInfoString", "ENTER")

    bool rtnBool = true;

    PinML digPin = RFDIAG.GetDIGPins(rfPin);
    utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
    utl_IPinMLIter ipinsIter = internal_pin.Begin();
    if(!ipinsIter.End())
    {
        StringS digpin = (*ipinsIter).GetPinName();
        if(RavenTrace) cout << "\tdigpin = " << digpin << endl;

        UnsignedS slot = (*ipinsIter).GetBoardSlot();
        UnsignedS channel = (*ipinsIter).GetBoardChannel();
        BoolS IsSysCoax = RFDIAG.GetDIGSystemCoax(rfPin)[SITE_1][0];
        StringS coaxS = IsSysCoax ? "A" : "B";
        IO.Print(digInfoString, "DigSlot%uCh%u%s", slot, channel, coaxS);
        rtnBool = true;
    }
    else
    {
        rtnBool = false;
    } //if( !ipinsIter.End())
    RAVEN_TRACE("RAVENDIGHBCheckSamples::GetDigitizerInfoString", "EXIT")

    return( rtnBool );
}
void RAVENDIGHBCheckSamples::GetCharParameters()
{
    // SelectedDigOption
    SelectedDigOption = 0;
    if(!GetCharParameter("SelectedDigOption", SelectedDigOption)) cout << "Internal Error: Characaterization Parameter SelectedDigOption not found" << endl;
    if(SelectedDigOption < 0 || SelectedDigOption > 8) SelectedDigOption = 0;
    if(RavenTrace)	cout << "SelectedDigOption = " << SelectedDigOption <<  endl;

    // EnablePlot  TODO fix
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        //cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    if(RavenTrace) cout << "EnablePlot = " << EnablePlot << endl;

}

UDSTASK_CLASS(RAVENDIGHBCheckSamples)

