// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri
// Date: May 20, 2020
// File: REDDRAGONVerifySwept1Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONVerifySwept1Port.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/arrayManipulationSV.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONVerifySwept1Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(16));
    AddCharParameter("DumpFreqList", "TRUE=Dump Freq and port List.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnableRawMeasure", "TRUE=Enable RawMeasure - No Calfactors Applied.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlogFail", "TRUE=Enable DumpRawData On Dlog Fail.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlog", "TRUE=Enable DumpRawData On ALL Dlog.", BoolS(false));
    AddCharParameter("EnableFFT", "TRUE=Enable FFT.", BoolS(false));
    
    AddCharParameter("SelectedStartFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedStopFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedFreqStep", "0=Default or freq entered.", FloatS(0));
}

void REDDRAGONVerifySwept1Port::TaskSetup()                // Hardware setup
{
    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifySwept1Port::TaskSetup", "EXIT");
        return;
    }

    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;

    RF.Initialize(RF_INITIALIZE_PARTIAL);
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

int REDDRAGONVerifySwept1Port::PromptUser( PinML msrPorts )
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

void REDDRAGONVerifySwept1Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

    //skip if setup failed unless Continue on Fail is true
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifySwept1Port::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    if (REDDRAGONBase::IsDIGHB)
    {
        REDDRAGON_TRACE("REDDRAGONVerifySwept1Port::TaskSetup", "Skip REDDRAGONVerifySwept1Port when using DIGHB");

        // Use generic datalogger
        pDatalogger->useRegistry(localRegistry);
        pDatalogger->DLogTestTitle("REDDRAGONVerifySwept1Port");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
          UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
          if (slot != -1)
          {
              cout << "REDDRAGONVerifySwept1Port is skipped on DIGHB.\n";
          }
        }
        return;
    }

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONVerifySwept1Port");

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    // find all source gen resources, see if they have an AWG connected to it
    int numGenWithAwgModulationConnection = 0;    
    LTXC::RFSystem::HwConfigTable &rfConfig(LTXC::RFSystem::HwConfigTable::get());
    if (rfConfig.isConfigValid()) 
    {
        //find all source gen resources, loop through them
        LTXC::Core::Resource genSlotRsrc("RF_CONTROL_GEN");        
        for (LTXC::Core::SlotRsrcIter slotItr(genSlotRsrc); !slotItr.atEnd(); ++slotItr) 
        {
            const LTXC::Core::ResourceItem &genRItem(slotItr.getFirstResourceItem()); 
            const LTXC::RFSystem::RfConnectionList &awgs(rfConfig.getGenAwgList(genRItem));
            
            //if RF connection found between the source gen and an AWG, count it
            if (!awgs.empty()) 
            {
                ++numGenWithAwgModulationConnection;
//                for (auto i: awgs)
//                    std::cout << *i << ' ';
            }
        }
    }

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON One-Port Vector Verify
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // open the AutoCalLoadBoard for use if it is not open
    IF_TESTER if(AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    static IntS plotFileCnt = 0;
    
    //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    REDDRAGON_TRACE("GetPortList", "")
    pCalList = pREDDRAGONCalObj->GetSweptPortList(RF_MEASURE_SWEPT, &MapFFFRemoveSweptBelow600MHzAbove8500MHz, RF_AUTOCAL_75OHM);
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) 
    {
        cout << "\nFocused frequency files have no RF_SETUP_SWEPT frequencies or ports, skipping task.\n" << endl;
        return;
    }
    
    if (numGenWithAwgModulationConnection == 0)
    { //spr187255
        cout << "\n Focused Frequency File has Swept S-Parameter associated tasks, but there are no SWG to RFgen connections in RF Connection Map, skipping task.\n" << endl;
        return;    
    }
    
    IntS numPorts = numPinSets;
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        
        if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port((int)msrPins[0].GetSlotChannel()[SITE_1]))
            continue;
        
        // allow for selecting an individual path (skip non-selected paths)
        int msrPortNum = GetChanFromPinM(msrPins[0]);
        if (!isPortSelected(msrPortNum)) {
            cout << "Measure Port " << msrPins[0].GetSlotChannel() << " not selected, skipping." << endl;
            continue;
        }
        // Define Setups
        if(DumpFreqList || ReddragonTrace) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;
        
        FloatM1D freqList = calStruct.FrequencyList;
        FloatM1D steps = calStruct.OptFreqStep;
        FloatM1D stops = calStruct.OptFreqList;
       
        if(DumpFreqList || ReddragonTrace)
        {
            cout << "sweep list: " << endl;
            for(int i = 0; i < freqList.GetSize(); ++i)
                cout << "start: " << freqList[i] << ",\t stop: " << stops[i] << ",\t step: " << steps[i] << endl;
        }
        
        // Check validity of measure pin
        if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " not valid");

        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
        
        RF.DefineSetup("SweptSetup", msrPins, RF_MEASURE_SWEPT);    
                
        RF.ResolveSetup("SweptSetup");
        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);

        if(RFDIAG.GetSetupResolved() == false) throw TaskIncompleteException(" Setup did not resolve"); 

        if(ReddragonTrace) cout << "Setup Resolved, msrPins=" << msrPins << endl;
        
        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
        REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
        REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
        
        int totalFreqs = 0;
        
        TerminateOutputsOfAllMuxes();
       
        for(int sweep = 0; sweep < freqList.GetSize(); ++sweep)
        {           
            FloatS start, stop, step;
            
            if(SelectedFreqStep != 0)
                step = SelectedFreqStep;
            else 
                step = steps[SITE_1][sweep];   
            
            if(SelectedStartFreq != 0 && SelectedStopFreq != 0)
                start = SelectedStartFreq, stop = SelectedStopFreq;
            else
                start = freqList[SITE_1][sweep], stop = stops[SITE_1][sweep];
            
            NumFreqs = (UnsignedS)ceil((stop - start)/step + 1);
            totalFreqs += NumFreqs;
            
            if(ReddragonTrace) cout << "\nSELECTED freqs: " << start << ", " << stop << ", " << step << endl;
            if(ReddragonTrace) cout << "NumFreqs for sweep: " << sweep << ": " << NumFreqs << endl;
        
            MsrFreqs = FloatS1D(NumFreqs, 0.0);
        
            for(int i = 0; i < NumFreqs; ++i)
                MsrFreqs[i] = start + i * step;
            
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
    
            
            
            ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArrayS1D);
            
            // Connectect Standard once for each pin
            if(EnableRawMeasure)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPins, RF_AUTOCAL_50OHM);
                if(ReddragonTrace) cout << "Connected ports " << msrPins << " to 50 ohm standard via autocalibration fixture" << endl << endl;
            }
            else
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPins, RF_AUTOCAL_75OHM);
                if(ReddragonTrace) cout << "Connected ports " << msrPins << " to 75 ohm standard via autocalibration fixture" << endl << endl;
            }
            //TIME.Wait(100e-3);
    
            REDDRAGON_TRACE("NumFreqs = ",  NumFreqs)
     
            
    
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

                if(ReddragonTrace) cout << "SetMeasure1PortSwept(" << msrPins << ", " << srcLevel << ", " << start << ", " << stop << ", " << step << ", " << numUtps << " )" << endl;
                
                RFDIAG.SetMeasure1PortSwept(msrPins, rfRcvPath, srcLevel, start, stop, step, numUtps);
                REDDRAGON_TRACE("RF.Prepare();", "")
                RF.Prepare();
                if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPins << ");"  << endl;
                //TIME.Wait(SourceDelay);
                
                //Path lock is required to force the measure path
                RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                RF.StartMeasure(msrPins);
                RF.SetPathMode(msrPins, RF_PATH_NORMAL);
                
                if(RFDumpTrace) RFDIAG.Dump(BrickNum);
                
                FloatM2D data;
                if(EnableDumpRawDataOnDlogFail || EnableDumpRawDataOnDlog || EnableFFT)
                {
                    RF.ReadTimeDomain(msrPins, RF_DATA_RAW, data, UTL_VOID);
                    pinDataRaw[msrRange-1] = data[SITE_1];
                }
                
                FloatM2D s11(msrPins.GetNumPins(), NumFreqs*2);
                FloatM2D simDataM2D(msrPins.GetNumPins(), NumFreqs * 2, 0.1);
                
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                if( EnableRawMeasure )
                {
                    RF.Read1PortSwept(msrPins, RF_VECTOR_CARTESIAN, RF_DATA_RAW, s11, simDataM2D); //use raw until we have calfactors
                }
                else
                {
                    if(ReddragonTrace) cout << "RF.Read1PortSwept(" << msrPins << ", RF_VECTOR_CARTESIAN, " << s11 << ", " <<  simDataM2D << " );"  << endl;
                    //temp fix for path locking issue
                    RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                    RF.Read1PortSwept(msrPins, RF_VECTOR_CARTESIAN, s11, simDataM2D);
                    RF.SetPathMode(msrPins, RF_PATH_NORMAL);
                }
                                
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                
                for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex ) 
                    GammaMeasArray2DS1D[msrRange - 1][pinIndex] = s11[SITE_1][pinIndex];
                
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
            
            if(EnablePlot)
                SaveS1p(msrPins, GammaStdArrayS1D, GammaMeasArray2DS1D, start, stop, EnableRawMeasure);
            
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
    
            
            
            
            if(SelectedStartFreq != 0 && SelectedStopFreq != 0)
                break;
            
        }// for sweeps
        
        if(ReddragonTrace) cout << "\nTotal num freqs for port " << msrPins << ": " << totalFreqs << endl;
        
        RF.DeleteSetup("SweptSetup");
            
        REDDRAGON_TRACE("Next Ports ", "")

    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
   
    // mark task end time
    EndTaskTimeTrace();


} // REDDRAGONVerifySwept1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifySwept1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONVerifySwept1Port::TaskCleanup", "ENTER")

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    IF_TESTER TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    TIME.Wait(InitializeDelay);
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void REDDRAGONVerifySwept1Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONVerifySwept1Port::GetCharParameters()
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

    // SelectedNumUTPs
    SelectedNumUTPs = 16;
    if(!GetCharParameter("SelectedNumUTPs", SelectedNumUTPs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 16;
    REDDRAGON_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // DumpFreqList
    DumpFreqList = false;
    if(!GetCharParameter("DumpFreqList", DumpFreqList))
    {
        cout << "Internal Error: Characterization Parameter DumpFreqList not found" << endl;
    }
    REDDRAGON_TRACE("DumpFreqList = ",  DumpFreqList)
    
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
    
    // SelectedStartFreq
    SelectedStartFreq = 0;
    if(!GetCharParameter("SelectedStartFreq", SelectedStartFreq))
    {
        cout << "Internal Error: Characaterization Parameter SelectedStartFreq not found" << endl;
    }
    if(SelectedStartFreq < REDDRAGON::REDDRAGON_MIN_SWEPT_FREQ || SelectedStartFreq >= 8.5e9) SelectedStartFreq = 0.0;
    REDDRAGON_TRACE("SelectedStartFreq = ",  SelectedStartFreq)
    
    // SelectedStopFreq
    SelectedStopFreq = 0;
    if(!GetCharParameter("SelectedStopFreq", SelectedStopFreq))
    {
        cout << "Internal Error: Characaterization Parameter SelectedStopFreq not found" << endl;
    }
    if(SelectedStopFreq <= REDDRAGON::REDDRAGON_MIN_SWEPT_FREQ || SelectedStopFreq > 8.5e9) SelectedStopFreq = 0.0;
    REDDRAGON_TRACE("SelectedStopFreq = ",  SelectedStopFreq)
    
    // SelectedFreqStep
    SelectedFreqStep = 0;
    if(!GetCharParameter("SelectedFreqStep", SelectedFreqStep))
    {
        cout << "Internal Error: Characaterization Parameter SelectedFreqStep not found" << endl;
    }
    if((int)SelectedFreqStep % 10000 != 0 && (int)SelectedFreqStep % 25000 != 0) SelectedFreqStep = 0.0;
    
} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifySwept1Port::TerminateOutputsOfAllMuxes()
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
void REDDRAGONVerifySwept1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, ArrayOfFloatS1D& GammaStdArrayS1D)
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
            if(ReddragonTrace && RFDumpTrace) cout << testFreq << ", \t" << gammaCalFactor[SITE_1][0] << ", " << gammaCalFactor[SITE_1][1] << endl;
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

