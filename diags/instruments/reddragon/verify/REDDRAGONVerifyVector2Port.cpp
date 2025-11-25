// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Jeff Muri, Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONVerifyVector2Port.cpp
// Description: REDDRAGON DCV source file
//
#include <RunTimeData.hxx>

#include "REDDRAGONVerifyVector2Port.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                     // for GNUPlotSV
#include "DiagCommonSupport.h"             // for svRow2Column
#include "common/support/complexMathSV.h"
#include "common/support/arrayManipulationSV.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"  //Used for Multi-S


using namespace DCV;
using namespace REDDRAGON;


void REDDRAGONVerifyVector2Port::InitParams()               // Used to initialize Task data
{
    // characterization parameters added here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

    // characterization parameters added here.
    AddCharParameter("SelectedMsrRange", "0=All MsrRanges, Num=MsrRange", IntS(0));
    AddCharParameter("SelectedResBand", "Resolution Bandwidth (100 Hz, 300Hz, 1 KHz, ...)", FloatS(0.0));
    AddCharParameter("SelectedNumUTPs", "Number of UTPs to average, Min=1, Max=512", UnsignedS(512));
    AddCharParameter("SelectedRatioAvgs", "Number of ratios to average, Min=1, Max=512", UnsignedS(1));
    AddCharParameter("OverrideFreqList", "TRUE=Overide Freq List", BoolS(false));
    AddCharParameter("SelectedOverrideFreq", "0=OverrideFreqList or Freq Entered", FloatS(0));
    AddCharParameter("EnablePlot", "TRUE=Enable Plotting", BoolS(false));
    AddCharParameter("EnableUnWrapPhase", "TRUE=Enable Phase Unwrap, accumulation", BoolS(true));
    AddCharParameter("EnablePlotSave", "TRUE=Enable Plot Save", BoolS(true));
    AddCharParameter("EnablePlotFileCounter", "TRUE=Run counter suffix added to plot data file, FALSE=No suffix added.", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlogFail", "TRUE=Enable DumpRawData On Dlog Fail", BoolS(false));
    AddCharParameter("EnableDumpRawDataOnDlog", "TRUE=Enable DumpRawData On ALL Dlog", BoolS(false));
    AddCharParameter("UseSameGenerator", "TRUE=Use RF_GEN_SPLIT_VECTOR with DefineSetup, causing vector pairs to use the same source generator", BoolS(false));
}

//  DEBUG code which allows for independent (non-AutoCal) Loadboard & Vector Standards to seamlessly integrate into our Cal & Verify Routines
//  to use, skip the loaboard check in SMC+, you will need to uncomment <Loadboard>DRAGONRF_AUTOCAL_LB</Loadboard> in the cal or verify xml, 
//  select the cal or verify task from the optional loadboard menu in SMC+, and uncheck the useAlb char param in cal or verify setup
//  go to /vobs/idrivers/support_lib/rf/rf_lb_main.h and uncomment #define VECTOR2_DEBUG
//  Define to allow testing of non-standard AutoCal with Swept/Vector 1 & 2-Port
//  Just follow the same naming conventions for port pairs and Cal or Verify will use the *s2p files in the LB_INFO_DEBUG_PATH directory

int PromptUser( PinML msrPorts, PinML msrPairedPorts )
{
    StringS soltText;
    soltText = "VRF STD";

    //Prompts for manual standards
    StringS stringval;
    StringS promptUser = "**Put ";
    promptUser += soltText;
    promptUser += " On end of cable for port ";
    promptUser += msrPorts[0].GetText();
    promptUser += " and port ";
    promptUser += msrPairedPorts[0].GetText();
    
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


void REDDRAGONVerifyVector2Port::TaskSetup()                // Hardware setup
{
    // Hardware setup should be done here.
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyVector2Port::TaskSetup", "EXIT");
        return;
    }

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(InitializeDelay);
    if(!using_sim) TIME.EnableSystemDelays();
}

void REDDRAGONVerifyVector2Port::DCVTaskExecute()        // Used to execute a Task
{
    // Basic task attributes
    if(DCVTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;
    
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyVector2Port::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    if (REDDRAGONBase::IsDIGHB)
    {
        REDDRAGON_TRACE("REDDRAGONVerifyVector2Port::TaskSetup", "Skip REDDRAGONVerifyVector2Port when using DIGHB");

        // Use generic datalogger
        pDatalogger->useRegistry(localRegistry);
        pDatalogger->DLogTestTitle("REDDRAGONVerifyVector2Port");
        for( unsigned brickNum = 1; brickNum <= 2; ++brickNum )
        {
          UnsignedS slot = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
          if (slot != -1)
          {
              cout << "REDDRAGONVerifyVector2Port is skipped on DIGHB.\n";
          }
        }
        return;
    }
    
    // task start time
    StartTaskTimeTrace();

    // Use generic datalogger
    pDatalogger->useRegistry(localRegistry);
    pDatalogger->DLogTestTitle("REDDRAGONVerifyVector2Port");

    // Get Characterization Parameters
    GetCharParameters();
    
    //Enable Multiport for Verify
    EnableMultiportSPars = true;        

    //UseSameGenerator override in case the tester config does not support dual gens, don't lock out apps
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    if(RFDIAG.GetNumGeneratorOptions() < 2)
        UseSameGenerator = true;

    //Set to Serial measurement mode
    PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
    pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

    UnsignedS numbricks = RFDIAG.GetNumBricks();                          

    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // REDDRAGON Two-Port Vector Verify
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    IF_TESTER if(useAlb && AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Auto Cal Loadboard Not Open");
    
    BoolS needInventoryForEdvt = true;
    BoolS isEDVT = false;
    
    if (!EnableMultiportSPars)
        needInventoryForEdvt = false;  //Lock out EDVT validation entirely

    static IntS plotFileCnt = 0;
    PlotFileCountString = (EnablePlotFileCounter ? "_Run" + (++plotFileCnt) : ""); // SPR131931 Note: SV postfix ++ operator acted the same as the prefix ++ operator

    RF.Initialize(RF_INITIALIZE_PARTIAL);
    RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);
    if(!using_sim) TIME.Wait(InitializeDelay);

    PinM    msrPin;
    PinM    msrPairedPin;
    //PinML   msrPins;
    
    double t, t_total = 0.0;
    timeval t0, t1;
    gettimeofday(&t0, NULL);

    // determine the CalList of ports and frequencies from the CalObject
    REDDRAGON_TRACE("GetPortList", "")
        pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE_VECTOR, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFRemoveVectorFreqs);
    
    UnsignedS numPinSets = pCalList->size();
    REDDRAGON_TRACE("numPinSets = ",  numPinSets)
    if(numPinSets < 1) {
        cout << "Cal Port List Has No Ports\n";
        return;
    }
    IntS numPorts = numPinSets;
    const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
    FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();      
    bool isWdsp = REDDRAGONBase::GetDigSlots("WDSPDIG").any() || REDDRAGONBase::GetDigSlots("WDSP").any();    
    
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    // loop through the ports under cal
    //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //TestedPortPairSet.clear();
    unsigned int portsIndex = 0;
    for( RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         calListIter++, portsIndex++ )
    {
        TestFreqPortStructure calStruct = (*calListIter);
        PinML msrPorts = calStruct.Ports;
        PinML msrPairedPorts = calStruct.PairedPort;
        FloatM1D freqList = calStruct.FrequencyList;

        msrPin = msrPorts[0]; // TODO: currently calStruct.Ports only returns a single port, may need to loop on ports later.
        msrPairedPin = msrPairedPorts[0]; // TODO: currently calStruct.PairedPort only returns a single port, may need to loop on ports later.
        //msrPins = msrPin + msrPairedPin;

        int msrPinNum = GetChanFromPinM(msrPin);
        if (!isPortSelected(msrPinNum)) {
            cout << "Measure Port " << msrPinNum << " not selected, skipping." << endl;
            continue;
        }
        

        PinML mpins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
        if(ReddragonTrace) cout << "\n--------------------------- VrfVector2  msrPin " << msrPin << " msrPairedPin " << msrPairedPin << ", freqList " << freqList << " ----------------------- \n" << endl;
        
        RF_BRICK brick;
        RF_MODULE module; 
        GetBrickAndModule(msrPorts, brick, module);

        //Load LO the same for dual brick
        if (numbricks ==2)
            RFDIAG.SetMux( RF_BRICK_3 - brick/* Adjacent brick */, (UnsignedS)3/* LO Mux */, RF_MUX_ISOLATED, (FloatS)31.75 /*Input DSA */, (UnsignedS)1/* First leg, don't care */, (FloatS)31.75 /* Output DSA */, false /* Gain */);

        double myFreqs[] = {
            7.0e9, 7.2e9, 7.4e9, 7.6e9, 7.8e9, 8.0e9, 8.2e9, 8.4e9, 8.5e9
        }; 
        
        for(auto fCIndex : calibratedFilterCombos)
        {
            int fcNum = fCIndex +1;
            if (isWdsp && ((fcNum == 1) || (fcNum == 7) || (fcNum == 10) || (fcNum == 13) )) continue;
        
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
                    REDDRAGON_TRACE_COUT << "filter combo has no supported freqs, skipping port " << mpins << endl;
                    continue;
                }
                
                if(EnablePlot) msrFreqs = validFreqs.Slice(4, validFreqs.GetSize()-1);
                else msrFreqs = validFreqs;
            }
            numFreqs = msrFreqs.GetSize();
    
            //Multiport S-Pars; check if Direct Pair
            IntM msrPinIntM = msrPin.GetSlotChannel();
            int msrPinInt = msrPinIntM[SITE_1]; 
            IntM msrPinPairIntM = msrPairedPin.GetSlotChannel();
            int msrPinPairInt = msrPinPairIntM[SITE_1]; 
            
            if (needInventoryForEdvt)
            {
                //Inventory ALB for EDVT contents, test EDVT pairs against standard if present
                if (useAlb && !using_sim)
                {
                    isEDVT = CheckAutoCalLoadBoardEdvt();  //Odd Brick use port 1 and EDVT pair; Even use port 2 and EDVT pair    
                }
                else
                    isEDVT = true;  //For manual ALB work-around, test the derived pairs
                
                needInventoryForEdvt = false;  //just do this once
            }
            
            bool isDirectPair = REDDRAGON::REDDRAGON_SUPPORT::IsDirectV2PCalPair(msrPinInt, msrPinPairInt);
            REDDRAGON_TRACE("isDirectPair = ", isDirectPair)
            if (!isDirectPair && !isEDVT )
            {
                continue;
            }
            else if (isEDVT && !isDirectPair)
            {
                //We also want to check that the 2 specific ports in question are on each others portPairsEdvt list
                BoolS isDirectEdvtPair = REDDRAGON::REDDRAGON_SUPPORT::IsEdvtV2PCalPair(msrPinInt, msrPinPairInt);
                if (!isDirectEdvtPair)
                    continue;
            }
            
            if(getenv("REDDRAGON_DCV_VEC_DEBUG_FFFMAPS")) continue;
    
            // Check validity of measure pin
            if(!mpins.ValidGroup()) throw TaskIncompleteException(mpins.GetName() + " are not valid");
    
            Set_Brick_PortModule_PortPath_Variables(mpins);
    
            ResizeAndInitializeStructuredVarables(numPorts, numFreqs);
            ReadAutoCalLoadBoardCalFactors(mpins);
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Digitizer Option
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            
            REDDRAGON_TRACE("NumberofDigitizers = ",  RFDIAG.GetNumDIGs())
    
            // Define Setups for source pins
            if(ReddragonTrace) cout << "---------------------------Define Setup " << mpins << "----------------------- " << endl;
    
            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
            
            if (UseSameGenerator)
                RF.DefineSetup("VectorSetup", msrPin, msrPairedPin, RF_MEASURE_VECTOR, RF_GEN_SPLIT_VECTOR);
            else
                RF.DefineSetup("VectorSetup", msrPin, msrPairedPin, RF_MEASURE_VECTOR);
                
            RF.ResolveSetup("VectorSetup");
            if(RFDIAG.GetSetupResolved() == false) continue;
            if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
            
            
            if (useAlb)
            {
                IF_TESTER RF.ConnectAutoCalLoadBoard(msrPin, msrPairedPin, RF_AUTOCAL_THRU_10DB);
                REDDRAGON_TRACE("Connected port " + msrPin.GetText() + " and port " + msrPairedPin.GetText() + " to autocalibration fixture through 10dB standard",  endl)
                if(!using_sim) TIME.Wait(ALBConnectDelay);
            }
            else
            {
                int promptRet = PromptUser( msrPorts, msrPairedPorts );
                if (!promptRet)
                    continue;
            }
        
            REDDRAGON_TRACE("numFreqs = ",  numFreqs)
    
            RFGeneratorM1D GeneratorID = RFDIAG.GetGeneratorID(msrPin); // TODO:
            REDDRAGON_TRACE("GeneratorID = ",  GeneratorID)
            REDDRAGON_TRACE("Generator ",  UnsignedS(GeneratorID[SITE_1][0]))
                
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // For each Measure Range
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            IsMsrRangeSelected.Resize(MAX_NUM_MSR_RANGES, false, SV_CONTENT_LOSE);    // Set to true if it is an option and it is selected
            for( int msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; msrRange++ )
            {
                // allow for selecting an individual msrRange (skip non-selected msrRange)
                if(SelectedMsrRange != 0  && SelectedMsrRange != msrRange) continue;
    
                IsMsrRangeSelected[msrRange - 1] = true;
    
                TerminateOutputsOfAllMuxes();
                
                 // Receive path for port 1
                RFRcvPathS msrPath1 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) >> 1));
                REDDRAGON_TRACE(" msrPath1",  msrPath1)
                                          
                // Receive path for port 2
                RFRcvPathS msrPath2 = RFRcvPathS(RF_RCV_PATH_7 - ((msrRange - 1) & 1));
                REDDRAGON_TRACE(" msrPath2",  msrPath2)
                
                /*            
                if (!isDirectPair)
                {
                    if (msrPath1 != msrPath2)
                        continue;  //TODO: Muliport S-Pars do not support mixed measure ranges today
                }
                */
    
                FloatM srcLevel;
                          
                //if path 6 is used on either port, we use a lower level for source.
                double srcLevelRefFreq    = 2e9; //Use the highest gain frequency as the level is common in the API for multiple freqs
                UnsignedS numUtps = SelectedNumUTPs;
                UnsignedS ratioAvgs = SelectedRatioAvgs;
    
                if(msrPath1 == RF_RCV_PATH_6 || msrPath2 == RF_RCV_PATH_6)
                {
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_6, srcLevelRefFreq, RF_HIGH_PRECISION);
                }
                else 
                    srcLevel = GetMsrPathNomLevelIn(RF_RCV_PATH_7, srcLevelRefFreq, RF_HIGH_PRECISION);
    
                if (msrPath1 != msrPath2 )  //Mixed measure ranges cause non-optimal ranging, so compensate with averaging
                {
                    numUtps   = 512; 
                    ratioAvgs = 8;            
                }

                bool digDdc = 1; // DDC is always on during vector
                u_int8_t  ddc_factor = digDdc ? 2 : 1;
                u_int16_t digSamples = 128; // samples collected is always min samples of 128
                u_int64_t maxCapture = REDDRAGONBase::GetWdspMaxSampleSize()/ddc_factor;
                u_int64_t loops = numFreqs*4*ratioAvgs; // 4 comes from RD 2-port msr setup
                u_int64_t captureSize = REDDRAGONBase::ComputeCaptureSize(digDdc, digSamples); // min 128 and mod compliant
                u_int64_t paddedCaptureSize = captureSize;
                u_int64_t maxNumFreq (maxCapture/(4*ratioAvgs*digSamples*numUtps));
                if(numUtps*loops > 1) 
                    paddedCaptureSize = REDDRAGONBase::GetModPaddedValue(digDdc, captureSize); // mod 32/16; e.g. real capture would round 130 up to 160

                paddedCaptureSize *= loops*numUtps;
                captureSize       *= loops*numUtps;

                // break freq list into partial list to avoid capture size limit
                std::vector<FloatS1D> msrFreqsPartial;
                if (paddedCaptureSize > maxCapture) {
                    u_int16_t numFreqsPartial = numFreqs/maxNumFreq;
                    for (int i=0; i<numFreqsPartial; i++) {
                        FloatS1D tmpFreqs (maxNumFreq);
                        VP.Pick(msrFreqs, i*maxNumFreq, 1, tmpFreqs, 0, 1, maxNumFreq);
                        msrFreqsPartial.push_back(tmpFreqs);
                    }
                    
                    if (numFreqs%maxNumFreq != 0) {
                        u_int16_t remainFreqs = numFreqs%maxNumFreq;
                        FloatS1D tmpFreqs (remainFreqs);
                        VP.Pick(msrFreqs, numFreqsPartial*maxNumFreq, 1, tmpFreqs, 0, 1, remainFreqs);
                        msrFreqsPartial.push_back(tmpFreqs);
                    }
                }
                else {
                    msrFreqsPartial.push_back(msrFreqs);
                }


                // Time Tracing
                TIME.StartTimer();
                double tStart = TIME.GetTimer();

                // loop through each partial freq list
                u_int32_t freqIndexSum = 0; // track freq index sum
                for (int fPartialIter=0; fPartialIter<msrFreqsPartial.size(); fPartialIter++)
                {
                    u_int16_t numFreqsPartial = msrFreqsPartial[fPartialIter].GetSize();
        
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                     
                    if(ReddragonTrace) cout << "SetMeasure2PortVector(" << msrPin << ", " << msrPairedPin << ", " << msrPath1 << ", " << msrPath2 << ", " << srcLevel << ", " << msrFreqsPartial[fPartialIter] << ", " << SelectedResBand << ", " << numUtps << ", " << ratioAvgs << " )" << endl;
                        
                    RFDIAG.SetMeasure2PortVector(msrPin, msrPairedPin, msrPath1, msrPath2, srcLevel, msrFreqsPartial[fPartialIter], SelectedResBand, numUtps, ratioAvgs);
                    
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                    REDDRAGON_TRACE("RF.Prepare();", "CALL")
                    
                    RF.Prepare();
                    
                    if(ReddragonTrace) cout << "RF.StartMeasure(" << msrPin << ");"  << endl;
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
        
                    double tVerify1;
                    if(TimeTrace) tVerify1 = TIME.GetTimer();
        
                    // Datalog the Task Time
                    if(TimeTrace) pDatalogger->DLogTestMessage(1, "RF.SetMeasure2PortVector RF.Prepare Time = %f  for numFreqs = %u\n", tVerify1 - tStart, (unsigned int)numFreqsPartial);
        
                    RF.SetPathMode(mpins, RF_PATH_LOCKED);
                    RF.StartMeasure(msrPin);
                    RF.SetPathMode(mpins, RF_PATH_NORMAL);
        
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
                    if(RFDumpTrace) RFDIAG.Dump(BrickNum);
                    if( ReddragonTrace)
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
                            //cout << "pin, paired: " << mag1 << ",\t" << mag2 << "\t" << i << "     \t" << phase1 << " \t" << phase2 << endl;
                        }
                    }
        
                    FloatM2D sData(1, numFreqsPartial*8);
                    FloatM2D simDataM2D(1, numFreqsPartial * 2 * 8, 0.1);
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_INFO);
                    
                    if(ReddragonTrace) cout << "RF.Read2PortVector(" << msrPin << ", " << msrPairedPin << ", RF_VECTOR_CARTESIAN, " << sData << ", " <<  simDataM2D << " );"  << endl;
                    //need to lock around read so that proper path keys are used in selecting calfactors
                    
                    
                    if(ReddragonTrace)
                    {
                        cout << endl << "raw read" << endl;
                        FloatM2D sDataPolar(1, numFreqsPartial*8);
                        FloatM2D sDataPolarC(1, numFreqsPartial*8);               
                        RF.Read2PortVector(msrPin, msrPairedPin, RF_VECTOR_LOG_POLAR, RF_DATA_RAW, sDataPolar, UTL_VOID);
                        //RF.SetPathMode(mpins, RF_PATH_LOCKED);
                        //RF.Read2PortVector(msrPin, msrPairedPin, RF_VECTOR_LOG_POLAR, sDataPolarC, UTL_VOID);
                        //RF.SetPathMode(mpins, RF_PATH_NORMAL);
                        for(int i = 0; i < sDataPolar[SITE_1][PinIndex].GetSize()/2; ++i)
                            cout << "mag, phase: " << sDataPolar[SITE_1][PinIndex][i*2] /*<< "\t " << MATH.Deg(sDataPolar[SITE_1][PinIndex][i*2+1])*/ << ", \t cald: " << 
                            /*sDataPolarC[SITE_1][PinIndex][i*2] <<*/ "\t " /*<< MATH.Deg(sDataPolarC[SITE_1][PinIndex][i*2+1])*/ <<  endl;
                        cout << endl;
                    }
                    
                    RF.SetPathMode(mpins, RF_PATH_LOCKED);
                    RF.Read2PortVector(msrPin, msrPairedPin, RF_VECTOR_CARTESIAN, sData, simDataM2D);
                    RF.SetPathMode(mpins, RF_PATH_NORMAL);
                    
                    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
        
                    double tVerify2;
                    if(TimeTrace) 
                    {
                        tVerify2 = TIME.GetTimer();
                        // Datalog the Task Time
                        pDatalogger->DLogTestMessage(1, "RF.StartMeasure RF.Read2PortVector Time = %f  for numFreqs = %u\n", tVerify2 - tVerify1, (unsigned int)numFreqsPartial);
                    }
                    
                    // extract actual S-parameters and store into arrays
                    for( short frequency_index=freqIndexSum, fPartial_index=0; fPartial_index < numFreqsPartial; frequency_index++, fPartial_index++ )
                    {
                        unsigned short sfreq_index = frequency_index * 2;
                        unsigned short index = fPartial_index * 8;
                        
                        if(ReddragonTrace) cout << "S params for " << frequency_index << " freq" << endl;
                        if(ReddragonTrace) cout << "sfreq_index: " << sfreq_index << ", index: " << index << ", S param size: " << S11act.GetSize() << endl;
                        
                        S11act[sfreq_index] = sData[SITE_1][PinIndex][index];
                        S11act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 1];
                        S21act[sfreq_index] = sData[SITE_1][PinIndex][index + 2];
                        S21act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 3];
                        S12act[sfreq_index] = sData[SITE_1][PinIndex][index + 4];
                        S12act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 5];
                        S22act[sfreq_index] = sData[SITE_1][PinIndex][index + 6];
                        S22act[sfreq_index + 1] = sData[SITE_1][PinIndex][index + 7];
                    }
        
                        freqIndexSum += numFreqsPartial;
                }// partial freq iter
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Convert error terms from cartesian to polar form for datalogging and ploting
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                ConvertToPolarForm(msrRange, numFreqs);
    
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                // Datalog Error Terms
                //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
                DatalogError(msrPin, msrPairedPin, msrRange, msrFreqs, isDirectPair);
    
            } // for( int msrRange
    
            
    
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            // Plot mag and phase frequency response
            //-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
            if(EnablePlot) // if EnablePlotOppositeOrientation is false then forward orientation will be plotted when all ports are selected.
                PlotFrequencyResponse(msrPin, msrPairedPin, numFreqs);
    
            //START DownConvert_Disconnect *********************************************** DDC
            //DownConvert_Disconnect();
            //END DownConvert_Disconnect *********************************************** DDC
            //ResizeAndInitializeStructuredVarables(numPorts, numFreqs);
            
            REDDRAGON_TRACE("Next Ports ", "")
            RF.DeleteSetup("VectorSetup");
        
        }// for fcNum
        
    } // for( RFCalPortFreqList


    gettimeofday(&t1, NULL);
    t = ((t1.tv_sec + (t1.tv_usec / 1e6)) - (t0.tv_sec + (t0.tv_usec / 1e6)));   // Sec
    cout << "Two Port Vector Verify time = " << t << endl << endl;

    // mark task end time
    EndTaskTimeTrace();

} // REDDRAGONVerifyVector2Port::DCVTaskExecute()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyVector2Port::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
    if(TaskSetupPassed == false) return;

    // Undo your hardware cleanup here. This function will be called in case of a user reset.
    REDDRAGON_TRACE("REDDRAGONVerifyVector2Port::TaskCleanup", "ENTER")

    // restore cal mode
    pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);

    if(!using_sim) TIME.DisableSystemDelays();
    RF.Initialize(RF_INITIALIZE_PARTIAL);
    if(!using_sim) TIME.Wait(InitializeDelay);
    if(RFDumpTrace) RFDIAG.SetDebug(RF_DEBUG_OFF);
}

