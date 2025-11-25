// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONVerifyVector1Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONVerifyVector1Port.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/arrayManipulationSV.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONVerifyVector1Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter("MsrLevelBelowMax", "Max Source Level.", FloatS(0.0));
    AddCharParameter("SelectedResBand", "Resolution Bandwidth (100 Hz, 300Hz, 1 KHz, ...).", FloatS(0.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(1));
    AddCharParameter("OverrideFreqList", "TRUE=Overide Freq List.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(true));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnableRawMeasure", "TRUE=Enable RawMeasure - No Calfactors Applied.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlogFail", "TRUE=Enable DumpRawData On Dlog Fail.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlog", "TRUE=Enable DumpRawData On ALL Dlog.", BoolS(false));
    AddCharParameter("EnableFFT", "TRUE=Enable FFT.", BoolS(false));
}

void REDDRAGONVerifyVector1Port::TaskSetup()                // Hardware setup
{
    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyVector1Port::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_FULL);
    TIME.Wait(InitializeDelay);
    IF_TESTER TIME.EnableSystemDelays();
}

//  DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  to use, skip the loaboard check in SMC+, you will need to change <Loadboard>DRAGONRF_AUTOCAL_LB</Loadboard> in the cal or verify xml 
//  to <Loadboard>Optional</Loadboard>, select the cal or verify task from the optional loadboard menu in SMC+, 
//  and uncheck the useAlb char param in cal or verify setup go to /vobs/idrivers/support_lib/rf/rfAutoCal_CommonLbrds.h 
//  and uncomment #define VECTOR2_DEBUG to allow testing of non-standard AutoCal with Swept/Vector 1 & 2-Port
//  Just follow the same naming conventions for port pairs and Cal or Verify will use the *s2p files 
//  in the LB_INFO_DEBUG_PATH directory "/tmp/RF32AUTOLB_DEBUG/" in rfAutoCal_CommonLbrds.cpp

int REDDRAGONVerifyVector1Port::PromptUser( PinML msrPorts )
{
    //This is for use of debug and manual cal standards.  Modify /vobs/idrivers/support_lib/rf/rf_lb_main.h to use it
    //  useAlb parameter is in Setup char params
    StringS soltText = "75OHM";


    //Prompts for manual standards
    StringS stringval;
    StringS promptUser = "==> put ";
    promptUser += soltText;
    promptUser += " On end of cable for port ";
    promptUser += msrPorts[0].GetText();
    
    while(!(stringval == "c" || stringval == "C"))
    {
        IO.Print(IO.Stdout, promptUser + "\nType \"c\"  and hit ENTER to continue to next loop, else hit ENTER to abort \n");
        IO.Print(IO.Stdout, "");
        IO.Scan(IO.Stdin, "%s", stringval);
        if(stringval == "c" || stringval == "C")
            return 1;
        else
            return 0;
    } // while... Prompt
    
    return 0;
}

