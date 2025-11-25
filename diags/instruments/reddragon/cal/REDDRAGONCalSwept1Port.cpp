// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCalSwept1Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONCalSwept1Port.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/arrayManipulationSV.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONCalSwept1Port::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::InitParams", "ENTER")

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All Ranges,  Num=MsrRange 1-2.", IntS(0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(16));
    AddCharParameter("DumpFreqList", "TRUE=Dump Freq and port List.", BoolS(false));
    AddCharParameter("EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlotS1p", "TRUE=Enable Plotting S1p files.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnableDeltaPlot", "TRUE=Enable DeltaPlot.", BoolS(false));
    AddCharParameter("EnableDumpRawData", "TRUE=Enable.", BoolS(false));
    
    AddCharParameter("SelectedStartFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedStopFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedFreqStep", "0=Default or freq entered.", FloatS(0));
    
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::InitParams", "EXIT")
}

void REDDRAGONCalSwept1Port::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskSetup", "EXIT");
        TaskPass = false;
        return;
    }

    // Hardware setup should be done here.

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER  TIME.Wait(InitializeDelay);

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskSetup", "EXIT")
}

//  DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  to use, skip the loaboard check in SMC+, you will need to change <Loadboard>DRAGONRF_AUTOCAL_LB</Loadboard> in the cal or verify xml 
//  to <Loadboard>Optional</Loadboard>, select the cal or verify task from the optional loadboard menu in SMC+, 
//  and uncheck the useAlb char param in cal or verify setup go to /vobs/idrivers/support_lib/rf/rfAutoCal_CommonLbrds.h 
//  and uncomment #define VECTOR2_DEBUG to allow testing of non-standard AutoCal with Swept/Vector 1 & 2-Port
//  Just follow the same naming conventions for port pairs and Cal or Verify will use the *s2p files 
//  in the LB_INFO_DEBUG_PATH directory "/tmp/RF32AUTOLB_DEBUG/" in rfAutoCal_CommonLbrds.cpp

