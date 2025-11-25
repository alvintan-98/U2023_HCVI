// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri, Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCalSwept2Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONCalSwept2Port.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"

#include "testerbus/resource/SlotRsrcIter.h"

using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONCalSwept2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange.", IntS(0));
    AddCharParameter("SelectedMaxSrcLevel", "Max Source Level.", FloatS(6.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512.", UnsignedS(16));
    AddCharParameter("OverrideFreqList", "TRUE=Overide Freq List.", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered.", FloatS(0));
    AddCharParameter("DumpFreqList", "TRUE=Dump Freq and port List.", BoolS(false));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnablePlotS2p", "TRUE=Enable Plotting S1p files.", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable Plotting.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlogFail", "TRUE=Enable DumpRawData On Dlog Fail.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlog", "TRUE=Enable DumpRawData On ALL Dlog.", BoolS(false));
    AddCharParameter("UseSameGenerator", "TRUE=Use RF_GEN_SPLIT_VECTOR with DefineSetup, causing vector pairs to use the same source generator", BoolS(true));
    
    AddCharParameter("SelectedStartFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedStopFreq", "0=Default or freq entered.", FloatS(0));
    AddCharParameter("SelectedFreqStep", "0=Default or freq entered.", FloatS(0));
}

void REDDRAGONCalSwept2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept2Port::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_FULL);
    if(!using_sim) TIME.Wait(InitializeDelay);
}

