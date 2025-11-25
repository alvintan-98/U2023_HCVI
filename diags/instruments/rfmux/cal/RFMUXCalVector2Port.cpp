// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Jul 25, 2023
// File: RFMUXCalVector2Port.cpp
// Description: RFMUX DCV source file
//
#include <RunTimeData.hxx>

#include "RFMUXCalVector2Port.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"

#include <iostream> //For math testing purposes only


using namespace DCV;
using namespace REDDRAGON;
using namespace RFMUX;

void RFMUXCalVector2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
    
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter("SelectedMaxSrcLevel", "Max Source Level.", FloatS(6.0));
    AddCharParameter("SelectedResBand", "Resolution Bandwidth (100 Hz, 300Hz, 1 KHz, ...).", FloatS(0.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(512));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512.", UnsignedS(1));
    AddCharParameter("OverrideFreqList", "TRUE=Overide Freq List.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("UseProtoPorts_33_35_ONLY", "FALSE=default for real PortMux HW; TRUE=for proto HW only.", BoolS(false));
    AddCharParameter("DumpFreqList", "TRUE=Dump Freq and port List.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save.", BoolS(false));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlogFail", "TRUE=Enable DumpRawData On Dlog Fail.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlog", "TRUE=Enable DumpRawData On ALL Dlog.", BoolS(false));
    AddCharParameter("UseSameGenerator", "TRUE=Use RF_GEN_SPLIT_VECTOR with DefineSetup, causing vector pairs to use the same source generator", BoolS(false));
}

void RFMUXCalVector2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalVector2Port::TaskSetup", "EXIT");
        return;
    }
    
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(InitializeDelay);
}