int REDDRAGONCalSwept1Port::PromptUser( PinML msrPorts, int calStd )
{
    //This is for use of debug and manual cal standards.  Modify /vobs/idrivers/support_lib/rf/rf_lb_main.h to use it
    //  useAlb parameter is in Setup char params
    StringS soltText;
    if (calStd == 1)
        soltText = "OPEN";
    else if (calStd == 2)
        soltText = "SHORT";
    else
        soltText = "50OHM";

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

void REDDRAGONCalSwept1Port::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept1Port::DCVTaskExecute", "EXIT");
        return;
    }
    
    if (REDDRAGONBase::IsDIGHB)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskSetup", "Skip REDDRAGONCalSwept1Port when using DIGHB");

        // Use generic datalogger
        pDatalogger->useRegistry(localRegistry);
        pDatalogger->DLogTestTitle("REDDRAGONCalSwept1Port");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
          UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
          if (slot != -1)
          {
              StringS dlogMessage;
              dlogMessage = "REDDRAGONCalSwept1Port is skipped on DIGHB.";
          }
        }
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCalSwept1Port");

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Get Characterization Parameters
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    GetCharParameters();

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    UnsignedS numbricks = RFDIAG.GetNumBricks();                          

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON One-Port Vector Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    bool isReddragonDebugDump = ( getenv("REDDRAGON_DEBUG_DUMP") ? true : false );
    if(ReddragonTrace) cout << "isReddragonDebugDump : " << isReddragonDebugDump << endl;
    IF_TESTER if(useAlb && AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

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
            }
        }
    }

    // Determine the CalList of ports and frequencies from the CalObject
    // Note: Since RF_AUTOCAL_OPEN, RF_AUTOCAL_SHORT, RF_AUTOCAL_50OHM, and RF_AUTOCAL_75OHM are of the same type autocal connection mode.
    //       GetPortList will return a pointer to the same CalList object for each of these enums. So we only need to call GetPortList once using one of these enums.
    REDDRAGON_TRACE("GetPortList", "")
    //TODO: this will change to the swept cal object eventually, but we can use the vector object for initial integration
    pCalList = pREDDRAGONCalObj->GetSweptPortList(RF_MEASURE_SWEPT, &MapFFFRemoveSweptBelow600MHzAbove8500MHz, RF_AUTOCAL_50OHM);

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
        
    UnsignedS numUtps = (int)SelectedNumUTPs;
    
    StringS prev = "";
    
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++)
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        
        if(!REDDRAGONBase::isPortSelected(RFFunctions::getChanFromPinM(msrPins[0]))){
            cout << "Measure port " << RFFunctions::getChanFromPinM(msrPins[0]) << " not selected, skipping." << endl;
            continue;
        }
        
        if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port((int)msrPins[0].GetSlotChannel()[SITE_1]))
            continue;
        
        // Check validity of measure pin
        if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " not valid");
        
        // Define Setups for source pins
        if(DumpFreqList || ReddragonTrace) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;

        RF.DefineSetup("SweptSetup", msrPins, RF_MEASURE_SWEPT);    
        
        RF.ResolveSetup("SweptSetup");

        if(RFDIAG.GetSetupResolved() == false) throw TaskIncompleteException(" Setup did not resolve");

        if(ReddragonTrace)   
            cout << "Setup Resolved, msrPins=" << msrPins << endl;
                
        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
        REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
        REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))

        TerminateOutputsOfAllMuxes();

        RF_BRICK brick;
        RF_MODULE module; 
        GetBrickAndModule(msrPins, brick, module);

        //Load LO the same for dual brick
        if (numbricks ==2)
            RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_ISOLATED, (FloatS)31.75 /*Input DSA */, (UnsignedS)1/* First leg, don't care */, (FloatS)31.75 /* Output DSA */, false /* Gain */);


        FloatM1D freqList = calStruct.FrequencyList;
        FloatM1D steps = calStruct.OptFreqStep;
        FloatM1D stops = calStruct.OptFreqList;
        
        if(DumpFreqList || ReddragonTrace)
        {
            cout << "sweep list: " << endl;
            for(int i = 0; i < freqList.GetSize(); ++i)
                cout << "start: " << freqList[i] << ",\t stop: " << stops[i] << ",\t step: " << steps[i] << endl;
        }
            
        int totalFreqs = 0;
        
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
    
            ArrayOfFloatS1D incidentArrayS1D(numPins, complexS1D);
            ArrayOfFloatS1D reflectedArrayS1D(numPins, complexS1D);
            ArrayOfFloatS1D GammaMeasArrayS1D(numPins, complexS1D);
            
            // Reflection coefficients read back from Autocal for each standard
            Array2DOfFloatS1D GammaStdArray2DS1D(MAX_NUM_CAL_STDS, complexArrayS1D);
            
            // Refection coefficients measured for each standard 
            Array3DOfFloatS1D GammaDataArray3DS1D(MAX_NUM_CAL_STDS, complexArray2DS1D);
            
            // Arrays used for calfactors / error terms
            Array2DOfFloatS1D E00Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
            Array2DOfFloatS1D E11Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
            Array2DOfFloatS1D E10E01Array2DS1D(MAX_NUM_MSR_RANGES, complexArrayS1D);
            
            // Arrays used for plotting
            Array2DOfFloatS1D E00MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E00PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E11MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E11PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E10E01MagArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E10E01PhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    
            Array2DOfFloatS1D E00UnwrapPhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E11UnwrapPhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
            Array2DOfFloatS1D E10E01UnwrapPhaseArray2DS1D(MAX_NUM_MSR_RANGES, dataArrayS1D);
    
            //if(UseAutocal)
                ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArray2DS1D);
            
            // For each Standard  (OPEN, SHORT, or 50 OHM)
            for( RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
            {
                IF_TESTER 
                {
                    if(useAlb)
                        RF.ConnectAutoCalLoadBoard(msrPins, calStd);
                    else 
                    {
                        int promptUser = PromptUser(msrPins, calStd);
                        if(!promptUser)
                            continue;      
                    }           
                }
                
                if(ReddragonTrace) cout << "Connected ports " << msrPins << " to " << calStd << " standard via autocalibration fixture" << endl << endl;
                IF_TESTER TIME.Wait(ALBConnectDelay);
    
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // For each Measure Range
                // msrRange     RFRcvPathS      srcLevel
                //    1         RF_RCV_PATH_7   >=  23.0
                //    2         RF_RCV_PATH_6   >= -10.0
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
                for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
                {
                    // allow for selecting an individual msrRange (skip non-selected msrRange)
                    if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
    
                    //track whether each range was selected for post-processing
                    IsMsrRangeSelected[msrRange - 1] = true;
    
                    // Receive path variable
                    RFRcvPathS rfRcvPath = RFRcvPathS(RF_RCV_PATH_7 - (msrRange - 1));
                    REDDRAGON_TRACE(" rfRcvPath",  rfRcvPath)
    
                    // Set msrPath
                    RF_RCV_PATH msrPath = rfRcvPath;
    
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // For each frequency capture incident and reflected measurements into digitizer memory
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    double loopTime, totalTime;
                    time_t StartTime, EndTime;
                    time(&StartTime);
    
                    RFSrcPathS srcPath = RF_SRC_PATH_1; // RF_SRC_PATH_2

                    FloatM srcLevel = (GetMsrPathNomLevelIn(msrPath, 2e9, RF_HIGH_PRECISION));         
                    srcLevel -= 5;
                    
                    if(ReddragonTrace) cout << "RFDIAG.SetMeasure1PortSwept(" << msrPins << ", " << rfRcvPath << ", " << srcLevel << ", " << 
                        start << ", " << stop << step << ", " << numUtps << ");" << endl; 
                    
                    RFDIAG.SetMeasure1PortSwept(msrPins, rfRcvPath, srcLevel, start, stop, step, numUtps);
                    
                    REDDRAGON_TRACE("RF.Prepare();\n", "")
                    RF.Prepare();
                    if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPins << ");"  << endl;
                    
                    RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                    RF.StartMeasure(msrPins);
                    RF.SetPathMode(msrPins, RF_PATH_NORMAL);
                    
                    //if(!UseAutocal)
                    //    continue;
                    
                    time(&EndTime);
                    totalTime = difftime(EndTime, StartTime);
                    loopTime = totalTime / NumFreqs;
                    if(TimeTrace) 
                    {
                        printf ("End of freq loop. Number of Generator Settings : %d\n", (unsigned int)NumFreqs);
                        printf ("Total Time : %f sec\n", totalTime);
                        printf ("Average Time between generator settings : %f sec\n", loopTime);
                    }
    
                    FloatM2D result(msrPins.GetNumPins(), NumFreqs * 2);
                    
                    RF.Read1PortSwept(msrPins, RF_VECTOR_CARTESIAN, RF_DATA_RAW, result, UTL_VOID);
                    
                    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
                        GammaMeasArrayS1D[pinIndex] = result[SITE_1][pinIndex];
                    
                    // Stuff data into array for processing later
                    GammaDataArray3DS1D[calStd - 1][msrRange - 1] = GammaMeasArrayS1D;                    
    
                } // for( int msrRange
    
            } // For each Standard
    
            if(EnablePlotS1p)
                SaveS1p(
                msrPins, 
                GammaStdArray2DS1D, 
                GammaDataArray3DS1D, 
                start, 
                stop 
                );
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Calculate the error term matrix
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            CalculateErrorTerms(msrPins, GammaDataArray3DS1D, GammaStdArray2DS1D, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D);
    
            //--------------------------------------------------------------------------------------------------
            // Set Vector Calibration factors
            //-------------------------------------------------------------------------------------------------
            SetCalFactors(msrPins, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D);
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Convert error terms from cartesian to polar form for datalogging and ploting
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            ConvertErrorTermsToPolarForm(msrPins, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D, E00MagArray2DS1D, E00PhaseArray2DS1D, E11MagArray2DS1D, E11PhaseArray2DS1D, E10E01MagArray2DS1D, E10E01PhaseArray2DS1D);
    
            if(EnableUnWrapPhase)
                ConvertErrorTermsToPolarForm(msrPins, E00Array2DS1D, E11Array2DS1D, E10E01Array2DS1D, E00MagArray2DS1D, E00UnwrapPhaseArray2DS1D, E11MagArray2DS1D, E11UnwrapPhaseArray2DS1D, E10E01MagArray2DS1D, E10E01UnwrapPhaseArray2DS1D, true);
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Datalog Error Terms. Datalog unwrapped phased if it's enabled.
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            if(EnableUnWrapPhase)
                DatalogErrorTerms(msrPins, E00MagArray2DS1D, E00UnwrapPhaseArray2DS1D, E11MagArray2DS1D, E11UnwrapPhaseArray2DS1D, E10E01MagArray2DS1D, E10E01UnwrapPhaseArray2DS1D);
            else
                DatalogErrorTerms(msrPins, E00MagArray2DS1D, E00PhaseArray2DS1D, E11MagArray2DS1D, E11PhaseArray2DS1D, E10E01MagArray2DS1D, E10E01PhaseArray2DS1D);
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Plot mag and phase frequency response
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            if(EnablePlot)
            {
                PlotMagErrorTermsFrequencyResponse(msrPins, E00MagArray2DS1D, E11MagArray2DS1D, E10E01MagArray2DS1D);
                
                PlotPhaseErrorTermsFrequencyResponse(msrPins, E00PhaseArray2DS1D, E11PhaseArray2DS1D, E10E01PhaseArray2DS1D);
                
                if(EnableUnWrapPhase)
                    PlotPhaseErrorTermsFrequencyResponse(msrPins, E00UnwrapPhaseArray2DS1D, E11UnwrapPhaseArray2DS1D, E10E01UnwrapPhaseArray2DS1D, true);
            }
            
            
        
            if(SelectedStartFreq != 0 && SelectedStopFreq != 0)
                break;
        
        } //for sweep
    
        if(ReddragonTrace) cout << "\nTotal num freqs for port " << msrPins << ": " << totalFreqs << endl;
        
        RF.DeleteSetup("SweptSetup");
            
        REDDRAGON_TRACE("Next Ports ", "")
    
    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "One Port Swept Calibration time = " << t << endl << endl;

    // Save Cal Factors
    pREDDRAGONCalObj->Save();

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::DCVTaskExecute", "EXIT")
} // REDDRAGONCalSwept1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalSwept1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time


    RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER  TIME.Wait(InitializeDelay);

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TaskCleanup", "EXIT")
}

