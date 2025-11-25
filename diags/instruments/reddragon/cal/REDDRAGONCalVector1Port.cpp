// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCalVector1Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONCalVector1Port.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          // for svRow2Column
#include "common/support/arrayManipulationSV.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONCalVector1Port::InitParams()               // Used to initialize Task data
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::InitParams", "ENTER")

    // characterization parameters added here.
    
    AddCharParameter("SelectedMsrRange", "0=All Ranges,  Num=MsrRange 1-2.", IntS(0));
    AddCharParameter("MsrLevelBelowMax", "Msr Level Below Max.", FloatS(3.0));
    AddCharParameter("SelectedResband", "Resolution Bandwidth (100 Hz, 300Hz, 1 KHz, ...).", FloatS(0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(1));
    AddCharParameter("OverrideFreqList", "TRUE=Overide freq list.", BoolS(false));
    AddCharParameter("EnablePlotIncident", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable UnWrapPhase.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("EnableDeltaPlot", "TRUE=Enable DeltaPlot.", BoolS(false));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableTrapOnIncidentDataBelow20mV", "TRUE=Enable.", BoolS(false));
    AddCharParameter("EnableDumpRawData", "TRUE=Enable.", BoolS(false));
    AddCharParameter("EnableFFT", "TRUE=Enable FFT.", BoolS(false));

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::InitParams", "EXIT")
}

void REDDRAGONCalVector1Port::TaskSetup()                // Hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TaskSetup", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalVector1Port::TaskSetup", "EXIT");
        TaskPass = false;
        return;
    }

    // Hardware setup should be done here.

    RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER  TIME.Wait(InitializeDelay);

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TaskSetup", "EXIT")
}

//  DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  to use, skip the loaboard check in SMC+, you will need to change <Loadboard>DRAGONRF_AUTOCAL_LB</Loadboard> in the cal or verify xml 
//  to <Loadboard>Optional</Loadboard>, select the cal or verify task from the optional loadboard menu in SMC+, 
//  and uncheck the useAlb char param in cal or verify setup go to /vobs/idrivers/support_lib/rf/rfAutoCal_CommonLbrds.h 
//  and uncomment #define VECTOR2_DEBUG to allow testing of non-standard AutoCal with Swept/Vector 1 & 2-Port
//  Just follow the same naming conventions for port pairs and Cal or Verify will use the *s2p files 
//  in the LB_INFO_DEBUG_PATH directory "/tmp/RF32AUTOLB_DEBUG/" in rfAutoCal_CommonLbrds.cpp

int REDDRAGONCalVector1Port::PromptUser( PinML msrPorts, int calStd )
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