void RFMUXCalVector2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalVector2Port::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    if (RFMUXBase::IsDIGHB)
    {   // is this dead code or still need for some strange Ops config?
        RFMUX_TRACE("RFMUXCalVector2Port::TaskSetup", "Skip RFMUXCalVector2Port when using DIGHB");

        // Use generic datalogger
        pDatalogger->useRegistry(localRegistry);
        pDatalogger->DLogTestTitle("RFMUXCalVector2Port");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
          UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
          if (slot != -1)
          {
            cout << "RFMUXCalVector2Port is skipped on DIGHB.\n";
          }
        }
        return;
    }
    
    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("RFMUXCalVector2Port");

    // Get Characterization Parameters
    GetCharParameters();

    //Enable collection of Multiport data
    EnableMultiportSPars = false;
        
    //UseSameGenerator override in case the test
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    if(RFDIAG.GetNumGeneratorOptions() < 2)
        UseSameGenerator = true;
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    UnsignedS numbricks = RFDIAG.GetNumBricks();                          

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON Two-Port Vector Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    IF_TESTER if(useAlb && AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    if(!using_sim) TIME.Wait(InitializeDelay);

    PinM    msrPin;
    PinM    msrPairedPin;
    
    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    RFMUX_TRACE("GetPortList", "")
    pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFRemoveVectorFreqs);
    
    GetTwoPortTaskLimits();
    
    UnsignedS numPinSets = pCalList->size();
    RFMUX_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) {
        cout << "Cal Port List Has No Ports\n";
        return;
    }
    IntS numPorts = numPinSets;
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();      
    bool isWdsp = RFMUXBase::GetDigSlots("WDSPDIG").any() || RFMUXBase::GetDigSlots("WDSP").any();
    
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    TestedPortPairSet.clear();
    unsigned int portsIndex = 0;
    bool alreadyMeasured[32][32] = {false}; //Used to track previously calibrated pairs, don't duplicate opposing direction
    
    //char param to allow selecting specific freqs in engdev mode
    double myFreqs[] = {1.0e9, 2.0e9, 3.0e9, 4.0e9, 5.0e9, 6.0e9, 7.0e9, 8.0e9, 8.5e9};     

    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;
        //std::cout << "msrPorts = " << msrPorts << ", msrPairedPorts = " << msrPairedPorts << std::endl;

        msrPin = msrPorts[0]; // TODO: currently calStruct.Ports only returns a single port, may need to loop on ports later.
        msrPairedPin = msrPairedPorts[0]; // TODO: currently calStruct.PairedPort only returns a single port, may need to loop on ports later.

        //Multiport S-Pars; check if Direct Cal Pair
        IntM msrPinIntM = msrPin.GetSlotChannel();
        int msrPinInt = msrPinIntM[SITE_1]; 
        IntM msrPinPairIntM = msrPairedPin.GetSlotChannel();
        int msrPinPairInt = msrPinPairIntM[SITE_1];
        
        if (alreadyMeasured[msrPinInt-33][msrPinPairInt-33] || alreadyMeasured[msrPinPairInt-33][msrPinInt-33])
            continue; //Skip it, error terms are stuffed for reverse order

        BoolS isDirectPair = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(msrPinInt-32, msrPinPairInt-32);
        //std::cout << "IsDirectPair (" << msrPinInt << ", " << msrPinPairInt << ") = " << isDirectPair << std::endl;
        
        RF_BRICK brick;
        RF_MODULE module; 
        GetBrickAndModule(msrPorts, brick, module);
        //Load LO the same for dual brick
        if (numbricks == 2)
        {
            RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);   
            RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_ISOLATED, (FloatS)31.75 /*Input DSA */, (UnsignedS)1/* First leg, don't care */, (FloatS)31.75 /* Output DSA */, false /* Gain */);        
            RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        }

        if (isDirectPair)
        {        
            // allow for selecting an individual path (skip non-selected paths)
            if(!RFMUXBase::isPortSelected(msrPinInt)){
                cout << "Measure port " << msrPinInt << " not selected, skipping." << endl;
                continue;
            }
            
            // skip any ports other than 33/35 on proto HW
            if(UseProtoPorts_33_35_ONLY && (msrPinPairInt>35))
            {
                cout << "Paired port " << msrPinPairInt << " not in config, skipping." << endl;
                continue;
            }           
            
            
            
            // track the port pairs measured, no need to test reciprocals as the opposite directions get stuffed
            alreadyMeasured[msrPinInt    -33][msrPinPairInt-33] = true; 
            alreadyMeasured[msrPinPairInt-33][msrPinInt    -33] = true; 

            PinML mpins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
            if(DumpFreqList || RfmuxTrace) cout << "--------------------------- CalVector2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;
           
            
           
            if(getenv("REDDRAGON_DCV_VEC_DEBUG_FFFMAPS")) continue;
    
            // Check validity of measure pin
            if(!mpins.ValidGroup()) throw TaskIncompleteException(mpins.GetName() + " are not valid");
    
            Set_Brick_PortModule_PortPath_Variables(mpins);
            BoolS isFactory = RFMUXBase::FactoryMode;
    
            for(auto fCIndex : calibratedFilterCombos)
            {
                int fcNum = fCIndex +1;
                if (isWdsp && ((fcNum == 1) || (fcNum == 10) || (fcNum == 13) )) continue;
                
                // Skip FC1 unless in Factory Mode
                if(!isFactory && fcNum == 1){
                    
                    RFMUX_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fcNum) << endl;
                    continue;
                }

    
                if(OverrideFreqList)
                {
                    if (SelectedOverrideFreq == 0.0)
                    msrFreqs = myFreqs;
                    else
                        msrFreqs.Resize(1, SelectedOverrideFreq);
                }
                else
                {
                    FloatS1D validFreqs;
                    int numValidFreqs = 0;
                    
                    //check if frequency is supported by filter combo currently being looped, if not, skip and remove from freq list
                    for(int i = 0; i < freqList[SITE_1].GetSize(); ++i)
                    { 
                        if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fcNum, freqList[SITE_1][i], filterComboDecision, true))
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
                        RFMUX_TRACE_COUT << "filter combo has no supported freqs, skipping port " << mpins << endl;
                        continue;
                    }
                    
                    msrFreqs = validFreqs;
                }
                numFreqs = msrFreqs.GetSize();
            
                if(DumpFreqList)
                {
                    cout << "\nFreq list: " << std::endl;
                    for(int i = 0; i < numFreqs; ++i)
                        cout << msrFreqs[i] << endl;
                }
                
                ResizeAndInitializeStructuredVarables(numPorts, false);
                ReadAutoCalLoadBoardCalFactors(mpins);
                if(RfmuxTrace)
                { 
                    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                    RFMUX_TRACE("NumberofDigitizers = ",  RFDIAG.GetNumDIGs())
                    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

                    cout << "---------------------------Define Setup " << mpins << "----------------------- " << endl;
                }
                // Define Setups for source pins                
                RFMUX_TRACE("UseSameGenerator = ", UseSameGenerator)
                if (UseSameGenerator)
                    RF.DefineSetup("VectorSetup", msrPin, msrPairedPin, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
                else
                    RF.DefineSetup("VectorSetup", msrPin, msrPairedPin, RF_MEASURE_VECTOR);
                
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                
                RF.ResolveSetup("VectorSetup");
                if(RFDIAG.GetSetupResolved() == false) continue;
                if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                
                RF.SelectSetup("VectorSetup");
                        
                RFMUX_TRACE("numFreqs = ",  numFreqs)
                
//                RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin);
//                RFMUX_TRACE("GeneratorID = ",  GeneratorID)
//                RFMUX_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
                
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // For each Measure Range - 4 ranges for all combos of paths 6 and 7
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
                for(unsigned int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
                {
                    // allow for selecting an individual msrRange (skip non-selected msrRange)
                    
                    if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
        
                    IsMsrRangeSelected[msrRange - 1] = true;
                    
                    // Receive path for port 1
                    RFRcvPathS msrPath1 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) >> 1));  //7, 7, 6, 6
                    RFMUX_TRACE(" msrPath1",  msrPath1)
                                              
                    // Receive path for port 2
                    RFRcvPathS msrPath2 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) & 1));  //7, 6, 7, 6
                    RFMUX_TRACE(" msrPath2",  msrPath2)
        
                    FloatM srcLevel;
    
                    //TODO not in Swept
                    double srcLevelRefFreq = 2e9;    //Use the highest gain frequency as the level is common in the API for multiple freqs
                    UnsignedS numUtps = SelectedNumUTPs;
                    UnsignedS ratioAvgs = SelectedRatioAvgs;
    
                    //if path 6 is used on either port, we use a lower level for source.
                    if(msrPath1 == RF_RCV_PATH_6 || msrPath2 == RF_RCV_PATH_6)
                        srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_6, srcLevelRefFreq, RF_HIGH_PRECISION);
                    else
                        srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_7, srcLevelRefFreq, RF_HIGH_PRECISION);
        
                    if (msrPath1 != msrPath2 )  //Mixed measure ranges cause non-optimal ranging, so compensate with averaging
                    {
                        numUtps   = 512; 
                        ratioAvgs = 8;            
                    }
                                              
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // For each autocal standard
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    for(int standard = 0; standard < 2; ++standard)
                    {
                        TerminateOutputsOfAllMuxes();
                        
                        if(useAlb)
                        {
                           if(standard == 0) // Do Isolation Measurement
                            {
                                IF_TESTER RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_50OHM);
                                RFMUX_TRACE("Connected ports " + mpins.GetText() + " to autocalibration fixture 50ohm standard",  endl)
                            }
                            else
                            {
                                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPin, msrPairedPin, RF_AUTOCAL_THRU);
                                RFMUX_TRACE("Connected port " + msrPin.GetText() + " and port " + msrPairedPin.GetText() + " to autocalibration fixture through standard",  endl);
                            }
                            
                            if(!IsTesterSimulated) TIME.Wait(ALBConnectDelay);
                        }
                        else
                        {
                            int promptUser = PromptUser(msrPin, msrPairedPin, standard);
                            if(!promptUser)
                                continue;      
                        }
                    
                        // Time Tracing
                        double tStart;
                        
                        if(TimeTrace)
                        {
                            TIME.StartTimer();
                            tStart = TIME.GetTimer();
                        }
                        
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                                                                  
                        if(RfmuxTrace) cout << "SetMeasure2PortVector(" << msrPin << ", " << msrPairedPin << ", " << msrPath1 << ", " << msrPath2 << ", " << srcLevel << ", " << msrFreqs << ", " << SelectedResBand << ", " << numUtps << ", " << ratioAvgs << " )" << endl;
                        
                        RFDIAG.SetMeasure2PortVector(msrPin, msrPairedPin, msrPath1, msrPath2, srcLevel, msrFreqs, SelectedResBand, numUtps, ratioAvgs); //TODO diff in Swept
                        
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                        RFMUX_TRACE("RF.Prepare();", "CALL")
                        
                        RF.Prepare();
                        
                        if(RfmuxTrace) cout << "RF.StartMeasure(" << msrPin << ");"  << endl;
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);                
            
                        double tCal1;
                        if(TimeTrace) tCal1 = TIME.GetTimer();
                                                                  
                        // Datalog the Task Time
                        if(TimeTrace) pDatalogger->DLogTestMessage(1, "RF.SetMeasure2PortVector RF.Prepare Time = %f  for numFreqs = %u\n", tCal1 - tStart, (unsigned int)numFreqs);
                        
                        //start measure will loop frequencies and direction. Also need to force the paths on each port by locking.
                        RF.SetPathMode(mpins, RF_PATH_LOCKED);
                        RF.StartMeasure(msrPin);
                        RF.SetPathMode(mpins, RF_PATH_NORMAL);
                        
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                        if(RFDumpTrace) RFDIAG.Dump(BrickNum);
                        
                        if(false) //TODO diff in Swept, && RFDumpTrace 
                        {
                            FloatM1D data;
                            FloatM1D data1;
                            RF.ReadTimeDomain(msrPin, RF_DATA_RAW, data, UTL_VOID);
                            RF.ReadTimeDomain(msrPairedPin, RF_DATA_RAW, data1, UTL_VOID);
                            for( int i = 0; i < data[SITE_1].GetSize()/2 && i < data1[SITE_1].GetSize()/2; i++ ) 
                            {
                                if(i % 16 == 0) cout << endl;
                                double mag1 = 10*MATH.Log(data[SITE_1][i*2] * data[SITE_1][i*2] + data[SITE_1][i*2+1] * data[SITE_1][i*2+1]);
                                double mag2 = 10*MATH.Log(data1[SITE_1][i*2] * data1[SITE_1][i*2] + data1[SITE_1][i*2+1] * data1[SITE_1][i*2+1]);
                                double phase1 = MATH.Deg(MATH.ATan2((FloatS)data[SITE_1][i*2+1], (FloatS)data[SITE_1][i*2]));
                                double phase2 = MATH.Deg(MATH.ATan2((FloatS)data1[SITE_1][i*2+1], (FloatS)data1[SITE_1][i*2]));
                                cout << "pin, paired: " << mag1 << ",\t" << mag2 << "\t" << i << "     \t" << phase1 << " \t" << phase2 << endl;
                            }
                        }
            
                        FloatM2D sData(1, numFreqs*8); //TODO diff in Swept 
                        FloatM2D simDataM2D(1, numFreqs * 2 * 8, 0.1);
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                        
                        //read will take care of post processing raw data.
                        RF.Read2PortVector(msrPin, msrPairedPin, RF_VECTOR_CARTESIAN, RF_DATA_RAW, sData, simDataM2D);
                        
                        if(false && standard == 1)
                        {
                            cout << endl << "raw read" << endl;
                            FloatM2D sDataPolar(1, numFreqs*8);
                            RF.Read2PortVector(msrPin, msrPairedPin, RF_VECTOR_LOG_POLAR, RF_DATA_RAW, sDataPolar, UTL_VOID);
                            for(int i = 0; i < sDataPolar[SITE_1][PinIndex].GetSize()/2; ++i)
                                cout << "mag, phase: " << sDataPolar[SITE_1][PinIndex][i*2] << "\t " /*<< MATH.Deg(sDataPolar[SITE_1][PinIndex][i*2+1])*/ << endl;
                            cout << endl;
                        }
                        
                        if(RfmuxTrace) cout << "RF.Read2PortVector(" << msrPin << ", " << msrPairedPin << ", RF_VECTOR_CARTESIAN, " << sData << ", " <<  simDataM2D << " );"  << endl;
                        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
            
                        double tCal2;
                        if(TimeTrace) 
                        {  
                            tCal2 = TIME.GetTimer();
                            // Datalog the Task Time
                            pDatalogger->DLogTestMessage(1, "RF.StartMeasure RF.Read2PortVector Time = %f  for numFreqs = %u\n", tCal2 - tCal1, (unsigned int)numFreqs);
                        }
                        
                        if(RfmuxTrace) cout << "data size: " << sData[SITE_1][PinIndex].GetSize() << ", freqs*8: " << numFreqs*8 << endl;
                        
                        // extract actual S-parameters and store into arrays
                        for( short frequency_index = 0; frequency_index < numFreqs; frequency_index++ )
                        {
                            unsigned short sfreq_index = frequency_index * 2;
                            unsigned short index = frequency_index * 8;
                            
                            if(false) cout << "S params for " << frequency_index << " freq" << endl;
                            if(false) cout << "sfreq_index: " << sfreq_index << ", index: " << index << ", S param size: " << S11meas.GetSize() << endl;
                            
                            //only need return loss params on through measurement
                            if(standard == 1)
                            {
                                S11meas[sfreq_index] = sData[SITE_1][PinIndex][index];
                                S11meas[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 1];                    
                                S22meas[sfreq_index] = sData[SITE_1][PinIndex][index + 6];
                                S22meas[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 7];
                            }
                            
                            S21meas[sfreq_index] = sData[SITE_1][PinIndex][index + 2];
                            S21meas[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 3];
                            S12meas[sfreq_index] = sData[SITE_1][PinIndex][index + 4];
                            S12meas[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 5];
                        }
                        
                        //save isolation measurements
                        if(standard == 0)
                        {
                            e30 = S21meas;
                            e03 = S12meas;    
                        }
                    
                    }// for standard
                    
                    //---------------------------------------------------------------------------------------------------------------
                    // Calculate the error term matrix.
                    //---------------------------------------------------------------------------------------------------------------
                    CalculateErrorTerms(mpins, msrPath1, msrPath2);
                    
                    //---------------------------------------------------------------------------------------------------------------
                    // Save error terms as calfactors
                    //---------------------------------------------------------------------------------------------------------------
                    SetCalFactors_Vector(msrPin, msrPairedPin, msrPath1, msrPath2);
                    
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Convert error terms from cartesian to polar form for datalogging and ploting
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    ConvertToPolarForm(msrRange, false);
                    
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    // Datalog Error Terms
                    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                    DatalogErrorTerms(msrPin, msrPairedPin, msrRange, false, true);
                    
                    //TerminateOutputsOfAllMuxes();
                
                } // for( int msrRange
        
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Plot mag and phase frequency response
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                if(EnablePlot)
                    PlotFrequencyResponse(msrPin, msrPairedPin, numFreqs);
                
                RF.DeleteSetup("VectorSetup");
            }// for fcNum
            
        } //Direct Cal Pair
        
        RFMUX_TRACE("Next Ports ", "")
    } // for( RFCalPortFreqList

    ///////////////////////////////////////////////////////////
    //**Multiport S-Parameters: Calculate the non-Direct Pairs on real HW(skip proto)
    ///////////////////////////////////////////////////////////
    if(!REDDRAGON_SUPPORT::isRD6() && !UseProtoPorts_33_35_ONLY)
        calc_multiS_nonDirectPaths(EnableMultiportSPars, numPorts, false);
    
    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "Two Port Vector Cal time = " << t << endl << endl;

    // mark task end time
    EndTaskTimeTrace();

} // RFMUXCalVector2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalVector2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXCalVector2Port::TaskCleanup", "ENTER")

    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Cal: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;   

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time


    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);
    
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void RFMUXCalVector2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}


