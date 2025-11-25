// Copyright (C) Xcerra 2023
//               All Rights Reserved
// Author: MK
// Date: May 22, 2023
// File: RFMUXVerifySystemEvm.cpp
// Description: RFMUX DCV source file
//

#include "RFMUXVerifySystemEvm.h"
#include "WaveCorrectorDiag.h"
#include "GNUplotSV.h"                    // for GNUPlotSV

using namespace DCV;
using namespace LTXC;
using namespace DCVAPI;
using namespace RFMUX;


// Used to initialize Task data
void RFMUXVerifySystemEvm::InitParams()
{
  // characterization parameters added here.
   RFMUX_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   AddCharParameter("SelectedSrcMode",   "0=All RFMUX module source modes(mux+split), 1=muxMode, 2=splitMode", IntS(0));
   AddCharParameter("SelectedGenOpt",    "0=All, Num=GenOpt", IntS(0));
   AddCharParameter("SelectedRFPort",    "0=All RFMUX Modules (ports 33-40), Num=RF Port#", IntS(0));
   AddCharParameter("SelectedFreq",      "0=All, Value=Freq(Hz). Ex: 5.5e9", FloatS(0));
   AddCharParameter("SelectedAWG",       "0=All (SWG+KS), Num=AwgType (1=SWG, 2=KSawg)", IntS(0));
   AddCharParameter("SrcLevelStart",     "Min level(avg burst power in dBm) for EVM vs Level sweep", FloatS(-15.0));
   AddCharParameter("SrcLevelStop",      "Max level(avg burst power in dBm) for EVM vs Level sweep",   FloatS(-5.0));
   AddCharParameter("SrcLevelStep",      "Level increments(step in dB) for EVM vs Level sweep", FloatS(5.0));
   AddCharParameter("Averages",          "1=default (no averaging), Num=number of utp averages", IntS(4));
   AddCharParameter("UseDot11ax160",     "true(default) = use 802.11ax 160MHz wf, false = skip task", BoolS(true));
   AddCharParameter("RunIQcal",          "true(default) = perform IQ cal on every run, false = only run IQ cal if no existing IQcalfile found", BoolS(true));
   AddCharParameter("SaveDemodInfo", "true = save time domain txt and demodulation png files under DemodInfoPath", BoolS(false));
   AddCharParameter("DemodInfoPath", "Folder to save demod data", StringS("/tmp/vrf_SystemEvm/"));
   AddCharParameter("RFMUX_AWG_PLOT_RESULTS", "Plot Results", BoolS(false)); 
}