void REDDRAGONCalSwept2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept2Port::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    if (REDDRAGONBase::IsDIGHB)
    {
        REDDRAGON_TRACE("REDDRAGONCalSwept2Port::TaskSetup", "Skip REDDRAGONCalSwept2Port when using DIGHB");

        // Use generic datalogger
        pDatalogger->useRegistry(localRegistry);
        pDatalogger->DLogTestTitle("REDDRAGONCalSwept2Port");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
          UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
          if (slot != -1)
          {
              cout << "REDDRAGONCalSwept2Port is skipped on DIGHB.\n";
          }
        }
        return;
    }

    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONCalSwept2Port");

    // Get Characterization Parameters
    GetCharParameters();

    //Enable collection of Multiport data
    EnableMultiportSPars = true;

    // find all source gen resources, see if they have an AWG connected to it
    // If system does not have 2 source gens with AWG connection, have to use
    // single generator mode instead (UseSameGenerator = true)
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

    //UseSameGenerator override in case the tester config does not support dual gens, don't lock out apps
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    if((RFDIAG.GetNumGeneratorOptions() < 2) || (numGenWithAwgModulationConnection < 2))
        UseSameGenerator = true;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    UnsignedS numbricks = RFDIAG.GetNumBricks();                          

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON Two-Port Swept Cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if(!using_sim && useAlb && AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");

    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

    PinM    msrPin;
    PinM    msrPairedPin;
    
    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    REDDRAGON_TRACE("GetPortList", "")
        pCalList = pREDDRAGONCalObj->GetSweptPortList(RF_MEASURE_SWEPT, &MapFFFRemoveSweptBelow600MHzAbove8500MHz, RF_AUTOCAL_THRU);
    
    GetTwoPortTaskLimits();
    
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
    bool alreadyMeasured[32][32] = {false}; //Used to track previously calibrated pairs, don't duplicate opposing direction
   
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    TestedPortPairSet.clear();
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;

        msrPin = msrPorts[0]; // TODO: currently calStruct.Ports only returns a single port, may need to loop on ports later.
        msrPairedPin = msrPairedPorts[0]; // TODO: currently calStruct.PairedPort only returns a single port, may need to loop on ports later.
        
        //Multiport S-Pars; check if Direct Cal Pair
        IntM msrPinIntM = msrPin.GetSlotChannel();
        int msrPinInt = msrPinIntM[SITE_1]; 
        IntM msrPinPairIntM = msrPairedPin.GetSlotChannel();
        int msrPinPairInt = msrPinPairIntM[SITE_1];
        
        if(REDDRAGON_SUPPORT::isRD6() && !REDDRAGON_SUPPORT::isRD6Port(msrPinInt, msrPinPairInt, true))
            continue;
        
        if (alreadyMeasured[msrPinInt-1][msrPinPairInt-1] || alreadyMeasured[msrPinPairInt-1][msrPinInt-1])
            continue; //Skip it, error terms are stuffed for reverse order
        
        // allow for selecting an individual path (skip non-selected paths)
        if(!REDDRAGONBase::isPortSelected(msrPinInt)){
            cout << "Measure port " << msrPinInt << " not selected, skipping." << endl;
            continue;
        }
        
        // track the port pairs measured, no need to test reciprocals as the opposite directions get stuffed
        alreadyMeasured[msrPinInt    -1][msrPinPairInt-1] = true; 
        alreadyMeasured[msrPinPairInt-1][msrPinInt    -1] = true; 
        
        BoolS isDirectPair = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(msrPinInt, msrPinPairInt);

        if (!isDirectPair)
            continue; //Can't calibrate multiport pairs, only mathematical derivation      
        
        PinML mpins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
        if(DumpFreqList || ReddragonTrace) cout << "\n--------------------------- CalSwept2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;

        if(getenv("REDDRAGON_DCV_VEC_DEBUG_FFFMAPS"))	continue;

        // Check validity of measure pin
        if(!mpins.ValidGroup()) throw TaskIncompleteException(mpins.GetName() + " are not valid");

        Set_Brick_PortModule_PortPath_Variables(mpins);
           
        REDDRAGON_TRACE("NumberofDigitizers = ",  RFDIAG.GetNumDIGs())

        // Define Setups for source pins
        if(ReddragonTrace) cout << "---------------------------Define Setup " << mpins << "----------------------- " << endl;
        
        if (UseSameGenerator)
            RF.DefineSetup("SweptSetup", msrPin, msrPairedPin, RF_MEASURE_SWEPT, RF_GEN_SPLIT_VECTOR);
        else
            RF.DefineSetup("SweptSetup", msrPin, msrPairedPin, RF_MEASURE_SWEPT);
        
        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
        
        RF.ResolveSetup("SweptSetup");
        if(RFDIAG.GetSetupResolved() == false) continue;
        if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
        
        RF.SelectSetup("SweptSetup");

        RF_BRICK brick;
        RF_MODULE module; 
        GetBrickAndModule(mpins, brick, module);

        //Load LO the same for dual brick
        if (numbricks ==2)
            RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_ISOLATED, (FloatS)31.75 /*Input DSA */, (UnsignedS)1/* First leg, don't care */, (FloatS)31.75 /* Output DSA */, false /* Gain */);


        RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin);
        REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
        REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
            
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
            
            numFreqs = (UnsignedS)ceil((stop - start)/step + 1);
            totalFreqs += numFreqs;
            
            if(ReddragonTrace) cout << "\nSELECTED freqs: " << start << ", " << stop << ", " << step << endl;
            if(ReddragonTrace) cout << "NumFreqs for sweep: " << sweep << ": " << numFreqs << endl;
            
            msrFreqs = FloatS1D(numFreqs, 0.0);
        
            for(int i = 0; i < numFreqs; ++i)
                msrFreqs[i] = start + i * step;
    
            ResizeAndInitializeStructuredVarables(numPorts, true);
            ReadAutoCalLoadBoardCalFactors(mpins);
                    
            REDDRAGON_TRACE("numFreqs = ",  numFreqs)
            
            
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
                RFRcvPathS msrPath1 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) >> 1));
                REDDRAGON_TRACE(" msrPath1",  msrPath1)
                                          
                // Receive path for port 2
                RFRcvPathS msrPath2 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) & 1));
                REDDRAGON_TRACE(" msrPath2",  msrPath2)
    
                FloatM srcLevel;
                          
                //if path 6 is used on either port, we use a lower level for source.
                if(msrPath1 == RF_RCV_PATH_6 || msrPath2 == RF_RCV_PATH_6)
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_6, 2e9, RF_HIGH_PRECISION);
                else 
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_7, 2e9, RF_HIGH_PRECISION);
                srcLevel -= 5;
                
                /*if(msrRange == 1)
                    srcLevel = 8;
                else
                    srcLevel = 0;
                //else if(msrRange == 4)
                //    srcLevel = -10.1;*/
                
                /*    
                if(msrPath1 == RF_RCV_PATH_6 && msrPath2 == RF_RCV_PATH_6)
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_6, 2e9, RF_HIGH_PRECISION);
                else if(msrPath1 != msrPath2) 
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_6, 2e9, RF_HIGH_PRECISION) - 5;
                else 
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_7, 2e9, RF_HIGH_PRECISION);
                */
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
                            if(!using_sim) RF.ConnectAutoCalLoadBoard(mpins, RF_AUTOCAL_50OHM);
                            REDDRAGON_TRACE("Connected ports " + mpins.GetText() + " to autocalibration fixture 50ohm standard",  endl)
                        }
                        else
                        {
                            if(!using_sim) RF.ConnectAutoCalLoadBoard(msrPin, msrPairedPin, RF_AUTOCAL_THRU);
                            REDDRAGON_TRACE("Connected port " + msrPin.GetText() + " and port " + msrPairedPin.GetText() + " to autocalibration fixture through standard",  endl);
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
                                         
                    UnsignedS numUtps = SelectedNumUTPs;                
                     
                    if(ReddragonTrace) cout << "SetMeasure2PortSwept(" << msrPin << ", " << msrPairedPin << ", " << msrPath1 << ", " << msrPath2 << ", " << srcLevel << ", " << numUtps << " )" << endl;
                    
                    RFDIAG.SetMeasure2PortSwept(msrPin, msrPairedPin, msrPath1, msrPath2, srcLevel, 0.0, start, stop, step, numUtps, 0.0);
                    
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                    REDDRAGON_TRACE("RF.Prepare();", "CALL")
                    
                    RF.Prepare();
                    
                    if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPin << ");"  << endl;
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);                
        
                    double tCal1;
                    if(TimeTrace) tCal1 = TIME.GetTimer();
        
                    // Datalog the Task Time
                    if(TimeTrace) pDatalogger->DLogTestMessage(1, "RF.SetMeasure2PortSwept RF.Prepare Time = %f  for numFreqs = %u\n", tCal1 - tStart, (unsigned int)numFreqs);
                    
                    //start measure will loop frequencies and direction. Also need to force the paths on each port by locking.
                    RF.SetPathMode(mpins, RF_PATH_LOCKED);
                    RF.StartMeasure(msrPin);
                    RF.SetPathMode(mpins, RF_PATH_NORMAL);
                    
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                    if(RFDumpTrace) RFDIAG.Dump(BrickNum);
                    
                    if(ReddragonTrace && RFDumpTrace)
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
        
                    FloatM1D sData;
                    FloatM2D simDataM2D(1, numFreqs * 2 * 8, 0.1);
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    
                    //read will take care of post processing raw data.
                    RF.Read2PortSwept(msrPin, msrPairedPin, RF_VECTOR_CARTESIAN, RF_DATA_RAW, sData, UTL_VOID);
                    
                    if(ReddragonTrace && RFDumpTrace && standard == 1)
                    {
                        cout << endl << "raw read" << endl;
                        FloatM2D sDataPolar(1, numFreqs*8);
                        RF.Read2PortSwept(msrPin, msrPairedPin, RF_VECTOR_LOG_POLAR, RF_DATA_RAW, sDataPolar, UTL_VOID);
                        for(int i = 0; i < sDataPolar[SITE_1][PinIndex].GetSize()/2; ++i)
                            cout << "mag, phase: " << sDataPolar[SITE_1][PinIndex][i*2] << "\t " /*<< MATH.Deg(sDataPolar[SITE_1][PinIndex][i*2+1])*/ << endl;
                        cout << endl;
                    }
                    
                    if(ReddragonTrace) cout << "RF.Read2PortSwept(" << msrPin << ", " << msrPairedPin << ", RF_Swept_CARTESIAN, " << sData << ", " <<  simDataM2D << " );"  << endl;
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
        
                    double tCal2;
                    if(TimeTrace) 
                    {  
                        tCal2 = TIME.GetTimer();
                        // Datalog the Task Time
                        pDatalogger->DLogTestMessage(1, "RF.StartMeasure RF.Read2PortSwept Time = %f  for numFreqs = %u\n", tCal2 - tCal1, (unsigned int)numFreqs);
                    }
                    
                    if(ReddragonTrace) cout << "data size: " << sData[SITE_1].GetSize() << ", freqs*8: " << numFreqs*8 << endl;
                    
                    // extract actual S-parameters and store into arrays
                    for( int frequency_index = 0; frequency_index < numFreqs; frequency_index++ )
                    {
                        int sfreq_index = frequency_index * 2;
                        int index = frequency_index * 8;
                        
                        if(ReddragonTrace && RFDumpTrace) cout << "S params for " << frequency_index << " freq" << endl;
                        if(ReddragonTrace && RFDumpTrace) cout << "sfreq_index: " << sfreq_index << ", index: " << index << ", S param size: " << S11meas.GetSize() << endl;
                        
                        //only need return loss params on through measurement
                        if(standard == 1 || EnablePlotS2p)
                        {
                            S11meas[sfreq_index] = sData[SITE_1][index];
                            S11meas[sfreq_index + 1] = sData[SITE_1][index + 1];                    
                            S22meas[sfreq_index] = sData[SITE_1][index + 6];
                            S22meas[sfreq_index + 1] = sData[SITE_1][index + 7];
                        }
                        
                        S21meas[sfreq_index] = sData[SITE_1][index + 2];
                        S21meas[sfreq_index + 1] = sData[SITE_1][index + 3];
                        S12meas[sfreq_index] = sData[SITE_1][index + 4];
                        S12meas[sfreq_index + 1] = sData[SITE_1][index + 5];
                    }
                    
                    //save isolation measurements
                    if(standard == 0)
                    {
                        e30 = S21meas;
                        e03 = S12meas;    
                    }
                    
                    if(EnablePlotS2p)
                        SaveS2p(msrPin, msrPairedPin, msrRange, standard);
                
                }// for standard
                
                //---------------------------------------------------------------------------------------------------------------
                // Calculate the error term matrix.
                //---------------------------------------------------------------------------------------------------------------
                CalculateErrorTerms(mpins, msrPath1, msrPath2);
                
                //---------------------------------------------------------------------------------------------------------------
                // Save error terms as calfactors
                //---------------------------------------------------------------------------------------------------------------
                REDDRAGON::SweptMeasureReadDataStruct centerData = REDDRAGON_SUPPORT::GetSweptMeasureReadData();
                SetCalFactors_Swept(msrPin, msrPairedPin, msrPath1, msrPath2, centerData);
                
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Convert error terms from cartesian to polar form for datalogging and ploting
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                ConvertToPolarForm(msrRange, true);
                
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Datalog Error Terms
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                DatalogErrorTerms(msrPin, msrPairedPin, msrRange, true, true); 
            
            } // for( int msrRange
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Plot mag and phase frequency response
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            if(EnablePlot)
                PlotFrequencyResponse(msrPin, msrPairedPin, numFreqs);
                
            if(SelectedStartFreq != 0 && SelectedStopFreq != 0)
                break;    
        
        } // for sweep
        
        if(ReddragonTrace) cout << "\nTotal num freqs for port " << msrPin << ": " << totalFreqs << endl;
        
        RF.DeleteSetup("SweptSetup");
        
        REDDRAGON_TRACE("Next Ports ", "")
    } // for( RFCalPortFreqList

    ///////////////////////////////////////////////////////////
    //Multiport S-Parameters: Calculate the non-Direct Pairs
    ///////////////////////////////////////////////////////////
    if(!REDDRAGON_SUPPORT::isRD6())
        calc_multiS_nonDirectPaths(EnableMultiportSPars, numPorts, true);
    
    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "Two Port Swept Cal time = " << t << endl << endl;

    // mark task end time
    EndTaskTimeTrace();

} // REDDRAGONCalSwept2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalSwept2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    REDDRAGON_TRACE("REDDRAGONCalSwept2Port::TaskCleanup", "ENTER")

    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Cal: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;   

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!IsTesterSimulated) TIME.Wait(InitializeDelay);
    
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void REDDRAGONCalSwept2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}