void REDDRAGONCalVector1Port::DCVTaskExecute()        // Used to execute a Task
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalVector1Port::DCVTaskExecute", "EXIT");
        return;
    }

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCalVector1Port");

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

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_FULL);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    //RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
    IF_TESTER  TIME.Wait(InitializeDelay);//3e-3);

    // TODO UseNominalCalFactor RF_NOMINAL_CAL_FACTOR_ALL for now
    

    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // Determine the CalList of ports and frequencies from the CalObject
    // Note: Since RF_AUTOCAL_OPEN, RF_AUTOCAL_SHORT, RF_AUTOCAL_50OHM, and RF_AUTOCAL_75OHM are of the same type autocal connection mode.
    //       GetPortList will return a pointer to the same CalList object for each of these enums. So we only need to call GetPortList once using one of these enums.
    REDDRAGON_TRACE("GetPortList", "")
    pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_50OHM, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveVectorFreqs);

    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) {
        cout << "Cal Port List Has No Ports\n";
        return;
    }

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Initialize the measure port path setup
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    
    capturesPerFreqLoop = 2;
    numRatioAvgs = SelectedRatioAvgs; 
    UnsignedS capturesPerFreq = capturesPerFreqLoop * numRatioAvgs;
    UnsignedS numUtps = (int)SelectedNumUTPs;
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    bool isWdsp = REDDRAGONBase::GetDigSlots("WDSPDIG").any() || REDDRAGONBase::GetDigSlots("WDSP").any();
   
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    BoolS IsDigitizerSettled = false;
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPins = calStruct.Ports;
        FloatM1D freqList = calStruct.FrequencyList;
        
        // allow for selecting an individual path (skip non-selected paths)
        if(!REDDRAGONBase::isPortSelected(RFFunctions::getChanFromPinM(msrPins[0]))){
            cout << "Measure port " << RFFunctions::getChanFromPinM(msrPins[0]) << " not selected, skipping." << endl;
            continue;
        }
        double myFreqs[] = {
            5.6e9,
            5.8e9,
        }; 

        RF_BRICK brick;
        RF_MODULE module; 
        GetBrickAndModule(msrPins, brick, module);

        //Load LO the same for dual brick
        if (numbricks ==2)
            RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_ISOLATED, (FloatS)31.75 /*Input DSA */, (UnsignedS)1/* First leg, don't care */, (FloatS)31.75 /* Output DSA */, false /* Gain */);

        FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
        BoolS isFactory = REDDRAGONBase::FactoryMode;
        
        for(auto fCIndex : calibratedFilterCombos)
        {
            //FCDigSettings fcDigSettings = GetAllDigParams().srcRef_DigSettings[1];//GetFilterComboSetups(fCIndex);
            
            int fcNum = fCIndex +1;
            if (isWdsp && ((fcNum == 1) || (fcNum == 7) || (fcNum == 10) || (fcNum == 13) )) continue;

            // Skip FC1 unless in Factory Mode
            if(!isFactory && fcNum == 1){

                REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fcNum) << endl;
                continue;
            }

            
            if(OverrideFreqList)
            {
                MsrFreqs = myFreqs;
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
    
            if(ReddragonTrace) cout << "--------------------------- CalVector1  msrPorts " << msrPins << ",  numberOfPorts " << numPins << ", MsrFreqs " << MsrFreqs << "----------------------- " << endl;
            
            // Get port pin under cal
            if(ReddragonTrace) cout << "\n--------------------------- CalVector1  msrPins " << msrPins << ", MsrFreqs " << MsrFreqs << "----------------------- \n" << endl; 
    
            //if(getenv("REDDRAGON_DCV_VEC_DEBUG_FFFMAPS")) continue;
    
            // Check validity of measure pin
            if(!msrPins.ValidGroup()) throw TaskIncompleteException(msrPins.GetName() + " not valid");
    
            // Define Setups for source pins
            if(ReddragonTrace) cout << "---------------------------Define Setups " << msrPins << "----------------------- " << endl;
    
            //RF.DefineSetup("VectorSetup", msrPins, RF_SOURCE_CW);
            RF.DefineSetup("VectorSetup", msrPins, RF_MEASURE_VECTOR);
            RF.ResolveSetup("VectorSetup");
    
            if(RFDIAG.GetSetupResolved() == false) throw TaskIncompleteException(" Setup did not resolve");
    
            if(ReddragonTrace)
            { 
                PinML digPins =  RFDIAG.GetDIGPins(msrPins);
                cout << "Setup Resolved, msrPins=" << msrPins << ", digPins=" << digPins << endl;
            }
    
            ReadAutoCalLoadBoardCalFactors(msrPins, GammaStdArray2DS1D);
    
            UnsignedS numLoops = capturesPerFreq * NumFreqs;
            REDDRAGON_TRACE("NumFreqs = ",  NumFreqs)
            REDDRAGON_TRACE("numLoops = ",  numLoops)
    
    
            RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPins);
            REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
            REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
    
            TerminateOutputsOfAllMuxes();
    
            // For each Standard  (OPEN, SHORT, or 50 OHM)
            for( RFAutoCalConnectModeS calStd = RF_AUTOCAL_OPEN; calStd <= RF_AUTOCAL_50OHM; calStd = RFAutoCalConnectModeS(calStd + 1) )
            {
                if (useAlb)
                {
                    IF_TESTER RF.ConnectAutoCalLoadBoard(msrPins, calStd);
                    if(ReddragonTrace) cout << "Connected ports " << msrPins << " to " << calStd << " standard via autocalibration fixture" << endl << endl;
                    IF_TESTER TIME.Wait(ALBConnectDelay);
                }
                else
                {
                    int promptRet = PromptUser( msrPins, calStd );
                    if (!promptRet)
                        continue;
                }
                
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
                    //FloatS srcPathCorrection = ( srcPath == RF_SRC_PATH_1 ? (msrRange==1 ? -9 : -24) : (msrRange==1 ? -3 : -23) );
                    FloatS srcLevel = (GetMsrPathNomLevelIn(msrPath, 2e9, RF_HIGH_PRECISION));// + srcPathCorrection) - MsrLevelBelowMax; // GetMsrPathNomLevelIn(msrPath, 2e9, RF_HIGH_PRECISION) + srcPathCorrection              
                    srcLevel -= 5;
                    /*
                    FloatS srcLevel;
                    if(msrRange == 1) srcLevel = 8;
                    else srcLevel = 0;
                    */
                    if(ReddragonTrace) cout << "RFDIAG.SetMeasure1PortVector(" << msrPins << ", " << rfRcvPath << ", " << srcLevel << ", " << MsrFreqs << ", " << "0, " << numUtps << ", " << numRatioAvgs << ");" << endl; 
                    RFDIAG.SetMeasure1PortVector(msrPins, rfRcvPath, srcLevel, MsrFreqs, SelectedResband, numUtps, numRatioAvgs);
                    
                    REDDRAGON_TRACE("RF.Prepare();\n", "")
                    RF.Prepare();
                    if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPins << ");"  << endl;
                                    //IF_TESTER  TIME.Wait(SourceDelay);
                    
                    RF.SetPathMode(msrPins, RF_PATH_LOCKED);
                    RF.StartMeasure(msrPins);
                    RF.SetPathMode(msrPins, RF_PATH_NORMAL);
    //make sure this only calls when time trace enabled
                    time(&EndTime);
                    totalTime = difftime(EndTime, StartTime);
                    loopTime = totalTime / NumFreqs;
                    if(TimeTrace) 
                    {
                        printf ("End of freq loop. Number of Generator Settings : %d\n", (unsigned int)NumFreqs);
                        printf ("Total Time : %f sec\n", totalTime);
                        printf ("Average Time between generator settings : %f sec\n", loopTime);
                    }
    
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Read back data from digitizer memory
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    FloatM2D Sdata(numPins, NumFreqs*2);
                    RF.Read1PortVector(msrPins, RF_VECTOR_CARTESIAN, RF_DATA_RAW, Sdata, UTL_VOID);
                    
                    for( int pinIndex = 0; pinIndex < numPins; pinIndex++ )
                        GammaMeasArrayS1D[pinIndex] = Sdata[SITE_1][pinIndex];
                    
                    //ReadDataFromDigitizer(msrPins, calStd, msrRange, capturesPerFreq, GammaMeasArrayS1D, incidentArrayS1D, reflectedArrayS1D);
                
                    // Stuff data into array for processing later
                    GammaDataArray3DS1D[calStd - 1][msrRange - 1] = GammaMeasArrayS1D;
                    //TODO: does this need to be done now that we use the driver?
                    //RF.Initialize(RF_INITIALIZE_PARTIAL);
                    //IF_TESTER  TIME.Wait(DigitizerDelay);
    
                } // for( int msrRange
    
            } // For each Standard
    
            // Set source to a low level
    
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
            PlotMagErrorTermsFrequencyResponse(msrPins, E00MagArray2DS1D, E11MagArray2DS1D, E10E01MagArray2DS1D);
            
            PlotPhaseErrorTermsFrequencyResponse(msrPins, E00PhaseArray2DS1D, E11PhaseArray2DS1D, E10E01PhaseArray2DS1D);
            
            if(EnableUnWrapPhase)
                PlotPhaseErrorTermsFrequencyResponse(msrPins, E00UnwrapPhaseArray2DS1D, E11UnwrapPhaseArray2DS1D, E10E01UnwrapPhaseArray2DS1D, true);
    
            REDDRAGON_TRACE("Next Ports ", "")

        //RF.Initialize(RF_INITIALIZE_PARTIAL);
        //IF_TESTER  TIME.Wait(DigitizerDelay);
        } // for fcNum
    } // for( RFCalPortFreqList

    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "One Port Vector Calibration time = " << t << endl << endl;

    // Save Cal Factors
    pREDDRAGONCalObj->Save();

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::DCVTaskExecute", "EXIT")
} // REDDRAGONCalVector1Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalVector1Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TaskCleanup", "ENTER")

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time


    RF.Initialize(RF_INITIALIZE_PARTIAL);
    IF_TESTER  TIME.Wait(InitializeDelay);

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TaskCleanup", "EXIT")
}