void RFMUXCalVector2Port::GetCharParameters()
{
    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > 4) SelectedMsrRange = 0;

    RFMUX_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // SelectedMaxSrcLevel
    SelectedMaxSrcLevel = 0;
    if(!GetCharParameter("SelectedMaxSrcLevel", SelectedMaxSrcLevel))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMaxSrcLevel not found" << endl;
    }
    if(SelectedMaxSrcLevel < -10.0 || SelectedMaxSrcLevel > 10.0) SelectedMaxSrcLevel = 6.0;
    RFMUX_TRACE("SelectedMaxSrcLevel = ",  SelectedMaxSrcLevel)

    // SelectedResBand
    SelectedResBand = 0.0;
    if(!GetCharParameter("SelectedResBand", SelectedResBand))
    {
        cout << "Internal Error: Characaterization Parameter SelectedResBand not found" << endl;
    }
    if(SelectedResBand != 0.0 && SelectedResBand != 100.0 && SelectedResBand != 300.0 && SelectedResBand != 1e3 &&
       SelectedResBand != 3e3 && SelectedResBand != 10e3 && SelectedResBand != 30e3 && SelectedResBand != 100e3) 
        SelectedResBand = 0.0;
    RFMUX_TRACE("SelectedResBand = ",  SelectedResBand)

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if(!GetCharParameter("SelectedNumUTPs", SelectedNumUTPs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedNumUTPs not found" << endl;
    }
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 100;

    RFMUX_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // SelectedRatioAvgs
    SelectedRatioAvgs = 1;
    if(!GetCharParameter("SelectedRatioAvgs", SelectedRatioAvgs))
    {
        cout << "Internal Error: Characaterization Parameter SelectedRatioAvgs not found" << endl;
    }
    if(SelectedRatioAvgs < 1 || SelectedRatioAvgs > 512) SelectedRatioAvgs = 1;

    RFMUX_TRACE("SelectedRatioAvgs = ",  SelectedRatioAvgs)

    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlot not found" << endl;
    }
    RFMUX_TRACE("EnablePlot = ",  EnablePlot)

    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    RFMUX_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // OverrideFreqList
    OverrideFreqList = true;
    if(!GetCharParameter("OverrideFreqList", OverrideFreqList))
    {
        cout << "Internal Error: Characaterization Parameter OverrideFreqList not found" << endl;
    }
    RFMUX_TRACE("OverrideFreqList = ",  OverrideFreqList)

    // SelectedOverrideFreq
    SelectedOverrideFreq = 0;
    if(!GetCharParameter("SelectedOverrideFreq", SelectedOverrideFreq))
    {
        cout << "Internal Error: Characaterization Parameter SelectedOverrideFreq not found" << endl;
    }
    if(SelectedOverrideFreq < 300e6 || SelectedOverrideFreq > 8.5e9) SelectedOverrideFreq = 0.0;
    RFMUX_TRACE("SelectedOverrideFreq = ",  SelectedOverrideFreq)

    // EnablePlotSave
    EnablePlotSave = false;
    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotSave not found" << endl;
    }
    RFMUX_TRACE("EnablePlotSave = ",  EnablePlotSave)   

    // DumpFreqList
    DumpFreqList = false;
    if(!GetCharParameter("DumpFreqList", DumpFreqList))
    {
        cout << "Internal Error: Characterization Parameter DumpFreqList not found" << endl;
    }
    RFMUX_TRACE("DumpFreqList = ",  DumpFreqList)

    // UseProtoPorts_33_35_ONLY
    UseProtoPorts_33_35_ONLY = false; 
    if(!GetCharParameter("UseProtoPorts_33_35_ONLY", UseProtoPorts_33_35_ONLY))
    {
        cout << "Internal Error: Characterization Parameter DumpFreqList not found" << endl;
    }
    RFMUX_TRACE("UseProtoPorts_33_35_ONLY = ",  UseProtoPorts_33_35_ONLY)

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if(!GetCharParameter("EnablePlotFileCounter", EnablePlotFileCounter))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotFileCounter not found" << endl;
    }
    RFMUX_TRACE("EnablePlotFileCounter = ",  EnablePlotFileCounter)

    // EnableDumpRawDataOnDlogFail
    EnableDumpRawDataOnDlogFail = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlogFail", EnableDumpRawDataOnDlogFail))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawDataOnDlogFail not found" << endl;
    }
    RFMUX_TRACE("EnableDumpRawDataOnDlogFail = ",  EnableDumpRawDataOnDlogFail)

    // EnableDumpRawDataOnDlog
    EnableDumpRawDataOnDlog = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlog", EnableDumpRawDataOnDlog))
    {
        cout << "Internal Error: Characaterization Parameter EnableDumpRawDataOnDlog not found" << endl;
    }
    RFMUX_TRACE("EnableDumpRawDataOnDlog = ",  EnableDumpRawDataOnDlog)
    
    // UseSameGenerator
    UseSameGenerator = false;
    if(!GetCharParameter("UseSameGenerator", UseSameGenerator))
    {
        cout << "Internal Error: Characterization Parameter UseSameGenerator not found" << endl;
    }
    RFMUX_TRACE("UseSameGenerator = ",  UseSameGenerator)
    

} // GetCharParameters()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCalVector2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if(RfmuxTrace) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( " << mpins << ")----------------------- " << endl;

    IF_TESTER for( int i = 0; i < numFreqs; i++ )
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        RFMUX_TRACE("  testFreq ",  testFreq)
        if (!using_sim) {
            RF.ReadAutoCalLoadBoardFactors(mpins[0], mpins[1], RF_AUTOCAL_THRU, testFreq, twoPortCalFactor, UTL_VOID);
            S11std[2 * i] = twoPortCalFactor[SITE_1][0];
            S11std[2 * i + 1] = twoPortCalFactor[SITE_1][1];
            S21std[2 * i] = twoPortCalFactor[SITE_1][2];
            S21std[2 * i + 1] = twoPortCalFactor[SITE_1][3];
            S12std[2 * i] = twoPortCalFactor[SITE_1][4];      // Check where S21 and S12 are
            S12std[2 * i + 1] = twoPortCalFactor[SITE_1][5];
            S22std[2 * i] = twoPortCalFactor[SITE_1][6];
            S22std[2 * i + 1] = twoPortCalFactor[SITE_1][7];
        }
        else {
            S11std[2 * i] = 0.5;
            S11std[2 * i + 1] = 0.5;
            S21std[2 * i] = 0.5;
            S21std[2 * i + 1] = 0.5;
            S12std[2 * i] = 0.5;      // Check where S21 and S12 are
            S12std[2 * i + 1] = 0.5;
            S22std[2 * i] = 0.5;
            S22std[2 * i + 1] = 0.5;
        }
        if(RfmuxTrace) cout << "  S11std ( " << S11std[2 * i] << ", " << S11std[2 * i + 1] << " ) " << endl;
        if(RfmuxTrace) cout << "  S21std ( " << S21std[2 * i] << ", " << S21std[2 * i + 1] << " ) " << endl;
        if(RfmuxTrace) cout << "  S12std ( " << S12std[2 * i] << ", " << S12std[2 * i + 1] << " ) " << endl;
        if(RfmuxTrace) cout << "  S22std ( " << S22std[2 * i] << ", " << S22std[2 * i + 1] << " ) " << endl;
    } // for (int i = 0; i < numFreqs
} // ReadAutoCalLoadBoardCalFactors


