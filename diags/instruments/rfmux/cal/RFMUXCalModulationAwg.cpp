// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: May 15, 2023
// File: RFMUXCalModulationAwg.cpp
// Description: RFMUX DCV source file

#include "RFMUXCalModulationAwg.h"
#include "RFMUXCalTestIDRegistry.h"     // for localRegistry[]
#include "GNUplotSV.h"                      // for GNUPlotSV
#include "DcvDlogControl.h"
#include "rfmux_cal_object.h"
#include "support_lib/rf/rf_math.h"
#include "dev/PinGroupFilter.h"

using namespace DCV;
using namespace RFMUX;
using namespace REDDRAGON;


void RFMUXCalModulationAwg::InitParams()
{               // Used to initialize Task data

   // characterization parameters added here.
   if (RfmuxTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   AddCharParameter("SelectedGenOpt",    "0=All, Num=GenOpt", IntS(0));
   AddCharParameter("SelectedAWGFilter", "0=All, Num=AWGFilter", IntS(0));
   AddCharParameter("SelectedFreq",      "0=All, Num=Freq", IntS(0));

   AddCharParameter("USE_RD_GAIN_CALFACTORS", " True = Only cal I/Q DC offset and reuse RD I/Q gain calfactors, False = cal gain+offset", BoolS(true));
   
   AddCharParameter("REDDRAGON_AWG_PLOT_ENABLE", "Enable plotting for RF spectrum", BoolS(false));
   AddCharParameter("REDDRAGON_AWG_PLOT_RESULTS", "Plot Results", BoolS(false));
 
   AddCharParameter("REDDRAGON_AWG_CAL_TONE", "Calibration Tone", FloatS(1e6));
   AddCharParameter("REDDRAGON_AWG_SAMPLERATE", "Awg SampleRate", FloatS(128e6));
   AddCharParameter("REDDRAGON_AWG_NUMSAMPLES", "Number of AWG Samples", IntS(128000));
   AddCharParameter("REDDRAGON_AWG_FILTER", "AWG Filter Frequency", FloatS(100e6));

   //Get Dig Parameters used for Modulation
   FCDigSettings digSettings = GetAllDigParams().awgMod_DigSettings[REDDRAGON::REDDRAGON_TOTAL_FILTER_COMBOS - 1];

   AddCharParameter("REDDRAGON_DIG_SAMPLERATE", "Digitizer Sample Rate", FloatS(digSettings.ConverterRate));
   AddCharParameter("REDDRAGON_DIG_NUMSAMPLES", "Digitizer Number of samples", UnsignedS(digSettings.Samples));
           
   StringS filterTypeString;
   DSP_FILTER_TYPE filterType = filterCombos[digSettings.FilterComboNumber - 1].dspFilterType;
    
   if (filterType == DSP_FILTER_LOW_PASS)
       filterTypeString = "LOWPASS";
   else if (filterType == DSP_FILTER_BANDPASS)
       filterTypeString = "BANDPASS";
   else
       filterTypeString = "BYPASS";
    
   AddCharParameter("REDDRAGON_DIG_FILTER_TYPE", "Digitizer Filter Type: BYPASS, LOWPASS, BANDPASS, NOISE, BANDREJECT", filterTypeString);
   
   calParameters.digDecimationRatio = digSettings.DecimationRatio;

   AddCharParameter("REDDRAGON_DIG_NUM_AVERAGES", "Digitizer Number of Averages", UnsignedS(16));
   AddCharParameter("REDDRAGON_DIG_FILTER_FREQ", "Digitizer Filter Frequency", FloatS(300e6));


}

void RFMUXCalModulationAwg::TaskSetup()
{                // Hardware setup
    RFMUX_TRACE("RFMUXCalModulationAwg::TaskSetup", "ENTER")
   
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalModulationAwg::TaskSetup", "EXIT");
        return;
    }

    GET_CHAR_PARAM_INT( SelectedGenOpt, 0, 0, 4)
    GET_CHAR_PARAM_INT( SelectedAWGFilter, 0, 0, 17)
    GET_CHAR_PARAM_INT( SelectedFreq, 0, 0, 1000)

   StringS OpvarString  = "REDDRAGON_AWG_PLOT_ENABLE";
   if (!GetCharParameter("REDDRAGON_AWG_PLOT_ENABLE", calParameters.plotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("plotEnable = ",  calParameters.plotEnable)

   OpvarString = "REDDRAGON_AWG_PLOT_RESULTS";
   if (!GetCharParameter("REDDRAGON_AWG_PLOT_RESULTS", calParameters.plotResultsBool)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("plotResults = ",  calParameters.plotResultsBool)
   
   OpvarString  = "USE_RD_GAIN_CALFACTORS";
   if (!GetCharParameter("USE_RD_GAIN_CALFACTORS", useRDgainCalfactors)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("USE_RD_GAIN_CALFACTORS = ",  useRDgainCalfactors)


   OpvarString = "REDDRAGON_AWG_CAL_TONE";
   if (!GetCharParameter(OpvarString, calParameters.awgTone)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_AWG_CAL_TONE = ",  calParameters.awgTone)

   OpvarString = "REDDRAGON_AWG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.awgSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_AWG_SAMPLERATE = ",  calParameters.awgSampleRate)

   OpvarString = "REDDRAGON_AWG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.awgNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_AWG_NUMSAMPLES = ",  calParameters.awgNumSamples)

   OpvarString = "REDDRAGON_AWG_FILTER";
   if (!GetCharParameter(OpvarString, calParameters.awgFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_AWG_FILTER = ",  calParameters.awgFilter)

//Digitizer
   OpvarString = "REDDRAGON_DIG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.digSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_DIG_SAMPLERATE = ",  calParameters.digSampleRate)

   OpvarString = "REDDRAGON_DIG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.digNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_DIG_NUMSAMPLES = ",  calParameters.digNumSamples)


   OpvarString = "REDDRAGON_DIG_NUM_AVERAGES";
   if (!GetCharParameter(OpvarString, calParameters.digNumAverages)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_DIG_NUM_AVERAGES = ",  calParameters.digNumAverages)

   OpvarString = "REDDRAGON_DIG_FILTER_TYPE";
   if (!GetCharParameter(OpvarString, calParameters.hbFilterTypeS)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   if (calParameters.hbFilterTypeS == "BANDPASS") // DIGHB
     calParameters.hbFilterType =  DSP_FILTER_BANDPASS;
   else if (calParameters.hbFilterTypeS == "LOWPASS")
     calParameters.hbFilterType =  DSP_FILTER_LOW_PASS;
   else // WDSP
     calParameters.hbFilterType =  DSP_FILTER_BYPASS;
   RFMUX_TRACE("REDDRAGON_DIG_FILTER_TYPE = ",  calParameters.hbFilterTypeS)

   OpvarString = "REDDRAGON_DIG_FILTER_FREQ";
   if (!GetCharParameter(OpvarString, calParameters.hbFilterFreq)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RFMUX_TRACE("REDDRAGON_DIG_FILTER_FREQ = ",  calParameters.hbFilterFreq)

   cout << "ExpandedDatalog=" << ExpandedDatalog << endl;

   // Open the AutoCalLoadBoard for use if it is not open
   RFMUX_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
   if (AutoCalLbStatus != RF_AUTOCAL_OK)
   {
      RFMUX_TRACE("OpenAutoCalLoadBoard", "")
      AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
      RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
   }
   if (AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("Reddragon Modulation Auto Cal Loadboard Not Open");

   RF.Initialize(RF_INITIALIZE_PARTIAL);

   RFMUX_TRACE("RFMUXCalModulationAwg::TaskSetup", "EXIT")
}

void RFMUXCalModulationAwg::DCVTaskExecute() {        // Used to execute a Task
   RFMUX_TRACE("RFMUXCalModulationAwg::DCVTaskExecute", "ENTER")

    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalModulationAwg::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }
    
    //----------------------------------------------------------
    // Not needed - redundant from above - commented out for now
    //----------------------------------------------------------
   // SPR139307: REDDRAGON diagnostics must fail if the AutoLoadBoard fails it's Open API - REDDRAGON Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
   //if (TaskSetupPassed == false) return;
   // task start time
   StartTaskTimeTrace();
   

   //Set to Serial measurement mode
   PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
   pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

   // Use generic datalogger
   DlogBool = true;
   StringS rfTitle = "RFMUXCalModulationAwg";
   pDatalogger->useRegistry(RFMUXCalRegistry);
   pDatalogger->DLogTestTitle(rfTitle);


   RFMUX_TRACE_COUT << "Entering AWG Mod Calibration" << endl;
   REDDRAGON_AwgCalibration();


   // restore cal mode
   pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

   //mark task end time
   EndTaskTimeTrace();

   RFMUX_TRACE("RFMUXCalModulationAwg::DCVTaskExecute", "EXIT")
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXCalModulationAwg::TaskCleanup(bool /*is_reset*/) { // Cleanup hardware setup
   RFMUX_TRACE("RFMUXCalModulationAwg::TaskCleanup", "ENTER")

   //skip if setup failed unless Continue on Fail is true or in simulator mode
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
       RFMUX_TRACE("RFMUXCalModulationAwg::TaskCleanup", "EXIT");
       return;
   }
    
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   RF.Initialize();
   IF_TESTER TIME.Wait(InitializeDelay);

   // restore cal mode
   pRFMUXCalObj->LoadEngineeringCalMode(PreviousCalMode);

   RFMUX_TRACE("RFMUXCalModulationAwg::TaskCleanup", "EXIT")
}

void RFMUXCalModulationAwg::UpdateCharParams()
{         // Used to update Char parameters

}


//-------------------------------------------------------------------------------------------------------------------------------------------------------
//                  AWG gain and offset calibration
//                  maximize carrier and sideband suppression
//-------------------------------------------------------------------------------------------------------------------------------------------------------

void RFMUXCalModulationAwg::REDDRAGON_AwgCalibration()
{
   RFMUX_TRACE_COUT << "Entering REDDRAGON_AwgCalibration" << endl;

   BoolS generator1 = false;
   BoolS generator2 = false;
   BoolS generator3 = false;
   BoolS generator4 = false;


   FloatS1D awgFilterArray(3);
   awgFilterArray[0] = 10e6;
   awgFilterArray[1] = 50e6;
   awgFilterArray[2] = 100e6;

   int numPlots = 4;
   FloatS2D iOffsetArray;
   FloatS2D qOffsetArray;
   FloatS2D iGainArray;
   FloatS2D qGainArray;
   StringS1D plotLables;
   plotLables.Resize(numPlots);
   plotLables[0] = "Frequency";
   plotLables[1] = "10 Mhz AWG  Filter";
   plotLables[2] = "50 Mhz AWG  Filter";
   plotLables[3] = "100 Mhz AWG  Filter";

   FloatS      limitHighGain = 0.75;  //Adjusted after ALC_OFF change for default modulation behavior
   FloatS      limitLowGain  = 0.25;  //Adjusted
   FloatS      limitTargetGain = 0.5;
   FloatS      limitHighOffset = 0.01;
   FloatS      limitLowOffset = -0.01;
   FloatS      limitTargetOffset = 0;
   FloatS      Start;
   FloatS      Stop;
   FloatS      Step;
   StringS     commentString;
   IntS        testID = 0;

//   int filterIndex = 1;

   RFMUX_TRACE_COUT << "RF_NOMINAL_CAL_FACTOR_ALL." << endl;
   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);


   //--------------
   // Get Port List
   //--------------

   RFMUX_TRACE_COUT << "GetPortList." << endl;
   // TBD: do we really need to cal every rfmux port here?
   pCalList = pRFMUXCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP, 
                                            &RFMUXFunctions::MapFFFRemoveNonRFMUXPorts);
   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();
   UnsignedS numPinSets = pCalList->size();
   bool testRuns = numPinSets > 0;
   RFMUX_TRACE_COUT << "pCalList->size()=" << numPinSets << endl;
   //-----------
   // Loop Ports
   //-----------
   RFMUX_TRACE_COUT << endl;
   RFMUX_TRACE_COUT << "//-----------" << endl;
   RFMUX_TRACE_COUT << "// Loop Ports" << endl;
   RFMUX_TRACE_COUT << "//-----------" << endl << endl;;

   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {
      //Only do first port
      //if (calListIter != pCalList->begin()) continue;   // TODO: make a FFFmap function to do this

      TestFreqPortStructure calStruct = (*calListIter);

      calParameters.srcPin = calStruct.Ports[0];
      calParameters.msrPin = calStruct.PairedPort[0];
      RFMUX_TRACE_COUT << "srcPort: " << calParameters.srcPin << "\tmsrPort: " << calParameters.msrPin << endl;
      
      //int srcPinNum = RFFunctions::getChanFromPinM(calParameters.srcPin);
      int srcPinNum = GetChanFromPinM(calParameters.srcPin);
      if(!RFMUXBase::isPortSelected(srcPinNum)) {
        cout << "Pin " << srcPinNum << " not selected, skipping" << endl;
        continue;
      }
            
      // ALB mode
      RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU_10DB; //RF_AUTOCAL_THRU;


      //--------------------------------------------------
      //Connect loadboard and get the Loadboard calfactors
      //--------------------------------------------------
      RFMUX_TRACE_COUT << endl;
      RFMUX_TRACE_COUT << "//------------------" << endl;
      RFMUX_TRACE_COUT << "// Connect loadboard" << endl;
      RFMUX_TRACE_COUT << "//------------------" << endl << endl;;

      RFMUX_TRACE_COUT << "Connecting Autocal Loadboard. srcPin:  " << calParameters.srcPin   << "\tmsrPort: " <<  calParameters.msrPin << endl;
      if (!using_sim)
      { // TODO needed because previous call to RF.OpenAutoCalLoadBoard() sets AutoCalLbStatus to sim value RF_AUTOCAL_OK thus skip property call that sets internals
            RF.ConnectAutoCalLoadBoard(calParameters.srcPin, calParameters.msrPin, autocalConnect);
            TIME.Wait(ALBConnectDelay);
      }   
      //frequency list
      FloatM1D msrFreqsM1D = calStruct.FrequencyList;
      int numFreqs = msrFreqsM1D.GetSize();

      iOffsetArray.Resize(numPlots, numFreqs);
      qOffsetArray.Resize(numPlots, numFreqs);
      iGainArray.Resize(numPlots, numFreqs);
      qGainArray.Resize(numPlots, numFreqs);


      //-----------------------
      // Loop Generator Options
      //-----------------------
      RFMUX_TRACE_COUT << endl;
      RFMUX_TRACE_COUT << "//-----------------------" << endl;
      RFMUX_TRACE_COUT << "// Loop Generator Options" << endl;
      RFMUX_TRACE_COUT << "//-----------------------" << endl << endl;;


      calParameters.generatorOption = 1;
      RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
      UnsignedS numGenOptions = RFDIAG.GetNumGeneratorOptions();
      RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
      for (calParameters.generatorOption = 1; calParameters.generatorOption <= numGenOptions; ++calParameters.generatorOption)
      {

          RFMUX_TRACE_COUT << "Generator Option: " << calParameters.generatorOption << endl;

          // skip non-selected ports
          bool isSelectedGenOpt = ( SelectedGenOpt==calParameters.generatorOption );
          if( SelectedGenOpt!=0  &&  !isSelectedGenOpt )
          {
              cout << "Skipping Non-slected GenOpt " << calParameters.generatorOption << endl;
              continue;
          }

          //----------------------
          // Loop AWG Type to find
          //----------------------
          RFMUX_TRACE_COUT << endl;
          RFMUX_TRACE_COUT << "//--------------" << endl;
          RFMUX_TRACE_COUT << "// Loop AWG Type" << endl;
          RFMUX_TRACE_COUT << "//--------------" << endl << endl;;

          for (calParameters.awgType = AWGHSB_TYPE; calParameters.awgType <= AWGKS_TYPE; ++calParameters.awgType)
          {
            RFMUX_TRACE_VAL( calParameters.awgType)

            // handle external AWG
            if (calParameters.awgType == AWGHSB_TYPE) 
            {
                // AWGHSB_TYPE
                RFMUX_TRACE_COUT << "RFDIAG.DefineSetup(AWG_Setup_CW, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_DEFAULT_MODE, " << calParameters.generatorOption << ");" << endl;
                RFDIAG.DefineSetup("AWG_Setup_CW", calParameters.srcPin, RF_SOURCE_MOD, RF_DEFAULT_MODE, calParameters.generatorOption);
            }
            else 
            {
                // AWGKS_TYPE
                RFMUX_TRACE_COUT << "RFDIAG.DefineSetup(AWG_Setup_CW, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_EXTERNAL, " << calParameters.generatorOption << ");" << endl;
                RFDIAG.DefineSetup("AWG_Setup_CW", calParameters.srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);
            }

            //----------------------------------------------------
            // Resolve Setup: Only Pass the AWG Type that Resolves
            //----------------------------------------------------
            RFMUX_TRACE_COUT << "RF.ResolveSetup(AWG_Setup_CW);" << endl;
            RF.ResolveSetup("AWG_Setup_CW");
            if (!RFDIAG.GetSetupResolved()) 
            {
                RFMUX_TRACE_COUT << "Setup Did Not Resolve - ie...AWG Type " << calParameters.awgType << " was not found" << endl;
                continue;
            }

            RFMUX_TRACE_COUT << "SelectSetup: AWG_Setup_CW." << endl;
            RF.SelectSetup("AWG_Setup_CW");

            //------------------
            // Loop AWG Filters
            //------------------
            RFMUX_TRACE_COUT << endl;
            RFMUX_TRACE_COUT << "//-----------------" << endl;
            RFMUX_TRACE_COUT << "// Loop AWG Filters" << endl;
            RFMUX_TRACE_COUT << "//-----------------" << endl << endl;;

            // detrmine number of AWG Filters .
            int numFilters = 0;
            if (calParameters.awgType  == AWGHSB_TYPE) 
                numFilters = 3; //3 filters for AWGHSB
            else if (calParameters.awgType  == AWGKS_TYPE) 
                numFilters = 1; //only 1 filter for AWGKS
            else 
                numFilters = 3; //3 filters for AWGhsb

            RFMUX_TRACE_VAL(numFilters)
            FloatS filter_gain_offset = 0;
            for ( int filterIndex = 0; filterIndex < numFilters; filterIndex = filterIndex + 1)
            {
               calParameters.awgFilter = awgFilterArray[filterIndex];
               RFMUX_TRACE_COUT << "Awg filter: " << calParameters.awgFilter  << endl;

               // skip non-selected ports
               bool isSelectedAWGFilter = ( SelectedAWGFilter==filterIndex+1 );
               if( SelectedAWGFilter!=0  &&  !isSelectedAWGFilter )
               {
                  cout << "Skipping Non-slected AWG Filter " << filterIndex+1 << endl;
                  continue;
               }

               //---------------
               // Loop Frequency
               //---------------
               RFMUX_TRACE_COUT << endl;
               RFMUX_TRACE_COUT << "//---------------" << endl;
               RFMUX_TRACE_COUT << "// Loop Frequency" << endl;
               RFMUX_TRACE_COUT << "//---------------" << endl << endl;;

               for (int freqIndex = 0; freqIndex < msrFreqsM1D.GetSize(); ++freqIndex)
               {
                  calParameters.srcFreq = msrFreqsM1D[SITE_1][freqIndex];
                  RFMUX_TRACE_COUT << endl << "Inside Frequency Loop. Freq: " << calParameters.srcFreq << endl;

                  // Skip non-selected frequencies
                  bool isSelectedFreq = (SelectedFreq==freqIndex+1);
                  if( SelectedFreq!=0 && !isSelectedFreq)
                  {
                     cout << "Skipping Freq " << (freqIndex+1) << endl;
                     continue; 
                  }
                  
                  if((RFMUXBase::IsDIGHB) && (calParameters.srcFreq < REDDRAGON_DIGHB_MIN_FC8_FREQ)) 
                  {
                    RFMUX_TRACE_COUT << "Skipping frequencies below 600MHz for AWG Modulation when using DIGHB" << endl;
                    continue;
                  }

                  //Limit to  test frequencies within range
                  //if ((calParameters.srcFreq < 600e6) || (calParameters.srcFreq > 10e9)) // TODO: make a part of the FFFmap function to do this
                  //{
                  //   cout << "Reddragon Modulation Cal. RF Frequency Outside of Range, 600Mhz to 10Ghz: " << calParameters.srcFreq  << "Hz." << endl;
                  //   continue;
                  //}
                  
                  if(calParameters.srcFreq < REDDRAGON_MIN_MODULATION_FREQ)
                  {
                    RFMUX_TRACE_COUT << "Skipping frequencies below min supportted modulation ferquency" << endl;
                    continue;
                  }

                  Updatefiltercombo_Mod(calParameters.srcFreq);
                  GetSrcMsrParameters(calParameters.srcFreq);
                  PinM rdRefPin =  MapPMEpinToRDrefPinXseries(calParameters.srcPin);
                  RFGeneratorM1D generatorID = RFDIAG.GetGeneratorID(rdRefPin);

                  RFMUX_TRACE_COUT << "calParameters.srcFreq: " <<  calParameters.srcFreq  << "\tPath: " <<   calParameters.sourcePath    << "\tSource Level: " <<  calParameters.sourceLevel   << "\tMeasure Level: " << calParameters.msrLevel << endl;

                  // skip calibrating all other filters other than the first filter or first frequency
                  if ((filterIndex == 0) || (SelectedAWGFilter != 0) || ((filterIndex == 1) && ((isSelectedFreq) || (freqIndex == 0))))
                  {
                    //Set Default calfactors
                    calFactors.awgLevel = 0.5;
                    calFactors.iOffset = 0.0;
                    calFactors.qOffset = 0.0;
                    calFactors.iGainImbalance =   calFactors.awgLevel;
                    calFactors.qGainImbalance =   calFactors.awgLevel;
                    calFactors.phaseError = 0.0;
                    
                    BoolS usePredictMethod = false;   //forces iteration
                    BoolS lsbTarget = true;   //used by the gain iteration method when enabled the iterator will look for minimal lsb and best image supression
                    
                    if (!useRDgainCalfactors)
                    {
                        //*********************************************************************************************************************************
                        //
                        //        This section finds the best Image suppression ratio of IGain and QGain by
                        //        modifing IGain and using and iterative method to find the best ratio of IGain/QGain
                        //        The section runs the IGain Iteraator again but uses a predictor to find the best IGain
                        //        Because we are in IQ modulation mode Both I and Q contribute to the gain, so our IGain is ovestated by a
                        //        factor of 2.This gain needs to be split between The I and Q channels combined with the ratio gain from
                        //        the first step above.
                        //
                        //*********************************************************************************************************************************
    
                        Start = 0.48;
                        Stop = 0.65;  //Adj after ALC_OFF for modulation default
                        Step = .001;
                        RFMUX_TRACE_COUT << "Calling I Gain Iter" << endl;
                        calFactors.iGainImbalance = AWGIterator(Start,  Stop,  Step, IGAIN, usePredictMethod, lsbTarget, &calFactors, calParameters);
    
                        Start = calFactors.iGainImbalance -  .002;
                        Stop = 0.65; //Adj after ALC_OFF for modulation default
                        Step = .00025;
                        RFMUX_TRACE_COUT << "Calling I Gain Iter" << endl;
                        calFactors.iGainImbalance = AWGIterator(Start,  Stop,  Step, IGAIN, usePredictMethod, lsbTarget, &calFactors, calParameters);
    
                        //----------------------------------------------
                        //Loop predicted method. Gets successively better
                        //----------------------------------------------
                        RFMUX_TRACE_COUT << endl;
                        RFMUX_TRACE_COUT << "//----------------------" << endl;
                        RFMUX_TRACE_COUT << "// Loop predicted method" << endl;
                        RFMUX_TRACE_COUT << "//----------------------" << endl << endl;;
    
                        for (int i = 0; i < 5; ++i)
                        {
                           FloatS iGainOriginal = calFactors.iGainImbalance;
                           FloatS bestRatio = calFactors.iGainImbalance / calFactors.qGainImbalance;  //Best supression Ratio. Not used but this needs to be the same as the final ratio this ratio needs to be conserved
                           usePredictMethod = true;
                           lsbTarget = false;
                           Start = calFactors.iGainImbalance;
                           RFMUX_TRACE_COUT << "Calling I Gain Iter" << endl;
                           calFactors.iGainImbalance = AWGIterator(Start,  Stop,  Step,  IGAIN, usePredictMethod, lsbTarget, &calFactors, calParameters);
                           //********************************************************************************************************************
                           //iGain is overcompensated because qGain is to low.
                           //must reduce Igain and increase qGain Proportionally.
                           FloatS gainCorrection = ((calFactors.iGainImbalance / iGainOriginal) - 1) / 2 + 1;
                           RFMUX_TRACE_COUT  << "\toriginalGain: " << iGainOriginal << "\tiGain: " << calFactors.iGainImbalance << "\tGainCorrection: " << gainCorrection << endl;
                           RFMUX_TRACE_COUT << "Before Gain Correction. iGainImbalance: " << calFactors.iGainImbalance << "\tqGainImbalance: " << calFactors.qGainImbalance << endl;
                           calFactors.iGainImbalance = iGainOriginal * gainCorrection;
                           calFactors.qGainImbalance = calFactors.qGainImbalance * gainCorrection;
                           RFMUX_TRACE_COUT << "After Gain Correction . Best Ratio: " <<  bestRatio << "\tNew Ratio: " << calFactors.iGainImbalance / calFactors.qGainImbalance << "\tiGainImbalance: " << calFactors.iGainImbalance << "\tqGainImbalance: " << calFactors.qGainImbalance << endl;
                           //***********************************************************************************************************************
    
                        }
                    }
                    else
                    {
                        calFactors.iGainImbalance = GetRDawgModulationCalfactorGainI((UnsignedS)generatorID[SITE_1][0], filterIndex + 1, calParameters.awgType, calParameters.srcFreq);
                        calFactors.qGainImbalance = GetRDawgModulationCalfactorGainQ((UnsignedS)generatorID[SITE_1][0], filterIndex + 1, calParameters.awgType, calParameters.srcFreq);
                    } // end if useRDgainCalfactors
                    
                    
                    if ((filterIndex == 1) && (SelectedAWGFilter == 0) && (freqIndex == 0)) 
                    {
                      filter_gain_offset = iGainArray[1][0] - calFactors.iGainImbalance;                  
                    }
                    else if ((filterIndex == 1) && (SelectedAWGFilter == 0) && (isSelectedFreq)) {
                      filter_gain_offset = iGainArray[1][SelectedFreq - 1] - calFactors.iGainImbalance; 
                    }

                    //--------
                    // Datalog
                    //--------
                    RFMUX_TRACE_COUT << endl;
                    RFMUX_TRACE_COUT << "//--------" << endl;
                    RFMUX_TRACE_COUT << "// Datalog" << endl;
                    RFMUX_TRACE_COUT << "//--------" << endl << endl;;

                    RFMUX_TRACE_COUT << "GeneratorID: " << generatorID[SITE_1][0] << endl;

                    // iGainImbalance
                    testID =  30000000 +   1000000 * (filterIndex + 1) + int(calParameters.srcFreq / 1e5) + int(calParameters.awgTone / 1e6);
                    IO.Print(commentString, "AWG Mod Cal I GainImb: Carrier Freq %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, %.2eHz, GEN Option: %d, AWG Type: %d", calParameters.srcFreq, FloatS(calParameters.awgTone),  (IntS)(filterIndex + 1), FloatS(calParameters.awgFilter), (UnsignedS)generatorID[SITE_1][0], (UnsignedS)calParameters.awgType);
                    DlogBool &= pDatalogger->DLog(testID, calParameters.srcPin,  calFactors.iGainImbalance,  limitTargetGain,  limitLowGain,  limitHighGain, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);

                    // qGainImbalance
                    testID =  40000000 +   1000000 * (filterIndex + 1) + int(calParameters.srcFreq / 1e5) + int(calParameters.awgTone / 1e6);
                    IO.Print(commentString, "AWG Mod Cal Q GainImb: Carrier Freq %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, %.2eHz, GEN Option: %d, AWG Type: %d", calParameters.srcFreq, FloatS(calParameters.awgTone), (IntS)(filterIndex + 1), FloatS(calParameters.awgFilter), (UnsignedS)generatorID[SITE_1][0], (UnsignedS)calParameters.awgType);
                    DlogBool &= pDatalogger->DLog(testID, calParameters.srcPin,  calFactors.qGainImbalance,  limitTargetGain,  limitLowGain,  limitHighGain, DLOG_SCALE_NONE,  DLOG_UNIT_NONE,  commentString, 8);


                    // iOffset
                    Step = 0.001;
                    Start = -0.010;
                    Stop = +0.010;
                    calFactors.iOffset = AWGIterator(Start,  Stop,  Step, IOFFSET, usePredictMethod, lsbTarget, &calFactors, calParameters);
                    testID =  10000000 +   1000000 * (filterIndex + 1) + int(calParameters.srcFreq / 1e5) + int(calParameters.awgTone / 1e6);
                    IO.Print(commentString, "AWG Mod Cal IOffset:   Carrier Freq %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, %.2eHz, GEN Option: %d, AWG Type: %d", calParameters.srcFreq, FloatS(calParameters.awgTone),  (IntS)(filterIndex + 1), FloatS(calParameters.awgFilter), (UnsignedS)generatorID[SITE_1][0], (UnsignedS)calParameters.awgType);
                    DlogBool &= pDatalogger->DLog(testID, calParameters.srcPin,  calFactors.iOffset,  limitTargetOffset,  limitLowOffset,  limitHighOffset, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, 8);

                    // qOffset
                    calFactors.qOffset = AWGIterator(Start,  Stop,  Step, QOFFSET, usePredictMethod, lsbTarget, &calFactors, calParameters);
                    testID =  20000000 +   1000000 * (filterIndex + 1) + int(calParameters.srcFreq / 1e5) + int(calParameters.awgTone / 1e6);
                    IO.Print(commentString, "AWG Mod Cal QOffset:   Carrier Freq %.4eHz, AWG Tone: %.4eHz, AWG Filter: %d, %.2eHz, GEN Option: %d, AWG Type: %d", calParameters.srcFreq, FloatS(calParameters.awgTone),  (IntS)(filterIndex + 1), FloatS(calParameters.awgFilter), (UnsignedS)generatorID[SITE_1][0], (UnsignedS)calParameters.awgType);
                    DlogBool &= pDatalogger->DLog(testID, calParameters.srcPin,  calFactors.qOffset,  limitTargetOffset,  limitLowOffset,  limitHighOffset, DLOG_SCALE_NONE,  DLOG_UNIT_VOLT,  commentString, 8);

                    pDatalogger->DLogTestMessage(0, "\n");
                  
                  }


                  //----------------
                  // Save Calfactors
                  //----------------
                  RFMUX_TRACE_COUT << endl;
                  RFMUX_TRACE_COUT << "//----------------" << endl;
                  RFMUX_TRACE_COUT << "// Save Calfactors" << endl;
                  RFMUX_TRACE_COUT << "//----------------" << endl << endl;;

                  //interleve all of the calfactors in one array
                  double calArray[5];
                  calArray[0] = calParameters.awgTone;
                  if ((filterIndex == 0) || (SelectedAWGFilter != 0))
                  {
                    calArray[1] = calFactors.iOffset;
                    calArray[2] = calFactors.qOffset;
                    calArray[3] = calFactors.iGainImbalance;
                    calArray[4] = calFactors.qGainImbalance;
                  }
                  else 
                  {
                    calArray[1] = iOffsetArray[1][freqIndex];
                    calArray[2] = qOffsetArray[1][freqIndex];
                    calArray[3] = iGainArray[1][freqIndex] - filter_gain_offset;
                    calArray[4] = qGainArray[1][freqIndex] - filter_gain_offset;
                  }
                  if (RfmuxTrace) 
                      for (int n = 0; n < 5; ++n) 
                          cout << "CalFactorArray n: " << n  << "\tCalFactor: " <<  calArray[n] << endl;

                  // Saving 
                  int portNum = GetChanFromPinM(calParameters.srcPin);
                  RFMUX_TRACE_COUT << "Saving calFactors. srcPort: " << calParameters.srcPin << "\tGenerator: " << (UnsignedS)generatorID[SITE_1][0] << "\tFilter: " << filterIndex   << "\tRFfreq: " << calParameters.srcFreq << endl;
                  RFMUX_TRACE_COUT << "CalFactor Keys. Port: " << portNum  << "\tGenerator: " << (UnsignedS)generatorID[SITE_1][0] << "\tAwg Filter: " << filterIndex + 1 << "\tAwg Type: " << calParameters.awgType  << endl;
                  RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)RFMUX_AWG_MODULATION;

                  pRFMUXCalObj->Set(factorTypeS, portNum, (UnsignedS)generatorID[SITE_1][0], filterIndex + 1, calParameters.awgType, 0, 0, 0, 0, calParameters.srcFreq, calArray);

                  //--------------
                  //Save plot data
                  //--------------

                  iOffsetArray[0][freqIndex] = calParameters.srcFreq;
                  qOffsetArray[0][freqIndex] = calParameters.srcFreq;
                  iGainArray[0][freqIndex] = calParameters.srcFreq;
                  qGainArray[0][freqIndex] = calParameters.srcFreq;

                  if ((filterIndex == 0) || (SelectedAWGFilter != 0)) 
                  {
                    iOffsetArray[filterIndex + 1][freqIndex] = calFactors.iOffset;
                    qOffsetArray[filterIndex + 1][freqIndex] = calFactors.qOffset;
                    iGainArray[filterIndex + 1][freqIndex] = calFactors.iGainImbalance;
                    qGainArray[filterIndex + 1][freqIndex] = calFactors.qGainImbalance;
                  }
                  else 
                  {
                    iOffsetArray[filterIndex + 1][freqIndex] = iOffsetArray[1][freqIndex];
                    qOffsetArray[filterIndex + 1][freqIndex] = qOffsetArray[1][freqIndex];
                    iGainArray[filterIndex + 1][freqIndex] = iGainArray[1][freqIndex] - filter_gain_offset;
                    qGainArray[filterIndex + 1][freqIndex] = qGainArray[1][freqIndex] - filter_gain_offset;
                  }

               } //for calParameters.srcFreq
            } //for filter index.


            //-----
            // Plot
            //-----

            if (calParameters.plotResultsBool)
            {
               StringS testerName = getenv("LTX_TESTER");
               plotInfo.xLabel = "Frequency";
               plotInfo.yLabel = "Volts";
               plotInfo.plotLimitString = "set yrange [-0.005:0.005];";

               plotInfo.name = testerName + "_RDMod_Cal_IOffset_Tone:" + CONV.FloatToString(calParameters.awgTone) + "_GenOption_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, iOffsetArray, plotLables);

               plotInfo.name = testerName + "_RDMod_Cal_QOffset_Tone:"  + CONV.FloatToString(calParameters.awgTone) + "_GenOption_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType ;
               plotResults(plotInfo, qOffsetArray, plotLables);

               plotInfo.yLabel = "Volts";
               plotInfo.plotLimitString = "set yrange [0.25:0.7];";
               plotInfo.name = testerName + "_RDMod_Cal_IGain_Tone:" + CONV.FloatToString(calParameters.awgTone) + "_GenOption_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, iGainArray, plotLables);

               plotInfo.name = testerName + "_RDMod_Cal_QGain_Tone:" + CONV.FloatToString(calParameters.awgTone) + "_GenOption_" + calParameters.generatorOption + "_Awg Option_" + calParameters.awgType;
               plotResults(plotInfo, qGainArray, plotLables);
            }//if plot results
         } // For awgType
      } //For Generator ID
   } //for callist iter

   // All generators are tested using the first brick only. That means that the datalog shows "untested" for the second brick.
   // To prevent confusion, copy the test result to the other bricks.
   for( int brickNum = 1; brickNum <= 2; ++brickNum )
   {
      RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);   
      IntS slotNum = RFDIAG.GetBrickSlot((RF_BRICK)brickNum);
      RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);   
      if (slotNum < 0)
         continue;
      if(testRuns) {
          if (DlogBool)
             pDatalogger->DLogPassMessage((int)slotNum, 0, 0, "", "");
          else
             pDatalogger->DLogFailMessage((int)slotNum, 0, 0, "", "");
      }
   }
} //REDDRAGON_AwgCalibration


FloatS RFMUXCalModulationAwg::AWGIterator(FloatS Start, FloatS Stop, FloatS Step, IterType Type, BoolS usePredictMethod, BoolS lsbTarget, structCalFactor *calFactors, structCalParameters calParameters)
{

   RFMUX_TRACE_COUT << "Entering AWGIterator :" <<  Type << endl;
   BoolS overRange;
   FloatS bestIter(0);
   FloatS errorVal;
   FloatS bestError(100);
   StringS plotText;
   IntS noImproveCount = 0;
   FloatM1D freqArray(calParameters.digNumSamples / 2 + 1);
   FloatM1D powerArray(calParameters.digNumSamples / 2 + 1);
   FloatM1D simData(calParameters.digNumSamples / 2 + 1);
   // ALB mode
   RFAutoCalConnectModeS autocalConnect = RF_AUTOCAL_THRU_10DB; //RF_AUTOCAL_THRU;


   int usbBin = RFMUXFunctions::BinNumberReal(calParameters.loOffset + calParameters.awgTone, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int carrierBin = RFMUXFunctions::BinNumberReal(calParameters.loOffset, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int lsbBin = RFMUXFunctions::BinNumberReal(calParameters.loOffset - calParameters.awgTone, calParameters.digSampleRate/calParameters.digDecimationRatio, calParameters.digNumSamples);
   int refBin = carrierBin;
   RFMUX_TRACE_VAL(usbBin)
   RFMUX_TRACE_VAL(carrierBin)
   RFMUX_TRACE_VAL(lsbBin)
   RFMUX_TRACE_VAL(refBin)
   
   FloatM1D LB_CalFactors(13);
   FloatM1D LBSimData(13, 0.1); // in sim ReadAutoCalLoadBoardFactors returns cal factors values of 0.0

   RF.ReadAutoCalLoadBoardFactors(calParameters.srcPin, calParameters.msrPin, autocalConnect, calParameters.srcFreq, LB_CalFactors, LBSimData);
   FloatS carrierLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));
   RF.ReadAutoCalLoadBoardFactors(calParameters.srcPin, calParameters.msrPin, autocalConnect, calParameters.srcFreq + calParameters.awgTone, LB_CalFactors, LBSimData);
   FloatS usbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));
   RF.ReadAutoCalLoadBoardFactors(calParameters.srcPin, calParameters.msrPin, autocalConnect, calParameters.srcFreq - calParameters.awgTone, LB_CalFactors, LBSimData);
   FloatS lsbLBLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));
   RFMUX_TRACE_COUT << "LSB LB Loss: " << lsbLBLoss  << "\tCarrier LB Loss: " << carrierLBLoss  << "\tUSB LB Loss: " << usbLBLoss << endl;


   //-----------------------
   // Reference  Measurement 
   //-----------------------
   RFMUX_TRACE_COUT << endl;
   RFMUX_TRACE_COUT << "//-----------------------" << endl;
   RFMUX_TRACE_COUT << "// Reference  Measurement" << endl;
   RFMUX_TRACE_COUT << "//-----------------------" << endl << endl;;

    // handle external AWG
    if (calParameters.awgType == AWGHSB_TYPE) 
    {
        // AWGHSB_TYPE
        RFMUX_TRACE_COUT << "RFDIAG.DefineSetup(AWG_Setup_CW, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_DEFAULT_MODE, " << calParameters.generatorOption << ");" << endl;
        RFDIAG.DefineSetup("AWG_Setup_CW", calParameters.srcPin, RF_SOURCE_MOD, RF_DEFAULT_MODE, calParameters.generatorOption);
    }
    else 
    {
        // AWGKS_TYPE
        RFMUX_TRACE_COUT << "RFDIAG.DefineSetup(AWG_Setup_CW, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_EXTERNAL, " << calParameters.generatorOption << ");" << endl;
        RFDIAG.DefineSetup("AWG_Setup_CW", calParameters.srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);
    }


   FloatS refFrequency;
   FloatS refLBLoss;
   switch (Type)
   {
   case IGAIN:
      refFrequency = calParameters.srcFreq;        refBin = usbBin;       refLBLoss = lsbLBLoss;     break;
   case QGAIN:
      refFrequency = calParameters.srcFreq;        refBin = lsbBin;       refLBLoss = usbLBLoss;     break;
   case IOFFSET:
      refFrequency = calParameters.srcFreq;        refBin = carrierBin;   refLBLoss = carrierLBLoss; break;
   case QOFFSET:
      refFrequency = calParameters.srcFreq;        refBin = carrierBin;   refLBLoss = carrierLBLoss; break;
   } //Switch
    
   RFMUX_TRACE_COUT << "RF.DefineSetup(AWG_Setup_CW, " << calParameters.msrPin << ", RF_MEASURE, RF_EXTERNAL);"  << endl;
   RF.DefineSetup("AWG_Setup_CW", calParameters.msrPin, RF_MEASURE, RF_EXTERNAL);

   RFMUX_TRACE_COUT << "Resolve Setup. AWG_Setup_CW" << endl;
   RF.ResolveSetup("AWG_Setup_CW");

   if (RFDIAG.GetSetupResolved() == false)
   {
      cout << "Setup not Resolved" << endl;
      return (0);
   }

   RFMUX_TRACE_COUT << "SelectSetup: AWG_Setup_CW." << endl;
   RF.SelectSetup("AWG_Setup_CW");

   RFMUX_TRACE_COUT << "srcPin: " << calParameters.srcPin << "\tSet Source. Ref Level: " << calParameters.sourceLevel << "\tSource Ref Freq: " << refFrequency << endl;
   RFDIAG.SetSource(calParameters.srcPin, calParameters.sourcePath, calParameters.sourceLevel, refFrequency);

   RFMUX_TRACE_COUT << "SetDigitizer. msrPin: " <<  calParameters.msrPin << endl;
   RF.SetDigitizer(calParameters.msrPin, 
                   calParameters.digSampleRate, 
                   calParameters.digDecimationRatio, 
                   calParameters.digNumSamples, 
                   calParameters.hbFilterType, 
                   calParameters.hbFilterFreq, 
                   RFPrecisionS(RF_HIGH_PRECISION), 
                   calParameters.digNumAverages, 
                   RFAverageModeS(RF_AVERAGE_UTP), 
                   UnsignedS(1), 
                   BoolS(false), 
                   BoolS(false), 
                   BoolS(false));


   RFMUX_TRACE_COUT << "SetMeasureUser. msrPin: " <<  calParameters.msrPin << "\tSet Measure path: " << calParameters.msrPath << endl;
   RFDIAG.SetMeasureUser( calParameters.msrPin, 
                          calParameters.msrPath, 
                          RF_INCIDENT, 
                          calParameters.msrLevel, 
                          refFrequency, 
                          calParameters.loOffset, 
                          calParameters.portFilterType, 
                          calParameters.portFilterFreq, 
                          calParameters.diplexerFreq);

   RFMUX_TRACE_COUT << "RF.Prepare();"  << endl;
   RF.Prepare();
   IF_TESTER TIME.Wait(SourceDelay); //Give source and measure setups time to settle

   if (RfmuxTrace) DumpModCalParameters();

   RFMUX_TRACE_COUT << "Start Measure" << endl;
   RF.StartMeasure(calParameters.msrPin);

   RFMUX_TRACE_COUT << endl;
   RFMUX_TRACE_COUT << "//------------------------------------------" << endl;
   RFMUX_TRACE_COUT << "// Reference  Measurement - Read Freq Domain" << endl;
   RFMUX_TRACE_COUT << "//------------------------------------------" << endl << endl;

   // debug
   FloatM2D time_domain; 
   RF.ReadTimeDomain (calParameters.msrPin, RF_DATA_RAW, time_domain, UTL_VOID);
   RFMUX_TRACE_VAL( time_domain)
   StringS cmtS = StringS("Reference"); ReadTimeAndFreqDomainAndPlot( ExpandedDatalog && (SelectedFreq!=0) , calParameters.msrPin, cmtS);

   RFMUX_TRACE_COUT << "ReadFrequencyDomain. Pin: " <<  calParameters.msrPin << endl;
   RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
   RFMUX_TRACE_VAL( freqArray)

   RFMUX_TRACE_COUT << "Check OverRange. Pin: " <<  calParameters.msrPin << endl;
   overRange = CheckOverRange(calParameters.msrPin);
   if (overRange) TaskPass &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Digitizer Over Range.", "");


   FloatS refPower = freqArray[SITE_1][carrierBin];
   IF_SIM refPower = 0.0;
   RFMUX_TRACE_COUT << endl << "Ref Freq: " << refFrequency << "\tRef Power: " << refPower <<  endl << endl;

   RF.DeleteSetup("AWG_Setup_CW");


   if (calParameters.plotEnable)
   {
      StringS plotName = " Reddragon AWG Cal.Reference Measurement. Source Freq: " + CONV.FloatToString(refFrequency);
      plotData(freqArray, calParameters.digSampleRate/calParameters.digDecimationRatio, plotName);
   }

   //-----------------------------
   // Setup For the Iteration Loop
   //-----------------------------
   RFMUX_TRACE_COUT << endl;
   RFMUX_TRACE_COUT << "//-----------------------------" << endl;
   RFMUX_TRACE_COUT << "// Setup For the Iteration Loop" << endl;
   RFMUX_TRACE_COUT << "//-----------------------------" << endl << endl;;

   //external AWG
   if (calParameters.awgType == AWGHSB_TYPE) 
   {
       // AWGHSB_TYPE
       RFMUX_TRACE_COUT << "RFDIAG.DefineSetup( AWG_Setup_Mod, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_DEFAULT_MODE ," << calParameters.generatorOption<< ");" << endl;
       RFDIAG.DefineSetup("AWG_Setup_Mod", calParameters.srcPin, RF_SOURCE_MOD, RF_DEFAULT_MODE, calParameters.generatorOption);
   }
   else 
   {
       // AWGKS_TYPE
       RFMUX_TRACE_COUT << "RFDIAG.DefineSetup( AWG_Setup_Mod, " << calParameters.srcPin << ", RF_SOURCE_MOD, RF_EXTERNAL, " << calParameters.generatorOption << ");" << endl;
       RFDIAG.DefineSetup("AWG_Setup_Mod", calParameters.srcPin, RF_SOURCE_MOD, RF_EXTERNAL, calParameters.generatorOption);
   }

   RFMUX_TRACE_COUT << "RF.DefineSetup(AWG_Setup_CW, " << calParameters.msrPin << ", RF_MEASURE, RF_EXTERNAL);"  << endl;
   RF.DefineSetup("AWG_Setup_Mod", calParameters.msrPin, RF_MEASURE, RF_EXTERNAL);

   RFMUX_TRACE_COUT << "Resolve Setup." << endl;
   RF.ResolveSetup("AWG_Setup_Mod");

   if (RFDIAG.GetSetupResolved() == false)
   {
      cout << "Setup not Resolved" << endl;
      return (0);
   }

   RFMUX_TRACE_COUT << "Select Setup." << endl;
   RF.SelectSetup("AWG_Setup_Mod");

   // Disconnect AWG
   RF_TONE rfToneMode =  RF_TONE_1;
   RFMUX_TRACE_COUT << "DisconnectAWG" << endl;
   RF.DisconnectAWG(calParameters.srcPin, RF_MODULATION_I_Q, rfToneMode);


   //TODO Should numPoints be a char parameter? start +  numPoints * step should not push us past best suppression
   IntS numPoints = 6;
   FloatS1D offsetArray(numPoints);
   FloatS1D carrierSuppressArray(numPoints);

   // Create Waveform  
   FloatM1D iatM1D = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.awgTone, MATH.Rad(0.0));
   FloatM1D qatM1D = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.awgTone, MATH.Rad(90.0));
   NormalizeToRss(iatM1D, qatM1D);
   RFMUX_TRACE_COUT << "Tone: " << calParameters.awgTone << "\tI WaveForm max: " << MATH.Max(iatM1D) << "\tI WaveForm min: " << MATH.Min(iatM1D) << "\tQ WaveForm max: " << MATH.Max(qatM1D) << "\tQ WaveForm min: " << MATH.Min(qatM1D) << endl;

   // set Digitizer
   RFMUX_TRACE_COUT << "Setup The Digitizer." << endl;
   RF.SetDigitizer( calParameters.msrPin, 
                    calParameters.digSampleRate, 
                    calParameters.digDecimationRatio, 
                    calParameters.digNumSamples, 
                    calParameters.hbFilterType, 
                    calParameters.hbFilterFreq, 
                    RFPrecisionS(RF_HIGH_PRECISION), 
                    calParameters.digNumAverages, 
                    RFAverageModeS(RF_AVERAGE_UTP), 
                    UnsignedS(1), 
                    BoolS(false), 
                    BoolS(false), 
                    BoolS(false));

      // Set Measure
   RFMUX_TRACE_COUT << "Setup The Measure." << endl;
   RFDIAG.SetMeasureUser( calParameters.msrPin, 
                          calParameters.msrPath, 
                          RF_INCIDENT, 
                          calParameters.msrLevel, 
                          calParameters.srcFreq, 
                          calParameters.loOffset, 
                          calParameters.portFilterType, 
                          calParameters.portFilterFreq, 
                          calParameters.diplexerFreq);


   // enable AWG modulation
   RF.EnableModulation(calParameters.srcPin);

   // Define Load and select waveforma
   RFMUX_TRACE_COUT << "Define Waveform." << "Sample rate: " << calParameters.awgSampleRate   << "\tFilter: " << calParameters.awgFilter << endl;
   RF.DefineWaveform("WaveForm", calParameters.srcPin, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);

   RFMUX_TRACE_COUT << "Load Waveform." << endl;
   RF.LoadWaveform("WaveForm", iatM1D, qatM1D, RFToneS(rfToneMode));

   RFMUX_TRACE_COUT << "Select WaveForm " << endl;
   RF.SelectWaveform("WaveForm", calParameters.srcPin, RF_MODULATION_I_Q, rfToneMode);

   // set source
   RFMUX_TRACE_COUT << "Set Source." << endl;
   RFDIAG.SetSource(calParameters.srcPin, calParameters.sourcePath, calParameters.sourceLevel, calParameters.srcFreq);

   // stop AWG and setup for modulation
   RF.StopAWG(calParameters.srcPin, RF_MODULATION_I_Q);

   RFMUX_TRACE_COUT << "Connect AWG." << endl;
   RF.ConnectAWG(calParameters.srcPin, RF_MODULATION_I_Q, rfToneMode);

   //Set The AWG Gains to a known Value(Take the KS out on composition mdde where analog and digital gain are used together
   RF.SetAWGGain(calParameters.srcPin, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
   RF.SetAWGGain(calParameters.srcPin, 0.5, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);

   // prepare
   RFMUX_TRACE_COUT << "Prepare." << endl;
   RF.Prepare();


   //---------------
   // Iteration Loop 
   //---------------
   RFMUX_TRACE_COUT << endl;

   int index = 0;
   for (FloatS iter = Start; iter <= Stop; iter += Step)
   {
      RFMUX_TRACE_COUT << "//---------------" << endl;
      RFMUX_TRACE_COUT << "// Iteration Loop" << endl;
      RFMUX_TRACE_COUT << "//---------------" << endl << endl;

      RFMUX_TRACE_COUT << "\tInside Modulation Iteration Loop." << endl;

      //Set up the selected calibration
      switch (Type)
      {
      case IGAIN:
         calFactors->iGainImbalance = FloatS(iter); plotText = "I Gain";   break;
      case QGAIN:
         calFactors->qGainImbalance = FloatS(iter); plotText = "Q Gain";   break;
      case IOFFSET:
         calFactors->iOffset  = FloatS(iter);       plotText = "I Offset"; break;
      case QOFFSET:
         calFactors->qOffset = FloatS(iter);        plotText = "Q Offset"; break;
      } //Switch

      // set the AWG parameters (calfactors)
      RFMUX_TRACE_COUT << "Setting AWG. I Gain: " << calFactors->iGainImbalance << "\tQ Gain: " << calFactors->qGainImbalance <<  "\tI Offset: " << calFactors->iOffset << "\tQ Offset: " << calFactors->qOffset << endl;
      RF.SetAWGGain(calParameters.srcPin, calFactors->iGainImbalance, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1);
      RF.SetAWGGain(calParameters.srcPin, calFactors->qGainImbalance, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1);
      RF.SetAWGCommonModeOffset(calParameters.srcPin, calFactors->iOffset, RF_MODULATION_I);
      RF.SetAWGCommonModeOffset(calParameters.srcPin, calFactors->qOffset, RF_MODULATION_Q);

      // start AWG
      RFMUX_TRACE_COUT << plotText << ". Start AWG " << endl;
      RF.StartAWG(calParameters.srcPin, RF_MODULATION_I_Q);
      IF_TESTER TIME.Wait(SourceDelay); 
      // start measure
      RFMUX_TRACE_COUT <<  plotText << ". Start Measure" << endl;
      RF.StartMeasure(calParameters.msrPin);
      // IF_TESTER TIME.Wait(1); //TODO do I need this and if so calculate it

      RFMUX_TRACE_COUT << endl;
      RFMUX_TRACE_COUT << "//----------------------------------" << endl;
      RFMUX_TRACE_COUT << "// Iteration Loop - Read Freq Domain" << endl;
      RFMUX_TRACE_COUT << "//----------------------------------" << endl << endl;;

      // debug
      FloatM2D time_domain; 
      RF.ReadTimeDomain (calParameters.msrPin, RF_DATA_RAW, time_domain, UTL_VOID);
      RFMUX_TRACE_VAL( time_domain)
      StringS cmtS = StringS("Iteration");ReadTimeAndFreqDomainAndPlot(ExpandedDatalog && (SelectedFreq!=0) , calParameters.msrPin, cmtS );

      // read frequency domain
      RFMUX_TRACE_COUT << plotText << ". ReadFrequencyDomain. msrPin: " <<  calParameters.msrPin << endl;
      RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
      RFMUX_TRACE_VAL( freqArray)

      // check overrange
      overRange = CheckOverRange(calParameters.msrPin);
      if (overRange) TaskPass &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Digitizer Over Range.", "");

      // determine the sideband and carrier powers
      RFMUX_TRACE_VAL( usbBin);
      RFMUX_TRACE_VAL( usbLBLoss);
      FloatS upperSBPower = freqArray[SITE_1][usbBin] - usbLBLoss;
      FloatS carrierSBPower = freqArray[SITE_1][carrierBin] - carrierLBLoss;
      FloatS lowerSBPower = freqArray[SITE_1][lsbBin] - lsbLBLoss;
      FloatS refPowerCal = refPower - refLBLoss;


      if (calParameters.plotEnable)
      {
          //DEBUG
          cout << "usbBin=" << usbBin << endl;
          cout << "carrierBin=" << carrierBin << endl;
          cout << "lsbBin=" << lsbBin << endl;

         StringS plotName = " Reddragon AWG Cal. " + plotText + ". Power FFT. RFFreq: " + CONV.FloatToString(calParameters.srcFreq) + ". Tone: " + CONV.FloatToString(calParameters.awgTone);
         plotData(freqArray, calParameters.digSampleRate/calParameters.digDecimationRatio, plotName);
      } 
      IF_SIM
      {
          upperSBPower = 0.0;
          carrierSBPower = -50.0;
          lowerSBPower = 0.0;
      }
      RFMUX_TRACE_VAL( upperSBPower);
      RFMUX_TRACE_VAL( carrierSBPower);
      RFMUX_TRACE_VAL( lowerSBPower);
      RFMUX_TRACE_VAL( refPowerCal);
      RFMUX_TRACE_COUT << plotText << ". Ref Power: " << refPowerCal  << "\tLower Sideband Power: " << lowerSBPower << "\tCarrier Power: " << carrierSBPower << "\tUpper Sideband Power: " << upperSBPower  <<  endl;

      //Calculations
      RFMUX_TRACE_COUT << endl;
      RFMUX_TRACE_COUT << "//------------------------------" << endl;
      RFMUX_TRACE_COUT << "// Iteration Loop - Calculations" << endl;
      RFMUX_TRACE_COUT << "//------------------------------" << endl << endl;;

      // IOffset or QOffset
      if ((Type == IOFFSET) || (Type == QOFFSET))
      {
         RFMUX_TRACE_COUT << "Calculations: OFFSET Type"<< endl;

         errorVal = carrierSBPower - upperSBPower;  //*** this will be a negative number the more negetive the better

         RFMUX_TRACE_VAL( errorVal);
         if (errorVal > -10) 
         {
            DlogBool &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Modulation Offset Cal. Check AWGs", "");
            return(0);
         }

         RFMUX_TRACE_COUT << plotText << " .Tone: " << calParameters.awgTone << ".\t" << plotText << ". Error Value:" << errorVal << ".\tBest Error: " << bestError << endl;

         RFMUX_TRACE_VAL( bestError);
         if (errorVal < bestError)
         {
            RFMUX_TRACE_COUT << plotText << " .Tone: " << calParameters.awgTone << ".\t" << plotText << ". Best iter Value:" << iter << ".\tBest Supression: " << errorVal   << "\tLine errorVal: " << MATH.Pow(10, (errorVal / 20)) << endl;


            if (index == numPoints)
               index = numPoints -1;

            offsetArray[index] = iter;
            carrierSuppressArray[index] = MATH.Pow(10, (errorVal / 20));
            bestError = errorVal;
            noImproveCount = 0;
            RFMUX_TRACE_VAL(index);
            RFMUX_TRACE_VAL(offsetArray[index]);
            RFMUX_TRACE_VAL(carrierSuppressArray[index]);
            RFMUX_TRACE_VAL(noImproveCount);
            RFMUX_TRACE_VAL(numPoints);

            //Do we have enough points to do Least Squares Fit
            if (index == numPoints - 1)
            {
               if (RfmuxTrace)    for (int i = 0; i < numPoints; ++i) cout << plotText << ".CalType Offset. offsetArray: " << offsetArray[i] << "\tcarrierSuppressArray: " << carrierSuppressArray[i] << endl;
               FloatS slope;
               LeastSquaresFit(offsetArray, carrierSuppressArray, slope, bestIter);
               RFMUX_TRACE_COUT << plotText << ". Coefficeints Slope: " <<  slope << "\tOffset" << bestIter << "\tbestError: " << bestError << endl;
               iter = Stop +  100; //kill the loop
            } //if (index == numPoints - 1)
         } //if (errorVal < bestError)
         else
         {
            if ((noImproveCount > 5) || (bestError < -60.0)) iter = Stop +  100; //Kill the iter Loop
            ++noImproveCount;
            RFMUX_TRACE_VAL(noImproveCount);

         }
      } //if (Type == IOFFSET) || (Type == QOFFSET)

      // IGain or QGain
      else if ((Type == IGAIN) || (Type == QGAIN))
      {
          RFMUX_TRACE_COUT << "Calculations: GAIN Type"<< endl;


         FloatS targetSBPower = 0;

         RFMUX_TRACE_VAL( upperSBPower)
         if (upperSBPower < -20)
         {
            DlogBool &= pDatalogger->DLogFailMessage(RFDIAG.GetBrickSlot((RF_BRICK)1), 0, 0, "FAILED: Modulation Gain. Check AWGs", "");
            return(0.5);
         }

         FloatS predictedVal =    iter *  MATH.Pow(10, (refPowerCal + targetSBPower - upperSBPower) / 20);
         RFMUX_TRACE_COUT << plotText << ". iter Value:" << iter << "\tError Val: " << errorVal  << ".\tpredicted Value: " << predictedVal   << "\tImage Supression: " <<  upperSBPower - lowerSBPower  << endl;

         RFMUX_TRACE_VAL( usePredictMethod)
         if (usePredictMethod)
         {  //Kill the loop after 1
            iter = Stop +  100;
            bestIter = predictedVal;
         } 
         else //iteration method
         {
            if (lsbTarget) 
                errorVal = lowerSBPower - upperSBPower; //best supression
            else 
                errorVal = refPowerCal + targetSBPower - upperSBPower;  // To REF measurement

            RFMUX_TRACE_VAL( errorVal)
            RFMUX_TRACE_VAL( bestError)
            if (errorVal < bestError)
            {
               bestError = errorVal;
               bestIter = iter;
               noImproveCount = 0;
            } 
            else
            {
               if ((noImproveCount > 5) || (bestError < -60.0))
                   iter = Stop +  100; //Kill the iter Loop
               ++noImproveCount;
            }
            RFMUX_TRACE_VAL( noImproveCount)
         } //iteration method

         IF_SIM bestIter = 0.5;

         RFMUX_TRACE_VAL( bestIter)
         if ((bestIter > 0.68) || (bestIter < 0.157)) 
         {
            cout<<"Gain out of range: " << bestIter <<"\tSetting to 0.5" <<endl;
            bestIter = 0.5;
         }

         RFMUX_TRACE_COUT << "iter: " << iter  << "\tbestIter: " << bestIter  << "\tPredicted Val: " <<  predictedVal   <<  "\terrorVal: " << errorVal <<  "\tbestError: " << bestError  << endl;

      } //IGAIN or QGAIN

      index++;

   } //for iter LOOP
   RFMUX_TRACE_COUT << "Cal Type: " << plotText << "\tTone: " << calParameters.awgTone  << "\tBest iter Value: " << bestIter << " \tBest Supression: " << bestError   << endl;

   //-----------------------
   //  End of Iteration Loop  
   //-----------------------


   //----
   //Plot
   //----

   if (calParameters.plotEnable)
   {
      StringS plotName = " Reddragon AWG Cal. " + plotText + ". Power FFT. RFFreq: " + CONV.FloatToString(calParameters.srcFreq) + ". Tone: " + CONV.FloatToString(calParameters.awgTone);
      plotData(freqArray, calParameters.digSampleRate/calParameters.digDecimationRatio, plotName);
   }

   //-------
   //Cleanup
   //-------

   RFMUX_TRACE_COUT << "Iterator Clean up " << endl;
   RF.StopAWG(calParameters.srcPin, RF_MODULATION_I_Q);
   RF.DisableModulation(calParameters.srcPin);
   RF.DisconnectAWG(calParameters.srcPin);
   RF.DeleteSetup("AWG_Setup_Mod");


   RFMUX_TRACE_COUT << "Returning Best Iterator " << bestIter << endl;
   return (bestIter);
} //REDDRAGON_AWGIterator