void REDDRAGONCalVector1Port::UpdateCharParams()         // Used to update Char parameters
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::UpdateCharParams", "ENTER")

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters
    GetCharParameters();

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::UpdateCharParams", "EXIT")
}

void REDDRAGONCalVector1Port::GetCharParameters()
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::GetCharParameters", "ENTER")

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

    // MsrLevelBelowMax
    MsrLevelBelowMax = 0;
    if(!GetCharParameter("MsrLevelBelowMax", MsrLevelBelowMax))
    {
        cout << "Internal Error: Characaterization Parameter MsrLevelBelowMax not found" << endl;
    }
    if(MsrLevelBelowMax < -24.0 || MsrLevelBelowMax > 24.0) MsrLevelBelowMax = 0.0;
    REDDRAGON_TRACE("MsrLevelBelowMax = ",  MsrLevelBelowMax)
    
    // SelectedResband
    SelectedResband = 0;
    if(!GetCharParameter("SelectedResband", SelectedResband))
    {
        cout << "Internal Error: Characaterization Parameter SelectedResband not found" << endl;
    }
    if(SelectedResband != 0.0 && SelectedResband != 100.0 && SelectedResband != 300.0 && SelectedResband != 1e3 &&
       SelectedResband != 3e3 && SelectedResband != 10e3 && SelectedResband != 30e3 && SelectedResband != 100e3) 
        SelectedResband = 0.0;
    REDDRAGON_TRACE("SelectedResband = ",  SelectedResband)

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

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    REDDRAGON_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // EnablePlotSave
    EnablePlotSave = false;
    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotSave = ",  EnablePlotSave)

    // EnableDeltaPlot
    EnableDeltaPlot = false;
    if(!GetCharParameter("EnableDeltaPlot", EnableDeltaPlot))
    {
        cout << "Internal Error: Characaterization Parameter EnableDeltaPlot not found" << endl;
    }
    REDDRAGON_TRACE("EnableDeltaPlot = ",  EnableDeltaPlot)

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if(!GetCharParameter("EnablePlotFileCounter", EnablePlotFileCounter))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotFileCounter = ",  EnablePlotFileCounter)

    // EnableTrapOnIncidentDataBelow20mV
    EnableTrapOnIncidentDataBelow20mV = false;
    if(!GetCharParameter("EnableTrapOnIncidentDataBelow20mV", EnableTrapOnIncidentDataBelow20mV))
    {
        cout << "Internal Error: Characaterization Parameter EnableTrapOnIncidentDataBelow20mV not found" << endl;
    }
    REDDRAGON_TRACE("EnableTrapOnIncidentDataBelow20mV = ",  EnableTrapOnIncidentDataBelow20mV)

    // EnableDumpRawData
    EnableDumpRawData = false;
    if(!GetCharParameter("EnableDumpRawData", EnableDumpRawData))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawData not found" << endl;
    }
    REDDRAGON_TRACE("EnableDumpRawData = ",  EnableDumpRawData)

    // EnableDumpRawData
    EnableFFT = false;
    if(!GetCharParameter("EnableFFT", EnableFFT))
    {
        cout << "Internal Error: Characaterization Parameter EnableFFT not found" << endl;
    }
    REDDRAGON_TRACE("EnableFFT = ",  EnableFFT)
   

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::GetCharParameters", "EXIT")
} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// switch to reflected receive path measure range
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::SwitchReceivePath(PinML msrPins, RFPortRcvModeS rcvMode, FloatS dsaVector)
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::SwitchToReflectedReceivePath", "ENTER")

    REDDRAGON_TRACE("---------------------------SwitchToReflectedReceivePath ", msrPins )

    UnsignedS               brickNum; 
    UnsignedS               portModuleNum; 
    UnsignedS               portNum;

    // determine the Brick, Port Module, and Port Path for internal pin 
    utl_IPinML pins =UTL_GetInternalPinML( msrPins );

    utl_IPinMLIter i_pin = pins.Begin();
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        RF_PORT portInst = (RF_PORT)((*i_pin).GetBoardChannel());
        brickNum = REDDRAGON_BRICK_PORT(portInst);
        portModuleNum = REDDRAGON_PORT_MOD(portInst);
        portNum = REDDRAGON_PORT_MOD_PORT(portInst);

        if( ReddragonTrace ) cout << "RFDIAG.SetPortRcvInput(brickNum" << brickNum << ", " << "portModuleNum" << portModuleNum << ", " << "portNum" << portNum << "," << rcvMode << ", dsaDUT=" << 6.0 << ", false, dsaVector=" << dsaVector << ")" << endl;
        RFDIAG.SetPortRcvInput(brickNum, portModuleNum, portNum, rcvMode, 6.0, false, dsaVector);
    }

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::SwitchToReflectedReceivePath", "EXIT")
} // SwitchToReflectedReceivePath()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::TerminateOutputsOfAllMuxes()
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TerminateOutputsOfAllMuxes", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::TerminateOutputsOfAllMuxes", "EXIT")
} // TerminateOutputsOfAllMuxes()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::ReadAutoCalLoadBoardCalFactors(PinML msrPins, Array2DOfFloatS1D& GammaStdArray2DS1D)
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ReadAutoCalLoadBoardCalFactors", "ENTER")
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
                REDDRAGON_TRACE_VAL( i) 
                REDDRAGON_TRACE_VAL( calStd) 
                REDDRAGON_TRACE_VAL( gammaCalFactor) 
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i] = gammaCalFactor[SITE_1][0];
                GammaStdArray2DS1D[calStd - 1][pinIndex][2 * i + 1] = gammaCalFactor[SITE_1][1];
            } // for each freq
        } // for( IntS stdIndex
    } // for( IntS pinIndex

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ReadAutoCalLoadBoardCalFactors", "EXIT")
} // ReadAutoCalLoadBoardCalFactors()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read back data from digitizer memory
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::ReadDataFromDigitizer(
   PinML msrPins, 
   RFAutoCalConnectModeS calStd, 
   IntS msrRange, 
   UnsignedS capturesPerFreq, 
   ArrayOfFloatS1D& GammaMeasArrayS1D,
   ArrayOfFloatS1D& incidentArrayS1D, ArrayOfFloatS1D& reflectedArrayS1D)
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ReadDataFromDigitizer", "ENTER")
    REDDRAGON_TRACE("msrPins", msrPins)
    REDDRAGON_TRACE("capturesPerFreq", capturesPerFreq)
    UnsignedM1D numSamplesM1D = RF.GetMeasureSamples(msrPins);
    if (numSamplesM1D[SITE_1][0] != numSamplesM1D)
    {
        UTL_ReportCriticalError(__FILE__ STRINGIFY(__LINE__) ": Internal error: Inconsistent number of samples across ports not supported");
        throw TaskIncompleteException(__FILE__ STRINGIFY(__LINE__) " ReadDataFromDigitizer(): Inconsistent number of samples across ports");
    }
    int numSamples = numSamplesM1D[SITE_1][0];
    UnsignedS complexData = 2;
    int digN    = numSamples * complexData;

    REDDRAGON_TRACE("digN", digN)

    int numPins = msrPins.GetNumPins();
    FloatM2D dArrayM2D(numPins, digN * capturesPerFreq * NumFreqs, 0.0);
    FloatM2D simDataM2D(numPins, digN * capturesPerFreq * NumFreqs, 0.1);
    BoolM1D notTimedOut(numPins, false);
    //float tOut = 10e-3;
    //RF.SetTimeout(tOut);
    BoolM1D waitStatus;
    waitStatus = RF.Wait(msrPins);
    StringS calStdString = calStd.GetText();
    calStdString.Erase(0, 36); // Remove the text "RF_AUTOCAL_CONNECT_MODE::RF_AUTOCAL_"
    FloatS pi_local = MATH.Rad(FloatS(180.0));

    if(waitStatus == notTimedOut)
    {
        // check overrange
        BoolM1D overrange;
        RF.ReadDigitizerOverrangeFlag(msrPins, overrange, UTL_VOID);
        if (overrange.AnyEqual(true))
        {
            int overRangeCount = 0;
            for(int i=0; i < overrange.GetSize(); ++i)
            {              
                if (overrange[i] == true )
                    ++overRangeCount;
            }
            cout << "OVERRANGE In ReadDataFromDigitizer WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << ", MsrRng" << msrRange << endl;
        }

        RF.ReadTimeDomain(msrPins, RF_DATA_RAW, dArrayM2D, simDataM2D);
        if(ReddragonTrace) cout << "RF.ReadTimeDomain(msrPins " << msrPins << ", RF_DATA_RAW " << RF_DATA_RAW << ", dArrayM2D " << dArrayM2D << ");" << endl;
    }
    else
    {
        
        IntM slotNum = msrPins[0].GetSlotNumber();
        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum[SITE_1], 0, msrRange*10000+(static_cast<unsigned int>(static_cast<int>(MsrFreqs[0] / FloatS(1e6)))), "RF.Wait timed out, raw capture not finished", "");
        throw TaskIncompleteException("Measure capture timed out");
        
    }
    
    for( int pinIndex = 0; pinIndex < numPins; pinIndex++ )
    {
        FloatS1D incidentData(NumFreqs * 2, 0.0);
        FloatS1D reflectedData(NumFreqs * 2, 0.0);
        FloatS1D GammaPolar(NumFreqs * 2, 0.0);
        FloatS1D GammaMeas(NumFreqs * 2, 0.0);
        FloatS1D incidentPowerLevels(NumFreqs, 0.0);
        FloatS1D incidentNoiseTotals(NumFreqs, 0.0);
        FloatS1D reflectPowerLevels(NumFreqs, 0.0);
        FloatS1D reflectNoiseTotals(NumFreqs, 0.0);
        FloatS1D GammaRatio(digN);

        FloatS1D fArrayS1D = dArrayM2D[SITE_1][pinIndex];

        if(EnableDumpRawData) 
        {
            cout << "Raw capture fArrayS1D : msrPin " << msrPins[0] << " : " << calStdString << " : Range" << msrRange.GetText() << endl;
            cout << "NumFreqs " << NumFreqs << " : " << "numRatioAvgs " << numRatioAvgs << " : " << "digN " << digN << " : " << "capturesPerFreqLoop " << capturesPerFreqLoop << endl;
            cout << "Re \t \tIm \t \tMag (dB) \t Phase (deg)  " << endl;
            int cur_freq = 0;
            bool incident = true;
            
            for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
            {
                 
                //label the raw data for incident/reflect and frequency
                if(((i*2) % (digN*capturesPerFreq) == 0) && cur_freq < MsrFreqs.GetSize()) 
                {
                    cout << "frequency: " << MsrFreqs[cur_freq] << ", coupler: " << (incident ? "incident" : "reflect") << endl;
                    ++cur_freq;
                    incident = !incident; 
                }
                else if((i != 0) && ((i*2) % digN == 0))
                {
                    cout << "coupler: " << (incident ? "incident" : "reflect") << endl;
                    incident = !incident;
                }
                cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << ",\t" << 10*MATH.Log(MATH.Pow((FloatS)fArrayS1D[i*2], (FloatS)2.0) + MATH.Pow((FloatS)fArrayS1D[i*2+1], (FloatS)2.0)) << 
                    "\t" << MATH.ATan(fArrayS1D[i*2+1]/fArrayS1D[i*2])*(180/pi_local) << endl;
            }
        }

        // complex ratio avg
        IntS startDex, stopDex, stepDex;
        for( int j = 0; j < NumFreqs; j++ )
        {
            // Sum i and q for incident and reflected over the number of loops
            
            //FloatS1D IncidentFFTLoopSum(2);
            //FloatS1D ReflectedFFTLoopSum(2);
            FloatS1D GammaRatioLoopAvg(2);
            FloatS IncidentFFTSum;
            FloatS ReflectFFTSum;
            
            for(int loopIndex = 0; loopIndex < numRatioAvgs; ++loopIndex)
            {
                //there are 64 complex samples (digN), 2 capturesperfreqloop (incident/reflect). startdex and stopdex basically increment over intervals of 
                //64 for each freq and ratio average to isolate each incident/reflect capture.
                startDex = digN * capturesPerFreqLoop * (loopIndex + j * numRatioAvgs);
                stopDex =  startDex + digN - 2;

                incidentData = fArrayS1D.Slice(startDex, stopDex + 1);
                reflectedData = fArrayS1D.Slice(startDex + digN, stopDex + digN + 1);

                FloatS rssIncident = MATH.Sqrt( MATH.SumOfSquares(incidentData)/numSamples);
                if(rssIncident < 0.00002)
                {
                    IO.Print(IO.Stdout, "\n");
                    IO.Print(IO.Stdout, "***********************************\n");
                    std::cout << "RSS of Raw Incident Data below 0.00002 V " << rssIncident << " : msrPin " << msrPins[0] << " : " << calStdString << " : Range" << msrRange.GetText() << " freq= " << MsrFreqs[j] << std::endl;
                    IO.Print(IO.Stdout, "***********************************\n");
                    if (EnableTrapOnIncidentDataBelow20mV)
                    {
                        StringS stringval;
                        while(!(stringval == "c" || stringval == "C"))
                        {
                            IO.Print(IO.Stdout, "Type \"c\"  and hit ENTER to continue to next loop, else hit ENTER to abort \n");
                            IO.Print(IO.Stdout, "");
                            IO.Scan(IO.Stdin, "%s", stringval);
                            if(stringval == "c" || stringval == "C")
                            {
                                break;
                            }
                            else
                            {
                                throw TaskIncompleteException("Raw Incident Data below 0.00002 V -- Task Aborted by user");
                            }   
                        } // while
                    }
                    else
                    {
                        IntM slotNum = msrPins[pinIndex].GetSlotNumber();
                        TaskPass &= pDatalogger->DLogFailMessage((int)slotNum[SITE_1], 0, msrRange*10000+(static_cast<unsigned int>(static_cast<int>(MsrFreqs[j] / FloatS(1e6)))), "RSS of Raw Incident Data below 0.00002 V", "");
                        throw TaskIncompleteException("Task Aborted RSS of Raw Incident Data below 0.00002 V");
                    }
                }
                                                                               
                FloatS1D IncidentLoopSum(2);
                FloatS1D ReflectedLoopSum(2);
                FloatS1D GammaRatioSamplesAvg(2);
                
                // Sum over the number of samples
                for(IntS n = 0; n < numSamples; ++n)
                {                    
                        IncidentLoopSum[0] += incidentData[n*2];
                        ReflectedLoopSum[0] += reflectedData[n*2];
                        
                        incidentData[n*2+1] *= -1;
                        reflectedData[n*2+1] *= -1;
                        IncidentLoopSum[1] += incidentData[n*2+1];
                        ReflectedLoopSum[1] += reflectedData[n*2+1];                                        
                    
                } // for(IntS n = 0; numSamples; ++n)
                
                //IncidentLoopSum /= numSamples;
                //ReflectedLoopSum /= numSamples;
                
                // For combo 8 only - high side LO measurements conjugate the q values (ie multiply by -1) before performing any calculations. Subject to change.
                //IncidentLoopSum[1] *= -1;
                //ReflectedLoopSum[1] *= -1;
                
                GammaRatioSamplesAvg = MATH.ComplexDivide(ReflectedLoopSum, IncidentLoopSum);
                GammaRatioLoopAvg += GammaRatioSamplesAvg;
                //IncidentFFTLoopSum[1] *= -1;
                //ReflectedFFTLoopSum[1] *= -1;
                
                //save complexfft data to analyze SNR (debug purposes only)
                if(EnableFFT)
                {
                    FloatS1D complexPowerFFTIncident = MATH.ComplexPowerFFT(incidentData);
                    FloatS1D complexPowerFFTReflected = MATH.ComplexPowerFFT(reflectedData);
                    
                    FloatS totalIncidentNoise = 0.0;
                    FloatS totalReflectNoise = 0.0;
                    
                    if(EnableDumpRawData)
                    {
                        cout << "incidentFFT: " << complexPowerFFTIncident[0] << "\t reflectFFT: " << complexPowerFFTReflected[0] << endl;
                    }
                    
                    for(int i = 1; i < complexPowerFFTIncident.GetSize() && i < complexPowerFFTReflected.GetSize(); ++i)
                    {
                        //sums for total noise power of the overall signal
                        totalIncidentNoise += complexPowerFFTIncident[i];
                        totalReflectNoise += complexPowerFFTReflected[i];
                        
                        if(EnableDumpRawData)
                        {
                            cout << "incidentFFT: " << complexPowerFFTIncident[i] << "\t reflectFFT: " << complexPowerFFTReflected[i] << endl;
                        }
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
                        
                        if(EnableDumpRawData)
                        {
                            cout << "incidentFFT: " << complexPowerFFTIncident[i] << "\t reflectFFT: " << complexPowerFFTReflected[i] << endl;
                        }
                    }
                    
                    cout << "SNR DATA-> current pin: " << msrPins.GetText() <<  ", frequency: " << MsrFreqs[j] << ", measure range: " << msrRange << ", cal standard: " << calStdString << endl;
                    
                    cout << "SNR INCIDENT DATA-> measured incident power: " << incidentPower << " dBm, total incident noise: " << incidentNoiseMag << " dBm, noise floor: " << incidentNoise/(complexPowerFFTIncident.GetSize() - 1) << " dBm" << endl; 
                    
                    cout << "SNR REFLECT DATA-> measured reflected power: " << reflectPower << " dBm, total reflected noise: " << reflectNoiseMag << " dBm, noise floor: " << reflectNoise/(complexPowerFFTReflected.GetSize() - 1) << " dBm" << endl << endl;
                    
                    //save SNR data for plotting 
                    incidentPowerLevels[j] = incidentPower;
                    incidentNoiseTotals[j] = incidentNoiseMag;
                    reflectPowerLevels[j] = incidentPower;
                    reflectNoiseTotals[j] = incidentNoiseMag;                                     
                }               
            } // for (int loopIdx

            // Calculate the complex ratios
            GammaRatioLoopAvg /= (double)numRatioAvgs;//MATH.ComplexDivide(ReflectedLoopSum, IncidentLoopSum);

            // Compute the complex ratios over the number of ratio loops
            GammaMeas[j*2] = GammaRatioLoopAvg[0];
            GammaMeas[j*2+1] = GammaRatioLoopAvg[1];
        } // for( int j = 0; j < NumFreqs; j++ )

        GammaMeasArrayS1D[pinIndex] = GammaMeas;


        if( EnablePlotIncident ) //&& calStd==RF_AUTOCAL_50OHM)
        {
            if(0)
            {
                std::cout << "Raw capture fArrayS1D 50Ohm" << std::endl;
                std::cout << "Re \tIm  " << std::endl;
                for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
                {
                    std::cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << std::endl;
                }
            }

            FloatS1D magGamma(NumFreqs, 0.0);
            FloatS1D phaseGamma(NumFreqs, 0.0);
            for(int i=0; i < NumFreqs; ++i)
            {
                magGamma[i] = (GammaMeas[2*i]*GammaMeas[2*i]+GammaMeas[2*i+1]*GammaMeas[2*i+1])+1e-21; 
                phaseGamma[i] = atan2(GammaMeas[2*i+1],GammaMeas[2*i]);
            }
            ArrayLog10(NumFreqs, magGamma, magGamma);
            ArrayScalarMultiply(NumFreqs, magGamma, 10.0, magGamma); 

            PlotXYCompareArrayOfFloatS1D(
               magGamma,                    // FloatS1D Mag data
               magGamma,                    // FloatS1D compareArray
               "GammaMagResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Mag Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "dB vs Freq MHz",                  // XLabel,
               "dB",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Gamma Raw Mag Rng" + msrRange.GetText(),    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Gamma Raw Mag Rng" + msrRange.GetText(),    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true,
               false                        // Show Grid
               );

            PlotXYCompareArrayOfFloatS1D(
               phaseGamma,                    // FloatS1D Phase data
               phaseGamma,                    // FloatS1D compareArray
               "GammaPhaseResponse" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "Phase Response vs Frequency " + msrPins[pinIndex].GetText() + ", " + calStdString + ", Rng" + msrRange.GetText(),    // plotTitle,
               "Radians vs Freq MHz",                  // XLabel,
               "dB",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Gamma Raw Phase Rng" + msrRange.GetText(),    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Gamma Raw Phase Rng" + msrRange.GetText(),    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true,
               false                        // Show Grid
            );
            
               
               
        }
        
        if(EnableFFT)
        {
            PlotXYCompareArrayOfFloatS1D(
               incidentPowerLevels,
               incidentNoiseTotals,                    // FloatS1D Phase data                    // FloatS1D compareArray
               "MeasuredIncidentPowerVsTotalSignalNoise" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "MeasuredIncidentPowerVsTotalSignalNoise" + msrPins[pinIndex].GetText() + ", " + calStdString + "Rng" + msrRange.GetText(),    // plotTitle,
               "Frequency (MHz)",                  // XLabel,
               "Level (dBm)",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Noise Totals",    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Measured Levels",    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true,
               false
                                      // Show Grid
             );
             
             PlotXYCompareArrayOfFloatS1D(
               reflectPowerLevels,
               reflectNoiseTotals,                    // FloatS1D Phase data                    // FloatS1D compareArray
               "MeasuredReflectedPowerVsTotalSignalNoise" + msrPins[pinIndex].GetText() + "_" + calStdString + "_Rng" + msrRange.GetText(),       // plotFileName,
               "MeasuredReflectedPowerVsTotalSignalNoise" + msrPins[pinIndex].GetText() + ", " + calStdString + "Rng" + msrRange.GetText(),    // plotTitle,
               "Frequency (MHz)",                  // XLabel,
               "Level (dBm)",                        // YLabel,
               TesterNameString,            // Series 0 description
               "Noise Totals",    // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
               "Measured Levels",    // SeriesPrefix.
               EnablePlotSave,              // save png file
               true,
               false
                                      // Show Grid
               );
        }
    } // for( int pinIndex

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ReadDataFromDigitizer", "EXIT")
} // ReadDataFromDigitizer()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::CalculateErrorTerms(
   PinML msrPins,
   Array3DOfFloatS1D GammaDataArray3DS1D,
   Array2DOfFloatS1D GammaStdArray2DS1D,
   Array2DOfFloatS1D& E00Array2DS1D,
   Array2DOfFloatS1D& E11Array2DS1D,
   Array2DOfFloatS1D& E10E01Array2DS1D
   )
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::CalculateErrorTerms", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::CalculateErrorTerms", "EXIT")
} // CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form for dlog and plotting
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::ConvertErrorTermsToPolarForm(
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
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ConvertErrorTermsToPolarForm", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::ConvertErrorTermsToPolarForm", "EXIT")
} // ConvertErrorTermsToPolarForm()