void REDDRAGONCalSwept2Port::GetCharParameters()
{
    // SelectedMsrRange
    SelectedMsrRange = 0;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > 4) SelectedMsrRange = 0;

    REDDRAGON_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // SelectedMaxSrcLevel
    SelectedMaxSrcLevel = 0;
    if(!GetCharParameter("SelectedMaxSrcLevel", SelectedMaxSrcLevel))
    {
        cout << "Internal Error: Characaterization Parameter SelectedMaxSrcLevel not found" << endl;
    }
    if(SelectedMaxSrcLevel < -10.0 || SelectedMaxSrcLevel > 10.0) SelectedMaxSrcLevel = 6.0;
    REDDRAGON_TRACE("SelectedMaxSrcLevel = ",  SelectedMaxSrcLevel)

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

    // EnablePlotS2p
    EnablePlotS2p = false;
    if(!GetCharParameter("EnablePlotS2p", EnablePlotS2p))
    {
        cout << "Internal Error: Characaterization Parameter EnablePlotS2p not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotS2p = ",  EnablePlotS2p)
    
    // EnableUnWrapPhase
    EnableUnWrapPhase = false;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characaterization Parameter EnableUnWrapPhase not found" << endl;
    }
    REDDRAGON_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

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
        
    // UseSameGenerator
    UseSameGenerator = true;
    if(!GetCharParameter("UseSameGenerator", UseSameGenerator))
    {
        cout << "Internal Error: Characterization Parameter UseSameGenerator not found" << endl;
    }
    REDDRAGON_TRACE("UseSameGenerator = ",  UseSameGenerator)    
    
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
    
} // GetCharParameters()


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if(ReddragonTrace) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( " << mpins << ")----------------------- " << endl;

    IF_TESTER for( int i = 0; i < numFreqs; i++ )
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        if(ReddragonTrace && RFDumpTrace) 
            REDDRAGON_TRACE("  testFreq ",  testFreq)
        if(!using_sim)
        {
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
        else
        {
            S11std[2 * i] = 0.5;
            S11std[2 * i + 1] = 0.5;
            S21std[2 * i] = 0.5;
            S21std[2 * i + 1] = 0.5;
            S12std[2 * i] = 0.5;      // Check where S21 and S12 are
            S12std[2 * i + 1] = 0.5;
            S22std[2 * i] = 0.5;
            S22std[2 * i + 1] = 0.5;
        }
        if(ReddragonTrace && RFDumpTrace) cout << "  S11std ( " << S11std[2 * i] << ", " << S11std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace && RFDumpTrace) cout << "  S21std ( " << S21std[2 * i] << ", " << S21std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace && RFDumpTrace) cout << "  S12std ( " << S12std[2 * i] << ", " << S12std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace && RFDumpTrace) cout << "  S22std ( " << S22std[2 * i] << ", " << S22std[2 * i + 1] << " ) " << endl;
    } // for (int i = 0; i < numFreqs
} // ReadAutoCalLoadBoardCalFactors