void REDDRAGONVerifyVector1Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyVector1Port::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONVerifyVector1Port");

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON One-Port Vector Verify
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // open the AutoCalLoadBoard for use if it is not open
    IF_TESTER if(AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_FULL);
    //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    IF_TESTER TIME.Wait(InitializeDelay);

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    REDDRAGON_TRACE("GetPortList", "")
    pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_75OHM, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveVectorFreqs);
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) {
        cout << "Cal Port List Has No Ports\n";
        return;
    }

    IntS numPorts = numPinSets;

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    UnsignedS complexData = 2;
    UnsignedS capturesPerFreq = 2;
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    bool isWdsp = REDDRAGONBase::GetDigSlots("WDSPDIG").any() || REDDRAGONBase::GetDigSlots("WDSP").any();
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

    UnsignedS columns = 0;              // sets indexing for output data files
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        FloatM1D freqList = calStruct.FrequencyList;
        
        // allow for selecting an individual path (skip non-selected paths)
        int msrPinNum = GetChanFromPinM(msrPins[0]);
        if (!isPortSelected(msrPinNum)) {
            cout << "Measure Port " << msrPinNum << " not selected, skipping." << endl;
            continue;
        }
        double myFreqs[] = {
            7.4e9
        }; 
        
        FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
        
        for(auto fCIndex : calibratedFilterCombos)
        {
            int fcNum = fCIndex +1;
            if (isWdsp && ((fcNum == 1) || (fcNum == 7) || (fcNum == 10) || (fcNum == 13) )) continue;
        
            if(OverrideFreqList)
            {
                if (SelectedOverrideFreq == 0.0)
                    MsrFreqs = myFreqs;
                else
                    MsrFreqs.Resize(1, SelectedOverrideFreq);
            }
            else
            {  

                FloatS1D validFreqs;
                int numValidFreqs = 0;
                
                //check if frequency is supported by filter combo currently being looped, if not, skip and remove from freq list
                for(int i = 0; i < freqList[SITE_1].GetSize(); ++i)
                { 
                    if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, freqList[SITE_1][i], filterComboDecision, true)
                        || (REDDRAGONBase::IsDIGHB && freqList[SITE_1][i] < REDDRAGON::REDDRAGON_BOUNDARY_VECTOR_FREQ))
                    {   
                        //cout << "freq not supported by filter combo, removing " << msrFreqsM1D[SITE_1][i] << endl; 
                        continue;
                    }
                    else
                    {
                        validFreqs.Resize(numValidFreqs + 1);
                        validFreqs[numValidFreqs] = freqList[SITE_1][i];
                        ++numValidFreqs;
                    }
                }
                
                if(numValidFreqs == 0)
                {
                    REDDRAGON_TRACE_COUT << "filter combo has no supported freqs, skipping port " << msrPins << endl;
                    continue;
                }
                
                MsrFreqs = validFreqs;
            }
            
            NumFreqs = MsrFreqs.GetSize();
            UnsignedS numPins = msrPins.GetNumPins();
            
            // Declare arrays and initialize
            FloatS1D dataS1D(NumFreqs, 0.0);
            FloatS1D complexS1D(NumFreqs * 2, 0.0);
            ArrayOfFloatS1D dataArrayS1D(numPins, dataS1D);
            ArrayOfFloatS1D complexArrayS1D(numPins, complexS1D);
            Array2DOfFloatS1D complexArray2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
    
            ArrayOfFloatS1D GammaStdArrayS1D(numPins, complexS1D);
            ArrayOfFloatS1D MagStd75ohmArrayS1D(numPins, dataS1D);
            ArrayOfFloatS1D PhaseStd75ohmArrayS1D(numPins, dataS1D);
            Array2DOfFloatS1D GammaMeasArray2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
            Array2DOfFloatS1D MagData75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D PhaseData75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D MagError75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D MagError75ohmRawArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D PhaseError75ohmArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            ArrayOfFloatS2D pinDataRaw(MAX_NUM_MSR_RANGES);
    
            if(ReddragonTrace) cout << "--------------------------- VrfVector1  msrPorts " << msrPins << ",  numberOfPorts " << numPins << ", freqList " << freqList << "----------------------- " << endl;
    
            // Get port pin under cal
            if(ReddragonTrace) cout << "\n--------------------------- VrfVector1  msrPins " << msrPins << ", freqList " << freqList << "----------------------- \n" << endl;
    
            if(getenv("REDDRAGON_DCV_VEC_DEBUG_FFFMAPS")) continue;
    
            // Check validity of measure pin
            if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " not valid");
    
            // Define Setups
            if(ReddragonTrace) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;
    
            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
            RF.DefineSetup("VectorSetup", msrPins, RF_MEASURE_VECTOR);
            RF.ResolveSetup("VectorSetup");
            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
    
            if(RFDIAG.GetSetupResolved() == false) throw TaskIncompleteException(" Setup did not resolve"); 
    
            PinML digitizerPins =  RFDIAG.GetDIGPins(msrPins);  // "DIGHSB1AP+DIGHSB1BP+DIGHSB2AP+DIGHSB2BP+DIGHSB3AP+DIGHSB3BP+DIGHSB4AP+DIGHSB4BP"
            if(ReddragonTrace) cout << "Setup Resolved, msrPins=" << msrPins << ", digitizerPins=" << digitizerPins << endl;
    
            ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArrayS1D);
            
            // Connectect Standard once for each pin
            if(EnableRawMeasure)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPins, RF_AUTOCAL_50OHM);
                if(ReddragonTrace) cout << "Connected ports " << msrPins << " to 50 ohm standard via autocalibration fixture" << endl << endl;
            }
            else
            {
                IF_TESTER 
                {   
                    if(useAlb)
                        RF.ConnectAutoCalLoadBoard(msrPins, RF_AUTOCAL_75OHM);
                    else
                    {
                        int promptUser = PromptUser(msrPins);
                        if(!promptUser)
                            continue; 
                    }
                }
                if(ReddragonTrace) cout << "Connected ports " << msrPins << " to 75 ohm standard via autocalibration fixture" << endl << endl;
            }
            //TIME.Wait(100e-3);
    
            UnsignedS numLoops = capturesPerFreq * NumFreqs;
            REDDRAGON_TRACE("NumFreqs = ",  NumFreqs)
            REDDRAGON_TRACE("numLoops = ",  numLoops)
    
    
            RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
            REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
            REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
    
            TerminateOutputsOfAllMuxes();
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Measure Range
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
            for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
            {
                // allow for selecting an individual msrRange (skip non-selected msrRange)
                if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
    
                IsMsrRangeSelected[msrRange - 1] = true;
    
                // Receive path variable
                RFRcvPathS rfRcvPath = RFRcvPathS(RF_RCV_PATH_7 - (msrRange - 1));
                RF_RCV_PATH msrPath = rfRcvPath;
                REDDRAGON_TRACE(" rfRcvPath",  rfRcvPath)
                //FloatS rngCorrection = (msrRange==1 ? -9 : -24);
                FloatS srcLevel = (GetMsrPathNomLevelIn(msrPath, 2e9, RF_HIGH_PRECISION)); //+ rngCorrection) - MsrLevelBelowMax;            
                srcLevel -= 5;
                REDDRAGON_TRACE("srcLevel",  srcLevel)
    
                UnsignedS numUtps = SelectedNumUTPs;
                UnsignedS ratioAvgs = SelectedRatioAvgs; 
                if(ReddragonTrace) cout << "SetMeasure1PortVector(" << msrPins << ", " << srcLevel << ", " << MsrFreqs << ", " << SelectedResBand << ", " << numUtps << ", " << ratioAvgs << " )" << endl;
                
                if(ReddragonTrace) cout << "intended verify path: " << msrPath << ", level: " << srcLevel << endl;
                
                RFDIAG.SetMeasure1PortVector(msrPins, msrPath, srcLevel, MsrFreqs, SelectedResBand, numUtps, ratioAvgs);
                REDDRAGON_TRACE("RF.Prepare();", "")
                RF.Prepare();
                if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPins << ");"  << endl;
                //TIME.Wait(SourceDelay);
                
                //Path lock is required to force the measure path
                RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                RF.StartMeasure(msrPins);
                RF.Wait(msrPins);
                RF.SetPathMode(msrPins, RF_PATH_NORMAL);
                
                if(RFDumpTrace) RFDIAG.Dump(BrickNum);
                
                FloatM2D data;
                if(EnableDumpRawDataOnDlogFail || EnableDumpRawDataOnDlog || EnableFFT)
                {
                RF.ReadTimeDomain(msrPins, RF_DATA_RAW, data, UTL_VOID);
                pinDataRaw[msrRange-1] = data[SITE_1];
                }
                
                FloatM2D s11(msrPins.GetNumPins(), ratioAvgs*NumFreqs*2);
                FloatM2D simDataM2D(msrPins.GetNumPins(), NumFreqs * 2, 0.1);
                
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                if( EnableRawMeasure )
                {
                    RF.Read1PortVector(msrPins, RF_VECTOR_CARTESIAN, RF_DATA_RAW, s11, simDataM2D); //use raw until we have calfactors
                }
                else
                {
                    //temp fix for path locking issue
                    RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                    RF.Read1PortVector(msrPins, RF_VECTOR_CARTESIAN, s11, simDataM2D);
                    RF.SetPathMode(msrPins, RF_PATH_NORMAL);
                }
                
                if(ReddragonTrace) cout << "RF.Read1PortVector(" << msrPins << ", RF_VECTOR_CARTESIAN, " << s11 << ", " <<  simDataM2D << " );"  << endl;
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex ) GammaMeasArray2DS1D[msrRange - 1][pinIndex] = s11[SITE_1][pinIndex];
                
                if(EnableFFT)
                    DatalogSNR(
                    msrPins,
                    msrRange,
                    pinDataRaw[msrRange-1]
                    );
    
            } // for( int msrRange
    
            // Set source to a low level
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Convert data from cartesian to polar form for datalogging and ploting
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            ConvertDataToPolarForm(
               msrPins,
               GammaStdArrayS1D,
               GammaMeasArray2DS1D,
               MagStd75ohmArrayS1D,
               PhaseStd75ohmArrayS1D,
               MagData75ohmArray2DS1D,
               PhaseData75ohmArray2DS1D,
               MagError75ohmArray2DS1D,
               MagError75ohmRawArray2DS1D,
               PhaseError75ohmArray2DS1D
               );
            
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Datalog Error
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            DatalogError(
               msrPins,
               MagStd75ohmArrayS1D,
               PhaseStd75ohmArrayS1D,
               MagData75ohmArray2DS1D,
               PhaseData75ohmArray2DS1D,
               MagError75ohmArray2DS1D,
               PhaseError75ohmArray2DS1D,
               pinDataRaw
               );
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Plot mag and phase frequency response
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            PlotFrequencyResponse(
               msrPins,
               MagStd75ohmArrayS1D,
               PhaseStd75ohmArrayS1D,
               MagData75ohmArray2DS1D,
               PhaseData75ohmArray2DS1D,
               MagError75ohmArray2DS1D,
               PhaseError75ohmArray2DS1D
               );
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Save error term data for each port to arrays used for writing to file
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    
            REDDRAGON_TRACE("Next Ports ", "")
        } //for fcNum
    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    
    // mark task end time
    EndTaskTimeTrace();


} // REDDRAGONVerifyVector1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyVector1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONVerifyVector1Port::TaskCleanup", "ENTER")

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    IF_TESTER TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void REDDRAGONVerifyVector1Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONVerifyVector1Port::GetCharParameters()
{
    DoSerialMeasure = true;

    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > 3) SelectedMsrRange = 0;
    REDDRAGON_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // MsrLevelBelowMax
    MsrLevelBelowMax = 0;
    if(!GetCharParameter("MsrLevelBelowMax", MsrLevelBelowMax))
    {
        cout << "Internal Error: Characaterization Parameter MsrLevelBelowMax not found" << endl;
    }
    if(MsrLevelBelowMax < -10.0 || MsrLevelBelowMax > 10.0) MsrLevelBelowMax = 0.0;
    REDDRAGON_TRACE("MsrLevelBelowMax = ",  MsrLevelBelowMax)

    // SelectedResBand
    SelectedResBand = 0.0;
    if(!GetCharParameter("SelectedResBand", SelectedResBand))
    {
        cout << "Internal Error: Characaterization Parameter SelectedResBand not found" << endl;
    }
    if(SelectedResBand != 0.0 && SelectedResBand != 100.0 && SelectedResBand != 300.0 && SelectedResBand != 1e3 &&
       SelectedResBand != 3e3 && SelectedResBand != 10e3 && SelectedResBand != 30e3 && SelectedResBand != 100e3) 
        SelectedResBand = 0.0;
    REDDRAGON_TRACE("SelectedResBand = ",  SelectedResBand)

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if(!GetCharParameter("SelectedNumUTPs", SelectedNumUTPs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 100;
    REDDRAGON_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // SelectedRatioAvgs
    SelectedRatioAvgs = 64;
    if(!GetCharParameter("SelectedRatioAvgs", SelectedRatioAvgs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedRatioAvgs not found" << endl;
    }
    if(SelectedRatioAvgs < 1 || SelectedRatioAvgs > 512) SelectedRatioAvgs = 64;

    REDDRAGON_TRACE("SelectedRatioAvgs = ",  SelectedRatioAvgs)

    // OverrideFreqList
    OverrideFreqList = false;
    if(!GetCharParameter("OverrideFreqList", OverrideFreqList))
    {
        cout << "Internal Error: Characaterization Parameter OverrideFreqList not found" << endl;
    }
    REDDRAGON_TRACE("OverrideFreqList = ",  OverrideFreqList)

    // SelectedOverrideFreq
    SelectedOverrideFreq = 0;
    if(!GetCharParameter("SelectedOverrideFreq", SelectedOverrideFreq))
    {
        cout << "Internal Error: Characaterization Parameter SelectedOverrideFreq not found" << endl;
    }
    if(SelectedOverrideFreq != 0.0 && (SelectedOverrideFreq < REDDRAGON::REDDRAGON_MIN_VECTOR_FREQ || SelectedOverrideFreq > 10e9)) SelectedOverrideFreq = 1e9;
    REDDRAGON_TRACE("SelectedOverrideFreq = ",  SelectedOverrideFreq)

    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlot = ",  EnablePlot)

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    REDDRAGON_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // EnablePlotSave
    EnablePlotSave = true;
    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotSave = ",  EnablePlotSave)

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if(!GetCharParameter("EnablePlotFileCounter", EnablePlotFileCounter))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotFileCounter = ",  EnablePlotFileCounter)

    // EnableRawMeasure
    EnableRawMeasure = false;
    if( !GetCharParameter ("EnableRawMeasure", EnableRawMeasure) )
    {
        cout<<"Internal Error: Characaterization Parameter EnableRawMeasure not found" << endl;
    }
    if( ReddragonTrace || EnableRawMeasure!=false) cout << "EnableRawMeasure = " << EnableRawMeasure <<  endl;

    // EnableDumpRawDataOnDlogFail
    EnableDumpRawDataOnDlogFail = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlogFail", EnableDumpRawDataOnDlogFail))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawDataOnDlogFail not found" << endl;
    }
    REDDRAGON_TRACE("EnableDumpRawDataOnDlogFail = ",  EnableDumpRawDataOnDlogFail)

    // EnableDumpRawDataOnDlog
    EnableDumpRawDataOnDlog = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlog", EnableDumpRawDataOnDlog))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawDataOnDlog not found" << endl;
    }
    REDDRAGON_TRACE("EnableDumpRawDataOnDlog = ",  EnableDumpRawDataOnDlog)
    
    // EnableFFT
    EnableFFT = false;
    if(!GetCharParameter("EnableFFT", EnableFFT))
    {
        cout << "Internal Error: Characaterization Parameter EnableFFT not found" << endl;
    }
    REDDRAGON_TRACE("EnableFFT = ",  EnableFFT)
    
} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector1Port::TerminateOutputsOfAllMuxes()
{
    REDDRAGON_TRACE("---------------------------TerminateOutputsOfAllMuxes()----------------------- ", "")
    BoolS1D termMux(4, true);

    for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
    {
        if (RFDIAG.GetBrickSlot((RF_BRICK)brickNum) == -1)
            continue;
        RFDIAG.SetMuxOutputTerminated(brickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.ResetPort(brickNum, 1);
        RFDIAG.ResetPort(brickNum, 2);
        RFDIAG.ResetPort(brickNum, 3);
        RFDIAG.ResetPort(brickNum, 4);
    }

    IF_TESTER TIME.Wait(2e-3);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each pin and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, ArrayOfFloatS1D& GammaStdArrayS1D)
{
    if(ReddragonTrace) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( " << msrPins << ")----------------------- " << endl;

    RFAutoCalConnectModeS calStd = EnableRawMeasure ? RF_AUTOCAL_50OHM : RF_AUTOCAL_75OHM;

    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        for( int i = 0; i < MsrFreqs.GetSize(); i++ )
        {
            FloatM testFreq = MsrFreqs[i];
            FloatM1D gammaCalFactor(2, 0.0);
            IF_TESTER
                RF.ReadAutoCalLoadBoardFactors(msrPins[pinIndex], calStd, testFreq, gammaCalFactor, UTL_VOID);
            if(ReddragonTrace) cout << testFreq << ", \t" << gammaCalFactor[SITE_1][0] << ", " << gammaCalFactor[SITE_1][1] << endl;
            double gamma = 0.05;
                IF_SIM 
                    gammaCalFactor[SITE_1][0] = gamma;
                IF_SIM
                    gammaCalFactor[SITE_1][1] = gamma; 
            GammaStdArrayS1D[pinIndex][2 * i] = gammaCalFactor[SITE_1][0];
            GammaStdArrayS1D[pinIndex][2 * i + 1] = gammaCalFactor[SITE_1][1];
        } // for each freq
    } // for( IntS pinIndex

} // ReadAutoCalLoadBoardCalFactors()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert S11 data from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector1Port::ConvertDataToPolarForm(
   PinML msrPins,
   ArrayOfFloatS1D GammaStdArrayS1D,
   Array2DOfFloatS1D GammaMeasArray2DS1D,
   ArrayOfFloatS1D& MagStd75ohmArrayS1D,
   ArrayOfFloatS1D& PhaseStd75ohmArrayS1D,
   Array2DOfFloatS1D& MagData75ohmArray2DS1D,
   Array2DOfFloatS1D& PhaseData75ohmArray2DS1D,
   Array2DOfFloatS1D& MagError75ohmArray2DS1D,
   Array2DOfFloatS1D& MagError75ohmRawArray2DS1D,
   Array2DOfFloatS1D& PhaseError75ohmArray2DS1D
   )
{
    REDDRAGON_TRACE("---------------------------ConvertDataToPolarForm()----------------------- ", "")

    for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
    {
        if(IsMsrRangeSelected[msrRange - 1] == false) continue;

        for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D Zact(NumFreqs, 0.0);
            FloatS1D Zstd(NumFreqs, 0.0);
            FloatS1D magStd75ohm(NumFreqs, 0.0);
            FloatS1D phaseStd75ohm(NumFreqs, 0.0);
            FloatS1D magData75ohm(NumFreqs, 0.0);
            FloatS1D phaseData75ohm(NumFreqs, 0.0);
            FloatS1D magError75ohm(NumFreqs, 0.0);
            FloatS1D magError75ohmRaw(NumFreqs, 0.0);
            FloatS1D phaseError75ohm(NumFreqs, 0.0);
            FloatS1D gammaStd75ohm = GammaStdArrayS1D[pinIndex];
            FloatS1D gammaMeas75ohm = GammaMeasArray2DS1D[msrRange - 1][pinIndex];

            for(UnsignedS m = 0; m < NumFreqs; ++m)
            {
                magData75ohm[m] = (gammaMeas75ohm[2 * m] * gammaMeas75ohm[2 * m] + gammaMeas75ohm[2 * m + 1] * gammaMeas75ohm[2 * m + 1]) + 1e-21;
                phaseData75ohm[m] = atan2(gammaMeas75ohm[2 * m + 1], gammaMeas75ohm[2 * m]);

                magStd75ohm[m] = (gammaStd75ohm[2 * m] * gammaStd75ohm[2 * m] + gammaStd75ohm[2 * m + 1] * gammaStd75ohm[2 * m + 1] + 1e-21);
                phaseStd75ohm[m] = atan2(gammaStd75ohm[2 * m + 1], gammaStd75ohm[2 * m]);

                // Calculate figure of merit FOM = 10*log(Zact/Zstd)
                // Where Z = (1+Gamma)/(1-Gamma)*Z0 ; Z0 = 50ohms  // All measurements are in a 50ohm system
                Zact[m] = ((1 + sqrt(magData75ohm[m])) / (1 - sqrt(magData75ohm[m]))) * 50.0;
                if(ReddragonTrace && Zact[m] < 0.0) 
                    cout << "ADVISORY: Measured Zact is negative, will get NaN for pin: " << msrPins[pinIndex] << ", freq: " << MsrFreqs[m] << ", range: " << msrRange << endl;
                
                Zstd[m] = ((1 + sqrt(magStd75ohm[m])) / (1 - sqrt(magStd75ohm[m]))) * 50.0;
                magError75ohm[m] = 10.0 * log10(Zact[m] / Zstd[m]);  //Figure of Merit

            }

            // calculate magData75ohm in dB
            ArrayLog10(NumFreqs, magData75ohm, magData75ohm);
            ArrayScalarMultiply(NumFreqs, magData75ohm, 10.0, magData75ohm);

            // calculate magStd75ohm in dB
            ArrayLog10(NumFreqs, magStd75ohm, magStd75ohm);
            ArrayScalarMultiply(NumFreqs, magStd75ohm, 10.0, magStd75ohm);
            
            if(EnableUnWrapPhase)
            {
                //PhaseUnwrap(NumFreqs, phaseError75ohm, phaseError75ohm);
                PhaseUnwrap(NumFreqs, phaseData75ohm, phaseData75ohm);
                PhaseUnwrap(NumFreqs, phaseStd75ohm, phaseStd75ohm);
                for(int i = 0; i < phaseStd75ohm.GetSize(); ++i)
                {
                    if(phaseData75ohm[i] - phaseStd75ohm[i] >= 2 * MLIB_PI - 60 * (MLIB_PI/180))
                        phaseData75ohm[i] -= 2 * MLIB_PI;
                    else if(phaseData75ohm[i] - phaseStd75ohm[i] <= -2 * MLIB_PI + 60 * (MLIB_PI/180))
                        phaseData75ohm[i] += 2 * MLIB_PI;
                }
            }
            
            // calculate raw error
            ArraySubtraction(NumFreqs, magData75ohm, magStd75ohm, magError75ohmRaw);
            ArraySubtraction(NumFreqs, phaseData75ohm, phaseStd75ohm, phaseError75ohm);

            // Put data in arrays
            MagStd75ohmArrayS1D[pinIndex] = magStd75ohm;
            PhaseStd75ohmArrayS1D[pinIndex] = phaseStd75ohm;
            MagData75ohmArray2DS1D[msrRange - 1][pinIndex] = magData75ohm;
            PhaseData75ohmArray2DS1D[msrRange - 1][pinIndex] = phaseData75ohm;
            MagError75ohmArray2DS1D[msrRange - 1][pinIndex] = magError75ohm;
            MagError75ohmRawArray2DS1D[msrRange - 1][pinIndex] = magError75ohmRaw;

            ArrayRadToDeg(phaseError75ohm.GetSize(), phaseError75ohm, phaseError75ohm);
            PhaseError75ohmArray2DS1D[msrRange - 1][pinIndex] = phaseError75ohm;

        } // for(int pinIndex

    } // for( IntS msrRange

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector1Port::PlotFrequencyResponse(
   PinML msrPins,
   ArrayOfFloatS1D MagStd75ohmArrayS1D,
   ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
   Array2DOfFloatS1D MagData75ohmArray2DS1D,
   Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
   Array2DOfFloatS1D MagError75ohmArray2DS1D,
   Array2DOfFloatS1D PhaseError75ohmArray2DS1D
   )
{
    // Arrays used for plotting
    ArrayOfFloatS1D MagData75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseData75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagError75ohmArrayS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseError75ohmArrayS1D(MAX_NUM_MSR_RANGES);

    if(ReddragonTrace) cout << "---------------------------PlotFrequencyResponse( " << msrPins << ")----------------------- " << endl;

    StringS stdName = EnableRawMeasure ? "50Ohm" : "75Ohm";

    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        FloatS1D magStd75ohm = MagStd75ohmArrayS1D[pinIndex];
        FloatS1D phaseStd75ohm = PhaseStd75ohmArrayS1D[pinIndex];

        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            MagData75ohmArrayS1D[msrRange - 1] = MagData75ohmArray2DS1D[msrRange - 1][pinIndex];
            PhaseData75ohmArrayS1D[msrRange - 1] = PhaseData75ohmArray2DS1D[msrRange - 1][pinIndex];
            MagError75ohmArrayS1D[msrRange - 1] = MagError75ohmArray2DS1D[msrRange - 1][pinIndex];
            PhaseError75ohmArrayS1D[msrRange - 1] = PhaseError75ohmArray2DS1D[msrRange - 1][pinIndex];
        } // for( IntS msrRange

        if(EnableUnWrapPhase)
        {
            for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
            {
                if(IsMsrRangeSelected[msrRange - 1] == false) continue;

                ArrayRadToDeg(PhaseData75ohmArrayS1D[msrRange - 1].GetSize(), PhaseData75ohmArrayS1D[msrRange - 1], PhaseData75ohmArrayS1D[msrRange - 1]);
            } // for( msrRange

            PhaseUnwrap(NumFreqs, phaseStd75ohm, phaseStd75ohm);
            ArrayRadToDeg(phaseStd75ohm.GetSize(), phaseStd75ohm, phaseStd75ohm);
            
        } // if( EnableUnWrapPhase )

        StringS magTitleStr = OverrideFreqList ? "Mag (dB) vs Freq (MHz)" : "Mag (dB) vs Freq (MHz)";
        StringS phaseUnitsStr = EnableUnWrapPhase ? "Deg" : "Rad";
        StringS phaseTitleStr = OverrideFreqList ? (EnableUnWrapPhase ? "Phase (Deg) vs Freq (MHz)" : "Phase (Rad) vs Freq (MHz)") : (EnableUnWrapPhase ? "Phase (Deg) vs Freq (MHz)" : "Phase (Rad) vs Freq (MHz)");
        StringS phaseErrorTitleStr = "Phase diff [meas-std] (Deg) vs Freq (MHz)";

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  S11 75 Ohm Compare Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYCompareArrayOfFloatS1D(
           MagData75ohmArrayS1D,          // the  ArrayOfFloatS1D
           magStd75ohm,                   // FloatS1D compareArray
           "S11Mag" + msrPins[pinIndex].GetText() + "_" + stdName+"Compare", // plotFileName,
           "Mag Response vs Frequency, Port " + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           TesterNameString,    // Series 0 description
           "S11 Mag "+stdName+" Std",           // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
           "S11 Mag "+stdName+" Meas",          // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        PlotXYCompareArrayOfFloatS1D(
           PhaseData75ohmArrayS1D,        // the  ArrayOfFloatS1D
           phaseStd75ohm,                 // FloatS1D compareArray
           "S11Phase" + msrPins[pinIndex].GetText()+ "_" + stdName + "Compare", // plotFileName,
           phaseTitleStr + ", Ports " + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           phaseUnitsStr,                         // YLabel,
           TesterNameString,    // Series 0 description
           "S11 Phase "+stdName+" Std",         // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
           "S11 Phase "+stdName+" Meas",        // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  S11 Mag and Phase Error Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        /*PlotXYArrayOfFloatS1D(
           MagError75ohmArrayS1D,         // the  ArrayOfFloatS1D
           "S11Port" + msrPins[pinIndex].GetText() + "MagError" , // plotFileName,
           "Mag Error (Zact - Zstd) vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           magTitleStr,    // Series 0 description
           "S11 Mag Error",               // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        PlotXYArrayOfFloatS1D(
           PhaseError75ohmArrayS1D,       // the  ArrayOfFloatS1D
           "S11Port" + msrPins[pinIndex].GetText() + "PhaseError", // plotFileName,
           phaseErrorTitleStr + ", Ports "  + msrPins[pinIndex].GetText() + ", " + TesterNameString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "Deg",                 // YLabel,
           phaseErrorTitleStr,              // Series 0 description
           "S11 Phase Error",             // SeriesPrefix,
           "MsrRng",                      // SeriesPrefix,
           IsMsrRangeSelected,            // Dimension Selection BoolS1D,
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );*/

    } // for(int pinIndex

}

