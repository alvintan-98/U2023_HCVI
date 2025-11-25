// Copyright (C) Xcerra 2022
//               All Rights Reserved
// Author: MK
// Date: Mar 30, 2022
// File: REDDRAGONVerifySystemEvm.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONVerifySystemEvm.h"
#include "WaveCorrectorDiag.h"
#include "GNUplotSV.h"                    // for GNUPlotSV

using namespace DCV;
using namespace LTXC;
using namespace DCVAPI;
using namespace REDDRAGON;


// Used to initialize Task data
void REDDRAGONVerifySystemEvm::InitParams()
{
  // characterization parameters added here.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   AddCharParameter("SelectedGenOpt",    "0=All, Num=GenOpt", IntS(0));
   AddCharParameter("SelectedRFPort",    "0=All Port Modules (ports 1-8), Num=RF Port#", IntS(0));
   AddCharParameter("SelectedFreq",      "0=All, Value=Freq(Hz). Ex: 5.5e9", FloatS(0));
   AddCharParameter("SelectedAWG",       "0=All (SWG+KS), Num=AwgType (1=SWG, 2=KSawg)", IntS(0));
// spr190299 Averages(1 or 40) and TrackSymbolTiming (on/off) are now based on SelectedMeasureSetup:
   AddCharParameter("SelectedMeasureSetup", "0=default (all setups: 1,2,3), Num=measureSetup (1=no utp Avrging, no symbolTimingTracking; 2=40utpAvgs, no symbolTimingTracking; 3=40utpAvgs, symbolTimingTracking enabled)", IntS(0));

   AddCharParameter("SrcLevelStart",     "Min level(avg burst power in dBm) for EVM vs Level sweep", FloatS(-25.0));
   AddCharParameter("SrcLevelStop",      "Max level(avg burst power in dBm) for EVM vs Level sweep",   FloatS(0.0));
   AddCharParameter("SrcLevelStep",      "Level increments(step in dB) for EVM vs Level sweep", FloatS(5.0));
   //AddCharParameter("Averages",          "1=default (no averaging), Num=number of utp averages", IntS(1));

   //AddCharParameter("UseDot11ax160",     "true(default) = use 802.11ax 160MHz wf, false = skip task", BoolS(true));
   AddCharParameter("RunIQcal",          "true(default) = perform IQ cal on every run, false = only run IQ cal if no existing IQcalfile found", BoolS(true));
   //AddCharParameter("TrackSymbolTiming", "true = symbol timing tracking enabled, false = do not compensate for SWG power supply pulling on Fs", BoolS(false));

   AddCharParameter("SaveDemodInfo", "true = save time domain txt and demodulation png files under DemodInfoPath", BoolS(false));
   AddCharParameter("DemodInfoPath", "Folder to save demod data", StringS("/tmp/vrf_SystemEvm/"));
   AddCharParameter("REDDRAGON_AWG_PLOT_RESULTS", "Plot Results", BoolS(false));
 
}