void REDDRAGONCalSwept2Port::SaveS2p(PinML msrPin, PinML msrPairedPin, int msrRange, int standard)
{

    // allow for selecting an individual msrRange (skip non-selected msrRange)
    if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) return;

    string folder = "/tmp/s2ps_swept2port_cal";
    if(!opendir(folder.c_str()))
        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
        
    folder += "/" + msrPin[0].GetText() + "_" + msrPairedPin[0].GetText();
    
    if(!opendir(folder.c_str()))
        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
        
    folder += "/msrRange_" + std::to_string(msrRange);
    
    if(!opendir(folder.c_str()))
        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
    
    if(standard == 0) folder += "/isolation_";
    else folder += "/thru_";
    
    folder += std::to_string(msrFreqs[0]) + "_to_" + std::to_string(msrFreqs[msrFreqs.GetSize()-1]) + "_MHz.s2p";
     
    FILE *meas = fopen(folder.c_str(), "w");
    if(!meas)
    {
        printf("Unable to open file. DONE!\n");
        return;
    }    
    fprintf(meas, "# HZ  S  RI  R  50\n");
    
    
    for(int i = 0; i < msrFreqs.GetSize(); ++i)
        fprintf(meas, "%f  %f  %f  %f  %f  %f  %f  %f  %f\n", msrFreqs[i], S11meas[i*2],  S11meas[i*2+1], S21meas[i*2],  
            S21meas[i*2+1], S12meas[i*2],  S12meas[i*2+1], S22meas[i*2], S22meas[i*2+1]);
            
    fclose(meas);
     
}