void REDDRAGONVerifyVector1Port::PlotXYCompareArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,           // the  ArrayOfFloatS1D
   FloatS1D& compareToArray,           // FloatS1D compareArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // SeriesPrefix,
   const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    FloatS1D msrFreqs;
    int numFreqs = 0;
    //remove the first 4 forced frequencies. this is used specifically to check higher freq ranges at finer freq steps.
    if(false && NumFreqs > 41)
    {
        FloatS1D temp = inArray[0].Slice(4, inArray[0].GetSize()-1);
        inArray[0].Resize(temp.GetSize());
        inArray[0] = temp;
        
        if(SelectedMsrRange == 0)
        {
            FloatS1D temprange2 = inArray[1].Slice(4, inArray[1].GetSize()-1);
            inArray[1].Resize(temprange2.GetSize());
            inArray[1] = temprange2;
        }
        FloatS1D temp1 = compareToArray.Slice(4, compareToArray.GetSize()-1);
        compareToArray.Resize(temp1.GetSize());
        compareToArray = temp1;
        FloatS1D temp2 = MsrFreqs.Slice(4, MsrFreqs.GetSize()-1);
        msrFreqs.Resize(temp2.GetSize());
        msrFreqs = temp2;
        numFreqs = msrFreqs.GetSize();
    }
    else 
    {
        numFreqs = NumFreqs;
        msrFreqs = MsrFreqs;
    }
    IntS xyDataIdx;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS dim2Size = inArray[0].GetSize();

    // x-axis indices
    FloatS1D xData(numFreqs, 0.0);
    for( UnsignedS i = 0; i < numFreqs; ++i ) xData[i] = msrFreqs[i] / 1e6;

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( UnsignedS dim1Option

    FloatS2D    compareXYdata(ySize, dim2Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    svRow2Column(xData, compareXYdata, 0);
    svRow2Column(compareToArray, compareXYdata, 1);
    xyDataIdx = 1;

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText();
        svRow2Column(inArray[dim1Option - 1], compareXYdata, xyDataIdx);
    } // for( UnsignedS dim1Option

    if(EnablePlot)
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(compareXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/reddragon1portverify/REDDRAGONVrfVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    StringS rawString = (EnableRawMeasure ? "_RAW" : "");
    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/reddragon1portverify/REDDRAGONVrfVector1Port_") + plotFileName + PlotFileCountString + rawString + ".txt");

} // PlotXYCompareArrayOfFloatS1D()

void REDDRAGONVerifyVector1Port::PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,           // the ArrayOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // SeriesPrefix,
   const BoolS1D& IsDim1Selected,      // Dimension Selection Bool,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim2Size = inArray[0].GetSize();

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;
 
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( UnsignedS dim1Option

    FloatS2D    currentXYdata(ySize, dim2Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    xyDataIdx = 0;
    XYheader[0] = title; // seriesDescription;
    svRow2Column(xData, currentXYdata, 0);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText();
        svRow2Column(inArray[dim1Option - 1], currentXYdata, xyDataIdx);
    } // for( UnsignedS dim1Option

    if(EnablePlot)
    {
        GNUPlotSV  plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/reddragon1portverify/REDDRAGONVrfVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    StringS rawString = (EnableRawMeasure ? "_RAW" : "");
    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/reddragon1portverify/REDDRAGONVrfVector1Port_") + plotFileName + rawString + ".txt");
    //if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("~/1portvectorverifyplots/REDDRAGONVrfVector1Port_") + plotFileName + rawString + ".txt");

} // PlotXY3DArrayOfFloatS1D()

void REDDRAGONVerifyVector1Port::DatalogSNR(        
    PinML msrPins,
    IntS msrRange,        
    FloatS2D pinDataRaw
    )
{
    
    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex)
    {
        FloatS1D incidentData(NumFreqs * 2, 0.0);
        FloatS1D reflectedData(NumFreqs * 2, 0.0);
        IntS startDex, stopDex, stepDex;       
        
        for( int j = 0; j < NumFreqs; ++j)
        {
             
        
            for(int loopIndex = 0; loopIndex < SelectedRatioAvgs; ++loopIndex)
            
            {
                startDex = 64 * 2 * (loopIndex + j * SelectedRatioAvgs);
                stopDex =  startDex + 64 - 2;
                
                incidentData = pinDataRaw[pinIndex].Slice(startDex, stopDex + 1);
                reflectedData = pinDataRaw[pinIndex].Slice(startDex + 64, stopDex + 64 + 1);
                
                /*cout << "Re(incident) \t Im(incident) \t Re(reflect) \t Im(reflect). Ratio Avg: " << loopIndex << endl;
                
                for(int i = 0; i < incidentData.GetSize()/2; ++i)
                {
                    cout << incidentData[i*2] << " \t " << incidentData[i*2+1] <<
                    " \t " << reflectedData[i*2] << " \t " << reflectedData[i*2+1] << endl; 
                }
                
                cout << endl;*/
                
                FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
                FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                
                FloatS totalIncidentNoise = 0.0;
                FloatS totalReflectNoise = 0.0;
                              
                for(int i = 1; i < complexPowerFFTIncident.GetSize() && i < complexPowerFFTReflected.GetSize(); ++i)
                {
                    //sums for total noise power of the overall signal
                    totalIncidentNoise += complexPowerFFTIncident[i];
                    totalReflectNoise += complexPowerFFTReflected[i];
                                       
                }
                
                //check the math on these, this way of converting to dB already existed, but is it correct?
                FloatS incidentNoiseMag = 10*MATH.Log(10*totalIncidentNoise);//MATH.Sqrt(totalIncidentNoise));
                FloatS reflectNoiseMag = 10*MATH.Log(10*totalReflectNoise);//MATH.Sqrt(totalReflectNoise));
                
                complexPowerFFTIncident = UTL_MATH::Log(complexPowerFFTIncident * 10.0 + 1e-21) * 10.0;                    
                complexPowerFFTReflected = UTL_MATH::Log(complexPowerFFTReflected * 10.0 + 1e-21) * 10.0;

                FloatS incidentPower = complexPowerFFTIncident[0];
                FloatS reflectPower = complexPowerFFTReflected[0];
                FloatS incidentNoise = 0.0;
                FloatS reflectNoise = 0.0;
                
                for(int i = 1; i < complexPowerFFTIncident.GetSize() && i < complexPowerFFTReflected.GetSize(); ++i)
                {
                    incidentNoise += complexPowerFFTIncident[i];
                    reflectNoise += complexPowerFFTReflected[i];                                       
                }
                
                cout << "SNR DATA-> pin: " << msrPins[pinIndex] << ", msr range: " << msrRange << ", freq: " << MsrFreqs[j] << "SNR DATA-> Ratio Avg: " << loopIndex << endl << endl;
                
                
                
                cout << "SNR INCIDENT DATA-> measured incident power: " << incidentPower << " dBm, total incident noise: " << incidentNoiseMag << " dBm, noise floor: " << incidentNoise/(complexPowerFFTIncident.GetSize() - 1) << " dBm" << endl; 
                
                cout << "SNR REFLECT DATA-> measured reflected power: " << reflectPower << " dBm, total reflected noise: " << reflectNoiseMag << " dBm, noise floor: " << reflectNoise/(complexPowerFFTReflected.GetSize() - 1) << " dBm" << endl << endl;
                
               
            }
        }
    }
    
} 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector1Port::DatalogError(
   PinML msrPins,
   ArrayOfFloatS1D MagStd75ohmArrayS1D,
   ArrayOfFloatS1D PhaseStd75ohmArrayS1D,
   Array2DOfFloatS1D MagData75ohmArray2DS1D,
   Array2DOfFloatS1D PhaseData75ohmArray2DS1D,
   Array2DOfFloatS1D MagError75ohmArray2DS1D,
   Array2DOfFloatS1D PhaseError75ohmArray2DS1D,
   ArrayOfFloatS2D pinDataRaw
   )
{
    if(ReddragonTrace) cout << "---------------------------DatalogError( " << msrPins << " )----------------------- " << endl;

    PinM            msrPin;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    mHzindex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;
    bool            dlogPass = true;

    // Datalog
    for( UnsignedS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        msrPin = msrPins[pinIndex];
        GetDigitizerInfoString(msrPin, digInfoString);
        int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            for( int m = 0; m < MsrFreqs.GetSize(); m++ )
            {
                mHzindex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e6)); if(mHzindex > 7999) mHzindex = 7999;
                // magError75ohmRaw = magData75ohm - magStd75ohm
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex);
                GetTaskLimits("Mag75ohmFigureOfMerit", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Mag75ohmFigureOfMerit,   rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS magError75ohm = MagError75ohmArray2DS1D[msrRange - 1][pinIndex][m];
                dlogPass &= pDatalogger->DLog(dlogTestID,
                                              msrPin,
                                              magError75ohm,
                                              expected,
                                              expected + loTol,
                                              expected + hiTol,
                                              displayScaling,
                                              DLOG_UNIT_DB,
                                              commentString,
                                              numDigits,
                                              STDF_RATIO_LINEAR);
                TaskPass &= dlogPass;
                                         
                if(ExpandedDatalog)
                {
                    FloatS magData = MagData75ohmArray2DS1D[msrRange - 1][pinIndex][m];
                    FloatS magStd  = MagStd75ohmArrayS1D[pinIndex][m];
                    StringS dlogMessage =         StringS("                                      MagData75ohm = ") + magData.GetText() + StringS(" dB\n")
                       + StringS("                                      MagStd75ohm  = ") + magStd.GetText() + StringS(" dB\n");
                    pDatalogger->DLogTestMessage(0, dlogMessage);
                }
                if(EnableUnWrapPhase)
                {
                    // phaseError75ohm = PhaseData75ohmArrayS1D[msrRange-1] - phaseStd75ohm
                    dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex);
                    GetTaskLimits("PhaseError75ohm", expected, loTol, hiTol, expected, loTol, hiTol);
                    
                    /*if(MsrFreqs[m] >= 6e9 && MagStd75ohmArrayS1D[pinIndex][m] <= -40.0)
                    {
                        loTol -= 25;
                        hiTol += 25;
                    }*/
                    
                    IO.Print(commentString, "PhaseError75ohm , rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                    FloatS phaseError75ohm = PhaseError75ohmArray2DS1D[msrRange - 1][pinIndex][m];
                    dlogPass &= pDatalogger->DLog(dlogTestID,
                                                  msrPin,
                                                  phaseError75ohm,
                                                  expected,
                                                  expected + loTol,
                                                  expected + hiTol,
                                                  displayScaling,
                                                  DLOG_UNIT_DEGREE,
                                                  commentString,
                                                  numDigits,
                                                  STDF_RATIO_LINEAR);
                    TaskPass &= dlogPass;
                                             
                    if(ExpandedDatalog == true)
                    {
                        FloatS phaseData = PhaseData75ohmArray2DS1D[msrRange - 1][pinIndex][m];
                        FloatS phaseStd  = PhaseStd75ohmArrayS1D[pinIndex][m];
                        StringS dlogMessage =         StringS("                                      PhaseData75ohm = ") + phaseData.GetText() + StringS(" radians\n")
                           + StringS("                                      PhaseStd75ohm  = ") + phaseStd.GetText() + StringS(" radians\n");
                        pDatalogger->DLogTestMessage(0, dlogMessage);
                    }
                } // if(EnableUnWrapPhase)
            } // for each freq
        
            if(EnableDumpRawDataOnDlogFail && !dlogPass || EnableDumpRawDataOnDlog)
            {
                std::cout << "REDDRAGONVerifyVector2Port::DatalogError Failed, Dumping Raw capture" << std::endl;
                //FloatS1D dataPin = pinDataRaw[msrRange-1][pinIndex];
                std::cout << "Raw capture : msrPin " << msrPin << " : Range" << msrRange << " NumFreqs " << MsrFreqs.GetSize() << std::endl;
                std::cout << "Re \tIm \t Magnitude \t Phase" << std::endl;
                for(int i=0; i < pinDataRaw[msrRange-1][pinIndex].GetSize()/2; ++i)
                {
                    std::cout << pinDataRaw[msrRange-1][pinIndex][i*2] << "\t " << pinDataRaw[msrRange-1][pinIndex][i*2+1] 
                    << ", \t" << MATH.Sqrt(MATH.Pow((FloatS)pinDataRaw[msrRange-1][pinIndex][i*2], (FloatS)2.0) + MATH.Pow((FloatS)pinDataRaw[msrRange-1][pinIndex][i*2+1], (FloatS)2.0)) << 
                    "\t" << MATH.ATan(pinDataRaw[msrRange-1][pinIndex][i*2+1]/pinDataRaw[msrRange-1][pinIndex][i*2]) << std::endl;
                }
            }
        } // for( int msrRange
    } // for( UnsignedS pinIndex

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortIsTested - checks that the port is tested, returns true if tested, otherwise returns false and adds the port to the set of tested ports
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGONVerifyVector1Port::PortIsTested(PinM msrPin)
{
    PortNameString p1((const char *)msrPin.GetName());

    if(TestedPortSet.count(p1) > 0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortSet.insert(p1);   // insert pair to be tested
        return false;    // return false so that pair is tested
                         //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }
} // PortPairIsTested


bool REDDRAGONVerifyVector1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    bool rtnBool = true;

    if(RFDIAG.GetSetupResolved())
    {
        PinML digPin = RFDIAG.GetDIGPins(rfPin);
        utl_IPinML internal_pin = UTL_GetInternalPinML(digPin);
        utl_IPinMLIter ipinsIter = internal_pin.Begin();
        if(!ipinsIter.End())
        {
            UnsignedS slot = (*ipinsIter).GetBoardSlot();
            UnsignedS channel = (*ipinsIter).GetBoardChannel();
            BoolM1D IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(rfPin);
            StringS coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
            IO.Print(digInfoString, "DigSlot%iCh%i%s", slot, channel, coaxS);
            rtnBool = true;
        }
        else
        {
            rtnBool = false;
        } //if( !ipinsIter.End())
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(REDDRAGONVerifyVector1Port)