// Hardware setup should be done here.
void RFMUXVerifySystemEvm::TaskSetup()
{
   RFMUX_TRACE("RFMUXVerifySystemEvm::TaskSetup", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      RFMUX_TRACE("RFMUXVerifySystemEvm::TaskSetup", "EXIT");
      return;
   }

   GET_CHAR_PARAM_INT( SelectedSrcMode, 0, 0, 2)
   GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 4)
   GET_CHAR_PARAM_INT( SelectedRFPort, 0, 0, 40)
   GET_CHAR_PARAM_FLOAT( SelectedFreq, 0, 0, 8.5e9)

   StringS OpvarString  = "SrcLevelStart";
   if (!GetCharParameter(OpvarString, SrcLevelStart)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("SrcLevelStart = ",  SrcLevelStart)

   OpvarString  = "SrcLevelStop";
   if (!GetCharParameter(OpvarString, SrcLevelStop)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("SrcLevelStop = ",  SrcLevelStop)

   OpvarString  = "SrcLevelStep";
   if (!GetCharParameter(OpvarString, SrcLevelStep)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("SrcLevelStep = ",  SrcLevelStep)

   OpvarString  = "SelectedAWG";
   if (!GetCharParameter(OpvarString, SelectedAWG)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("SelectedAWG = ",  SelectedAWG)

   OpvarString  = "Averages";
   if (!GetCharParameter(OpvarString, utpAvgs)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("Averages = ",  utpAvgs)

   OpvarString  = "UseDot11ax160";
   if (!GetCharParameter(OpvarString, UseDot11ax160)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("UseDot11ax160 = ",  UseDot11ax160)

   OpvarString  = "RunIQcal";
   if (!GetCharParameter(OpvarString, RunIQcal)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("RunIQcal = ",  RunIQcal)

   OpvarString  = "SaveDemodInfo";
   if (!GetCharParameter(OpvarString, calParameters.plotEnable)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("plotEnable = ",  calParameters.plotEnable)

   OpvarString  = "DemodInfoPath";
   if (!GetCharParameter(OpvarString, DemodInfoPath)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("DemodInfoPath = ",  DemodInfoPath)
   if (calParameters.plotEnable) SYS.Command("mkdir "+DemodInfoPath);
   

   OpvarString  = "RFMUX_AWG_PLOT_RESULTS";
   if (!GetCharParameter(OpvarString, calParameters.plotResultsBool)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("plotResults = ",  calParameters.plotResultsBool)

   RFMUX_TRACE("RFMUXVerifySystemEvm::TaskSetup", "EXIT")
}


void RFMUXVerifySystemEvm::DCVTaskExecute()        // Used to execute a Task
{
   RFMUX_TRACE("RFMUXVerifySystemEvm::DCVTaskExecute", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      RFMUX_TRACE("RFMUXVerifySystemEvm::DCVTaskExecute", "EXIT");
      TaskPass = false;
      return;
   }
   RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON); 
   int numAWGs = RFDIAG.GetNumAWGs();
   RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
   if (numAWGs != 0)
   {

      RFMUX_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

      // task start time
      StartTaskTimeTrace();

      //Set to Serial measurement mode
      PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
      pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

      pDatalogger->useRegistry(localRegistry);
      // Use generic datalogger
      StringS rfTitle = "RFMUXVerifySystemEvm";
      pDatalogger->DLogTestTitle(rfTitle);
   
      RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE); //need them all for ranging/modulation

      if (UseDot11ax160) RFMUX_AwgVerify160ax();
      //if (Use5GNR) REDDRAGON_AwgVerify5GNR(); //TBA

   }
   // mark task end time
   EndTaskTimeTrace();
   RFMUX_TRACE("RFMUXVerifySystemEvm::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXVerifySystemEvm::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   RFMUX_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

   // restore cal mode
   pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RFMUXVerifySystemEvm::UpdateCharParams()         // Used to update Char parameters
{
   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   RFMUX_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}






void RFMUXVerifySystemEvm::RFMUX_AwgVerify160ax()
{
   FloatS          limitTarget;
   FloatS          limitLow;
   FloatS          limitHigh;
   unsigned        testID;
   StringS         commentString = "";
   int             numDigits = 4;
   PinM            msrPin;
   PinM            srcPin;
   FloatS          RfFreq;
   BoolS           DlogBool = true;

   //for FFT Plots
   FloatS1D        plotArray;

   //For results Plots
   FloatS2D        evmArray;
   FloatS2D        levelArray;      //meas burst power 
   FloatS2D        diffErrorArray;  //differential level error
   StringS1D       plotLables;

   // new folder for diags urf waveforms 
   StringS urfDir("/ltx/unison/dcv/misc/waveforms/"); 
   // per spr183416
   StringS fileURF("dot11ax_11_HESU160M_active_302_total_600_250MSource_200MMsr.urf"); 
      
   if(RFMUXBase::IsDIGHB) 
   {
        RFMUX_TRACE_COUT << "DIGHB doesn't support 802.11ax_160. Skipping task.." << endl;
        return;
   }

   RFMUX_TRACE_COUT  << "Getting Port List" << endl;
   pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &RFMUXFunctions::MapFFFToOnePortPerRfmuxModule);

   //get out if pCalList is empty
   if (pCalList->size() < 1)
   {
        cout << " Couldn't find any RF_SOURCE_MOD ports in the FocusedFreqFile! Skipping task.. " << endl;
        return;
   } 
   
   // init
   RF.Initialize(RF_INITIALIZE_PARTIAL);
   TIME.Wait(InitializeDelay);
   
   // using diag only api for IQcal instead to allow define RF setup with getOption and pass it into IQcal   
   VSA.DOT11.AX.DisableSourceIqCorrection();
   VSA.DOT11.AX.SetSourcePowerMode(RF_POWER_PEAK);
   // load from urf file once, but save orig IQ files before iqCal messes them up             
   RFMUX_TRACE_COUT  << "Getting waveform " << urfDir+fileURF << endl;  
   mywave.LoadFromFile(waveID, urfDir+fileURF);
   if (calParameters.plotEnable) mywave.Plot(); 
   FloatM1D iOrig(mywave.iArray), qOrig(mywave.qArray);  

   // frequency list - way too many freqs in calStruct.FrequencyList, let's just do a few where WLAN operates
   double freqs[] {2.4e9, 3.5e9, 5.1e9, 5.5e9, 5.9e9, 6.5e9, 7.2e9}; 
   FloatS1D msrFreqs(freqs); 
   int numFreqs = msrFreqs.GetSize();
   // allow testing opVar SelectedFreq that's not already part of msrFreqs[]
   if (SelectedFreq!=0)
   {
        bool addSelectedFreq = true;
        for (int i = 0; i<numFreqs; i++)
        {
           if (SelectedFreq==msrFreqs[i]) 
           {
               addSelectedFreq = false;
               break; 
           } 
        }  
        if (addSelectedFreq)
        {   //append new freq to the end of the list
            numFreqs++;
            msrFreqs.Resize(numFreqs);
            msrFreqs[numFreqs-1] = SelectedFreq;
        }
        //msrFreqs.Print();
   }// end if (SelectedFreq!=0)
   
   RFMUX_TRACE("numFreqs",  numFreqs)

   // rf ports loop 
   for (RFCalPortFreqList::iterator calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {

      TestFreqPortStructure calStruct = (*calListIter);

      PinML   srcPorts = calStruct.Ports;
      UnsignedS numMsrPorts = srcPorts.GetNumPins();
      srcPin = srcPorts[0];
      PinML srcPinMl = srcPin;

      PinML msrPorts;
      msrPorts = calStruct.PairedPort;
      msrPin = msrPorts[0];
      
      IntS srcPortNum = GetChanFromPinM(srcPin);

      if(!RFMUXBase::isPortSelected(srcPortNum))
      {
           cout << "Source port " << srcPortNum << " not selected, skipping." << endl;
           continue;
      }
      
      // skip non-selected ports via opVar
      bool isSelectedRFPort = ( SelectedRFPort==srcPortNum );
      if( SelectedRFPort!=0  &&  !isSelectedRFPort )
      {
        cout << "Skipping Non-selected RF Port " << srcPortNum << endl;
        continue;
      }
 
      RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU; //RF_AUTOCAL_THRU_10DB;
      //Connect loadboard and get the Loadboard calfactors
      RFMUX_TRACE_COUT  << "Connecting Autocal Loadboard. srcPin:  " << srcPin   << "\tmsrPort: " <<  msrPin << endl;
      IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, autocalConnect);
      TIME.Wait(ALBConnectDelay);
      RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
      int numGenOptions = RFDIAG.GetNumGeneratorOptions();
      RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

      // srcMode loop (1=pme mux mode, 2=pme split mode)
      for (int srcMode = 1; srcMode < 3; srcMode++)
      {
          bool isSelectedSrcMode = ( SelectedSrcMode==srcMode );
          if( SelectedSrcMode!=0  &&  !isSelectedSrcMode )
          {
            cout << "Skipping Non-selected srcMode " << srcMode << endl;
            continue;
          } 
                  
          // gen loop
          for (calParameters.generatorOption = 1; calParameters.generatorOption <= numGenOptions; ++calParameters.generatorOption)
          {
              // skip non-selected gens
              bool isSelectedGenOpt = ( SelectedGenOpt==calParameters.generatorOption );
              if( SelectedGenOpt!=0  &&  !isSelectedGenOpt )
              {
                  cout << "Skipping Non-selected GenOpt " << calParameters.generatorOption << endl;
                  continue;
              }
    
             // AWG type loop swg=1, KS=2
             for (calParameters.awgType = 1; calParameters.awgType <= 2; ++calParameters.awgType)
             {
    
                // skip non-selected AWG type 
                bool isSelectedAWG = ( SelectedAWG==calParameters.awgType );
                if( SelectedAWG!=0  &&  !isSelectedAWG )
                {
                      cout << "Skipping Non-selected AWG type" << SelectedAWG << endl;
                      continue;
                }
                
                bool resourceValid = true;
                if (calParameters.awgType == 2)
                {
                    VSA.HW.SetBasebandHardware(EXTERNAL_AWG); //KSawg
                    waveID = "dot11axKS";
                    //check if KS is in the system
                    Core::Resource resources("AWGKS", &resourceValid);
                    if (!resourceValid)
                    {
                      cout << "Skipping KS AWG type. Keysight AWG not found" << endl;
                      continue;                
                    }                
                } 
                else 
                {
                    VSA.HW.SetBasebandHardware(SYSTEM_AWG); //swg
                    waveID = "dot11axSWG";
                    //check if SWG is in the system
                    Core::Resource resources("SWGHSB", &resourceValid);
                    if (!resourceValid)
                    {
                      cout << "Skipping SWG type. SWG not found" << endl;
                      continue;                
                    }               
          
                } //end if calParameters.awgType
                
                if (!IsSetupSupported(srcPin, waveID))
                {
                    // still possible that one SWG/KS is installed on a dual gen system, but only 1 generator is connected for modulation (Ops tester - not a supported customer config)
                    cout << " Warning: due to unsupported config skipping RF setup: " << "DIAG_CAL_IQ"+waveID+srcPin.GetName() << " for gen option" << calParameters.generatorOption << endl;
                    continue;            
                }        
                
                // rf freq loop
                for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
                {
                    // next freq    
                    RfFreq = msrFreqs[freqIndex];
                    RFMUX_TRACE("Inside Freq Loop: ", RfFreq)
    
                    // Skip non-selected frequencies
                    bool isSelectedFreq = (SelectedFreq==RfFreq);
                    if( SelectedFreq!=0 && !isSelectedFreq)
                    {
                       cout << "Skipping Freq " << RfFreq << endl;
                       continue; 
                    }
                    if (RfFreq < 600_MHz) 
                    { // in case someone tries to enter low RF freq..
                      RFMUX_TRACE_COUT << "Skipping frequency " << RfFreq << endl;
                      continue;
                    } 
    
                    IntS numLevels = 1 + (SrcLevelStop - SrcLevelStart)/SrcLevelStep;
                    FloatS1D evmVsLevel(numLevels);
                    FloatS1D PowerErrorVsLevel(numLevels), DiffErrorVsLevel(numLevels, 0.0);
                    int levelIdx = 0;
                    
                    // for plots 
                    evmArray.Resize(numFreqs+1, numLevels);
                    levelArray.Resize(numFreqs+1, numLevels);
                    diffErrorArray.Resize(numFreqs+1, numLevels);
                    plotLables.Resize(numFreqs+1);
                    plotLables[0]="Level";
                    plotLables[freqIndex+1] = RfFreq.GetText()+"Hz";
                    
                    // JK suggested to run IQcal every time by default
                    if (RunIQcal) DeleteIQcalfile();
                    mywave.iArray = iOrig;
                    mywave.qArray = qOrig;
                    
                    // level loop
                    for (calParameters.sourceLevel = SrcLevelStart; calParameters.sourceLevel <= SrcLevelStop; calParameters.sourceLevel+=SrcLevelStep)
                    { // evmValues[0] = DEVM; evmValues[1] = measured avg burst power                  
                      FloatS1D evmValues = RFMUX_DEVMTest(srcPin, msrPin, RfFreq, calParameters.sourceLevel, srcMode);   
                      evmVsLevel[levelIdx] = evmValues[0];
                      //abs level error can be quite large esp with SWG ~2-3dB
                      PowerErrorVsLevel[levelIdx] = evmValues[1] - calParameters.sourceLevel; 
                       //differentail level error
                      if (levelIdx > 0) 
                          DiffErrorVsLevel[levelIdx] = PowerErrorVsLevel[levelIdx] - PowerErrorVsLevel[levelIdx-1];
    
                      //--------
                      // datalog and plot
                      //--------
                      UnsignedS portNum = GetChanFromPinM(srcPin);
                      // evm 
                      testID =  20000000 * calParameters.generatorOption +   1000000 * calParameters.awgType + int(RfFreq / 1e5) + 100*srcMode + levelIdx;
                      GetTaskLimits("EVM_dB", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                      IO.Print(commentString, "802.11ax 160MHz EVM(dB):                 SrcMode %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", IntS(srcMode), calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
                      DlogBool &= pDatalogger->DLog(testID, srcPin, evmVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); //STDF_RATIO_20LOG messes up stdf
                      // burst power error from programmed
                      testID = 30000000 * calParameters.generatorOption   +   1000000 * calParameters.awgType +  int(RfFreq / 1e5) + 100*srcMode + levelIdx;
                      GetTaskLimits("LevelError", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                      IO.Print(commentString, "802.11ax 160MHz Burst Power Error(dB):   SrcMode %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", IntS(srcMode), calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
                      DlogBool &= pDatalogger->DLog(testID, srcPin, PowerErrorVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); // STDF_RATIO_10LOG messes up stdf
                      // diff level error: per CV drop
    //                  testID = 30000000   +   1000000 * calParameters.awgType +  int(RfFreq / 1e5) + 100*srcMode + levelIdx;
    //                  GetTaskLimits("DiffLevelError", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
    //                  IO.Print(commentString, "Differential Linearity(dB):              srcMode %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", srcMode, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
    //                  DlogBool &= pDatalogger->DLog(testID, srcPin, DiffErrorVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_10LOG);
    
                      pDatalogger->DLogTestMessage(0, "\n");
                      
                      //set plot data
                      evmArray[0][levelIdx] = calParameters.sourceLevel;
                      evmArray[freqIndex+1][levelIdx] = evmValues[0];
                      levelArray[0][levelIdx] = calParameters.sourceLevel;
                      levelArray[freqIndex+1][levelIdx] = evmValues[1];
                      diffErrorArray[0][levelIdx] = calParameters.sourceLevel;
                      diffErrorArray[freqIndex+1][levelIdx] = DiffErrorVsLevel[levelIdx];
                                        
                      levelIdx++;
                    } // for SrcLevelStart..
                    
                    if (calParameters.plotEnable)
                    {
                        VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "EVMvsLevel", RfFreq.GetText() , evmVsLevel);    
                        VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "LinearityVsLevel", RfFreq.GetText() , DiffErrorVsLevel);                        
                    }
                    
                 } //For Carrier Index
    
                //-----
                // Plot
                //-----
                if (calParameters.plotResultsBool)
                { //per CV drop DifferentialLinearity for now
                   IntS msrPortNum = GetChanFromPinM(msrPin);
                   StringS testerName = getenv("LTX_TESTER");
                   plotInfo.xLabel = "SrcLevel(avg)";
                   plotInfo.yLabel = "dB";
                   plotInfo.plotLimitString = "set yrange [-55:-35];";
    
                   plotInfo.name = testerName + "_EVM_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption +"_SrcMode" + IntS(srcMode).GetText() + "_AwgType" + UnsignedS(calParameters.awgType).GetText()+ "_" + utpAvgs.GetText()+"utpAvgs";               
                   plotResults(plotInfo, evmArray, plotLables);
    
    //               plotInfo.name = testerName + "_DifferentialLinearity_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
    //               plotInfo.plotLimitString = "set yrange [-1:1];";               
    //               plotResults(plotInfo, diffErrorArray, plotLables);
                   
                   plotInfo.name = testerName + "_MeasuredBurstPower_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_SrcMode" + IntS(srcMode).GetText() + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
                   plotInfo.yLabel = "dBm";
                   plotInfo.plotLimitString = "set yrange ["+(SrcLevelStart-5).GetText() +":" +(SrcLevelStop+1).GetText()   +"];"   ;        
                   plotResults(plotInfo, levelArray, plotLables);
    
                } //If plot Enable
             } //For awgType
          } //for generator option
      } //for srcMode option (mux/split)

      //clean up delays, triggers, etc. 
      RF.SetTriggerDelay(msrPin, 0);       
 
      StringS1D allSetups = RFDIAG.GetSetups(); 
      RFMUX_TRACE_COUT << "Deleting all RF setups: " << allSetups << endl;     
      for (int idx = 0; idx < allSetups.GetSize(); idx++)
            RFDIAG.DeleteSetup(allSetups[idx]);
      
   } //For calListIter rf ports loop
   
} //end RFMUX_AwgVerify160ax()

FloatS1D  RFMUXVerifySystemEvm::RFMUX_DEVMTest(PinM srcPin, PinM msrPin, FloatS RfFreq,  FloatS level, int srcMode)
{   // devm env triggered loopback returns evm_dB and measured burst power of the 1st burst out of the source
    // using new backgrounded wlan calc instead of VSA.DOT11.AX.OfdmDemod()
    
    FloatS1D devm_level(2,0);
    static BoolS firstRun = true;               
    BoolS enableTestToolPlots(calParameters.plotEnable), loadRefData(false);

    FloatM par = mywave.GetBaseBandPeakToAverage(); 
    FloatM levelPk = level + par;
    BoolS reloadWf(false);

    // trigger msr off the envelope: level-sensitive     
    EnvTriggerMsr triggerEnv(levelPk, 50.0e-9, -5e-6, RF_RISING_EDGE); //50ns ~ filter over 10samples   
    RfTriggerSource				*msrTrigger	= &triggerEnv;

    if (firstRun)
    {
        RfEnvelope   envSpecRef;
        int iArrSz = mywave.iArray.GetSize();
        FloatM1D iqArr(iArrSz*2);
        VP.Pick(mywave.iArray, 0, 1, iqArr, 0, 2, iArrSz);
        VP.Pick(mywave.qArray, 0, 1, iqArr, 1, 2, iArrSz);
        envSpecRef.CreateFromRealTime(iqArr, mywave.refSampleRate);
        dutyCycle = envSpecRef.GetDutyCycle();    
        firstRun = false; 
    }  
    
    StringS setupName("DIAG_CAL_IQ"+waveID+srcPin.GetName());

    // to make iqCal and PrepareSrc() use the same genOption
    if (level == SrcLevelStart) 
    {  
            RFMUX_TRACE_COUT << "Inside RFMUXVerifySystemEvm::REDDRAGON_DEVMTest() iqCal setup, freq=" << RfFreq<<", rf level=" << level << endl;     
          
            FloatS awgFilter(100_MHz); 
            // using diag only api for IQcal that will allow DIAG to define RF setup with getOption and pass it into IQcal
            WaveCorrectorDiag myIQcal;  
            
            RFMUX_TRACE_COUT << " setting WaveCorrectorDiag for awgType" << calParameters.awgType << endl;     

            if (calParameters.awgType == 1)
            {
                RF_RESOURCE_MODE rfSrcMode = RF_GEN_PER_PORT;
                if (srcMode>1)
                    rfSrcMode = RF_PORTEXP_SPLIT;
            
                RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, rfSrcMode, calParameters.generatorOption);
                myIQcal.SetBasebandSource(SYSTEM_AWG);
            }
            else
            {
                RF_RESOURCE_MODE rfSrcMode = RF_EXTERNAL;
                if (srcMode>1)
                    rfSrcMode = RF_PORTEXP_GEN_SPLIT_EXTERNAL;
                                
                RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, rfSrcMode, calParameters.generatorOption);
                myIQcal.SetBasebandSource(EXTERNAL_AWG);
            }
            RFDIAG.ResolveSetup(setupName);           
            RFDIAG.SelectSetup(setupName);
            // run IQcal     
            RFMUX_TRACE_COUT << " myIQcal.ApplyCorrection() for setup=" << setupName<< endl; 
            myIQcal.ApplyCorrection(mywave.iArray, mywave.qArray, mywave.bbSampleRate, awgFilter, RfFreq, srcPin, false, waveID, setupName);
            RFDIAG.StopAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_BOTH);  
            
            RFMUX_TRACE_COUT << " reload wf after IQcal and PrepareSrc() for setup=" << setupName<< endl;           
            // reload wf after IQcal    TODO: figure out why this single shot is often needed here - KS not stopped after IQcal?
            PrepareSrc(srcPin, setupName, waveID, RfFreq, levelPk, mywave.iArray, mywave.qArray, mywave.bbSampleRate, awgFilter, true);
            loadRefData = true;
    } //end if level == SrcLevelStart

    
    //ALB loss
    FloatM AlbCalFact(0);
    if (!using_sim)
    {
        FloatM1D calfactorLb;
		RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, RfFreq, calfactorLb, UTL_VOID);	//    calfactorLb[0].Print(); //    calfactorLb[1].Print(); //    calfactorLb[2].Print(); //    calfactorLb[3].Print();
		
		FloatM1D S21Cartesian(2), S21Polar(2);
		FloatM S21LogMag;
		S21Cartesian.SetValue(0, calfactorLb[2]);
		S21Cartesian.SetValue(1, calfactorLb[3]);
		S21Polar 									= CONV.CartesianToPolar(S21Cartesian);
		S21LogMag 								= CONV.MagRatioTodB(S21Polar[0]);
		AlbCalFact 							= -1*S21LogMag;
    }
       
    // msr setup
    FloatM  msrLevel(levelPk - AlbCalFact);
    // KS roll off is negl so incr msrRange to avoid clipping:
    if (calParameters.awgType == 2)
        msrLevel+=1;
    FloatS  loOffset = 250_MHz;
    FloatS  digFs = mywave.refSampleRate;
    UnsignedS digN = MATH.Round(mywave.GetBaseBandPeriodMax()*digFs);
    VSA.HW.SetMeasureRangingMode (RF_RANGE_HIGH_SNR); 
    // setup to capture the 1st and only burst out of RF src
    RFMUX_TRACE_COUT << " VSA.DOT11.AX.MeasureSetup() for msrPin=" << msrPin << endl;           
    VSA.DOT11.AX.MeasureSetup(msrPin,  msrLevel, RfFreq, loOffset, digFs, digN, utpAvgs, 900_MHz, 1_GHz, -loOffset, *msrTrigger);

    // change src level, freq, prepare wf
    RFMUX_TRACE_COUT << " PrepareSrc() for srcPin=" << srcPin << endl;           
    PrepareSrc(srcPin, setupName, waveID, RfFreq, levelPk, mywave.iArray, mywave.qArray, mywave.bbSampleRate, 100_MHz, reloadWf, utpAvgs);
    // arm env trigger 
    VSA.DOT11.AX.StartMeasure();
    // start src wf
    RFDIAG.StartAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);
  
   // =============== Buffered Demodulator ===================================================
    StringS calcID(waveID);
    WlanCalc calcObj(calcID, msrPin);        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(mywave, loadRefData);    // Load the reference data 
    calcObj.SignalDescribeFromWaveform(mywave);          // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetSampleRate(digFs);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnable(true);                             // This is enabled by default
    //calcObj.DemodSetDebug(true);
    calcObj.DemodEnableMeasuredTimeDomainResult(true);
    if (enableTestToolPlots)
    {
        calcObj.DemodEnableEvmVsSymbolResult(true);
        calcObj.DemodEnableConstellationResult(true);       //for wlanRes.Plot();   
        calcObj.DemodEnablePilotPhaseVsSymbolResult(true);
    }
    // due to an issue related to some WDSPs starting early, for now search the whole capture for the burst   
    calcObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);   // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
     
    FloatM1D timeDomainSim(UTL_VOID);  
    if(SYS.TesterSimulated())                               // If on a simulator use the reference time domain as the input to the demodulator
    {
        timeDomainSim = mywave.refArray;
        timeDomainSim.Resize(digN*2);                      // *2 because on a tester we are retrieving a complex measurement
    }
    RF.Wait(msrPin);
    
    // ============== Start the calculations =================================================
    VSA.DOT11.AX.StartCalcs( calcObj, RF_DATA_RAW, timeDomainSim);  // Start the calculation from the calcObj. It can have up to two calc objects
                                                                   
    // =======================================================================================
    // 
    // User code for other measurements and tasks.
    // while demod Calculations are running in the background.    
	FloatM calfactorRf, calfactorIf, calfactorIfRf; 
    RF.ReadCalFactorsRF	( msrPin, calfactorRf);
    RF.ReadCalFactorsIF	( msrPin, MATH.Abs(loOffset), calfactorIf);
    calfactorIfRf = calfactorRf + calfactorIf;     

    // ============== Retrieve the results ===================================================
    WlanResults wlanRes(calcID, msrPin);        // Create an object to retrieve and store the EVM results for the calculation object called "wlanBuffCalc".
                                                            // The result object can be created anywhere in the program after the Nr5gCalc object has been created and StartCalcs has been called.
    wlanRes.SetDataTimeOut(1_s);                             // Extend the time to wait for the results if needed. 

    // Individual EVM results
    devm_level[0] = wlanRes.DemodGetRmsEvmDb()[SITE_1];

    // get raw time domain     
    FloatM1D timeDomain = wlanRes.DemodGetMeasuredTimeDomain();
    //calc burst power
    RfEnvelope   envSpec;
	envSpec.CreateFromCplxTime		(timeDomain, digFs);
	FloatM avgPwr = envSpec.GetAveragePower() + calfactorIfRf + AlbCalFact;
	//compensate avg power for duty cycle to return avg burst power
	devm_level[1] = avgPwr[SITE_1] - 10.0*MATH.Log(dutyCycle[SITE_1]); 
     
	// for debug
    if (enableTestToolPlots)
    {
        // only save data for 1st and last level
        if (level== SrcLevelStart || level== SrcLevelStop)
        {   
            // timeDomain png+txt, EVM and Phase vs symbol
            SavePlot(timeDomain[SITE_1], "complexRawTimeDomain_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm", "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "IQsample#", "wdsp Level(V)", true);        
            FloatM1D evmVsSymbol = wlanRes.DemodGetEvmVsSymbol();
            SavePlot(evmVsSymbol[SITE_1], "DevmVsSymbol_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm", "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "symbol#", "EVM(%)");
            FloatM1D phaseVsSymbol = wlanRes.DemodGetPilotPhaseVsSymbol();
            SavePlot(phaseVsSymbol[SITE_1], "pilotPhaseVsSymbol_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm", "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "symbol#", "phase(deg)");
            // spectum
            RfPowerSpectrum spectrum;// = VSA.HW.GetMeasurePowerSpectrum();
            spectrum.CreateFromCplxTime(timeDomain, digFs, 1_kHz, RfFreq);
            FloatM1D spectrumArr(spectrum.GetPowerSpectrumArray());  
            spectrumArr =  10.0*MATH.Log(10*spectrumArr + 0.1e-12);        
            SavePlot(spectrumArr[SITE_1], "spectrum_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm", "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "Freq(bin)", "dBm");
            // plots in testTool 
            wlanRes.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab    
            envSpec.Plot("and_TimeDomain_Dot11"+waveID);
            VSAPlotter::PLOT.BasicLine ("RfEnvelope_and_TimeDomain_Dot11"+waveID, "timeDomain", "timeDomain" , timeDomain);          
        }
    } //end if 	enableTestToolPlots    
    
    return devm_level;
} //end RFMUX_DEVMTest()

void RFMUXVerifySystemEvm::DeleteIQcalfile()
{   // only remove what's yours
    StringS IQcalfilepathname("/opt/ltx_nic/calfiles/WaveCorrection/IqCorr_" + waveID + "*");
    SYS.Command("rm -r "+IQcalfilepathname);
    RFMUX_TRACE("Deleting ", IQcalfilepathname)
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plots
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXVerifySystemEvm::SavePlot(FloatS1D arrayToSave, StringS SeriesName, StringS pinNameS, StringS xLabel, StringS yLabel, BoolS saveTxt)
{
    if( calParameters.plotEnable)
    {   
        BoolS Persist_Mode = true;
        IntS mySeries = 0;
        StringS generatorString = "_GenOpt"+calParameters.generatorOption.GetText();
        //IO.Print(generatorString, "Generator%u", (UnsignedS)GeneratorID[SITE_1][0] );
        GNUPlotSV  my1stPlot("vrf160ax", SeriesName + pinNameS);
        my1stPlot.SetPersist(Persist_Mode);
        my1stPlot.SetBinaryDataFileMode(false);
        my1stPlot.PlotTimeDomain(mySeries, arrayToSave, 1.0, SeriesName, "", false); 
        my1stPlot.SetXLabel(xLabel);
        my1stPlot.SetYLabel(yLabel);
        if(1)
        {
            my1stPlot.SetTitle(SystemIdentificationString);
            my1stPlot.DoPlot(DemodInfoPath+SeriesName+generatorString+pinNameS+"_"+TesterNameString+".png"); // saves plot
        }        
        if (saveTxt)
        {
            cout << " Saving "+DemodInfoPath +SeriesName+generatorString+pinNameS+"_"+TesterNameString+".txt (takes ~10sec...)" << endl;
            my1stPlot.PlotTimeDomain(mySeries, arrayToSave, 1.0, SeriesName, DemodInfoPath+SeriesName+"_GenOpt"+generatorString+"_"+pinNameS+"_"+TesterNameString+".txt", false);   
        }
        my1stPlot.Close();

    }                            

}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PrepareSrc with predefined rfSetup that can include genOption
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RFMUXVerifySystemEvm::PrepareSrc(PinM srcPin, StringS rfSetupName, StringS waveID, FloatS RfFreq, FloatM levelPk, FloatM1D &iArray, FloatM1D &qArray, FloatS bbSampleRate, FloatS awgFilterFreq, BoolS reloadWf, UnsignedS numLoops)
{
    RFDIAG.SelectSetup(rfSetupName);
    if (reloadWf)    
    {
        RFDIAG.DeleteWaveform(waveID);
        RFDIAG.DefineWaveform(waveID, srcPin, bbSampleRate, awgFilterFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
        //MD_MATH.NormalizeToRss(iArray, qArray); already scaled rss in IQcal
        RFDIAG.LoadWaveform(waveID, iArray, qArray, false, RF_TONE_1);
    }
    RFDIAG.ConnectAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RFDIAG.SelectWaveform(waveID, srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RFDIAG.EnableModulation(srcPin);    
    RFDIAG.SetWaveformLoopCount (waveID, numLoops, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetSource(srcPin, levelPk, RfFreq, RF_PERFORMANCE_HIGH_SNR);
    RFDIAG.Prepare();
    TIME.Wait(SourceDelay);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsSetupSupported check to avoid errors on unsupported Ops config (like 2 generators but only 1 connected to SWG)
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool RFMUXVerifySystemEvm::IsSetupSupported(PinM srcPin, StringS waveID)
{
    StringS setupName("DIAG_CAL_IQ"+waveID+srcPin.GetName());           
    if (calParameters.awgType == 1)
        RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT, calParameters.generatorOption);           
    else
        RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);

    RFDIAG.ResolveSetup(setupName);
    return RFDIAG.GetSetupResolved();
}


///////////////////////
// Envelope Trigger - use my own to avoid ModDemodTrigger's ExecBeforeMeasurePrepare() property Trigger Time Offset(not yet defined in wdsp driver) 
///////////////////////
EnvTriggerMsr::EnvTriggerMsr(const FloatM &rfTriggerLevel, const FloatS &filterPeriod,
                                             const FloatM &triggerDelay, const RfTriggerEdgeMode &triggerEdge)
{
    m_rfTriggerLevel = rfTriggerLevel;
    m_filterPeriod   = filterPeriod;
    m_triggerDelay   = triggerDelay;
    m_triggerEdge    = triggerEdge;
    m_pin            = UTL_VOID;

    SetTriggerType(RF_TRIGGER_SOURCE_ENVELOPE);
}
void EnvTriggerMsr::ExecBeforeMeasurePrepare(const PinM &pin)
{ //overwrite JK's func to avoid using UTL_DSP_PR_TRIGGER_TIME_OFFSET property (not yet defined in wdsp driver)
    m_pin = pin;

    RF.ConnectTrigger(pin, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSPTriggerEventS trig = DSP_TRIGGER_RISING;
    if (m_triggerEdge == RF_FALLING_EDGE)
        trig = DSP_TRIGGER_FALLING;

    RF.SetEnvelopeTriggerLevel(pin, m_rfTriggerLevel, m_filterPeriod, trig, false);
    //RF.SetTriggerDelay(pin, DSP_TRIGGER_ENVELOPE_DETECTOR, m_triggerDelay); //multisite delay  -property Trigger Time Offset req (not yet defined in wdsp driver)
    RF.SetTriggerDelay(pin, m_triggerDelay[SITE_1]); //this API uses Trigger Delay property instead to make wdsp driver happy (takes siteless delay)
}
EnvTriggerMsr::~EnvTriggerMsr()
{
  try
  {
    Disconnect(); // Disconnect when out of scope
  }
  catch (...) //catch any thrown exception and get out
  {
    cout << " An exception occurred in ~EnvTriggerMsr() destructor! Leaving measure port connected to envelope trigger... " << endl;
    return; //prevent exception from being rethrown
  }
}
void EnvTriggerMsr::Disconnect()
{
    if (m_pin != UTL_VOID)
    {
        RF.DisconnectTrigger(m_pin, DSP_TRIGGER_ENVELOPE_DETECTOR);
    }
}



UDSTASK_CLASS(RFMUXVerifySystemEvm)