void REDDRAGONVerifySwept1Port::SaveS1p(PinML msrPins, ArrayOfFloatS1D GammaStdArrayS1D, Array2DOfFloatS1D GammaMeasArray2DS1D, double startFreq, double stopFreq, bool EnableRawMeasure)
{
    string folder = "/tmp/s1ps_swept1port_verify";
    if(!opendir(folder.c_str()))
        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
    
    stringstream stream;
    stream << fixed << setprecision(0) << startFreq/1e6;
    string start = stream.str();
    
    stringstream stream2;
    stream2 << fixed << setprecision(0) << stopFreq/1e6;
    string stop = stream2.str();
    
    folder += "/pin_" + msrPins[0].GetText(); 
    folder += "_" + start + "to" + stop + "MHz";
    string ideal = folder + "_ideal";
    
    if(EnableRawMeasure)
    {
        folder += "_50OhmRaw_";
        ideal += "_50Ohm.s1p";
    }
    else
    {
        folder += "_75OhmCal_";
        ideal += "_75Ohm.s1p";
    }
    
    FILE *std = fopen(ideal.c_str(), "w");
    
    if(!std)
    {
        printf("Unable to open file. DONE!\n");
        return;
    }
    
    fprintf(std, "# HZ  S  RI  R  50\n");
    
    for(int i = 0; i < MsrFreqs.GetSize(); ++i)
        fprintf(std, "%f  %f  %f\n", MsrFreqs[i], GammaStdArrayS1D[0][i * 2], GammaStdArrayS1D[0][i * 2 + 1]);
       
    fclose(std);
    
    for(int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
    {
        // allow for selecting an individual msrRange (skip non-selected msrRange)
        if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
        
        string measFile = folder + "msrRange" + std::to_string(msrRange) + ".s1p"; 
        FILE *meas = fopen(measFile.c_str(), "w");
        if(!meas)
        {
            printf("Unable to open file. DONE!\n");
            return;
        }    
        fprintf(meas, "# HZ  S  RI  R  50\n");
        
        for(int i = 0; i < MsrFreqs.GetSize(); ++i)
            fprintf(meas, "%f  %f  %f\n", MsrFreqs[i], GammaMeasArray2DS1D[msrRange-1][0][i * 2], GammaMeasArray2DS1D[msrRange-1][0][i * 2 + 1]);
        
        fclose(meas);
    }
    
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert S11 data from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifySwept1Port::ConvertDataToPolarForm(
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

void REDDRAGONVerifySwept1Port::DatalogSNR(        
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
             
            startDex = 64 * 2 * j;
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
            
            cout << "SNR DATA-> pin: " << msrPins[pinIndex] << ", msr range: " << msrRange << ", freq: " << MsrFreqs[j] << endl << endl;
            
            
            
            cout << "SNR INCIDENT DATA-> measured incident power: " << incidentPower << " dBm, total incident noise: " << incidentNoiseMag << " dBm, noise floor: " << incidentNoise/(complexPowerFFTIncident.GetSize() - 1) << " dBm" << endl; 
            
            cout << "SNR REFLECT DATA-> measured reflected power: " << reflectPower << " dBm, total reflected noise: " << reflectNoiseMag << " dBm, noise floor: " << reflectNoise/(complexPowerFFTReflected.GetSize() - 1) << " dBm" << endl << endl;
                
        }
    }
    
} 

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifySwept1Port::DatalogError(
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
    unsigned int    minStepIndex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  baseUnit = DLOG_UNIT_NONE;
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 10;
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
                minStepIndex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e4)); if(minStepIndex > 850000) minStepIndex = 850001;
                // magError75ohmRaw = magData75ohm - magStd75ohm
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 1, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("Mag75ohmFigureOfMerit", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Mag75ohmFigureOfMerit,   rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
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
                    dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 2, 0, 0, 0, 0, 0, minStepIndex);
                    GetTaskLimits("PhaseError75ohm", expected, loTol, hiTol, expected, loTol, hiTol);
                    
                    /*if(MsrFreqs[m] >= 6e9 && MagStd75ohmArrayS1D[pinIndex][m] <= -40.0)
                    {
                        loTol -= 25;
                        hiTol += 25;
                    }*/
                    
                    IO.Print(commentString, "PhaseError75ohm , rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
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
BoolS REDDRAGONVerifySwept1Port::PortIsTested(PinM msrPin)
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


bool REDDRAGONVerifySwept1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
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

UDSTASK_CLASS(REDDRAGONVerifySwept1Port)