void REDDRAGONCalSwept1Port::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters
    GetCharParameters();

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::UpdateCharParams", "EXIT")
}

void REDDRAGONCalSwept1Port::GetCharParameters()
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::GetCharParameters", "ENTER")

    //DoSerialMeasure = true;
    calFileDir = "/tmp";

    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > MAX_NUM_MSR_RANGES) SelectedMsrRange = 0;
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
    
    // EnablePlotIncident
    EnablePlotIncident = false;
    if(!GetCharParameter("EnablePlotIncident", EnablePlotIncident))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotIncident not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotIncident = ",  EnablePlotIncident)

    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlot = ",  EnablePlot)
    
    // EnablePlotS1p
    EnablePlotS1p = false;
    if(!GetCharParameter("EnablePlotS1p", EnablePlotS1p))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotS1p not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotS1p = ",  EnablePlotS1p)

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    REDDRAGON_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // EnableDeltaPlot
    EnableDeltaPlot = false;
    if(!GetCharParameter("EnableDeltaPlot", EnableDeltaPlot))
    {
        cout << "Internal Error: Characaterization Parameter EnableDeltaPlot not found" << endl;
    }
    REDDRAGON_TRACE("EnableDeltaPlot = ",  EnableDeltaPlot)
    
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
    REDDRAGON_TRACE("SelectedFreqStep = ",  SelectedFreqStep)

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::GetCharParameters", "EXIT")

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::GetCharParameters", "EXIT")
} // GetCharParameters()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::TerminateOutputsOfAllMuxes()
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TerminateOutputsOfAllMuxes", "ENTER")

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
   IF_TESTER  TIME.Wait(2e-3);

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::TerminateOutputsOfAllMuxes", "EXIT")
} // TerminateOutputsOfAllMuxes()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D)
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::ReadAutoCalLoadBoardCalFactors", "ENTER")
    REDDRAGON_TRACE("msrPins", msrPins)

    for( IntS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        for(  RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
        {
            for( int i = 0; i < MsrFreqs.GetSize(); i++ )
            {
                FloatM testFreq = MsrFreqs[i];
                FloatM1D gammaCalFactor( 2, 0.0);
                IF_TESTER 
                    RF.ReadAutoCalLoadBoardFactors(msrPins[pinIndex], calStd, testFreq, gammaCalFactor, UTL_VOID);
                double gamma = 0.5;
                IF_SIM 
                    gammaCalFactor[SITE_1][0] = gamma;
                IF_SIM
                    gammaCalFactor[SITE_1][1] = gamma;
                
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i] = gammaCalFactor[SITE_1][0];
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i + 1] = gammaCalFactor[SITE_1][1];
            } // for each freq
        } // for( IntS stdIndex
    } // for( IntS pinIndex

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::ReadAutoCalLoadBoardCalFactors", "EXIT")
} // ReadAutoCalLoadBoardCalFactors()