//---------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//---------------------------------------------------------------------------------------------------------------
void RFMUXCalVector2Port::CalculateErrorTerms(PinML msrPins, RFRcvPathS msrPath1, RFRcvPathS msrPath2)
{
    if(RfmuxTrace) cout << "---------------------------CalculateErrorTerms( " << numFreqs << ")----------------------- " << endl;

    FloatS1D complexArray1(numFreqs * 2, 0.0);
    FloatS1D complexArray2(numFreqs * 2, 0.0);
    FloatS1D complexArray3(numFreqs * 2, 0.0);
    FloatS1D complexArray4(numFreqs * 2, 0.0);
    FloatS1D complexArray5(numFreqs * 2, 0.0);  // initializes to zeros
    ArraySet(0, numFreqs * 2 - 2, 2, complexArray5, 1.0);  // creates complex array of (1,0)

    // get msr pins
    utl_IPinML pins = UTL_GetInternalPinML(msrPins);
    
    UTL_CAL_OBJECT * pBaseCalObj = (UTL_CAL_OBJECT *)pRFMUXCalObj;
    RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_VECTOR_ONE_PORT_ERROR_TERM;

    // loop pins
    utl_IPinMLIter i_pin;
    for( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
    {
        // get port #
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int pin_index = (*i_pin).GetPinIndex();

        // Read 1-port error terms
        for( int i = 0; i < numFreqs; i++ )
        {
            // read cal factors
            double *terms;

            if(i_pin == pins.Begin())
            {
                if (!using_sim) {
                    terms = pBaseCalObj->Get(factorTypeS, (int)port, (int)msrPath1, 0, 0, 0, 0, 0, 0, (double)msrFreqs[i]);
                    if (!terms) {
                        printf("Missing Vector 1-port Cal Factor type %d port %d path %d %8.3fMHz\n",
                               (int)factorTypeS, port, (int)msrPath1, msrFreqs[i]*1e-6);
                        throw TaskIncompleteException("Missing Vector 1-port Cal Factors");
                    }
                    if (RfmuxTrace)
                    {
                        printf( "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, (int)msrPath1, msrFreqs[i], terms[0],
                                                terms[1], terms[2], terms[3], terms[4], terms[5]);
                    }
                    // check if valid
                    if(terms[0] != TR_NO_FLOAT)
                    {
                        // save error terms
                        e00[2 * i] =        terms[0];
                        e00[2 * i + 1] =      terms[1];
                        e11[2 * i] =        terms[2];
                        e11[2 * i + 1] =      terms[3];
                        e10e01[2 * i] =     terms[4];
                        e10e01[2 * i + 1] =   terms[5];
                    }
                }
            }
            else // paired port
            {
                if (!using_sim) {
                    terms = pBaseCalObj->Get(factorTypeS, (int)port, (int)msrPath2, 0, 0, 0, 0, 0, 0, (double)msrFreqs[i]);
                    if (RfmuxTrace)
                    {
                        printf( "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, (int)msrPath2, msrFreqs[i], terms[0],
                                                terms[1], terms[2], terms[3], terms[4], terms[5]);
                    }
                    // check if valid
                    if(terms[0] != TR_NO_FLOAT)
                    {
                        // save error terms
                        e33[2 * i] =        terms[0];
                        e33[2 * i + 1] =      terms[1];
                        e22r[2 * i] =       terms[2];
                        e22r[2 * i + 1] =     terms[3];
                        e23e32[2 * i] =     terms[4];
                        e23e32[2 * i + 1] =   terms[5];
                    }
                }
            }
        } // for( int i

    } // for (i_pin = pins.Begin()

    // Calculate deltaS
    ComplexMultiply(numFreqs * 2, S11std, S22std, complexArray1);
    ComplexMultiply(numFreqs * 2, S12std, S21std, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray1, complexArray2, deltaSstd);  // Through Standard S matrix Determinant

    // Calculate e22
    ComplexSubtract(numFreqs * 2, S11meas, e00, complexArray1);  //(S11m-e00)
    ComplexMultiply(numFreqs * 2, e11, S11std, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray5, complexArray2, complexArray2);  //(1-e11*S11)
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray2, complexArray4);  //(S11m-e00)*(1-e11*S11)
    ComplexMultiply(numFreqs * 2, S11std, e10e01, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray4, complexArray2, complexArray3);  //(S11m-e00)*(1-e11*S11)-S11*e10e01
    ComplexMultiply(numFreqs * 2, e11, deltaSstd, complexArray2);
    ComplexSubtract(numFreqs * 2, S22std, complexArray2, complexArray4); //(S22-e11*deltaS) the negative of this term will be used in e10e32 calc
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray4, complexArray2); //(S11m-e00)*(S22-e11*deltaS)
    ComplexMultiply(numFreqs * 2, deltaSstd, e10e01, complexArray1);
    ComplexSubtract(numFreqs * 2, complexArray2, complexArray1, complexArray2); //(S11m-e00)*(S22-e11*deltaS)-deltaS*e10e01
    ComplexDivide(numFreqs * 2, complexArray3, complexArray2, e22);

    // Calculate e10e32
    ComplexSubtract(numFreqs * 2, S21meas, e30, complexArray1);  //(S21m-e00)
    ComplexMultiply(numFreqs * 2, e11, S11std, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray5, complexArray2, complexArray2); //(1-e11*S11)
    ComplexMultiply(numFreqs * 2, e22, complexArray4, complexArray3); //e22*(S22-e11*deltaS)
    ComplexSubtract(numFreqs * 2, complexArray2, complexArray3, complexArray4); //(1-e11*S11)-e22*(S22-e11*deltaS)
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray4, e10e32);
    ComplexDivide(numFreqs * 2, e10e32, S21std, e10e32);

    // Calculate e11r
    ComplexSubtract(numFreqs * 2, S22meas, e33, complexArray1);  //(S22m-e33)
    ComplexMultiply(numFreqs * 2, e22r, S22std, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray5, complexArray2, complexArray2);  //(1-e22r*S22)
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray2, complexArray4);  //(S22m-e33)*(1-e22r*S22)
    ComplexMultiply(numFreqs * 2, S22std, e23e32, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray4, complexArray2, complexArray3);  //(S22m-e33)*(1-e22r*S22)-S22*e23e32
    ComplexMultiply(numFreqs * 2, e22r, deltaSstd, complexArray2);
    ComplexSubtract(numFreqs * 2, S11std, complexArray2, complexArray4); //(S11-e22r*deltaS) the negative of this term will be used in e23e01 calc
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray4, complexArray2); //(S22m-e33)*(S11-e22r*deltaS)
    ComplexMultiply(numFreqs * 2, deltaSstd, e23e32, complexArray1);
    ComplexSubtract(numFreqs * 2, complexArray2, complexArray1, complexArray2); //(S22m-e33)*(S11-e22r*deltaS)-deltaS*e23e32
    ComplexDivide(numFreqs * 2, complexArray3, complexArray2, e11r);

    // Calculate e23e01
    ComplexSubtract(numFreqs * 2, S12meas, e03, complexArray1);  //(S12m-e03)
    ComplexMultiply(numFreqs * 2, e22r, S22std, complexArray2);
    ComplexSubtract(numFreqs * 2, complexArray5, complexArray2, complexArray2); //(1-e22r*S22)
    ComplexMultiply(numFreqs * 2, e11r, complexArray4, complexArray3); //e11r*(S11-e22r*deltaS)
    ComplexSubtract(numFreqs * 2, complexArray2, complexArray3, complexArray4); //(1-e22r*S22)-e11r*(S11-e22r*deltaS)
    ComplexMultiply(numFreqs * 2, complexArray1, complexArray4, e23e01);
    ComplexDivide(numFreqs * 2, e23e01, S12std, e23e01);

} // CalculateErrorTerms()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXCalVector2Port::PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs)
{

    if(RfmuxTrace) cout << "---------------------------PlotFrequencyResponse( " << msrPin << ", " << msrPairedPin << ", " << numFreqs << ")----------------------- " << endl;
    
       
    if(EnableUnWrapPhase)
    {       
        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

            PhaseUnwrap(numFreqs, PhaseS11DataArrayS1D[msrRange - 1], PhaseS11DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseS21DataArrayS1D[msrRange - 1], PhaseS21DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseS12DataArrayS1D[msrRange - 1], PhaseS12DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseS22DataArrayS1D[msrRange - 1], PhaseS22DataArrayS1D[msrRange - 1]);

            PhaseUnwrap(numFreqs, PhaseE22DataArrayS1D[msrRange - 1], PhaseE22DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseE10E32DataArrayS1D[msrRange - 1], PhaseE10E32DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseE11rDataArrayS1D[msrRange - 1], PhaseE11rDataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseE23E01DataArrayS1D[msrRange - 1], PhaseE23E01DataArrayS1D[msrRange - 1]);

            PhaseUnwrap(numFreqs, PhaseE30DataArrayS1D[msrRange - 1], PhaseE30DataArrayS1D[msrRange - 1]);
            PhaseUnwrap(numFreqs, PhaseE03DataArrayS1D[msrRange - 1], PhaseE03DataArrayS1D[msrRange - 1]);

        } // for( msrRange
        
    }

    StringS magTitleStr = OverrideFreqList ? "Mag (dB) vs Freq (MHz)" : "Mag (dB) vs Freq";
    StringS phaseUnitsStr = EnableUnWrapPhase ? "Deg" : "Rad";
    StringS phaseTitleStr = OverrideFreqList ? (EnableUnWrapPhase ? "Phase (Deg) vs Freq" : "Phase (Rad) vs Freq") : (EnableUnWrapPhase ? "Phase (Deg) vs Freq (MHz)" : "Phase (Rad) vs Freq (MHz)");

    StringS phaseErrorTitleStr = "Phase (Deg) vs Freq (MHz)";

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  Raw S21 vs S12 Through Measure Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArraysOfFloatS1D(
       MagS21DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       MagS12DataArrayS1D,          // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21S12ThoughMeasMagComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S21 vs S12 Through, Mag vs Frequency, Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString, // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S21",                     // SeriesPrefix description of inArray data,
       "Raw S12",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       false
       );

    PlotXYCompare2DArraysOfFloatS1D(
       PhaseS21DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       PhaseS12DataArrayS1D,        // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21S12ThoughMeasPhaseComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S21 vs S12 Through, Phase vs Frequency, Port " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S21",                     // SeriesPrefix description of inArray data,
       "Raw S12",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       false
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  Raw S11 vs S22 Through Measure Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArraysOfFloatS1D(
       MagS11DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       MagS22DataArrayS1D,          // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S11S22ThoughMeasMagComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S11 vs S22 Through, Mag vs Frequency, Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString, // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S11",                     // SeriesPrefix description of inArray data,
       "Raw S22",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       false
       );

    PlotXYCompare2DArraysOfFloatS1D(
       PhaseS11DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       PhaseS22DataArrayS1D,        // the 2DArray Of FloatS1D compareArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S11S22ThoughMeasPhaseComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S11 vs S22 Through, Phase vs Frequency, Port " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S11",                     // SeriesPrefix description of inArray data,
       "Raw S22",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       false
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E22 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE22DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E22MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Mag",                     // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE22DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E22PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Phase",                   // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E10E32 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE10E32DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E10E32MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE10E32DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E10E32PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E11r Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE11rDataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E11rMagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Mag",                    // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE11rDataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E11rPhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Phase",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E23E01 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE23E01DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E23E01MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE23E01DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E23E01PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );
       
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E30 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE30DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E30MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E30 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE30DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E30PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E30 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );
       
    PlotXY2DArrayOfFloatS1D(
       MagE03DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E03MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E03 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE03DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E03PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E03 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       false,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );


}

UDSTASK_CLASS(RFMUXCalVector2Port)