//--------------------------------------------------------------------------------------------------
// Set Vector Calibration factors
//-------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::SetCalFactors(PinML msrPins, Array2DOfFloatS1D E00Array2DS1D, Array2DOfFloatS1D E11Array2DS1D, Array2DOfFloatS1D E10E01Array2DS1D)
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::SetCalFactors", "ENTER")

    // Set functions for Vector cal:
    // one port error terms
    // 1) CalValues[0] = Directivity, Real (e00)
    // 2) CalValues[1] = Directivity, Img (e00)
    // 3) CalValues[2] = Port Match, Real (e11)
    // 4) CalValues[3] = Port Match, Img (e11)
    // 5) CalValues[4] = Reflection Tracking, Real (e10e01)
    // 6) CalValues[5] = Reflection Tracking, Img (e10e01)
    // Keys: Port, RF Measure Range (1/2/3), Frequency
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
            double calFreq;
            for( int m = 0; m < MsrFreqs.GetSize(); m++ )
            {
                calFreq = MsrFreqs[m];
                CalValues[0] = e00[m * 2];      //real
                CalValues[1] = e00[m * 2 + 1];    //imaginary
                CalValues[2] = e11[m * 2];      //real
                CalValues[3] = e11[m * 2 + 1];    //imaginary
                CalValues[4] = e10e01[m * 2];   //real
                CalValues[5] = e10e01[m * 2 + 1]; //imaginary

                if (ReddragonTrace)
                {
                    printf( "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, (int)msrPath, calFreq, CalValues[0],
                                            CalValues[1], CalValues[2], CalValues[3], CalValues[4], CalValues[5]);
                }
                pREDDRAGONCalObj->Set(RFFactorTypeS(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM), port, (int)msrPath, 0, 0, 0, 0, 0, 0, calFreq, CalValues); 
            } // for each freq
        } // for( int msrRange
    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::SetCalFactors", "EXIT")
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::PlotMagErrorTermsFrequencyResponse(
   PinML msrPins,
   Array2DOfFloatS1D E00MagArray2DS1D,
   Array2DOfFloatS1D E11MagArray2DS1D,
   Array2DOfFloatS1D E10E01MagArray2DS1D
   )
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotErrorTermsFrequencyResponse", "ENTER")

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
           EnablePlotSave,                // save png file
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
           EnablePlotSave,                // save png file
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
           EnablePlotSave,                // save png file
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
               EnablePlotSave,                // save png file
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
               EnablePlotSave,                // save png file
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
               EnablePlotSave,                // save png file
               true,                          // Show Grid
               0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
               );
        }      

    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotErrorTermsFrequencyResponse", "EXIT")
} // PlotErrorTermsFrequencyResponse()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::PlotPhaseErrorTermsFrequencyResponse(
   PinML msrPins,
   Array2DOfFloatS1D E00PhaseArray2DS1D,
   Array2DOfFloatS1D E11PhaseArray2DS1D,
   Array2DOfFloatS1D E10E01PhaseArray2DS1D,
   const BoolS& UnwrapPhase
   )
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotErrorTermsFrequencyResponse", "ENTER")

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
           EnablePlotSave,                // save png file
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
           EnablePlotSave,                // save png file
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
           EnablePlotSave,                // save png file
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
               EnablePlotSave,                // save png file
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
               EnablePlotSave,                // save png file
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
           EnablePlotSave,                // save png file
           true,                          // Show Grid
           0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
           );
        }      

    } // for(int pinIndex
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotErrorTermsFrequencyResponse", "EXIT")
} // PlotErrorTermsFrequencyResponse()