void REDDRAGONCalSwept1Port::SaveS1p(
    PinML msrPins, 
    Array2DOfFloatS1D GammaStdArray2DS1D, 
    Array3DOfFloatS1D GammaMeasArray3DS1D, 
    double startFreq, 
    double stopFreq 
        )
{

    string folder = "/tmp/s1ps_swept1port_cal";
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
    
    for( RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
    {
        
        string calstring = folder + "OPEN";
        if(calStd = RF_AUTOCAL_SHORT) calstring = folder + "SHORT";
        else if(calStd = RF_AUTOCAL_50OHM) calstring = folder + "50OHM";
        
        
        for(int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            // allow for selecting an individual msrRange (skip non-selected msrRange)
            if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
            
            string measFile = calstring + "msrRange" + to_string(msrRange) + ".s1p"; 
            FILE *meas = fopen(measFile.c_str(), "w");
            if(!meas)
            {
                printf("Unable to open file. DONE!\n");
                return;
            }    
            fprintf(meas, "# HZ  S  RI  R  50\n");
            
            for(int i = 0; i < MsrFreqs.GetSize(); ++i)
                fprintf(meas, "%f  %f  %f\n", MsrFreqs[i], GammaMeasArray3DS1D[calStd - 1][msrRange-1][0][i * 2], GammaMeasArray3DS1D[calStd - 1][msrRange-1][0][i * 2 + 1]);
            
            fclose(meas);
        }
    
    }

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::CalculateErrorTerms(
    PinML msrPins,
    Array3DOfFloatS1D GammaDataArray3DS1D,
    Array2DOfFloatS1D GammaStdArray2DS1D,
    Array2DOfFloatS1D& E00Array2DS1D,
    Array2DOfFloatS1D& E11Array2DS1D,
    Array2DOfFloatS1D& E10E01Array2DS1D
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::CalculateErrorTerms", "ENTER")

    if(IsTesterSimulated) return;

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange - 1] == false) continue;

        for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D deltaM;
            FloatS1D complexArray1;
            FloatS1D complexArray2;
            FloatS1D complexArray3;
            FloatS1D complexArray4;
            FloatS1D complexArray5;
            FloatS1D complexArray6;
            FloatS1D complexArray7;
            FloatS1D e00;
            FloatS1D e11;
            FloatS1D deltaE;
            FloatS1D e10e01;
            FloatS1D gammaMeasOpen = GammaDataArray3DS1D[RF_AUTOCAL_OPEN - 1][msrRange - 1][pinIndex];
            FloatS1D gammaMeasShort = GammaDataArray3DS1D[RF_AUTOCAL_SHORT - 1][msrRange - 1][pinIndex];
            FloatS1D gammaMeasTerm = GammaDataArray3DS1D[RF_AUTOCAL_50OHM - 1][msrRange - 1][pinIndex];
            FloatS1D gammaStdOpen = GammaStdArray2DS1D[RF_AUTOCAL_OPEN - 1][pinIndex];
            FloatS1D gammaStdShort = GammaStdArray2DS1D[RF_AUTOCAL_SHORT - 1][pinIndex];
            FloatS1D gammaStdTerm = GammaStdArray2DS1D[RF_AUTOCAL_50OHM - 1][pinIndex]; 
            FloatS1D NgammaStdOpen  = gammaStdOpen * (-1.0);
            FloatS1D NgammaStdShort = gammaStdShort * (-1.0);
            FloatS1D NgammaStdTerm  = gammaStdTerm * (-1.0);


            complexArray1 = MATH.ComplexMultiply(gammaStdOpen, gammaMeasOpen);
            complexArray2 = MATH.ComplexMultiply(gammaStdShort, gammaMeasShort);
            complexArray3 = MATH.ComplexMultiply(gammaStdTerm, gammaMeasTerm);

            complexArray5 = MATH.ComplexMultiply(complexArray2, NgammaStdTerm);
            complexArray4 = MATH.ComplexMultiply(NgammaStdShort, complexArray3);
            complexArray7 = complexArray5 - complexArray4;                      // 1st partial term

            complexArray4 = NgammaStdTerm - NgammaStdShort;
            complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray4);
            deltaM = complexArray7 - complexArray5;                             //2nd partial term

            complexArray4 = complexArray3 - complexArray2;
            complexArray5 = MATH.ComplexMultiply(NgammaStdOpen, complexArray4);  // determinant calculated
            deltaM = complexArray5 + deltaM;

            // e00
            complexArray4 = MATH.ComplexMultiply(gammaMeasOpen, complexArray7);  // 1st partial term
            complexArray5 = MATH.ComplexMultiply(gammaMeasShort, NgammaStdTerm);
            complexArray6 = MATH.ComplexMultiply(NgammaStdShort, gammaMeasTerm);
            complexArray7 = complexArray5 - complexArray6;
            complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray7);  // 2nd partial term
            e00 = complexArray4 - complexArray5;
            complexArray4 = MATH.ComplexMultiply(gammaMeasShort, complexArray3);
            complexArray5 = MATH.ComplexMultiply(complexArray2, gammaMeasTerm);
            complexArray7 = complexArray4 - complexArray5;
            complexArray6 = MATH.ComplexMultiply(NgammaStdOpen, complexArray7);
            e00 = e00 + complexArray6;                                          // determinant calculated
            e00 = MATH.ComplexDivide(e00, deltaM);                               // solve for e00 using Cramer's Rule

            // e11
            complexArray4 = MATH.ComplexMultiply(gammaMeasShort, NgammaStdTerm);
            complexArray5 = MATH.ComplexMultiply(NgammaStdShort, gammaMeasTerm);
            complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

            complexArray4 = NgammaStdTerm - NgammaStdShort;
            complexArray5 = MATH.ComplexMultiply(gammaMeasOpen, complexArray4); // 2nd partial term
            complexArray7 = complexArray6 - complexArray5;
            complexArray4 = gammaMeasTerm - gammaMeasShort;
            complexArray5 = MATH.ComplexMultiply(NgammaStdOpen, complexArray4); // 3rd partial term
            e11 = complexArray7 + complexArray5;                                // determinant calculated
            e11 = MATH.ComplexDivide(e11, deltaM);                               // solve for e11 using Cramer's Rule

            // deltaE
            complexArray4 = MATH.ComplexMultiply(complexArray2, gammaMeasTerm);
            complexArray5 = MATH.ComplexMultiply(gammaMeasShort, complexArray3);
            complexArray6 = complexArray4 - complexArray5;                      // 1st partial term

            complexArray4 = gammaMeasTerm - gammaMeasShort;
            complexArray5 = MATH.ComplexMultiply(complexArray1, complexArray4);  // 2nd partial term
            complexArray7 = complexArray6 - complexArray5;

            complexArray4 = complexArray3 - complexArray2;
            complexArray5 = MATH.ComplexMultiply(gammaMeasOpen, complexArray4);  // 3rd partial term
            deltaE = complexArray7 + complexArray5;                             // determinant calculated
            deltaE = MATH.ComplexDivide(deltaE, deltaM);                         // solve for deltaE using Cramer's Rule

            // e10e01 = e00*e11 - deltaE
            complexArray6 = MATH.ComplexMultiply(e00, e11);
            e10e01 = complexArray6 - deltaE;

            E00Array2DS1D[msrRange - 1][pinIndex] = e00;
            E11Array2DS1D[msrRange - 1][pinIndex] = e11;
            E10E01Array2DS1D[msrRange - 1][pinIndex] = e10e01;
        } // for(int pinIndexPlotXYArrayOfFloatS1D
    } // for( int msrRange

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::CalculateErrorTerms", "EXIT")
} // CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form for dlog and plotting
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::ConvertErrorTermsToPolarForm(
   PinML msrPins,
   Array2DOfFloatS1D E00Array2DS1D,
   Array2DOfFloatS1D E11Array2DS1D,
   Array2DOfFloatS1D E10E01Array2DS1D,
   Array2DOfFloatS1D& E00MagArray2DS1D,
   Array2DOfFloatS1D& E00PhaseArray2DS1D,
   Array2DOfFloatS1D& E11MagArray2DS1D,
   Array2DOfFloatS1D& E11PhaseArray2DS1D,
   Array2DOfFloatS1D& E10E01MagArray2DS1D,
   Array2DOfFloatS1D& E10E01PhaseArray2DS1D,
   const BoolS& UnwrapPhase
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::ConvertErrorTermsToPolarForm", "ENTER")

    for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
    {
        if(IsMsrRangeSelected[msrRange - 1] == false) continue;

        for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
        {
            FloatS1D magDataE00(NumFreqs, 0.0);
            FloatS1D phaseDataE00(NumFreqs, 0.0);
            FloatS1D magDataE11(NumFreqs, 0.0);
            FloatS1D phaseDataE11(NumFreqs, 0.0);
            FloatS1D magDataE10E01(NumFreqs, 0.0);
            FloatS1D phaseDataE10E01(NumFreqs, 0.0);

            FloatS1D e00 = E00Array2DS1D[msrRange - 1][pinIndex];
            FloatS1D e11 = E11Array2DS1D[msrRange - 1][pinIndex];
            FloatS1D e10e01 = E10E01Array2DS1D[msrRange - 1][pinIndex]; 

            for( int m = 0; m < NumFreqs; m++ )
            {
                magDataE00[m] = (e00[2 * m] * e00[2 * m] + e00[2 * m + 1] * e00[2 * m + 1]) + 1e-21;
                phaseDataE00[m] = atan2(e00[2 * m + 1], e00[2 * m]);
                magDataE11[m] = (e11[2 * m] * e11[2 * m] + e11[2 * m + 1] * e11[2 * m + 1]) + 1e-21;
                phaseDataE11[m] = atan2(e11[2 * m + 1], e11[2 * m]);
                magDataE10E01[m] = (e10e01[2 * m] * e10e01[2 * m] + e10e01[2 * m + 1] * e10e01[2 * m + 1]) + 1e-21;
                phaseDataE10E01[m] = atan2(e10e01[2 * m + 1], e10e01[2 * m]);

            }
            ArrayLog10(NumFreqs, magDataE00, magDataE00);
            ArrayScalarMultiply(NumFreqs, magDataE00, 10.0, magDataE00);

            ArrayLog10(NumFreqs, magDataE11, magDataE11);
            ArrayScalarMultiply(NumFreqs, magDataE11, 10.0, magDataE11);

            ArrayLog10(NumFreqs, magDataE10E01, magDataE10E01);
            ArrayScalarMultiply(NumFreqs, magDataE10E01, 10.0, magDataE10E01);

            if(UnwrapPhase)
            {
                PhaseUnwrap(NumFreqs, phaseDataE00, phaseDataE00);
                PhaseUnwrap(NumFreqs, phaseDataE11, phaseDataE11);
                PhaseUnwrap(NumFreqs, phaseDataE10E01, phaseDataE10E01);
                ArrayScalarMultiply(NumFreqs, phaseDataE00, 180.0 / MLIB_PI, phaseDataE00);
                ArrayScalarMultiply(NumFreqs, phaseDataE11, 180.0 / MLIB_PI, phaseDataE11);
                ArrayScalarMultiply(NumFreqs, phaseDataE10E01, 180.0 / MLIB_PI, phaseDataE10E01);
            }
            else
            {
                ArrayRadToDeg(NumFreqs, phaseDataE00, phaseDataE00);
                ArrayRadToDeg(NumFreqs, phaseDataE11, phaseDataE11);
                ArrayRadToDeg(NumFreqs, phaseDataE10E01, phaseDataE10E01);
                
                ArrayScalarAddition(NumFreqs, phaseDataE00, 180.0, phaseDataE00);
                ArrayScalarAddition(NumFreqs, phaseDataE11, 180.0, phaseDataE11);
                ArrayScalarAddition(NumFreqs, phaseDataE10E01, 180.0, phaseDataE10E01);
            }
            
            E00MagArray2DS1D[msrRange - 1][pinIndex] =  magDataE00;
            E00PhaseArray2DS1D[msrRange - 1][pinIndex] = phaseDataE00;
            E11MagArray2DS1D[msrRange - 1][pinIndex] =  magDataE11;
            E11PhaseArray2DS1D[msrRange - 1][pinIndex] = phaseDataE11;
            E10E01MagArray2DS1D[msrRange - 1][pinIndex] = magDataE10E01;
            E10E01PhaseArray2DS1D[msrRange - 1][pinIndex] = phaseDataE10E01;
        } // for(int pinIndex
    } // for( int msrRange

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::ConvertErrorTermsToPolarForm", "EXIT")
} // ConvertErrorTermsToPolarForm()