void REDDRAGONVerifyVector2Port::UpdateCharParams()         // Used to update Char parameters
{
    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    if(DCVTrace) std::cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;

    GetCharParameters();
}

void REDDRAGONVerifyVector2Port::GetCharParameters()
{
    // SelectedMsrRange
    SelectedMsrRange = 1;
    if(!GetCharParameter("SelectedMsrRange", SelectedMsrRange))
    {
        cout << "Internal Error: Characterization Parameter SelectedMsrRange not found" << endl;
    }
    if(SelectedMsrRange < 0 || SelectedMsrRange > 4) SelectedMsrRange = 0;

    REDDRAGON_TRACE("SelectedMsrRange = ",  SelectedMsrRange)

    // SelectedResBand
    SelectedResBand = 0.0;
    if(!GetCharParameter("SelectedResBand", SelectedResBand))
    {
        cout << "Internal Error: Characterization Parameter SelectedResBand not found" << endl;
    }
    if(SelectedResBand != 0.0 && SelectedResBand != 100.0 && SelectedResBand != 300.0 && SelectedResBand != 1e3 &&
       SelectedResBand != 3e3 && SelectedResBand != 10e3 && SelectedResBand != 30e3 && SelectedResBand != 100e3) 
        SelectedResBand = 0.0;
    REDDRAGON_TRACE("SelectedResBand = ",  SelectedResBand)

    // SelectedNumUTPs
    SelectedNumUTPs = 512;
    if(!GetCharParameter("SelectedNumUTPs", SelectedNumUTPs))
    {
        cout << "Internal Error: Characterization Parameter SelectedNumUTPs not found" << endl;
    }
    if(SelectedNumUTPs < 1 || SelectedNumUTPs > 512) SelectedNumUTPs = 100;

    REDDRAGON_TRACE("SelectedNumUTPs = ",  SelectedNumUTPs)

    // SelectedRatioAvgs
    SelectedRatioAvgs = 1;
    if(!GetCharParameter("SelectedRatioAvgs", SelectedRatioAvgs))
    {
        cout << "Internal Error: Characterization Parameter SelectedRatioAvgs not found" << endl;
    }
    if(SelectedRatioAvgs < 1 || SelectedRatioAvgs > 512) SelectedRatioAvgs = 64;

    REDDRAGON_TRACE("SelectedRatioAvgs = ",  SelectedRatioAvgs)

    // EnablePlot
    EnablePlot = false;
    if(!GetCharParameter("EnablePlot", EnablePlot))
    {
        cout << "Internal Error: Characterization Parameter EnablePlot not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlot = ",  EnablePlot)

    // EnableUnWrapPhase
    EnableUnWrapPhase = true;
    if(!GetCharParameter("EnableUnWrapPhase", EnableUnWrapPhase))
    {
        cout << "Internal Error: Characterization Parameter EnableUnWrapPhase not found" << endl;
    }
    REDDRAGON_TRACE("EnableUnWrapPhase = ",  EnableUnWrapPhase)

    // OverrideFreqList
    OverrideFreqList = true;
    if(!GetCharParameter("OverrideFreqList", OverrideFreqList))
    {
        cout << "Internal Error: Characterization Parameter OverrideFreqList not found" << endl;
    }
    REDDRAGON_TRACE("OverrideFreqList = ",  OverrideFreqList)

    // SelectedOverrideFreq
    SelectedOverrideFreq = 0;
    if(!GetCharParameter("SelectedOverrideFreq", SelectedOverrideFreq))
    {
        cout << "Internal Error: Characterization Parameter SelectedOverrideFreq not found" << endl;
    }
    if(SelectedOverrideFreq < 300e6 || SelectedOverrideFreq > 8.5e9) SelectedOverrideFreq = 0.0;
    REDDRAGON_TRACE("SelectedOverrideFreq = ",  SelectedOverrideFreq)

    // EnablePlotSave
    EnablePlotSave = true;
    if(!GetCharParameter("EnablePlotSave", EnablePlotSave))
    {
        cout << "Internal Error: Characterization Parameter EnablePlotSave not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotSave = ",  EnablePlotSave)

    // EnablePlotFileCounter
    EnablePlotFileCounter = false;
    if(!GetCharParameter("EnablePlotFileCounter", EnablePlotFileCounter))
    {
        cout << "Internal Error: Characterization Parameter EnablePlotFileCounter not found" << endl;
    }
    REDDRAGON_TRACE("EnablePlotFileCounter = ",  EnablePlotFileCounter)

    // EnableDumpRawDataOnDlogFail
    EnableDumpRawDataOnDlogFail = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlogFail", EnableDumpRawDataOnDlogFail))
    {
        cout << "Internal Error: Characterization Parameter EnableDumpRawDataOnDlogFail not found" << endl;
    }
    REDDRAGON_TRACE("EnableDumpRawDataOnDlogFail = ",  EnableDumpRawDataOnDlogFail)

    // EnableDumpRawDataOnDlog
    EnableDumpRawDataOnDlog = false;
    if(!GetCharParameter("EnableDumpRawDataOnDlog", EnableDumpRawDataOnDlog))
    {
        cout << "Internal Error: Characterization Parameter EnableDumpRawDataOnDlog not found" << endl;
    }
    REDDRAGON_TRACE("EnableDumpRawDataOnDlog = ",  EnableDumpRawDataOnDlog)
    
    // UseSameGenerator
    UseSameGenerator = false;
    if(!GetCharParameter("UseSameGenerator", UseSameGenerator))
    {
        cout << "Internal Error: Characterization Parameter UseSameGenerator not found" << endl;
    }
    REDDRAGON_TRACE("UseSameGenerator = ",  UseSameGenerator)    

} // GetCharParameters()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Resize and initialize static structured varables
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::ResizeAndInitializeStructuredVarables(UnsignedS numPorts, UnsignedS numFreqs)
{
    if(ReddragonTrace) cout << "---------------------------ResizeAndInitializeStructuredVarables( " << numPorts << ", " << numFreqs << ")----------------------- " << endl;

    deltaSstd.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S11std.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S21std.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S12std.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S22std.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);

    S11meas.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S21meas.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S12meas.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S22meas.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);

    S11act.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S21act.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S12act.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S22act.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);

    S11error.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S21error.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S12error.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);
    S22error.Resize(2 * numFreqs, 0.0, SV_CONTENT_LOSE);

    magS11act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS11act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS21act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS21act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS12act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS12act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS22act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS22act.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);

    magS11std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS11std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS21std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS21std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS12std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS12std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    magS22std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);
    phaseS22std.Resize(numFreqs, 0.0, SV_CONTENT_LOSE);

    // plot variables
    xData.Resize(numFreqs, SV_CONTENT_LOSE);
    yData.Resize(numFreqs, SV_CONTENT_LOSE);

    currentXYdata.Resize(2, numFreqs, SV_CONTENT_LOSE);  // XY plot series
    XYheader.Resize(2, "");

    // x-axis indices
    for( UnsignedS i = 0; i < numFreqs; ++i ) xData[i] = (OverrideFreqList ? (double)(i+1) : msrFreqs[i] / 1e6);

    compareXYdata.Resize(3, numFreqs, SV_CONTENT_LOSE);  // XY plot series per port
    compareXYheader.Resize(3, "");
    
    MagS11DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS11DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS21DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS21DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS12DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS12DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS22DataArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);

    MagS11ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS21ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS12ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    MagS22ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);

    //PhaseS11ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS21ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    PhaseS12ErrorArrayS1D.Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);
    //PhaseS22ErrorArray2DS1D[digIdx].Resize(MAX_NUM_MSR_RANGES, magS11act, SV_CONTENT_LOSE);

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determine Brick # (1 to 2), Port Module # (1 to 4), Port Path # (1 to 4) on Port Module
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::Set_Brick_PortModule_PortPath_Variables(PinML mpins)
{
    if(ReddragonTrace) cout << "---------------------------Set_Brick_PortModule_PortPath_Variables( " << mpins << ")----------------------- " << endl;

    utl_IPinML ipins;
    utl_IPinMLIter ipinsIter;

    // determine the Brick, Port Module, and Port Path for internal pin
    ipins = UTL_GetInternalPinML(mpins);
    for( ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
    {
        RF_PORT portInst = (RF_PORT)((*ipinsIter).GetBoardChannel());

        // determine the Brick, Port Module, and Port Path for internal pin
        if(ipinsIter == ipins.Begin())
        {
            PinIndex = (*ipinsIter).GetPinIndex(); // keys off of first pin
            BrickNum = REDDRAGON_BRICK_PORT(portInst);
            PortModuleNum = REDDRAGON_PORT_MOD_PORT(portInst);
            PortModulePortNum = REDDRAGON_MUX_MOD_PORT(portInst);
            PortNum = portInst;

            if(ReddragonTrace) cout << "BrickNum " << BrickNum << ", PortModuleNum " << PortModuleNum << ", PortModulePortNum " << PortModulePortNum << ", PortNum " << PortNum << endl;
        }
        else // determine the PairedBrick, PairedPort Module, and PairedPort Path for internal pin
        {
            PairedBrickNum = REDDRAGON_BRICK_PORT(portInst);
            PairedPortModuleNum = REDDRAGON_PORT_MOD_PORT(portInst);
            PairedPortModulePortNum = REDDRAGON_MUX_MOD_PORT(portInst);
            PairedPortNum = portInst;

            if(ReddragonTrace) cout << "PairedBrickNum " << PairedBrickNum << ", PairedPortModuleNum " << PairedPortModuleNum << ", PairedPortModulePortNum " << PairedPortModulePortNum << ", PairedPortNum " << PairedPortNum << endl;
        }
    } // for (ipinsIter
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Terminate the source mux on all ports to avoid isolation problems
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::TerminateOutputsOfAllMuxes()
{
    if(ReddragonTrace) cout << "---------------------------TerminateOutputsOfAllMuxes Brick" << BrickNum << " ----------------------- " << endl;

    BoolS1D termMux(4, true);
    RFDIAG.SetMuxOutputTerminated(BrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
    RFDIAG.SetMuxOutputTerminated(BrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

    // sets up all port modules to a known state (port terminated, bypass amplifiers, and filters)
    RFDIAG.ResetPort(BrickNum, 1);
    RFDIAG.ResetPort(BrickNum, 2);
    RFDIAG.ResetPort(BrickNum, 3);
    RFDIAG.ResetPort(BrickNum, 4);

    if(PairedBrickNum != BrickNum)
    {
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 1, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 2, termMux);  // terminate the source mux on all ports to avoid isolation problems
        RFDIAG.SetMuxOutputTerminated(PairedBrickNum, 3, termMux);  // terminateRF.ReadPower(mpins[0], powerM, UTL_VOID); the LO mux on all ports to avoid isolation problems

        RFDIAG.ResetPort(PairedBrickNum, 1);
        RFDIAG.ResetPort(PairedBrickNum, 2);
        RFDIAG.ResetPort(PairedBrickNum, 3);
        RFDIAG.ResetPort(PairedBrickNum, 4);
    }
    if(!using_sim) TIME.Wait(2e-3);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Read AutoCalLoadBoard CalFactors for each standard and frequency
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::ReadAutoCalLoadBoardCalFactors(PinML mpins)
{
    if(ReddragonTrace) cout << "---------------------------ReadAutoCalLoadBoardCalFactors( " << mpins << ")----------------------- " << endl;

    IF_TESTER for( int i = 0; i < numFreqs; i++ )
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        REDDRAGON_TRACE("  testFreq ",  testFreq)
        if (!using_sim) {
            RF.ReadAutoCalLoadBoardFactors(mpins[0], mpins[1], RF_AUTOCAL_THRU_10DB, testFreq, twoPortCalFactor, UTL_VOID);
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
        if(ReddragonTrace) cout << "  S11std ( " << S11std[2 * i] << ", " << S11std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace) cout << "  S21std ( " << S21std[2 * i] << ", " << S21std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace) cout << "  S12std ( " << S12std[2 * i] << ", " << S12std[2 * i + 1] << " ) " << endl;
        if(ReddragonTrace) cout << "  S22std ( " << S22std[2 * i] << ", " << S22std[2 * i + 1] << " ) " << endl;
    } // for (int i = 0; i < numFreqs
} // ReadAutoCalLoadBoardCalFactors

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Check AutoCalLoadBoard CalFactors for Edvt Content
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGONVerifyVector2Port::CheckAutoCalLoadBoardEdvt()
{
    BoolS checkBool = true;
    if(ReddragonTrace) cout << "---------------------------CheckAutoCalLoadBoardEdvt()-----------------------\n" << endl;

    if (numFreqs <1)
        return false;

    //Check for active brick only
    int p1     = 1;
    int p1pair = REDDRAGON::REDDRAGON_SUPPORT::ReturnEdvtV2PCalPair(p1);
    int p2     = 2;
    int p2pair = REDDRAGON::REDDRAGON_SUPPORT::ReturnEdvtV2PCalPair(p2);
    
    PinM pAPinM;
    PinM pBPinM;
    if (RFDIAG.GetBrickSlot((RF_BRICK)1) != -1)  //Odd Brick Present
    {
        pAPinM = GetGabPin( p1 );
        pBPinM = GetGabPin( p1pair );
    }
    else  //Even Brick must be present
    {
        pAPinM = GetGabPin( p2 );
        pBPinM = GetGabPin( p2pair );
    }    
    
    REDDRAGON_TRACE("\tPortA check ", pAPinM)
    REDDRAGON_TRACE("\tPortB check ", pBPinM)

    IF_TESTER for( int i = 0; i < numFreqs; i++ )
    {
        FloatM testFreq = msrFreqs[i];
        FloatM1D twoPortCalFactor;
        REDDRAGON_TRACE("  testFreq ",  testFreq)
        RF.ReadAutoCalLoadBoardFactors(pAPinM, pBPinM, RF_AUTOCAL_THRU_10DB, testFreq, twoPortCalFactor, UTL_VOID);
        
        //All Zeroes means it doesn't exist
        if (twoPortCalFactor[0] == 0.0 && twoPortCalFactor[2] ==0.0 && twoPortCalFactor[4] ==0.0 && twoPortCalFactor[6]==0.0)
        {
            checkBool = false;
            break;  //Kill the loop
        }
        
        if(ReddragonTrace) cout << "  S11std ( " << twoPortCalFactor[0] << ", " << twoPortCalFactor[1] << " ) " << endl;
        if(ReddragonTrace) cout << "  S21std ( " << twoPortCalFactor[2] << ", " << twoPortCalFactor[3] << " ) " << endl;
        if(ReddragonTrace) cout << "  S12std ( " << twoPortCalFactor[4] << ", " << twoPortCalFactor[4] << " ) " << endl;
        if(ReddragonTrace) cout << "  S22std ( " << twoPortCalFactor[6] << ", " << twoPortCalFactor[5] << " ) " << endl;
    } // for (int i = 0; i < numFreqs
    
    REDDRAGON_TRACE("\tisEDVT? ", checkBool)
    return checkBool;
    
} // CheckAutoCalLoadBoardEdvt


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Convert error terms from cartesian to polar form
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::ConvertToPolarForm(int msrRange, UnsignedS numFreqs)
{
    if(ReddragonTrace) cout << "---------------------------ConvertToPolarForm( " << numFreqs << ")----------------------- " << endl;

    FloatS1D complexArrayOfOne(2 * numFreqs, 0.0);  // initializes to zeros
    ArraySet(0, 2 * numFreqs - 2, 2, complexArrayOfOne, 1.0);  // creates complex array of (1,0)

    FloatS1D OnePlusGammaA(2 * numFreqs, 0.0);
    FloatS1D OneMinusGammaA(2 * numFreqs, 0.0);
    FloatS1D OnePlusGammaS(2 * numFreqs, 0.0);
    FloatS1D OneMinusGammaS(2 * numFreqs, 0.0);
    FloatS1D ZactS11(numFreqs, 0.0);
    FloatS1D ZstdS11(numFreqs, 0.0);
    FloatS1D ZactS22(numFreqs, 0.0);
    FloatS1D ZstdS22(numFreqs, 0.0);
    FloatS1D complexRatio(2 * numFreqs, 0.0);

    FloatS1D magS11Error(numFreqs, 0.0);
    FloatS1D magS21Error(numFreqs, 0.0);
    FloatS1D magS12Error(numFreqs, 0.0);
    FloatS1D magS22Error(numFreqs, 0.0);
    //FloatS1D phaseS11Error(numFreqs, 0.0);
    FloatS1D phaseS21Error(numFreqs, 0.0);
    FloatS1D phaseS12Error(numFreqs, 0.0);
    //FloatS1D phaseS22Error(numFreqs, 0.0);

    // Calculate error
    ComplexDivide(2 * numFreqs, S21act, S21std, S21error);
    ComplexDivide(2 * numFreqs, S12act, S12std, S12error);

    for( int m = 0; m < numFreqs; m++ )
    {
        magS11act[m] = (S11act[2 * m] * S11act[2 * m] + S11act[2 * m + 1] * S11act[2 * m + 1]) + 1e-21;
        phaseS11act[m] = atan2(S11act[2 * m + 1], S11act[2 * m]);
        magS21act[m] = (S21act[2 * m] * S21act[2 * m] + S21act[2 * m + 1] * S21act[2 * m + 1]) + 1e-21;
        phaseS21act[m] = atan2(S21act[2 * m + 1], S21act[2 * m]);
        magS12act[m] = (S12act[2 * m] * S12act[2 * m] + S12act[2 * m + 1] * S12act[2 * m + 1]) + 1e-21;
        phaseS12act[m] = atan2(S12act[2 * m + 1], S12act[2 * m]);
        magS22act[m] = (S22act[2 * m] * S22act[2 * m] + S22act[2 * m + 1] * S22act[2 * m + 1]) + 1e-21;
        phaseS22act[m] = atan2(S22act[2 * m + 1], S22act[2 * m]);

        magS11std[m] = (S11std[2 * m] * S11std[2 * m] + S11std[2 * m + 1] * S11std[2 * m + 1]) + 1e-21;
        phaseS11std[m] = atan2(S11std[2 * m + 1], S11std[2 * m]);
        magS21std[m] = (S21std[2 * m] * S21std[2 * m] + S21std[2 * m + 1] * S21std[2 * m + 1]) + 1e-21;
        phaseS21std[m] = atan2(S21std[2 * m + 1], S21std[2 * m]);
        magS12std[m] = (S12std[2 * m] * S12std[2 * m] + S12std[2 * m + 1] * S12std[2 * m + 1]) + 1e-21;
        phaseS12std[m] = atan2(S12std[2 * m + 1], S12std[2 * m]);
        magS22std[m] = (S22std[2 * m] * S22std[2 * m] + S22std[2 * m + 1] * S22std[2 * m + 1]) + 1e-21;
        phaseS22std[m] = atan2(S22std[2 * m + 1], S22std[2 * m]);

        // Calculate figure of merit FOM = 10*log(Zact/Zstd)
        // Where Z = (1+Gamma)/(1-Gamma)*Z0 ; Z0 = 50ohms  // All measurements are in a 50ohm system
        ZactS11[m] = ((1 + sqrt(magS11act[m])) / (1 - sqrt(magS11act[m]))) * 50.0;
        ZstdS11[m] = ((1 + sqrt(magS11std[m])) / (1 - sqrt(magS11std[m]))) * 50.0;
        magS11Error[m] = 10.0 * log10(ZactS11[m] / ZstdS11[m]);  //Figure of Merit

        ZactS22[m] = ((1 + sqrt(magS22act[m])) / (1 - sqrt(magS22act[m]))) * 50.0;
        ZstdS22[m] = ((1 + sqrt(magS22std[m])) / (1 - sqrt(magS22std[m]))) * 50.0;
        magS22Error[m] = 10.0 * log10(ZactS22[m] / ZstdS22[m]);  //Figure of Merit

        magS21Error[m] = (S21error[2 * m] * S21error[2 * m] + S21error[2 * m + 1] * S21error[2 * m + 1]) + 1e-21;
        magS12Error[m] = (S12error[2 * m] * S12error[2 * m] + S12error[2 * m + 1] * S12error[2 * m + 1]) + 1e-21;

        phaseS21Error[m] = atan2(S21error[2 * m + 1], S21error[2 * m]);
        phaseS12Error[m] = atan2(S12error[2 * m + 1], S12error[2 * m]);

    }

    ArrayLog10(numFreqs, magS11act, magS11act);
    ArrayLog10(numFreqs, magS21act, magS21act);
    ArrayLog10(numFreqs, magS12act, magS12act);
    ArrayLog10(numFreqs, magS22act, magS22act);

    ArrayScalarMultiply(numFreqs, magS11act, 10.0, magS11act);
    ArrayScalarMultiply(numFreqs, magS21act, 10.0, magS21act);
    ArrayScalarMultiply(numFreqs, magS12act, 10.0, magS12act);
    ArrayScalarMultiply(numFreqs, magS22act, 10.0, magS22act);

    ArrayLog10(numFreqs, magS11std, magS11std);
    ArrayLog10(numFreqs, magS21std, magS21std);
    ArrayLog10(numFreqs, magS12std, magS12std);
    ArrayLog10(numFreqs, magS22std, magS22std);

    ArrayScalarMultiply(numFreqs, magS11std, 10.0, magS11std);
    ArrayScalarMultiply(numFreqs, magS21std, 10.0, magS21std);
    ArrayScalarMultiply(numFreqs, magS12std, 10.0, magS12std);
    ArrayScalarMultiply(numFreqs, magS22std, 10.0, magS22std);

    ArrayLog10(numFreqs, magS21Error, magS21Error);
    ArrayLog10(numFreqs, magS12Error, magS12Error);

    ArrayScalarMultiply(numFreqs, magS21Error, 10.0, magS21Error);
    ArrayScalarMultiply(numFreqs, magS12Error, 10.0, magS12Error);

    

    if(EnableUnWrapPhase)
    {
        PhaseUnwrap(numFreqs, phaseS11act, phaseS11act);
        PhaseUnwrap(numFreqs, phaseS21act, phaseS21act);
        PhaseUnwrap(numFreqs, phaseS12act, phaseS12act);
        PhaseUnwrap(numFreqs, phaseS22act, phaseS22act);
        
        PhaseUnwrap(numFreqs, phaseS11std, phaseS11std);
        PhaseUnwrap(numFreqs, phaseS21std, phaseS21std);
        PhaseUnwrap(numFreqs, phaseS12std, phaseS12std);
        PhaseUnwrap(numFreqs, phaseS22std, phaseS22std);
    }
    
    //ArraySubtraction(numFreqs, phaseS11act, phaseS11std, phaseS11Error);
    //ArraySubtraction(numFreqs, phaseS21act, phaseS21std, phaseS21Error);
    //ArraySubtraction(numFreqs, phaseS12act, phaseS12std, phaseS12Error);
    //ArraySubtraction(numFreqs, phaseS22act, phaseS22std, phaseS22Error);

    MagS11ErrorArrayS1D[msrRange - 1] = magS11Error;
    MagS21ErrorArrayS1D[msrRange - 1] = magS21Error;
    MagS12ErrorArrayS1D[msrRange - 1] = magS12Error;
    MagS22ErrorArrayS1D[msrRange - 1] = magS22Error;

    ArrayScalarMultiply(numFreqs, phaseS21Error, 180.0 / MLIB_PI, phaseS21Error);
    ArrayScalarMultiply(numFreqs, phaseS12Error, 180.0 / MLIB_PI, phaseS12Error);

    ArrayScalarMultiply(numFreqs, phaseS11act, 180.0 / MLIB_PI, phaseS11act);
    ArrayScalarMultiply(numFreqs, phaseS21act, 180.0 / MLIB_PI, phaseS21act);
    ArrayScalarMultiply(numFreqs, phaseS12act, 180.0 / MLIB_PI, phaseS12act);
    ArrayScalarMultiply(numFreqs, phaseS22act, 180.0 / MLIB_PI, phaseS22act);
    
    ArrayScalarMultiply(numFreqs, phaseS11std, 180.0 / MLIB_PI, phaseS11std);
    ArrayScalarMultiply(numFreqs, phaseS21std, 180.0 / MLIB_PI, phaseS21std);
    ArrayScalarMultiply(numFreqs, phaseS12std, 180.0 / MLIB_PI, phaseS12std);
    ArrayScalarMultiply(numFreqs, phaseS22std, 180.0 / MLIB_PI, phaseS22std);
    
    MagS11DataArrayS1D[msrRange - 1] = magS11act;
    PhaseS11DataArrayS1D[msrRange - 1] = phaseS11act;
    MagS21DataArrayS1D[msrRange - 1] = magS21act;
    PhaseS21DataArrayS1D[msrRange - 1] = phaseS21act;
    MagS12DataArrayS1D[msrRange - 1] = magS12act;
    PhaseS12DataArrayS1D[msrRange - 1] = phaseS12act;
    MagS22DataArrayS1D[msrRange - 1] = magS22act;
    PhaseS22DataArrayS1D[msrRange - 1] = phaseS22act;
    
    //PhaseS11ErrorArray2DS1D[digOption - 1][msrRange - 1] = phaseS11Error;
    PhaseS21ErrorArrayS1D[msrRange - 1] = phaseS21Error;
    PhaseS12ErrorArrayS1D[msrRange - 1] = phaseS12Error;
    //PhaseS22ErrorArray2DS1D[digOption - 1][msrRange - 1] = phaseS22Error;
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plot mag and phase frequency response
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::PlotFrequencyResponse(PinM msrPin, PinM msrPairedPin, UnsignedS numFreqs)
{

    if(ReddragonTrace) cout << "---------------------------PlotFrequencyResponse( " << msrPin << ", " << msrPairedPin << ", " << numFreqs << ")----------------------- " << endl;

    if(EnableUnWrapPhase)
    {        

        /*PhaseUnwrap(numFreqs, phaseS11std, phaseS11std);       
        PhaseUnwrap(numFreqs, phaseS22std, phaseS22std);
        ArrayScalarMultiply(numFreqs, phaseS11std, 180.0 / MLIB_PI, phaseS11std);
        
        ArrayScalarMultiply(numFreqs, phaseS22std, 180.0 / MLIB_PI, phaseS22std);

        for( IntS msrRange = 1; msrRange <= MAX_NUM_MSR_RANGES; ++msrRange )
        {
            if(IsMsrRangeSelected[msrRange - 1] == false) continue;

             //make sure phase unwrapping gets normalized to the autocal stdandard
             for(int i = 0; i < PhaseS11DataArrayS1D[msrRange - 1].GetSize(); ++i)
             {
                if(PhaseS11DataArrayS1D[msrRange - 1][i] - phaseS11std[i] >= 300)
                    PhaseS11DataArrayS1D[msrRange - 1][i] -= 360;
                else if(PhaseS11DataArrayS1D[msrRange - 1][i] - phaseS11std[i] <= -300)
                    PhaseS11DataArrayS1D[msrRange - 1][i] += 360;
                    
                if(PhaseS21DataArrayS1D[msrRange - 1][i] - phaseS21std[i] >= 300)
                    PhaseS21DataArrayS1D[msrRange - 1][i] -= 360;
                else if(PhaseS21DataArrayS1D[msrRange - 1][i] - phaseS21std[i] <= -300)
                    PhaseS21DataArrayS1D[msrRange - 1][i] += 360;
                    
                if(PhaseS12DataArrayS1D[msrRange - 1][i] - phaseS12std[i] >= 300)
                    PhaseS12DataArrayS1D[msrRange - 1][i] -= 360;
                else if(PhaseS12DataArrayS1D[msrRange - 1][i] - phaseS12std[i] <= -300)
                    PhaseS12DataArrayS1D[msrRange - 1][i] += 360;
                    
                if(PhaseS22DataArrayS1D[msrRange - 1][i] - phaseS22std[i] >= 300)
                    PhaseS22DataArrayS1D[msrRange - 1][i] -= 360;
                else if(PhaseS22DataArrayS1D[msrRange - 1][i] - phaseS22std[i] <= -300)
                    PhaseS22DataArrayS1D[msrRange - 1][i] += 360;
             }
        } // for( msrRange
        */
        
    } // if( EnableUnWrapPhase )

    StringS magTitleStr = OverrideFreqList ? "Mag (dB) vs Freq (MHz)" : "Mag (dB) vs Freq";
    StringS phaseUnitsStr = EnableUnWrapPhase ? "Deg" : "Rad";
    StringS phaseTitleStr = OverrideFreqList ? (EnableUnWrapPhase ? "Phase (Deg) vs Freq" : "Phase (Rad) vs Freq") : (EnableUnWrapPhase ? "Phase (Deg) vs Freq (MHz)" : "Phase (Rad) vs Freq (MHz)");

    StringS phaseErrorTitleStr = "Phase (Deg) vs Freq (MHz)";

     //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S11 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompareArrayOfFloatS1D(
       MagS11DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       magS11std,                   // FloatS1D compareArray
       "S11MagCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       TesterNameString,    // Series 0 description
       "S11 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S11 Mag Meas",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXYCompareArrayOfFloatS1D(
       PhaseS11DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       phaseS11std,                   // FloatS1D compareArray
       "S11PhaseCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       phaseUnitsStr,                         // YLabel,
       TesterNameString,    // Series 0 description
       "S11 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S11 Phase Meas",              // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S11 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       MagS11ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S11MagError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag Error (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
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

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S21 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompareArrayOfFloatS1D(
       MagS21DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       magS21std,                   // FloatS1D compareArray
       "S21MagCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S21 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S21 Mag Meas",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXYCompareArrayOfFloatS1D(
       PhaseS21DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       phaseS21std,                   // FloatS1D compareArray
       "S21PhaseCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       phaseUnitsStr,                         // YLabel,
       phaseTitleStr,    // Series 0 description
       "S21 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S21 Phase Meas",              // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S21 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       MagS21ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21MagError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag Error (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S21 Mag Error",               // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S21 Phase Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       PhaseS21ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S21PhaseError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseErrorTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Deg",                 // YLabel,
       phaseErrorTitleStr,              // Series 0 description
       "S21 Phase Error",             // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S12 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompareArrayOfFloatS1D(
       MagS12DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       magS12std,                   // FloatS1D compareArray
       "S12MagCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S12 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S12 Mag Meas",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXYCompareArrayOfFloatS1D(
       PhaseS12DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       phaseS12std,                   // FloatS1D compareArray
       "S12PhaseCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       phaseUnitsStr,                         // YLabel,
       phaseTitleStr,    // Series 0 description
       "S12 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S12 Phase Meas",              // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S12 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       MagS12ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S12MagError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag Error (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S12 Mag Error",               // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S12 Phase Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       PhaseS12ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S12PhaseError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseErrorTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "Deg",                 // YLabel,
       phaseErrorTitleStr,              // Series 0 description
       "S12 Phase Error",             // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S22 Compare Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYCompareArrayOfFloatS1D(
       MagS22DataArrayS1D,          // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       magS22std,                   // FloatS1D compareArray
       "S22MagCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S22 Mag Std",                 // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S22 Mag Meas",                // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    PlotXYCompareArrayOfFloatS1D(
       PhaseS22DataArrayS1D,        // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       phaseS22std,                   // FloatS1D compareArray
       "S22PhaseCompare2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       phaseTitleStr + ", Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       phaseUnitsStr,                         // YLabel,
       TesterNameString,    // Series 0 description
       "S22 Phase Std",               // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
       "S22 Phase Meas",              // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    //  S22 Mag Error Frequency Response
    //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    PlotXYArrayOfFloatS1D(
       MagS22ErrorArrayS1D,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
       "S22MagError2PortVerifyPorts" + msrPin.GetText() + "-" + msrPairedPin.GetText(), // plotFileName,
       "Mag Error (dB) vs Freq (MHz), Ports " + msrPin.GetText() + "-" + msrPairedPin.GetText() + ", " + TesterNameString,    // plotTitle,
       "Freq MHz",                    // XLabel,
       "dB",                          // YLabel,
       magTitleStr,    // Series 0 description
       "S22 Mag Error",               // SeriesPrefix,
       "MsrRng",                      // SeriesPrefix,
       IsMsrRangeSelected,            // Dimension Selection BoolS1D,
       EnablePlotSave,                // save png file
       true,                          // Show Grid
       0                              // LinesPointsStyle, 0=line, 1=point, 2=linepoint
       );

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Datalog Error
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifyVector2Port::DatalogError(PinM msrPin, PinM msrPairedPin, int msrRange, FloatS1D msrFreqs, bool directCalPair)
{

    if(ReddragonTrace) cout << "---------------------------DatalogError( " << msrPin << ", msrRange=" << msrRange << ", " << msrFreqs << ")----------------------- " << endl;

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
    StringS         taskLimsName = "";
    StringS         taskLimsNameLowFreq = "";
    StringS         taskMultiDirect = (directCalPair) ? "" : "_Multiport";

    FloatS limitMult    = (directCalPair) ? 1.0 : 2.0; //EDVT tested derived pairs adjust to 2X direct cal verify limits  
    StringS multiportComment = (directCalPair) ? "" : "_Multiport";
    

    GetDigitizerInfoString(msrPin, msrPairedPin, digInfoString);
    int dlogPortNum = (UniqueTestIDPerPort ? (int)msrPin.GetSlotChannel()[SITE_1] : 0);
    int dlogPort2Num = (UniqueTestIDPerPort ? (int)msrPairedPin.GetSlotChannel()[SITE_1] : 0);
    int portIndex = (dlogPortNum << 5) | dlogPort2Num;
    int multiportIndex = directCalPair ? 0 : 4;
    
    for( int m = 0; m < msrFreqs.GetSize(); m++ )
    {

        FloatS limitMagMult = 1.0;
        
        if (msrFreqs[m] < 600e6)
        {
            taskLimsNameLowFreq = "_Less600MHz";
            taskLimsName = "";
        }
        else if (msrRange == 2 || msrRange ==3) //mixed ranges
        {
            taskLimsName = "_MixedMeasureRanges";
            taskLimsNameLowFreq = "";                        
        }
        else if (msrFreqs[m] >= 6.0e9)
        {
            taskLimsName = "_Greater6GHz";
            taskLimsNameLowFreq = "";
        }
        
        /*        
        if (msrRange == 2 || msrRange ==3) //mixed ranges
            limitMagMult = 2.0;     //0.25 * 2 = 0.5dB
        else if (msrFreqs[m] >= 6.0e9)
            limitMagMult = 1.4;     //0.25 * 1.4 = 0.35dB
        */

        mHzindex = static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / 1.0e6)); if(mHzindex > 8500) mHzindex = 8501;
        // MagS11Error
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 1, 0, 0, 0, 0, 0, mHzindex);
        GetTaskLimits("MagS11S22FigureOfMerit"+taskLimsName+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS11FigureOfMerit%s, %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        FloatS magS11Error = (!using_sim) ? (FloatS)(MagS11ErrorArrayS1D[msrRange - 1][m]) : (FloatS)expected;
        dlogPass &= pDatalogger->DLog(dlogTestID,
                                      msrPin,
                                      magS11Error,
                                      expected,
                                      expected + loTol,
                                      expected + hiTol,
                                      displayScaling,
                                      DLOG_UNIT_DB,
                                      commentString,
                                      numDigits,
                                      STDF_RATIO_LINEAR);
        TaskPass &= dlogPass;
                                         
        if(ExpandedDatalog == true)
        {
            FloatS magData = MagS11DataArrayS1D[msrRange - 1][m];
            FloatS magStd  = magS11std[m];
            StringS dlogMessage =         StringS("                                      MagS11Data = ") + magData.GetText() + StringS(" dB\n")
               + StringS("                                      MagS11Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage(0, dlogMessage);
        }
        
        // MagS22Error
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 2, 0, 0, 0, 0, 0, mHzindex);
        GetTaskLimits("MagS11S22FigureOfMerit"+taskLimsName+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS22FigureOfMerit%s, %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        FloatS magS22Error = (!using_sim) ? (FloatS)(MagS22ErrorArrayS1D[msrRange - 1][m]) : (FloatS)expected;
        dlogPass &= pDatalogger->DLog(dlogTestID,
                                         msrPin,
                                         magS22Error,
                                         expected,
                                         expected + loTol,
                                         expected + hiTol,
                                         displayScaling,
                                         DLOG_UNIT_DB,
                                         commentString,
                                         numDigits,
                                         STDF_RATIO_LINEAR);
        TaskPass &= dlogPass;
                                         
        if(ExpandedDatalog == true)
        {
            FloatS magData = MagS22DataArrayS1D[msrRange - 1][m];
            FloatS magStd  = magS22std[m];
            StringS dlogMessage =         StringS("                                      MagS22Data = ") + magData.GetText() + StringS(" dB\n")
               + StringS("                                      MagS22Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage(0, dlogMessage);
        }
        
        // MagS21Error
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 3, 0, 0, 0, 0, 0, mHzindex);
        if (directCalPair && (msrFreqs[m] >= 6.0e9) && (taskLimsName == "_MixedMeasureRanges")) taskLimsName+="_Greater6GHz"; //spr188105
        GetTaskLimits("MagS21S12Error"+taskLimsName+taskLimsNameLowFreq+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS21Error%s,         %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        FloatS magS21Error = (!using_sim) ? (FloatS)(MagS21ErrorArrayS1D[msrRange - 1][m]) : (FloatS)expected;
        dlogPass &= pDatalogger->DLog(dlogTestID,
                                      msrPin,
                                      magS21Error,
                                      expected,
                                      expected + loTol,
                                      expected + hiTol,
                                      displayScaling,
                                      DLOG_UNIT_DB,
                                      commentString,
                                      numDigits,
                                      STDF_RATIO_LINEAR);
        TaskPass &= dlogPass;
                                         
        if(ExpandedDatalog == true)
        {
            FloatS magData = MagS21DataArrayS1D[msrRange - 1][m];
            FloatS magStd  = magS21std[m];
            StringS dlogMessage =         StringS("                                      MagS21Data = ") + magData.GetText() + StringS(" dB\n")
               + StringS("                                      MagS21Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage(0, dlogMessage);
        }
        if(EnableUnWrapPhase)
        {
            // PhaseS21Error
            dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 4, 0, 0, 0, 0, 0, mHzindex);
            GetTaskLimits("PhaseS21S12Error"+taskLimsName+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
            IO.Print(commentString, "PhaseS21Error%s,        %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
            FloatS phaseS21Error = PhaseS21ErrorArrayS1D[msrRange - 1][m];
            
            //Phase needs to be <360
            IntS int360 = phaseS21Error / 360;
            if (using_sim)
                phaseS21Error = expected;
            else
                phaseS21Error -= int360 * 360.0;
            
            dlogPass &= pDatalogger->DLog(dlogTestID,
                                          msrPin,
                                          phaseS21Error,
                                          expected,
                                          expected + loTol,
                                          expected + hiTol,
                                          displayScaling,
                                          DLOG_UNIT_DEGREE,
                                          commentString,
                                          numDigits,
                                          STDF_RATIO_LINEAR);
             TaskPass &= dlogPass;
                                         
            //if(ExpandedDatalog == true)
            //{
            //    FloatS magData = PhaseS21ErrorArray2DS1D[digOption - 1][msrRange - 1][m];
            //    FloatS magStd  = magS21std[m];
            //    StringS dlogMessage =         StringS("                                      MagS21Data = ") + magData.GetText() + StringS(" dB\n")
            //       + StringS("                                      MagS21Std  = ") + magStd.GetText() + StringS(" dB\n");
            //    pDatalogger->DLogTestMessage(0, dlogMessage);
            //}
        } // if(EnableUnWrapPhase)
        
        // MagS12Error
        dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 5, 0, 0, 0, 0, 0, mHzindex);
        GetTaskLimits("MagS21S12Error"+taskLimsName+taskLimsNameLowFreq+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
        IO.Print(commentString, "MagS12Error%s,        %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
        FloatS magS12Error = (!using_sim) ? (FloatS)(MagS12ErrorArrayS1D[msrRange - 1][m]) : (FloatS)expected;
        dlogPass &= pDatalogger->DLog(dlogTestID,
                                      msrPin,
                                      magS12Error,
                                      expected,
                                      expected + loTol,
                                      expected + hiTol,
                                      displayScaling,
                                      DLOG_UNIT_DB,
                                      commentString,
                                      numDigits,
                                      STDF_RATIO_LINEAR);
        TaskPass &= dlogPass;
                                         
        if(ExpandedDatalog == true)
        {
            FloatS magData = MagS12DataArrayS1D[msrRange - 1][m];
            FloatS magStd  = magS12std[m];
            StringS dlogMessage =         StringS("                                      MagS12Data = ") + magData.GetText() + StringS(" dB\n")
               + StringS("                                      MagS12Std  = ") + magStd.GetText() + StringS(" dB\n");
            pDatalogger->DLogTestMessage(0, dlogMessage);
        }
        
        if(EnableUnWrapPhase)
        {
            // PhaseS12Error
            dlogTestID = GetDlogTestID(portIndex, multiportIndex + msrRange, 6, 0, 0, 0, 0, 0, mHzindex);
            GetTaskLimits("PhaseS21S12Error"+taskLimsName+taskMultiDirect, expected, loTol, hiTol, expected, loTol, hiTol);
            IO.Print(commentString, "PhaseS12Error%s,        %s, rng%i, %s, %iMHz, ", multiportComment, msrPin.GetText() + "-" + msrPairedPin.GetText(), UnsignedS(msrRange), digInfoString, UnsignedS(static_cast<unsigned int>(static_cast<int>(msrFreqs[m] / FloatS(1e6)))));
            FloatS phaseS12Error = PhaseS12ErrorArrayS1D[msrRange - 1][m];
            
            //Phase needs to be <360
            IntS int360 = phaseS12Error / 360;
            if (using_sim)
                phaseS12Error = expected;
            else
                phaseS12Error -= int360 * 360.0;
            
            dlogPass &= pDatalogger->DLog(dlogTestID,
                                          msrPin,
                                          phaseS12Error,
                                          expected,
                                          expected + loTol,
                                          expected + hiTol,
                                          displayScaling,
                                          DLOG_UNIT_DEGREE,
                                          commentString,
                                          numDigits,
                                          STDF_RATIO_LINEAR);
             TaskPass &= dlogPass;
                                         
            //if(ExpandedDatalog == true)
            //{
            //    FloatS magData = PhaseS21ErrorArray2DS1D[digOption - 1][msrRange - 1][m];
            //    FloatS magStd  = magS21std[m];
            //    StringS dlogMessage =         StringS("                                      MagS21Data = ") + magData.GetText() + StringS(" dB\n")
            //       + StringS("                                      MagS21Std  = ") + magStd.GetText() + StringS(" dB\n");
            //    pDatalogger->DLogTestMessage(0, dlogMessage);
            //}
        } // if(EnableUnWrapPhase)
    } // for each freq

    if(EnableDumpRawDataOnDlogFail && !dlogPass || EnableDumpRawDataOnDlog)
    {
        std::cout << "REDDRAGONVerifyVector2Port::DatalogError Failed Dumping Raw capture" << std::endl;
        FloatM1D dataPin;
        FloatM1D dataPairedPin;
        RF.ReadTimeDomain(msrPin, RF_DATA_RAW, dataPin, UTL_VOID);
        RF.ReadTimeDomain(msrPairedPin, RF_DATA_RAW, dataPairedPin, UTL_VOID);
        std::cout << "Raw capture : msrPin " << msrPin << " : msrPairedPin " << msrPairedPin << " : Range" << msrRange << " NumFreqs " << msrFreqs.GetSize() << std::endl;
        std::cout << "p1 Re \tp1 Im \tp2 Re \tp2 Im" << std::endl;
        for(int i=0; i < dataPin[SITE_1].GetSize()/2; ++i)
        {
            if(i % 128 == 0) std::cout << "\n" << i << "\n" << std::endl;
            std::cout << dataPin[SITE_1][i*2] << "\t\t" << dataPin[SITE_1][i*2+1] << 
            /*"\t\t" << dataPairedPin[SITE_1][i*2] << "\t\t" << dataPairedPin[SITE_1][i*2+1] <<*/ std::endl;
            
        }
        std::cout << "\nport2 \n" << std::endl;
        for(int i=0; i < dataPairedPin[SITE_1].GetSize()/2; ++i)
        {
            if(i % 128 == 0) std::cout << "\n" << i << "\n" << std::endl;
            std::cout << dataPin[SITE_1][i*2] << "\t\t" << dataPin[SITE_1][i*2+1] << std::endl;
            
        }
    }
} // REDDRAGONVerifyVector2Port::DatalogError

void REDDRAGONVerifyVector2Port::PlotXYCompareArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
   FloatS1D& compareToArray,           // FloatS1D compareArray
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesCompareToDescription,   // Series 1 description of compareToArray data. Example: standard data to compare the rest of the series to.
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim3Prefix,    // SeriesPrefix,
   const BoolS1D& IsDim3Selected,      // Dimension Selection Bool,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{

    IntS xyDataIdx;
    IntS ySize = 2; // keeps track of the number of series to plot
    IntS dim4Size = inArray[0].GetSize();

    
        

    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( dim3Option
    

    FloatS2D    compareXYdata(ySize, dim4Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[0] = title; //seriesDescription;
    XYheader[1] = seriesCompareToDescription;
    compareXYdata[0] = xData;
    compareXYdata[1] = compareToArray;
    xyDataIdx = 1;

    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;
        XYheader[++xyDataIdx] = seriesPrefix + " " + " " + seriesDim3Prefix + dim3Option.GetText();
        compareXYdata[xyDataIdx] = inArray[dim3Option - 1];
    } // for( dim3Option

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
        if(savePngBool) plotSV.DoPlot("/tmp/VrfVector2Port/plots/" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(compareXYdata, XYheader, StringS("/tmp/VrfVector2Port/") + plotFileName + PlotFileCountString + ".txt");

} // PlotXYCompare2DArrayOfFloatS1D()

void REDDRAGONVerifyVector2Port::PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& inArray,         // the 2DArray Of FloatS1D inArray is a vector < ArrayOfFloatS1D > Array2DOfFloatS1D
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   const StringS& xLabel,              // XLabel,
   const StringS& yLabel,              // YLabel,
   const StringS& seriesDescription,   // Series 0 description
   const StringS& seriesPrefix,        // SeriesPrefix,
   const StringS& seriesDim3Prefix,    // SeriesPrefix3,
   const BoolS1D& IsDim3Selected,      // Dimension3 Selection BoolS1D,
   const BoolS& savePngBool,           // save a plot in png file format
   const BoolS& showGridBool,          // Show Grid
   const IntS& plotLinesPointsStyle    // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   )
{
    /*FloatS1D temp;
    FloatS1D temp1;
    
    if(numFreqs > 41)
    {
        temp1 = xData.Slice(4, xData.GetSize() - 1);
        xData.Resize(temp1.GetSize());
        xData = temp1;
        
        for(int i = 0; i < inArray.GetSize(); ++i)
        {
            temp = inArray[i].Slice(4, inArray[i].GetSize() - 1);
            inArray[i].Resize(temp.GetSize());
            inArray[i] = temp;  
        }
    }*/

    IntS xyDataIdx = 0;
    IntS ySize = 1; // keeps track of the number of series to plot
    IntS dim4Size = inArray[0].GetSize();
    
    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;

        ++ySize;    // keeps track of the number of series to plot
    } // for( dim3Option

    FloatS2D    currentXYdata(ySize, dim4Size);  // XY plot series
    StringS1D   XYheader(ySize, "");
    XYheader[xyDataIdx] = seriesDescription;
    currentXYdata[xyDataIdx] = xData;

    for( UnsignedS dim3Option = 1; dim3Option <= inArray.GetSize(); ++dim3Option )
    {
        if(IsDim3Selected[dim3Option - 1] == false) continue;
        XYheader[++xyDataIdx] = seriesPrefix + " " + seriesDim3Prefix + dim3Option.GetText();
        currentXYdata[xyDataIdx] = inArray[dim3Option - 1];
    } // for( dim3Option

    if(EnablePlot)
    {
        GNUPlotSV   plotSV(plotFileName, title);
        if(savePngBool) plotSV.SetTerminal(true); // gnuplot will use an x11 termincal to render graphics - X11 is profiled to be ~15% faster that wxt for large arrays ( > 1M )
        else plotSV.SetPersist(true);  // Default Terminal Mode will be wxt - wxt is a better terminal with more control functions in persist mode

        plotSV.SetXLabel(xLabel);
        plotSV.SetYLabel(yLabel);
        plotSV.SetGrid(showGridBool);
        plotSV.SetLinesPointsStyle(plotLinesPointsStyle);
        plotSV.PlotXY(currentXYdata, XYheader, "", "", false, false);
        if(savePngBool) plotSV.DoPlot("/tmp/VrfVector2Port_" + plotFileName + ".png");
        else plotSV.DoPlot();
        plotSV.Close();
    } // if (EnablePlot)

    if(EnableWriteTmpPlotFiles) WriteSVArray(currentXYdata, XYheader, StringS("/tmp/VrfVector2Port_") + plotFileName + ".txt");

} // PlotXY2DArrayOfFloatS1D()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PortPairInSet - checks that the port pair is in set, returns true if in set, otherwise returns false and adds the pair to the set of port pairs
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
BoolS REDDRAGONVerifyVector2Port::PortPairInSet(PinM msrPin, PinM msrPairedPin)
{
    PortPair p1((const char *)msrPin.GetName(), (const char *)msrPairedPin.GetName());

    if(TestedPortPairSet.count(p1) > 0)
    {
        //cout << "(" << p1.first << ", " << p1.second << ") found\n" << endl;
        return true; // tested pair is found in set
    }
    else
    {
        TestedPortPairSet.insert(p1);   // insert pair to be tested
        TestedPortPairSet.insert(make_pair(p1.second, p1.first));    // insert reverse orientatio of pair to be tested
        return false;    // return false so that pair is tested
                         //cout << "(" << p1.first << ", " << p1.second << ") not found\n" << endl;
    }
} // PortPairInSet


bool REDDRAGONVerifyVector2Port::GetDigitizerInfoString(PinM msrPin, PinM msrPairedPin, StringS& digInfoString)
{
    bool rtnBool = true;
    UnsignedS       slot;
    UnsignedS       channel;
    BoolM1D         IsSysCoaxM1D;
    StringS         coaxS;
    StringS         digInfoString1;
    StringS         digInfoString2;

    if(RFDIAG.GetSetupResolved())
    {
        PinML mpins = msrPin.GetText() + "+" + msrPairedPin.GetText();  // pins for measuring with digitizer
        PinML digPins = RFDIAG.GetDIGPins(mpins);
        utl_IPinML      ipins = UTL_GetInternalPinML(digPins);
        for( utl_IPinMLIter  ipinsIter = ipins.Begin(); !ipinsIter.End(); ipinsIter++ )
        {
            // pin
            if(ipinsIter == ipins.Begin())
            {
                slot = (*ipinsIter).GetBoardSlot();
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                IO.Print(digInfoString1, "DigSlot%iCh%i%s", slot, channel, coaxS);
            }
            else // paired pin
            {
                channel = (*ipinsIter).GetBoardChannel();
                IsSysCoaxM1D = RFDIAG.GetDIGSystemCoax(msrPairedPin);
                coaxS = IsSysCoaxM1D[SITE_1][0] ? "Sys" : "Usr";
                if(slot == (*ipinsIter).GetBoardSlot()) IO.Print(digInfoString2, "Ch%i%s", channel, coaxS);
                else // digitizer channel not on same board
                    IO.Print(digInfoString2, "Slot%iCh%i%s", slot, channel, coaxS);
            }
        } // for (ipinsIter

        digInfoString = digInfoString1 + "-" + digInfoString2;
    }
    else
    {
        rtnBool = false;
    } // if( RFDIAG.GetSetupResolved())

    return( rtnBool );
} // GetDigitizerInfoString()

UDSTASK_CLASS(REDDRAGONVerifyVector2Port)