// Hardware setup should be done here.
void REDDRAGONVerifySystemEvm::TaskSetup()
{
   REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::TaskSetup", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::TaskSetup", "EXIT");
      return;
   }

   GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 4)
   GET_CHAR_PARAM_INT( SelectedRFPort, 0, 0, 8)
   GET_CHAR_PARAM_INT( SelectedMeasureSetup, 0, 0, 3)
   GET_CHAR_PARAM_FLOAT( SelectedFreq, 0, 0, 8.5e9)

   StringS OpvarString  = "SrcLevelStart";
   if (!GetCharParameter(OpvarString, SrcLevelStart)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("SrcLevelStart = ",  SrcLevelStart)

   OpvarString  = "SrcLevelStop";
   if (!GetCharParameter(OpvarString, SrcLevelStop)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("SrcLevelStop = ",  SrcLevelStop)

   OpvarString  = "SrcLevelStep";
   if (!GetCharParameter(OpvarString, SrcLevelStep)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("SrcLevelStep = ",  SrcLevelStep)

   OpvarString  = "SelectedAWG";
   if (!GetCharParameter(OpvarString, SelectedAWG)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("SelectedAWG = ",  SelectedAWG)

//   OpvarString  = "Averages";
//   if (!GetCharParameter(OpvarString, utpAvgs)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
//   REDDRAGON_TRACE("Averages = ",  utpAvgs)
    utpAvgs = 1;

//   OpvarString  = "UseDot11ax160";
//   if (!GetCharParameter(OpvarString, UseDot11ax160)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
//   REDDRAGON_TRACE("UseDot11ax160 = ",  UseDot11ax160)
    UseDot11ax160 = true;

   OpvarString  = "RunIQcal";
   if (!GetCharParameter(OpvarString, RunIQcal)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("RunIQcal = ",  RunIQcal)

//   OpvarString  = "TrackSymbolTiming";
//   if (!GetCharParameter(OpvarString, TrackSymbolTiming)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
//   REDDRAGON_TRACE("TrackSymbolTiming = ",  TrackSymbolTiming)
    TrackSymbolTiming = false;

   OpvarString  = "SaveDemodInfo";
   if (!GetCharParameter(OpvarString, calParameters.plotEnable)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotEnable = ",  calParameters.plotEnable)

   OpvarString  = "DemodInfoPath";
   if (!GetCharParameter(OpvarString, DemodInfoPath)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("DemodInfoPath = ",  DemodInfoPath)
   if (calParameters.plotEnable) SYS.Command("mkdir "+DemodInfoPath);
   

   OpvarString  = "REDDRAGON_AWG_PLOT_RESULTS";
   if (!GetCharParameter(OpvarString, calParameters.plotResultsBool)) cout << "Internal Error: Characterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.plotResultsBool)

   REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::TaskSetup", "EXIT")
}


void REDDRAGONVerifySystemEvm::DCVTaskExecute()        // Used to execute a Task
{
   REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::DCVTaskExecute", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
      REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::DCVTaskExecute", "EXIT");
      TaskPass = false;
      return;
   }


   if (RFDIAG.GetNumAWGs() != 0)
   {

      REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

      // task start time
      StartTaskTimeTrace();

      //Set to Serial measurement mode
      PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
      pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

      pDatalogger->useRegistry(localRegistry);
      // Use generic datalogger
      StringS rfTitle = "REDDRAGONVerifySystemEvm";
      pDatalogger->DLogTestTitle(rfTitle);
   
      RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE); //need them all for ranging/modulation

      if (UseDot11ax160) REDDRAGON_AwgVerify160ax();
      //if (Use5GNR) REDDRAGON_AwgVerify5GNR(); //TBA

   }
   // mark task end time
   EndTaskTimeTrace();
   REDDRAGON_TRACE("REDDRAGONVerifySystemEvm::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifySystemEvm::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

   // restore cal mode
   pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void REDDRAGONVerifySystemEvm::UpdateCharParams()         // Used to update Char parameters
{
   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   REDDRAGON_TRACE_COUT  << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}






void REDDRAGONVerifySystemEvm::REDDRAGON_AwgVerify160ax()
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
   FloatS2D        snrArray;
   FloatS2D        levelArray;      //meas burst power 
   FloatS2D        deltaEvmArray;   //delta EVM between symbolTimingTracking on/off
   FloatS2D        diffErrorArray;  //differential level error
   StringS1D       plotLables;

   // new folder for diags urf waveforms 
   StringS urfDir("/ltx/unison/dcv/misc/waveforms/"); 
   // per spr183416
   StringS fileURF("dot11ax_11_HESU160M_active_302_total_600_250MSource_200MMsr.urf"); 
      
   if(REDDRAGONBase::IsDIGHB) 
   {
        REDDRAGON_TRACE_COUT << "DIGHB doesn't support 802.11ax_160. Skipping task.." << endl;
        return;
   }

   REDDRAGON_TRACE_COUT  << "Getting Port List" << endl;
   pCalList = pREDDRAGONCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule);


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
   VSA.DOT11.AX.SetSourceSplitMode(false);
   
   // load from urf file once, but save orig IQ files before iqCal messes them up             
   REDDRAGON_TRACE_COUT  << "Getting waveform " << urfDir+fileURF << endl;  
   mywave.LoadFromFile(waveID, urfDir+fileURF);
   if (calParameters.plotEnable) mywave.Plot(); 
   FloatM1D iOrig(mywave.iArray), qOrig(mywave.qArray);  
   
   // cal list
   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();
   TestFreqPortStructure calStruct = (*calListIter);
   
   // frequency list - way too many freqs in calStruct.FrequencyList, so let's pick some where WiFi operates
//   double freqs[] {4.9e9, 5.1e9, 5.5e9, 5.9e9, 6.3e9, 6.8e9, 7.2e9}; 
   double freqs[] {2.4e9, 3.5e9, 5.1e9, 5.5e9, 5.9e9, 6.5e9, 7.2e9}; // can't hold spec at 2.4GHz lower levels due to msr path changes - poor snr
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
   
   REDDRAGON_TRACE("numFreqs",  numFreqs)

   // rf ports loop 
   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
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
      
      // skip non-selected ports
      bool isSelectedRFPort = ( SelectedRFPort==srcPortNum );
      if( SelectedRFPort!=0  &&  !isSelectedRFPort )
      {
        cout << "Skipping Non-selected RF Port " << srcPortNum << endl;
        continue;
      }
 
      RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU; //RF_AUTOCAL_THRU_10DB;
      //Connect loadboard and get the Loadboard calfactors
      REDDRAGON_TRACE_COUT  << "Connecting Autocal Loadboard. srcPin:  " << srcPin   << "\tmsrPort: " <<  msrPin << endl;
      IF_TESTER RF.ConnectAutoCalLoadBoard(srcPin, msrPin, autocalConnect);
      TIME.Wait(0.1);
   
      // gen loop
      for (calParameters.generatorOption = 1; calParameters.generatorOption <= RFDIAG.GetNumGeneratorOptions(); ++calParameters.generatorOption)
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
                  cout << "Skipping Non-selected AWG type" << calParameters.awgType  << endl;
                  continue;
            }
            
            bool resourceValid = true;
            if (calParameters.awgType == 2)
            {
                VSA.HW.SetBasebandHardware(EXTERNAL_AWG); //KSawg
                waveID = "dot11axKS" + srcPin.GetName();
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
                waveID = "dot11axSWG" + srcPin.GetName();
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
                cout << " Warning: due to unsupported config skipping RF setup: " << "DIAG_CAL_IQ"+waveID << " for gen option" << calParameters.generatorOption << endl;
                continue;            
            }        
            
            IntS numLevels = 1 + (SrcLevelStop - SrcLevelStart)/SrcLevelStep;
            FloatS2D evmVsLevelSymbolTimingTrackingOff(numLevels, numFreqs);        
            // on DMDx measSetupNum 3 deltaEVM>3dB
            for (IntS measSetupNum = 1; measSetupNum < 4; ++measSetupNum)
            { //measSetupNum 1 means utpAvgs=1, symbolTimingTracking off; 2 means utpAvgs=40, symbolTimingTracking off; 3 means utpAvgs=40, symbolTimingTracking on

                // skip non-selected measure setup
                bool isSelectedSetup = ( SelectedMeasureSetup==measSetupNum );
                if( SelectedMeasureSetup!=0  &&  !isSelectedSetup )
                {
                      cout << "Skipping Non-selected measure setup" << measSetupNum << endl;
                      continue;
                }

                bool removeIQcalfiles;
                if (measSetupNum == 1)
                {
                    utpAvgs = 1;
                    TrackSymbolTiming = false;
                    removeIQcalfiles = RunIQcal;
                }
                else if (measSetupNum == 2)
                {
                    utpAvgs = 40;
                    TrackSymbolTiming = false;
                    removeIQcalfiles = false;
                }    
                else
                {
                    utpAvgs = 40;
                    TrackSymbolTiming = true;
                    removeIQcalfiles = false;
                } // end if (measSetupNum == 
                
                // TBD: is it sufficient to only force IQcal during measSetupNum 1? what if the user manually chooses measSetupNum via SelectedMeasureSetup param?
                if (removeIQcalfiles) DeleteIQcalfile();
            
            // rf freq loop
            for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
            {
                // next freq    
                RfFreq = msrFreqs[freqIndex];
                REDDRAGON_TRACE("Inside Freq Loop: ", RfFreq)

                // Skip non-selected frequencies
                bool isSelectedFreq = (SelectedFreq==RfFreq);
                if( SelectedFreq!=0 && !isSelectedFreq)
                {
                   cout << "Skipping Freq " << RfFreq << endl;
                   continue; 
                }
                if ( (RfFreq > RFDIAG.GetMaxSourceFrequency() ) || (RfFreq < 600_MHz) )
                { // in case of 6GHz system or someone tries to enter low RF freq..
                  REDDRAGON_TRACE_COUT << "Skipping frequency " << RfFreq << endl;
                  continue;
                } 

                    FloatS1D evmVsLevel(numLevels), snrVsLevel(numLevels);
                FloatS1D PowerErrorVsLevel(numLevels), DiffErrorVsLevel(numLevels, 0.0);
                
                // for plots 
                evmArray.Resize(numFreqs+1, numLevels);
                    snrArray.Resize(numFreqs+1, numLevels);
                levelArray.Resize(numFreqs+1, numLevels);
                    deltaEvmArray.Resize(numFreqs+1, numLevels);
                diffErrorArray.Resize(numFreqs+1, numLevels);
                plotLables.Resize(numFreqs+1);
                plotLables[0]="Level";
                plotLables[freqIndex+1] = RfFreq.GetText()+"Hz";
                
                mywave.iArray = iOrig;
                mywave.qArray = qOrig;
                
                // level loop
                    int levelIdx = 0;
                for (calParameters.sourceLevel = SrcLevelStart; calParameters.sourceLevel <= SrcLevelStop; calParameters.sourceLevel+=SrcLevelStep)
                    { // evmValues[0] = DEVM; evmValues[1] = measured avg burst power; evmValues[2] = snr                 
                      FloatS1D evmValues = REDDRAGON_DEVMTest(srcPin, msrPin, RfFreq, calParameters.sourceLevel, measSetupNum);   
                  evmVsLevel[levelIdx] = evmValues[0];
                      if (measSetupNum == 2)
                        evmVsLevelSymbolTimingTrackingOff[levelIdx][freqIndex] = evmValues[0];
                      
                  //abs level error can be quite large esp with SWG ~2-3dB
                  PowerErrorVsLevel[levelIdx] = evmValues[1] - calParameters.sourceLevel; 
                   //differentail level error
                  if (levelIdx > 0) 
                      DiffErrorVsLevel[levelIdx] = PowerErrorVsLevel[levelIdx] - PowerErrorVsLevel[levelIdx-1];

                      snrVsLevel[levelIdx] = evmValues[2];
                      
                  //--------
                  // datalog and plot
                  //--------
                  UnsignedS portNum = GetChanFromPinM(srcPin);
                      unsigned  startTestNum = (measSetupNum-1)*300000000;
                      // snr 
                      testID = startTestNum + 23000000 * calParameters.generatorOption +   1000000 * calParameters.awgType + int(RfFreq / 1e5) + levelIdx;
                      GetTaskLimits("SNR_dB", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                      IO.Print(commentString, "802.11ax 160MHz SNR(dB):                 Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", portNum, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
                      DlogBool &= pDatalogger->DLog(testID, srcPin, snrVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); //STDF_RATIO_20LOG messes up stdf                  
                  // evm 
                      testID = startTestNum + 20000000 * calParameters.generatorOption +   1000000 * calParameters.awgType + int(RfFreq / 1e5) + levelIdx;
                      if (measSetupNum > 1)
                        GetTaskLimits("EVM_dB_40utp", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                      else
                  GetTaskLimits("EVM_dB", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                      IO.Print(commentString, "802.11ax 160MHz EVM(dB):                 Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm, utpAvgs: %d, trackSymbolTiming: %d", portNum, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel, utpAvgs, TrackSymbolTiming);
                  DlogBool &= pDatalogger->DLog(testID, srcPin, evmVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); //STDF_RATIO_20LOG messes up stdf

                      // if symbolTimingTracking is enabled, dlog EVM delta from symbolTimingTracking=FALSE; else dlog burst power error
                      testID = startTestNum + 30000000 * calParameters.generatorOption   +   1000000 * calParameters.awgType +  int(RfFreq / 1e5) + levelIdx;                      
                      FloatS deltaEVM;
                      if (measSetupNum == 3 && SelectedMeasureSetup != 3)
                      {                    
                           // evmDelta with 8utpAvgs between systemTimingTracking off/on
                          deltaEVM = evmVsLevel[levelIdx] - evmVsLevelSymbolTimingTrackingOff[levelIdx][freqIndex];
                          GetTaskLimits("deltaEVM", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                          IO.Print(commentString, "802.11ax 160MHz EVM delta(dB):           Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", portNum, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
                          DlogBool &= pDatalogger->DLog(testID, srcPin, deltaEVM,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); // STDF_RATIO_10LOG messes up stdf                     
                      }
                      else
                      {
                  // burst power error from programmed
                  GetTaskLimits("LevelError", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                  IO.Print(commentString, "802.11ax 160MHz Burst Power Error(dB):   Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", portNum, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
                  DlogBool &= pDatalogger->DLog(testID, srcPin, PowerErrorVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits); // STDF_RATIO_10LOG messes up stdf
                      }
                  // diff level error: per CV drop
//                  testID = 30000000   +   1000000 * calParameters.awgType +  int(RfFreq / 1e5) + levelIdx;
//                  GetTaskLimits("DiffLevelError", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
//                  IO.Print(commentString, "Differential Linearity(dB):              Pin %d, Gen Option: %d, Carrier Freq: %.4eHz, AWG Type: %d, Level %.2fdBm", portNum, calParameters.generatorOption, FloatS(RfFreq), IntS(calParameters.awgType), calParameters.sourceLevel);
//                  DlogBool &= pDatalogger->DLog(testID, srcPin, DiffErrorVsLevel[levelIdx],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_10LOG);

                  pDatalogger->DLogTestMessage(0, "\n");
                  
                  //set plot data
                  evmArray[0][levelIdx] = calParameters.sourceLevel;
                  evmArray[freqIndex+1][levelIdx] = evmValues[0];
                      snrArray[0][levelIdx] = calParameters.sourceLevel;
                      snrArray[freqIndex+1][levelIdx] = evmValues[2];
                  levelArray[0][levelIdx] = calParameters.sourceLevel;
                  levelArray[freqIndex+1][levelIdx] = evmValues[1];
                      deltaEvmArray[0][levelIdx] = calParameters.sourceLevel;
                      deltaEvmArray[freqIndex+1][levelIdx] = deltaEVM;                      
                  diffErrorArray[0][levelIdx] = calParameters.sourceLevel;
                  diffErrorArray[freqIndex+1][levelIdx] = DiffErrorVsLevel[levelIdx];
                                    
                  levelIdx++;
                } // for SrcLevelStart..
                
                if (calParameters.plotEnable)
                {
                    VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "EVMvsLevel", RfFreq.GetText() , evmVsLevel);    
                        VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "SNRvsLevel", RfFreq.GetText() , snrVsLevel);    
                        VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "MeasuredBurstPowerErrorVsLevel", RfFreq.GetText() , PowerErrorVsLevel);    
                    VSAPlotter::PLOT.BasicLine ("EVMvsLevel"+waveID, "LinearityVsLevel", RfFreq.GetText() , DiffErrorVsLevel);                        
                }
                
                } //for freqIndex

            //-----
            // Plot
            //-----
            if (calParameters.plotResultsBool)
            { //per CV drop DifferentialLinearity for now
               IntS msrPortNum = GetChanFromPinM(msrPin);
               StringS testerName = getenv("LTX_TESTER");
    
    //               plotInfo.name = testerName + ".RD_DifferentialLinearity_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
    //               plotInfo.plotLimitString = "set yrange [-1:1];";               
    //               plotResults(plotInfo, diffErrorArray, plotLables);
    
                    if (measSetupNum == 3 && SelectedMeasureSetup != 3)
                    {
                       //measured DEVM delta between symbol timing tracking off/on (using 8utp avgs)
                       plotInfo.name = testerName + ".RD_deltaEVM_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
                       plotInfo.yLabel = "dB";
                       //plotInfo.plotLimitString = "set yrange ["+(SrcLevelStart-5).GetText() +":" +(SrcLevelStop+1).GetText()   +"];"   ;        
                       plotInfo.plotLimitString = "set yrange [-6:6];";
                       plotResults(plotInfo, deltaEvmArray, plotLables);                   
                   
                    }
                    else
                    { 
                       //measured burst power error
                       plotInfo.name = testerName + ".RD_MeasuredBurstPower_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
                       plotInfo.yLabel = "dBm";
                       plotInfo.plotLimitString = "set yrange ["+(SrcLevelStart-5).GetText() +":" +(SrcLevelStop+1).GetText()   +"];"   ;        
                       plotResults(plotInfo, levelArray, plotLables);
                    }
                          
                   //snr 
                   plotInfo.name = testerName + ".RD_SNR_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText();
                   plotInfo.yLabel = "dB";
                   plotInfo.plotLimitString = "set yrange [35:55];";
                   plotResults(plotInfo, snrArray, plotLables);
                   //evm
               plotInfo.xLabel = "SrcLevel(avg)";
               plotInfo.yLabel = "dB";
                   if (measSetupNum > 1)
                        plotInfo.plotLimitString = "set yrange [-60:-40];";
                   else
               plotInfo.plotLimitString = "set yrange [-50:-30];";

                   plotInfo.name = testerName + ".RD_EVM_srcRF" + srcPortNum.GetText() + "-msrRF" + msrPortNum.GetText() + "_Gen" + calParameters.generatorOption + "_AwgType" + UnsignedS(calParameters.awgType).GetText() + "_numUtpAvgs" + utpAvgs.GetText()+ "_symbolTimingTracking:" + TrackSymbolTiming.GetText();               
               plotResults(plotInfo, evmArray, plotLables);
            } //If plot Enable
            } //for measSetupNum
         } //For awgType
      } //for generator option

      //clean up delays, triggers, etc. 
      RF.SetTriggerDelay(msrPin, 0);       
 
      StringS1D allSetups = RFDIAG.GetSetups(); 
      REDDRAGON_TRACE_COUT << "Deleting all RF setups: " << allSetups << endl;     
      for (int idx = 0; idx < allSetups.GetSize(); idx++)
            RFDIAG.DeleteSetup(allSetups[idx]);
      
   } //For calListIter rf ports loop
   
   // All generators are tested using the first brick only. That means that the datalog shows "untested" for the second brick.
   // To prevent confusion, copy the test result to the other bricks.
   for( int brickNum = 1; brickNum <= 2; ++brickNum )
   {
      IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
      if (slotNum < 0)
         continue;
      if (DlogBool && TaskPass)
         pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
      else
         pDatalogger->DLogFailMessage((int)slotNum, 0, 0, "", "");
   }
}

FloatS1D  REDDRAGONVerifySystemEvm::REDDRAGON_DEVMTest(PinM srcPin, PinM msrPin, FloatS RfFreq,  FloatS level, IntS measSetupNum)
{   // devm env triggered loopback returns evm_dB and measured burst power and snr of the 1st burst out of the source
    // using new backgrounded wlan calc instead of VSA.DOT11.AX.OfdmDemod()
    
    FloatS1D devm_level(3,0);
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
    
    StringS setupName("DIAG_CAL_IQ" + waveID);

    // to make iqCal and PrepareSrc() use the same genOption
    if (level == SrcLevelStart) 
    {  
            FloatS awgFilter(100_MHz);
            // using diag only api for IQcal that will allow DIAG to define RF setup with getOption and pass it into IQcal
            WaveCorrectorDiag myIQcal;             
            if (calParameters.awgType == 1)
            {
                RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, RF_GEN_PER_PORT, calParameters.generatorOption);
                myIQcal.SetBasebandSource(SYSTEM_AWG);
            }
            else
            {
                RFDIAG.DefineSetup(setupName, srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);
                myIQcal.SetBasebandSource(EXTERNAL_AWG);
            }
            RFDIAG.ResolveSetup(setupName);           
            RFDIAG.SelectSetup(setupName);
            // run IQcal        
            myIQcal.ApplyCorrection(mywave.iArray, mywave.qArray, mywave.bbSampleRate, awgFilter, RfFreq, srcPin, false, waveID, setupName);
            RFDIAG.StopAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_BOTH);         
                        
            // reload wf after IQcal    TODO: figure out why this single shot is often needed here - KS not stopped after IQcal?
            PrepareSrc(srcPin, setupName, waveID, RfFreq, levelPk, mywave.iArray, mywave.qArray, mywave.bbSampleRate, awgFilter, true);
            loadRefData = true;
    } //end if level == SrcLevelStart

    
    //ALB loss
    FloatM AlbCalFact(0);
    if (!using_sim)
    {
        FloatM1D calfactorLb;
		RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU, RfFreq, calfactorLb, UTL_VOID);
		
		FloatM1D S21Cartesian(2), S21Polar(2);
		FloatM S21LogMag;
		S21Cartesian.SetValue(0, calfactorLb[2]);
		S21Cartesian.SetValue(1, calfactorLb[3]);
		S21Polar 									= CONV.CartesianToPolar(S21Cartesian);
		S21LogMag 								= CONV.MagRatioTodB(S21Polar[0]);
		AlbCalFact 							= -1*S21LogMag;			//	AlbCalFact.Print();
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
    VSA.DOT11.AX.MeasureSetup(msrPin,  msrLevel, RfFreq, loOffset, digFs, digN, utpAvgs, 900_MHz, 1_GHz, -loOffset, *msrTrigger);

    // change src level, freq, prepare wf
    PrepareSrc(srcPin, setupName, waveID, RfFreq, levelPk, mywave.iArray, mywave.qArray, mywave.bbSampleRate, 100_MHz, reloadWf, utpAvgs);
    // arm env trigger 
    VSA.DOT11.AX.StartMeasure();
    // start src wf
    RFDIAG.StartAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);

    // =============== Buffered Demodulator ===================================================
    StringS calcID(waveID);
    WlanCalc calcObj (calcID, msrPin );        // Create a calculation object for the WLAN measurement
    // =============== Set Signal Options =====================================================
    calcObj.DemodLoadReferenceData(mywave, loadRefData);    // Load the reference data 
    calcObj.SignalDescribeFromWaveform(mywave);          // Load the information about the waveform from the .urf object directly
    calcObj.SignalSetSampleRate(digFs);           // Set the sample rate of the measure    
     
    // =============== Demod Options =========================================================
    calcObj.DemodEnable(true);                             // This is enabled by default
    calcObj.DemodEnableMeasuredTimeDomainResult(true);
    if (enableTestToolPlots)
    {
        calcObj.DemodEnableEvmVsSymbolResult(true);
        calcObj.DemodEnableConstellationResult(true);       //for wlanRes.Plot();   
        calcObj.DemodEnablePilotPhaseVsSymbolResult(true);
    }
    // due to an issue related to some WDSPs starting early, for now search the whole capture for the burst   
    calcObj.DemodSetSynchronizationMode(DOT11_FREE_RUN);   // Other options: DOT11_TRIGGERED, DOT11_TRIGGERED_BURST
    calcObj.DemodSetTimingTracking(TrackSymbolTiming);
     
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
    IntS syncLoc  = wlanRes.DemodGetSyncSampleLocation()[SITE_1];

    // get raw time domain     
    FloatM1D timeDomain = wlanRes.DemodGetMeasuredTimeDomain();
    //calc burst power
    RfEnvelope   envSpec;
	envSpec.CreateFromCplxTime		(timeDomain, digFs);
	FloatM avgPwr = envSpec.GetAveragePower() + calfactorIfRf + AlbCalFact;
	//compensate avg power for duty cycle to return avg burst power
	devm_level[1] = avgPwr[SITE_1] - 10.0*MATH.Log(dutyCycle[SITE_1]); 
     
    // process freq domain for snr
    RfPowerSpectrum spectrum;// = VSA.HW.GetMeasurePowerSpectrum();
    spectrum.CreateFromCplxTime(timeDomain, digFs, 1_kHz, RfFreq);
    FloatM1D spectrumArr(spectrum.GetPowerSpectrumArray());  
	int fdSize = spectrumArr.GetSize();
    FloatM1D deadSpace(spectrumArr.Slice(1, fdSize/12) + spectrumArr.Slice(11*fdSize/12, fdSize-1));
    FloatM1D burstSlice(spectrumArr.Slice(fdSize/2-fdSize/6, fdSize/2-fdSize/12) + spectrumArr.Slice(fdSize/2+fdSize/12, fdSize/2+fdSize/6));
    FloatM deadSpacePwr(MATH.Sum(deadSpace));
    FloatM burstSlicePwr(MATH.Sum(burstSlice));
    FloatS snr_lin(burstSlicePwr[SITE_1]/deadSpacePwr[SITE_1]);
    devm_level[2] = 10.0*MATH.Log(snr_lin);   
    
	// for debug
    if (enableTestToolPlots)
    {
        // only save data for 1st and last level
        if (level== SrcLevelStart || level== SrcLevelStop)
        {   
            // timeDomain png+txt, EVM and Phase vs symbol
            SavePlot(timeDomain[SITE_1], "complexRawTimeDomain_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm_measSetup"+measSetupNum.GetText(), "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "IQsample#", "wdsp Level(V)", true);        
            FloatM1D evmVsSymbol = wlanRes.DemodGetEvmVsSymbol();
            SavePlot(evmVsSymbol[SITE_1], "DevmVsSymbol_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm_measSetup"+measSetupNum.GetText(), "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "symbol#", "EVM(%)");
            FloatM1D phaseVsSymbol = wlanRes.DemodGetPilotPhaseVsSymbol();
            SavePlot(phaseVsSymbol[SITE_1], "pilotPhaseVsSymbol_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm_measSetup"+measSetupNum.GetText(), "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "symbol#", "phase(deg)");
            // spectum
            spectrumArr =  10.0*MATH.Log(10*spectrumArr + 0.1e-12);        
            SavePlot(spectrumArr[SITE_1], "spectrum_"+waveID+RfFreq.GetText()+"_"+level.GetText()+"dBm_measSetup"+measSetupNum.GetText(), "_Src"+srcPin.GetName()+"-Msr"+msrPin.GetName(), "Freq(bin)", "dBm");
            // plots in testTool 
            wlanRes.Plot();                                     // Plots the received waveform and the EVM results in the DataAnalysis tab    
            envSpec.Plot("and_TimeDomain_Dot11"+waveID);
            VSAPlotter::PLOT.BasicLine ("RfEnvelope_and_TimeDomain_Dot11"+waveID, "timeDomain", "timeDomain" , timeDomain);          
            VSAPlotter::PLOT.BasicLine ("Spectrum"+waveID, "spectrum", "spectrum" , spectrumArr);          
        }
    } //end if 	enableTestToolPlots    
    
    return devm_level;
}

void REDDRAGONVerifySystemEvm::DeleteIQcalfile()
{   // only remove what's yours
    StringS IQcalfilepathname("/opt/ltx_nic/calfiles/WaveCorrection/IqCorr_" + waveID + "*");
    SYS.Command("rm -r "+IQcalfilepathname);
    REDDRAGON_TRACE("Deleting ", IQcalfilepathname)
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plots
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifySystemEvm::SavePlot(FloatS1D arrayToSave, StringS SeriesName, StringS pinNameS, StringS xLabel, StringS yLabel, BoolS saveTxt)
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
}//end SavePlot()

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PrepareSrc with predefined rfSetup that can include genOption
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void REDDRAGONVerifySystemEvm::PrepareSrc(PinM srcPin, StringS rfSetupName, StringS waveID, FloatS RfFreq, FloatM levelPk, FloatM1D &iArray, FloatM1D &qArray, FloatS bbSampleRate, FloatS awgFilterFreq, BoolS reloadWf, UnsignedS numLoops)
{
    RFDIAG.SelectSetup(rfSetupName);
    if (reloadWf)    
    {
        RFDIAG.DeleteWaveform(waveID);
        RFDIAG.DefineWaveform(waveID, srcPin, bbSampleRate, awgFilterFreq, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);
        //MD_MATH.NormalizeToRss(iArray, qArray); already scaled rss in IQcal
        //do not scale
        RFDIAG.LoadWaveform(waveID, iArray, qArray, false, RF_TONE_1);
    }
    RFDIAG.ConnectAWG(srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RFDIAG.SelectWaveform(waveID, srcPin, RF_MODULATION_I_Q, RF_TONE_1);
    RFDIAG.EnableModulation(srcPin);    
    RFDIAG.SetWaveformLoopCount (waveID, numLoops, RF_MODULATION_I_Q, RF_TONE_1);
    RF.SetSource(srcPin, levelPk, RfFreq, RF_PERFORMANCE_HIGH_SNR);
    RFDIAG.Prepare();
    TIME.Wait(0.003);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// IsSetupSupported check to avoid errors on unsupported Ops config (like 2 generators but only 1 connected to SWG)
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool REDDRAGONVerifySystemEvm::IsSetupSupported(PinM srcPin, StringS waveID)
{
    StringS setupName("DIAG_CAL_IQ"+waveID);           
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



UDSTASK_CLASS(REDDRAGONVerifySystemEvm)