void REDDRAGONCalVector1Port::PlotXYArrayOfFloatS1D(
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
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotXYArrayOfFloatS1D", "ENTER")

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
        if(savePngBool) plotSV.DoPlot("/tmp/vector1portdata/REDDRAGONCalVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/vector1portdata/REDDRAGONCalVector1Port_") + plotFileName + PlotFileCountString + ".txt");

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::PlotXYArrayOfFloatS1D", "EXIT")
} // PlotXYArrayOfFloatS1D()

void REDDRAGONCalVector1Port::PlotXYCompareArrayOfFloatS1D(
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
        if(savePngBool) plotSV.DoPlot("/tmp/vector1portdata/REDDRAGONCalVector1Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/vector1portdata/REDDRAGONCalVector1Port_") + plotFileName + PlotFileCountString + ".txt");

} // PlotXYCompareArrayOfFloatS1D()

#ifdef UNUSED_CODE
void REDDRAGONCalVector1Port::PlotXYFloatS1D(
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
    REDDRAGON_TRACE("REDDRAGONCalVector1Port:: PlotXYFloatS1D", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalVector1Port:: PlotXYFloatS1D", "EXIT")
} //  PlotXYFloatS1D()
#endif //UNUSED_CODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error Terms
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalVector1Port::DatalogErrorTerms(
   PinML msrPins,
   Array2DOfFloatS1D E00MagArray2DS1D,
   Array2DOfFloatS1D E00PhaseArray2DS1D,
   Array2DOfFloatS1D E11MagArray2DS1D,
   Array2DOfFloatS1D E11PhaseArray2DS1D,
   Array2DOfFloatS1D E10E01MagArray2DS1D,
   Array2DOfFloatS1D E10E01PhaseArray2DS1D
   )

{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::DatalogErrorTerms", "ENTER")
    REDDRAGON_TRACE("msrPins", msrPins)

    PinM            msrPin;
    FloatS          expected;
    FloatS          loTol;
    FloatS          hiTol;
    unsigned int    dlogTestID;
    unsigned int    mHzindex;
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
                mHzindex = static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / 1.0e6)); if(mHzindex > 9000) mHzindex = 9000;
                // e00 magnitude
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 1, 0, 0, 0, mHzindex);
                GetTaskLimits("E00_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E00_Magnitude:     rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS e00mag =  IS_TESTER ? (FloatS)E00MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e00mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e00 phase
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 2, 0, 0, 0, mHzindex);
                GetTaskLimits("E00_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E00_Phase:         rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS ee0phase = IS_TESTER ? (FloatS)E00PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, ee0phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);

                // e11 magnitude
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 3, 0, 0, 0, mHzindex);
                GetTaskLimits("E11_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E11_Magnitude:     rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS e11mag = IS_TESTER ? (FloatS)E11MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e11mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e11 phase
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 4, 0, 0, 0, mHzindex);
                GetTaskLimits("E11_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E11_Phase:         rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS e11phase = IS_TESTER ? (FloatS)E11PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e11phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);

                // e10e01 magnitude
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 5, 0, 0, 0, mHzindex);
                GetTaskLimits("E10E01_Magnitude", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E10E01_Magnitude:  rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS e10e01mag = IS_TESTER ? (FloatS)E10E01MagArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e10e01mag, expected, expected + loTol, expected + hiTol, displayScaling, DLOG_UNIT_DB, commentString, numDigits);

                // e10e01 phase
                dlogTestID = GetDlogTestID(0, 0, dlogPortNum, msrRange, 6, 0, 0, 0, mHzindex);
                GetTaskLimits("E10E01_Phase", expected, loTol, hiTol, expected, loTol, hiTol);
                IO.Print(commentString, "Vector1Port Cal E10E01_Phase:      rng%i, %s, %iMHz", UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(MsrFreqs[m] / FloatS(1e6)))));
                FloatS e10e01phase = IS_TESTER ? (FloatS)E10E01PhaseArray2DS1D[msrRange - 1][pinIndex][m] : expected;
                TaskPass &= pDatalogger->DLog(dlogTestID, msrPin, e10e01phase, expected, expected + loTol, expected + hiTol, displayScaling, dlogUnit, commentString, numDigits);
            } // for each freq
        } // for( int msrRange
        pDatalogger->DLogTestMessage( 0, "" ); // add blank line to dataviewer after each
    } // for( UnsignedS pinIndex
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::DatalogErrorTerms", "EXIT")
} // DatalogErrorTerms()

bool REDDRAGONCalVector1Port::GetDigitizerInfoString(PinM rfPin, StringS& digInfoString)
{
    REDDRAGON_TRACE("REDDRAGONCalVector1Port::GetDigitizerInfoString", "ENTER")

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

    REDDRAGON_TRACE("REDDRAGONCalVector1Port::GetDigitizerInfoString", "EXIT")
    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(REDDRAGONCalVector1Port)