//--------------------------------------------------------------------------------------------------
// Set Vector Calibration factors
//-------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::SetCalFactors(PinML msrPins, Array2DOfFloatS1D E00Array2DS1D, Array2DOfFloatS1D E11Array2DS1D, Array2DOfFloatS1D E10E01Array2DS1D)
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::SetCalFactors", "ENTER")

    // Set functions for Vector cal:
    // one port error terms
    // 1) CalValues[0] = Directivity, Real (e00)
    // 2) CalValues[1] = Directivity, Img (e00)
    // 3) CalValues[2] = Port Match, Real (e11)
    // 4) CalValues[3] = Port Match, Img (e11)
    // 5) CalValues[4] = Reflection Tracking, Real (e10e01)
    // 6) CalValues[5] = Reflection Tracking, Img (e10e01)
    // Keys: Port, RF Measure Range (1/2/3), Frequency
    REDDRAGON::SweptMeasureReadDataStruct centerData = REDDRAGON_SUPPORT::GetSweptMeasureReadData();
    
    //cout << centerData.m_numCenterFreqs << ", " << centerData.m_centerFreqs[0] << endl; 
    //REDDRAGON_SUPPORT::SweptMeasureReadDataStruct centerData;// = REDDRAGON_SUPPORT::GetSweptMeasureReadData();
    
    
    //        cout << centerData.m_freqIndex[i][j].first << ": " << MsrFreqs[centerData.m_freqIndex[i][j].first] << ", " << centerData.m_freqIndex[i][j].second
    //        << ": " << MsrFreqs[centerData.m_freqIndex[i][j].second] << endl;
   
    
    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            // Receive path variable
            RFRcvPathS rfRcvPath = RFRcvPathS(RF_RCV_PATH_7 - (msrRange - 1));
            RF_RCV_PATH msrPath = rfRcvPath;

            IntM channelM = msrPins[pinIndex].GetSlotChannel();
            int port = channelM[SITE_1];
            FloatS1D e00 = E00Array2DS1D[msrRange - 1][pinIndex];
            FloatS1D e11 = E11Array2DS1D[msrRange - 1][pinIndex];
            FloatS1D e10e01 = E10E01Array2DS1D[msrRange - 1][pinIndex]; 

            REDDRAGON_TRACE("msrPins[pinIndex] = ", msrPins[pinIndex])
            REDDRAGON_TRACE("channelM = ", channelM)

            double CalValues[6];
            double RFFreq;
            
            // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
            for (int sweepNum=0; sweepNum < centerData.numSweepsRequired; sweepNum++)
            {
                int sweepOffset = centerData.FreqOffsets[sweepNum];
                
                for(int bandIndex = 0; bandIndex < centerData.m_numCenterFreqs; ++bandIndex)
                {
                    double centerFreq = centerData.m_centerFreqs[bandIndex] + sweepOffset;
                       
                    for(int stepIndex = 0; stepIndex < centerData.m_bandStepCounts[bandIndex]; ++stepIndex)
                    {
                        //loop over each of the dual bands of the step index 
                        for(int dual = 0; dual < 2; ++dual)
                        {
                            //index of the rfFreq 
                            int freqIndex; 
                            //index to map each rfFreq to its corresponding center freq. represents how many 250kHz steps each rfFreq is away from the center freq.
                            unsigned int ddcIndex; 
    
                            if(dual == 0)
                            {                        
                                freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                            
                                //if right side band, use the right side index
                                if(centerData.m_bandPosition[bandIndex][stepIndex] == 1)
                                    ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                                else
                                    //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                                    ddcIndex = 380 - centerData.m_bandStepData[bandIndex][stepIndex];         
                            }    
                            else
                            {
                                freqIndex = centerData.m_freqIndex[bandIndex][stepIndex].second;
                                //if right side index is 0, this is center freq which is not dual band, skip it
                                if(freqIndex == 0) continue; 
                                freqIndex += sweepNum;
                                //can't use negative calfactors, so map high side bands from 381-760
                                ddcIndex = centerData.m_bandStepData[bandIndex][stepIndex] + 380;
                            }
                            
                            //if storeIndex + sweep Offset would try to populate beyond size of result array,
                            //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                            if(freqIndex >= NumFreqs) continue;    
                                  
                            RFFreq = MsrFreqs[freqIndex];
                            
                            CalValues[0] = e00[freqIndex * 2];      //real
                            CalValues[1] = e00[freqIndex * 2 + 1];    //imaginary
                            CalValues[2] = e11[freqIndex * 2];      //real
                            CalValues[3] = e11[freqIndex * 2 + 1];    //imaginary
                            CalValues[4] = e10e01[freqIndex * 2];   //real
                            CalValues[5] = e10e01[freqIndex * 2 + 1]; //imaginary
                             
                            //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                            //store the entire key, so shift the most significant 2 bits into the first key, and the least
                            //significant 8 bits into the second key.
                            unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                            unsigned short LSBIndex = ddcIndex & 0xFF;    
                                
                            if (RFDumpTrace && ReddragonTrace)
                            {
                                printf( "(%d,%d,%u, %u, %u, %f %f %d)\n e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f] \n\n", port, (int)msrPath, ddcIndex, 
                                MSBIndex, LSBIndex, centerFreq, RFFreq, freqIndex, CalValues[0],CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5]); 
                            }
                            
                            pREDDRAGONCalObj->Set(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), port, (int)msrPath, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, CalValues);                 
                        } 
                    } // for each freq
                }
            } // for( int msrRange
        }
    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::SetCalFactors", "EXIT")
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::PlotMagErrorTermsFrequencyResponse(
   PinML msrPins,
   Array2DOfFloatS1D E00MagArray2DS1D,
   Array2DOfFloatS1D E11MagArray2DS1D,
   Array2DOfFloatS1D E10E01MagArray2DS1D
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotErrorTermsFrequencyResponse", "ENTER")

    // Arrays used for plotting
    ArrayOfFloatS1D MagDataE00ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagDataE11ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D MagDataE10E01ArrayOfS1D(MAX_NUM_MSR_RANGES);

    REDDRAGON_TRACE("---------------------------PlotErrorTermsFrequencyResponse()----------------------- ", "")

    StringS phaseUnitStr = (EnableUnWrapPhase ? "Deg" : "Deg");

    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            MagDataE00ArrayOfS1D[msrRange - 1] = E00MagArray2DS1D[msrRange - 1][pinIndex];
            MagDataE11ArrayOfS1D[msrRange - 1] = E11MagArray2DS1D[msrRange - 1][pinIndex];
            MagDataE10E01ArrayOfS1D[msrRange - 1] = E10E01MagArray2DS1D[msrRange - 1][pinIndex];
        }

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Directivity Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
           MagDataE00ArrayOfS1D,          // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E00Mag", // plotFileName,
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           SystemIdentificationString,    // Series 0 description
           "Directivity Mag",             // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Port Match Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
           MagDataE11ArrayOfS1D,          // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E11Mag", // plotFileName,
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           SystemIdentificationString,    // Series 0 description
           "Port Match Mag",              // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Reflection Tracking Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
           MagDataE10E01ArrayOfS1D,          // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E10E01Mag", // plotFileName,/* >=   2 */ { _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_, _PATH_7_ },
           "Mag Response vs Frequency Port" + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           "dB",                          // YLabel,
           SystemIdentificationString,    // Series 0 description
           "Reflection Tracking Mag",     // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

         //Delta plots   
        if(IsMsrRangeSelected[0] && IsMsrRangeSelected[1] && EnableDeltaPlot)
        { 
            ArrayOfFloatS1D MagDataDeltaE00ArrayOfS1D(1);
            ArrayOfFloatS1D MagDataDeltaE11ArrayOfS1D(1);
            ArrayOfFloatS1D MagDataDeltaE10E01ArrayOfS1D(1);
            
            MagDataDeltaE00ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            MagDataDeltaE11ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            MagDataDeltaE10E01ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            
            //ArraySubtraction(NumFreqs, PhaseDataE00ArrayOfS1D[0], PhaseDataE00ArrayOfS1D[1], temp00);
            //ArraySubtraction(NumFreqs, PhaseDataE11ArrayOfS1D[0], PhaseDataE11ArrayOfS1D[1], temp11);
            //ArraySubtraction(NumFreqs, PhaseDataE10E01ArrayOfS1D[0], PhaseDataE10E01ArrayOfS1D[1], temp1001);
            
            for(int i = 0; i < NumFreqs; ++i)
            {
                MagDataDeltaE00ArrayOfS1D[0][i] = MagDataE00ArrayOfS1D[0][i] - MagDataE00ArrayOfS1D[1][i];
                MagDataDeltaE11ArrayOfS1D[0][i] = MagDataE11ArrayOfS1D[0][i] - MagDataE11ArrayOfS1D[1][i];
                MagDataDeltaE10E01ArrayOfS1D[0][i] = MagDataE10E01ArrayOfS1D[0][i] - MagDataE10E01ArrayOfS1D[1][i];
            }
            
            BoolS1D plotdim(2, false);
            plotdim[0] = true;            
            
            PlotXYArrayOfFloatS1D(
               MagDataDeltaE00ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E00MagDelta", // plotFileName,
               "Mag Difference vs MHz, " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference (dB)",                         // YLabel,
               SystemIdentificationString,    // Series 0 description
               "Directivity Mag",           // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
               true,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
            
            PlotXYArrayOfFloatS1D(
               MagDataDeltaE11ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E11MagDelta", // plotFileName,
               "Mag Difference vs MHz, " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference (dB)",                         // YLabel,
               SystemIdentificationString,    // Series 0 description
               "Port Match Mag",           // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
               true,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
            
            PlotXYArrayOfFloatS1D(
               MagDataDeltaE10E01ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E10E01MagDelta", // plotFileName,
               "Mag Difference vs MHz, " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference (dB)",                         // YLabel,
               SystemIdentificationString,    // Series 0 description
               "Reflection Tracking Mag",           // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
               true,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
        }      

    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotErrorTermsFrequencyResponse", "EXIT")
} // PlotErrorTermsFrequencyResponse()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::PlotPhaseErrorTermsFrequencyResponse(
   PinML msrPins,
   Array2DOfFloatS1D E00PhaseArray2DS1D,
   Array2DOfFloatS1D E11PhaseArray2DS1D,
   Array2DOfFloatS1D E10E01PhaseArray2DS1D,
   const BoolS& UnwrapPhase
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotErrorTermsFrequencyResponse", "ENTER")

    // Arrays used for plotting
    ArrayOfFloatS1D PhaseDataE00ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataE11ArrayOfS1D(MAX_NUM_MSR_RANGES);
    ArrayOfFloatS1D PhaseDataE10E01ArrayOfS1D(MAX_NUM_MSR_RANGES);

    REDDRAGON_TRACE("---------------------------PlotErrorTermsFrequencyResponse()----------------------- ", "")

    StringS phaseUnitStr = (EnableUnWrapPhase ? "Deg" : "Deg");
    StringS phaseUnwrapStr = (UnwrapPhase ? "Unwrapped" : "");

    for( int pinIndex = 0; pinIndex < msrPins.GetNumPins(); pinIndex++ )
    {
        // Transfer data from 2D ArrayOfS1D to ArrayOfS1D
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            PhaseDataE00ArrayOfS1D[msrRange - 1] = E00PhaseArray2DS1D[msrRange - 1][pinIndex];
            PhaseDataE11ArrayOfS1D[msrRange - 1] = E11PhaseArray2DS1D[msrRange - 1][pinIndex];
            PhaseDataE10E01ArrayOfS1D[msrRange - 1] = E10E01PhaseArray2DS1D[msrRange - 1][pinIndex];
        }        
        
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Directivity Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        PlotXYArrayOfFloatS1D(
           PhaseDataE00ArrayOfS1D,        // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E00Phase"+ phaseUnwrapStr, // plotFileName,
           phaseUnwrapStr + " " + phaseUnitStr + " vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           phaseUnitStr,                         // YLabel,
           SystemIdentificationString,    // Series 0 description
           phaseUnwrapStr + " Directivity Phase",           // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Port Match Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------        
        PlotXYArrayOfFloatS1D(
           PhaseDataE11ArrayOfS1D,        // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E11Phase"+ phaseUnwrapStr,      // plotFileName,
           phaseUnwrapStr + " " + phaseUnitStr + " vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           phaseUnitStr,                         // YLabel,
           SystemIdentificationString,    // Series 0 description
           phaseUnwrapStr + " Port Match Phase",            // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );

        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        //  Reflection Tracking Frequency Response
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------        
        PlotXYArrayOfFloatS1D(
           PhaseDataE10E01ArrayOfS1D,        // the ArrayOfFloatS1D
           msrPins[pinIndex].GetText() + "_E10E01Phase"+ phaseUnwrapStr, // plotFileName,
           phaseUnwrapStr + " " + phaseUnitStr + " vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
           "Freq MHz",                    // XLabel,
           phaseUnitStr,                         // YLabel,
           SystemIdentificationString,    // Series 0 description
           phaseUnwrapStr + " Reflection Tracking Phase",   // SeriesPrefix,
           "MsrRng",                            // seriesDim1Prefix,
           IsMsrRangeSelected,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );
           
         //Delta plots. Note: last condition is so if unwrap is enabled, we only show delta from unwrapped plots. Will use wrapped plots otherwise.   
        if(IsMsrRangeSelected[0] && IsMsrRangeSelected[1] && EnableDeltaPlot && (!EnableUnWrapPhase || UnwrapPhase))
        { 
            ArrayOfFloatS1D PhaseDataDeltaE00ArrayOfS1D(1);
            ArrayOfFloatS1D PhaseDataDeltaE11ArrayOfS1D(1);
            ArrayOfFloatS1D PhaseDataDeltaE10E01ArrayOfS1D(1);
            
            PhaseDataDeltaE00ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            PhaseDataDeltaE11ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            PhaseDataDeltaE10E01ArrayOfS1D[0] = FloatS1D(NumFreqs, 0);
            
            //ArraySubtraction(NumFreqs, PhaseDataE00ArrayOfS1D[0], PhaseDataE00ArrayOfS1D[1], temp00);
            //ArraySubtraction(NumFreqs, PhaseDataE11ArrayOfS1D[0], PhaseDataE11ArrayOfS1D[1], temp11);
            //ArraySubtraction(NumFreqs, PhaseDataE10E01ArrayOfS1D[0], PhaseDataE10E01ArrayOfS1D[1], temp1001);
            
            for(int i = 0; i < NumFreqs; ++i)
            {
                PhaseDataDeltaE00ArrayOfS1D[0][i] = PhaseDataE00ArrayOfS1D[0][i] - PhaseDataE00ArrayOfS1D[1][i];
                PhaseDataDeltaE11ArrayOfS1D[0][i] = PhaseDataE11ArrayOfS1D[0][i] - PhaseDataE11ArrayOfS1D[1][i];
                PhaseDataDeltaE10E01ArrayOfS1D[0][i] = PhaseDataE10E01ArrayOfS1D[0][i] - PhaseDataE10E01ArrayOfS1D[1][i];
            }
                        
            BoolS1D plotdim(2, false);
            plotdim[0] = true;
            
            PlotXYArrayOfFloatS1D(
               PhaseDataDeltaE00ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E00PhaseDelta", // plotFileName,
               phaseUnitStr + " Difference vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference " + phaseUnitStr,                         // YLabel,
               SystemIdentificationString,    // Series 0 description
               "Directivity Phase",           // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
               true,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
            
            PlotXYArrayOfFloatS1D(
               PhaseDataDeltaE11ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E11PhaseDelta", // plotFileName,
               phaseUnitStr + " Difference vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference " + phaseUnitStr,                         // YLabel,
               SystemIdentificationString,    // Series 0 description
               "Port Match Phase",           // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
               true,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
            
            PlotXYArrayOfFloatS1D(
               PhaseDataDeltaE10E01ArrayOfS1D,        // the ArrayOfFloatS1D
               msrPins[pinIndex].GetText() + "_E10E01PhaseDelta", // plotFileName,
               phaseUnitStr + " Difference vs MHz " + ", " + msrPins[pinIndex].GetText() + ", " + SystemIdentificationString,    // plotTitle,
               "Freq MHz",                    // XLabel,
               "difference " + phaseUnitStr,                         // YLabel,
           SystemIdentificationString,    // Series 0 description
           "Reflection Tracking Phase",   // SeriesPrefix,
               "MsrRng diff",                            // seriesDim1Prefix,
               plotdim,            // Dimension1 Selection BoolS1D,
           true,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );
        }      

    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotErrorTermsFrequencyResponse", "EXIT")
} // PlotErrorTermsFrequencyResponse()


void REDDRAGONCalSwept1Port::PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,         // the ArrayOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim1Prefix,    // seriesDim1Prefix,
   const BoolS1D& IsDim1Selected,      // Dimension1 Selection Bool,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotXYArrayOfFloatS1D", "ENTER")

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim1Size = inArray[0].GetSize();

    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( dim1Option

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;

    FloatS2D    currentXYdata(ySize, dim1Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData, currentXYdata, 0);
    for( UnsignedS dim1Option = 1; dim1Option <= inArray.GetSize(); ++dim1Option )
    {
        if(IsDim1Selected[dim1Option - 1] == false) continue;

        XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim1Prefix + dim1Option.GetText();
        svRow2Column(inArray[dim1Option - 1], currentXYdata, xyDataIdx);
    } // for( dim1Option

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
        if(savePngBool) plotSV.DoPlot("/tmp/Swept1Portdata/REDDRAGONCalSwept1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/Swept1Portdata/REDDRAGONCalSwept1Port_") + plotFileName + ".txt");

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::PlotXYArrayOfFloatS1D", "EXIT")
} // PlotXYArrayOfFloatS1D()

void REDDRAGONCalSwept1Port::PlotXYCompareArrayOfFloatS1D(
   FloatS1D& inArray,                  // FloatS1D data
   FloatS1D& compareToArray,           // FloatS1D compareArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
   const StringS& seriesPrefix,        // SeriesPrefix,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const BoolS& overrideXData,
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx;
    IntS ySize = 3; // number of series to plot
    IntS dim2Size = inArray.GetSize();

    // x-axis indices
    FloatS1D xData;
    if(overrideXData)
    {
        xData = FloatS1D(dim2Size, 0.0);
        for(int i = 0; i < dim2Size; ++i) xData[i] = i;
    }
    else
    {
        xData = FloatS1D(MsrFreqs.GetSize(), 0.0);
        for( UnsignedS i = 0; i < NumFreqs; ++i ) xData[i] = MsrFreqs[i] / 1e6;
    }
    FloatS2D    compareXYdata(ySize, dim2Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    svRow2Column(xData, compareXYdata, 0);
    svRow2Column(compareToArray, compareXYdata, 1);
    xyDataIdx = 1;
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(inArray, compareXYdata, xyDataIdx);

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
        if(savePngBool) plotSV.DoPlot("/tmp/Swept1Portdata/REDDRAGONCalSwept1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/Swept1Portdata/REDDRAGONCalSwept1Port_") + plotFileName + ".txt");

} // PlotXYCompareArrayOfFloatS1D()

#ifdef UNUSED_CODE
void REDDRAGONCalSwept1Port::PlotXYFloatS1D(
   FloatS1D& inArray,                  // the FloatS1D inArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port:: PlotXYFloatS1D", "ENTER")

    IntS xyDataIdx = 0;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS xSize = inArray.GetSize();

    // x-axis indices
    FloatS1D xData(NumFreqs, 0.0);
    for( UnsignedS i = 0; i < NumFreqs; ++i ) 
        xData[i] = MsrFreqs[i] / 1e6;

    FloatS2D    currentXYdata(ySize, xSize);  // XY plot series
    StringS1D   XYheader(ySize, "");
    GNUPlotSV  plotSV(plotFileName, title);
    if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
    else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

    plotSV.SetXLabel(xLabel);
    plotSV.SetYLabel(yLabel);
    plotSV.SetGrid(showGridBool);
    plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
    XYheader[xyDataIdx] = title; //seriesDescription;;
    svRow2Column(xData, currentXYdata, 0);
    XYheader[++xyDataIdx] = seriesPrefix;
    svRow2Column(inArray, currentXYdata, xyDataIdx);
    plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
    if(savePngBool) plotSV.DoPlot("/tmp/REDDRAGON" + plotFileName + ".png");
    else plotSV.DoPlot();
    plotSV.Close();

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port:: PlotXYFloatS1D", "EXIT")
} //  PlotXYFloatS1D()
#endif //UNUSED_CODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept1Port::DatalogErrorTerms(
   PinML msrPins,
   Array2DOfFloatS1D E00MagArray2DS1D,
   Array2DOfFloatS1D E00PhaseArray2DS1D,
   Array2DOfFloatS1D E11MagArray2DS1D,
   Array2DOfFloatS1D E11PhaseArray2DS1D,
   Array2DOfFloatS1D E10E01MagArray2DS1D,
   Array2DOfFloatS1D E10E01PhaseArray2DS1D
   )

{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::DatalogErrorTerms", "ENTER")
    REDDRAGON_TRACE("msrPins", msrPins)

    PinM            msrPin;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    minStepIndex;
    DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
    DLOG_UNIT_ENUM  dlogUnit = (EnableUnWrapPhase ? DLOG_UNIT_DEGREE : DLOG_UNIT_DEGREE);
    StringS         commentString;
    StringS         digInfoString;
    int             numDigits = 6;

    // Datalog

    for( UnsignedS pinIndex = 0; pinIndex < msrPins.GetNumPins(); ++pinIndex )
    {
        msrPin = msrPins[pinIndex];
        GetDigitizerInfoString(msrPin, digInfoString);
        int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);

        StringS phaseUnitStr = (EnableUnWrapPhase ? "Deg" : "Deg");
        DLOG_UNIT_ENUM dlogUnit = (EnableUnWrapPhase ? DLOG_UNIT_DEGREE : DLOG_UNIT_DEGREE);

        for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            for( int m = 0; m < MsrFreqs.GetSize(); m++ )
            {
                minStepIndex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e4)); if(minStepIndex > 850000) minStepIndex = 850001;
                
                // e00 magnitude
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 1, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E00_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E00_Magnitude:     rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS e00mag =  IS_TESTER ? (FloatS)E00MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e00mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e00 phase
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 2, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E00_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E00_Phase:         rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS ee0phase = IS_TESTER ? (FloatS)E00PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, ee0phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);

                // e11 magnitude
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 3, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E11_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E11_Magnitude:     rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS e11mag = IS_TESTER ? (FloatS)E11MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e11mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e11 phase
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 4, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E11_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E11_Phase:         rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS e11phase = IS_TESTER ? (FloatS)E11PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e11phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);

                // e10e01 magnitude
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 5, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E10E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E10E01_Magnitude:  rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS e10e01mag = IS_TESTER ? (FloatS)E10E01MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e10e01mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e10e01 phase
                dlogTestID = GetDlogTestID(dlogPortNum, msrRange, 6, 0, 0, 0, 0, 0, minStepIndex);
                GetTaskLimits("E10E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Swept1Port Cal E10E01_Phase:      rng%i, %s, %fMHz", UnsignedS(msrRange), digInfoString, FloatS((MsrFreqs[m] / FloatS(1e6))));
                FloatS e10e01phase = IS_TESTER ? (FloatS)E10E01PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e10e01phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);
            } // for each freq
        } // for( int msrRange
        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each
    } // for( UnsignedS pinIndex
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::DatalogErrorTerms", "EXIT")
} // DatalogErrorTerms()

bool REDDRAGONCalSwept1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::GetDigitizerInfoString", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalSwept1Port::GetDigitizerInfoString", "EXIT")
    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(REDDRAGONCalSwept1Port)