void RFMUXCalModulationAwg::NormalizeToRss(FloatM1D& I_Array, FloatM1D& Q_Array)
{
   FloatS peak;
   peak = MATH.Max(MATH.Sqrt((I_Array[SITE_1] * I_Array[SITE_1]) + (Q_Array[SITE_1] * Q_Array[SITE_1])));
   I_Array[SITE_1] = I_Array[SITE_1] / peak;
   Q_Array[SITE_1] = Q_Array[SITE_1] / peak;
}



/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RFMUXCalModulationAwg::plotData(FloatM1D freqArray, FloatS digSampleRate,  StringS  plotName)
{
   GNUPlotSV   plotSV("RedDragon AWG Cal");
   FloatS2D plotArray(2, freqArray.GetSize());
   plotArray[0][0] = 0.0;
   plotArray[1][0] = freqArray[SITE_1][0];


   double max = -1000.0;
   double fmax = 0.0;
   int imax = 0;
   for (int x = 1; x < freqArray.GetSize(); ++x)
   {
      plotArray[0][x] =  plotArray[0][x - 1] + digSampleRate / (2 * (freqArray.GetSize() - 1));   //col 0 always x axis data ie frequency
      plotArray[1][x] = freqArray[SITE_1][x];
      //cout << "x = " << x << ",\tPlot Arry Freq = " << plotArray[0][x]    <<   ",\tValues = " << plotArray[1][x] <<endl;

      if( plotArray[0][x]>max)
      {
          max  = plotArray[1][x];
          fmax = plotArray[0][x];
          imax = x;

      }
   }
   cout << "max="<<max << " fmax="<<fmax << " imax="<<imax << endl << endl;

   plotName = getenv("LTX_TESTER") + plotName;
   StringS1D plotArrayLables(2);
   plotArrayLables[0] = "Frequency";
   plotArrayLables[1] = "dBm";
   plotSV.SetXLabel("Frequency");    //TODO Do I need this if I have set plotArrayLables
   plotSV.SetYLabel("dBm");          //TODO Do I need this if I have set plotArrayLables

   plotSV.SetTitle(plotName);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data

void RFMUXCalModulationAwg::LeastSquaresFit(const FloatS1D& y_values, const FloatS1D& x_values, FloatS& slope, FloatS& intercept)
{
   unsigned long size = y_values.GetSize();
   if (size != x_values.GetSize())
   {
      fprintf(stderr, "LeastSquaresFit:: Error, Y and X arrays must have the same length!\n");
      return;
   }

   FloatS sum_x = 0;
   FloatS sum_x_squared = 0;
   FloatS sum_xy = 0;
   FloatS sum_y = 0;

   FloatS D;
   sum_x = MATH.Sum(x_values);
   sum_y = MATH.Sum(y_values);
   sum_xy = MATH.Sum(x_values * y_values);
   sum_x_squared = MATH.SumOfSquares(x_values);

   D = FloatS(size) * sum_x_squared - sum_x * sum_x;

   slope = (FloatS(size) * sum_xy - sum_x * sum_y) / D;
   intercept = (sum_y * sum_x_squared - sum_x * sum_xy) / D;



} //RFMUXCalModulationAwg::LeastSquaresFit



UDSTASK_CLASS(RFMUXCalModulationAwg)