//---------------------------------------------------------------------------------------------------------------
// Calculate the error term matrix
//---------------------------------------------------------------------------------------------------------------
void REDDRAGONCalSwept2Port::CalculateErrorTerms(PinML msrPins, RFRcvPathS msrPath1, RFRcvPathS msrPath2)
{
    if(ReddragonTrace) cout << "---------------------------CalculateErrorTerms( " << numFreqs << ")----------------------- " << endl;

    FloatS1D complexArray1(numFreqs * 2, 0.0);
    FloatS1D complexArray2(numFreqs * 2, 0.0);
    FloatS1D complexArray3(numFreqs * 2, 0.0);
    FloatS1D complexArray4(numFreqs * 2, 0.0);
    FloatS1D complexArray5(numFreqs * 2, 0.0);  // initializes to zeros
    ArraySet(0, numFreqs * 2 - 2, 2, complexArray5, 1.0);  // creates complex array of (1,0)

    // get msr pins
    utl_IPinML pins = UTL_GetInternalPinML(msrPins);

    // loop pins
    utl_IPinMLIter i_pin;
    for( i_pin = pins.Begin(); !i_pin.End(); i_pin++ )
    {
        // get port #
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int pin_index = (*i_pin).GetPinIndex();
        
        REDDRAGON::SweptMeasureReadDataStruct centerData = REDDRAGON_SUPPORT::GetSweptMeasureReadData();
        
        // Read 1-port error terms
        
        // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
        for (int sweepNum=0; sweepNum < centerData.numSweepsRequired; sweepNum++)
        {
            int sweepOffset = centerData.FreqOffsets[sweepNum];
            
            // loop center freq
            for( int bandIndex = 0; bandIndex < centerData.m_numCenterFreqs; ++bandIndex) 
            {
                double centerFreq = centerData.m_centerFreqs[bandIndex] + sweepOffset;
                
                //loop number of measurements for that center freq
                for (int stepIndex = 0; stepIndex < centerData.m_bandStepCounts[bandIndex]; ++stepIndex) 
                {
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
                        if(freqIndex >= numFreqs) continue;   
                        
                        //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                        //store the entire key, so shift the most significant 2 bits into the first key, and the least
                        //significant 8 bits into the second key.
                        unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                        unsigned short LSBIndex = ddcIndex & 0xFF;
                        
                        // read cal factors
                        double *terms;
            
                        if(i_pin == pins.Begin())
                        {
                            //make sure calfactors were'nt interpolated
                            bool hasFactors = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), port, msrPath1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                            // check if valid
                            if(hasFactors)
                            {
                                terms = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), port, msrPath1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                                // save error terms
                                e00[2 * freqIndex] =        terms[0];
                                e00[2 * freqIndex + 1] =      terms[1];
                                e11[2 * freqIndex] =        terms[2];
                                e11[2 * freqIndex + 1] =      terms[3];
                                e10e01[2 * freqIndex] =     terms[4];
                                e10e01[2 * freqIndex + 1] =   terms[5];
                            }
                            if((!hasFactors || !terms) && !using_sim)
                            {
                                char key[100];
                                sprintf(key,"%d:%d:%d:%d", port, (int)msrPath1, MSBIndex, LSBIndex);
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 1 port calfactor. 2 port swept calibration requires equivalent 1 port swept calibration", UTL_VOID, NO_SITES, "Port:Path:MSBIndex:LSBIndex", StringS(key), 
                                    "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);     
                            }
                            
                            if (ReddragonTrace && RFDumpTrace)
                            {
                                printf( "1PORTCALF: (%d,%d,%u, %u, %u, %f %f %d)\n e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f] \n\n", port, (int)msrPath1, ddcIndex, 
                                MSBIndex, LSBIndex, centerFreq, msrFreqs[freqIndex], freqIndex, terms[0],terms[1], terms[2], terms[3], terms[4], terms[5]);
                            }
                        }
                        else // paired port
                        {
                            
                            //make sure calfactors were'nt interpolated
                            bool hasFactors = pREDDRAGONCalObj->HasFactors(RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), port, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                            // check if valid
                            if(hasFactors)
                            {
                                terms = pREDDRAGONCalObj->Get( RFFactorTypeS(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM), port, msrPath2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq);
                                // save error terms
                                e33[2 * freqIndex] =        terms[0];
                                e33[2 * freqIndex + 1] =      terms[1];
                                e22r[2 * freqIndex] =       terms[2];
                                e22r[2 * freqIndex + 1] =     terms[3];
                                e23e32[2 * freqIndex] =     terms[4];
                                e23e32[2 * freqIndex + 1] =   terms[5];
                            }
                            if((!hasFactors || !terms) && !using_sim)
                            {
                                char key[100];
                                sprintf(key,"%d:%d:%d:%d", port, (int)msrPath2, MSBIndex, LSBIndex);
                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid swept 1 port calfactor. 2 port swept calibration requires equivalent 1 port swept calibration", UTL_VOID, NO_SITES, "Port:Path:MSBIndex:LSBIndex", StringS(key), 
                                    "Center Frequency", FloatS(centerFreq), "RF Frequency", FloatS(centerFreq + (((MSBIndex << 8) | LSBIndex)-380)*250000), __FILE__, __LINE__);     
                            }
                            
                            if (ReddragonTrace && RFDumpTrace)
                            {
                                printf( "1PORTCALF: (%d,%d,%u, %u, %u, %f %f %d)\n e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f] \n\n", port, (int)msrPath2, ddcIndex, 
                                MSBIndex, LSBIndex, centerFreq, msrFreqs[freqIndex], freqIndex, terms[0],terms[1], terms[2], terms[3], terms[4], terms[5]);
                            }
                        }
                    } // for( int i
                }
            }
        }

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
void REDDRAGONCalSwept2Port::PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs)
{

    if(ReddragonTrace) cout << "---------------------------PlotFrequencyResponse( " << msrPin << ", " << msrPairedPin << ", " << numFreqs << ")----------------------- " << endl;
    
       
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
       MagS21DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       MagS12DataArrayS1D,          // the 2DArray Of FloatS1D compareArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21S12ThoughMeasMagComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S21 vs S12 Through, Mag vs Frequency, Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString, // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S21",                     // SeriesPrefix description of inArray data,
       "Raw S12",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       true,                // save png file
       true,                          // Show Grid
       0,                           // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       true
       );

    PlotXYCompare2DArraysOfFloatS1D(
       PhaseS21DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       PhaseS12DataArrayS1D,        // the 2DArray Of FloatS1D compareArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21S12ThoughMeasPhaseComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S21 vs S12 Through, Phase vs Frequency, Port " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S21",                     // SeriesPrefix description of inArray data,
       "Raw S12",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       true,                // save png file
       true,                          // Show Grid
       0,                          // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       true
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  Raw S11 vs S22 Through Measure Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompare2DArraysOfFloatS1D(
       MagS11DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       MagS22DataArrayS1D,          // the 2DArray Of FloatS1D compareArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S11S22ThoughMeasMagComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S11 vs S22 Through, Mag vs Frequency, Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString, // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S11",                     // SeriesPrefix description of inArray data,
       "Raw S22",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       true,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       true
       );

    PlotXYCompare2DArraysOfFloatS1D(
       PhaseS11DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       PhaseS22DataArrayS1D,        // the 2DArray Of FloatS1D compareArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "S11S22ThoughMeasPhaseComparePort" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "S11 vs S22 Through, Phase vs Frequency, Port " + msrPin.GetText() + "-" + msrPairedPin.GetText() + " ," + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "Raw S11",                     // SeriesPrefix description of inArray data,
       "Raw S22",                     // SeriesPrefix description of compareArray data,
       "MsrRng",                      // SeriesPrefix2,
       IsMsrRangeSelected,            // Dimension2 Selection BoolS1D,
       true,                // save png file
       true,                          // Show Grid
       0,                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       true
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E22 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE22DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E22MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Mag",                     // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE22DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E22PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E22 Phase",                   // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E10E32 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE10E32DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E10E32MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE10E32DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E10E32PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E10E32 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E11r Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE11rDataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E11rMagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Mag",                    // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE11rDataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E11rPhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E11r Phase",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  E23E01 Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXY2DArrayOfFloatS1D(
       MagE23E01DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E23E01MagPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Mag",                  // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXY2DArrayOfFloatS1D(
       PhaseE23E01DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a Swept< ArrayOfFloatS1D > Array2DOfFloatS1D
       "E23E01PhasePorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Phase vs Frequency Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Rad",                         // YLabel,
       TesterNameString,    // Series 0 description
       "E23E01 Phase",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       true,
       true,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );


}

UDSTASK_CLASS(REDDRAGONCalSwept2Port)


