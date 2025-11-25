
// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifyModulationAwg.cpp
// Description: RAVEN DCV source file
//

#include "RAVENVerifyModulationAwg.h"
#include "GNUplotSV.h"
#include "dev/PinGroupFilter.h"
#include "system/diag/SYSTEMDiag.h"
#include "diags/reporting/DcvDlogControl.h"

using namespace DCV;
using namespace LTXC;
using namespace DCVAPI;

// Used to initialize Task data
void RAVENVerifyModulationAwg::InitParams()
{
   // characterization parameters added here.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;
   AddCharParameter("RAVEN_AWG_PLOT_ENABLE", "RAVEN_AWG_PLOT_ENABLE", BoolS(false));
   AddCharParameter("RAVEN_AWG_PLOT_RESULTS", "RAVEN_AWG_PLOT_RESULTS", BoolS(false));
   AddCharParameter("RAVEN_AWG_TEMPERATURE_ENABLE", "RAVEN_AWG_TEMPERATURE_ENABLE", BoolS(false));




   AddCharParameter("RAVEN_AWG_CAL_LEVEL", "RAVEN_AWG_CAL_LEVEL", FloatS(-20.0));

   AddCharParameter("RAVEN_AWG_CAL_TONE", "RAVEN_AWG_CAL_TONE", FloatS(10e3));

   AddCharParameter("RAVEN_AWG_SAMPLERATE", "RAVEN_AWG_SAMPLERATE", FloatS(16.384e6));
   AddCharParameter("RAVEN_AWG_NUMSAMPLES", "RAVEN_AWG_NUMSAMPLES", IntS(16384));

   AddCharParameter("RAVEN_DIG_SAMPLERATE", "RAVEN_DIG_SAMPLERATE", FloatS(16.384e6));
   AddCharParameter("RAVEN_DIG_NUMSAMPLES", "RAVEN_DIG_NUMSAMPLES", IntS(16384));
   AddCharParameter("RAVEN_DIG_NUM_AVERAGES", "RAVEN_DIG_NUM_AVERAGES", IntS(16));

   AddCharParameter("RAVEN_DIG_FILTER", "RAVEN_DIG_FILTER", FloatS(100e6));

   AddCharParameter("RAVEN_MSR_LOOFFSET", "RAVEN_MSR_LOOFFSET", FloatS(5e6));
   AddCharParameter("RAVEN_MSR_FILTER", "RAVEN_MSR_FILTER", FloatS(40e6));

   AddCharParameter("RAVEN_WAVEFORM_PHASE", "RAVEN_WAVEFORM_PHASE", FloatS(0.0));




   RAVEN_TRACE("RAVENCalModulationAwg::InitParams", "EXIT")

}

// Hardware setup should be done here.
void RAVENVerifyModulationAwg::TaskSetup()
{
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskSetup()" << endl;
}

void RAVENVerifyModulationAwg::DCVTaskExecute()        // Used to execute a Task
{

   bAWGVER_PlotEnable = false;
   StringS OpvarString  = "RAVEN_AWG_PLOT_ENABLE";
   if (!GetCharParameter("RAVEN_AWG_PLOT_ENABLE", bAWGVER_PlotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("bAWGVER_PlotEnable = ",  bAWGVER_PlotEnable)

   OpvarString  = "RAVEN_AWG_PLOT_RESULTS";
   if (!GetCharParameter("RAVEN_AWG_PLOT_RESULTS", bAWGVER_PlotResults)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("bAWGVER_PlotResults = ",  bAWGVER_PlotResults)

   OpvarString  = "RAVEN_AWG_TEMPERATURE_ENABLE";
   if (!GetCharParameter("RAVEN_AWG_TEMPERATURE_ENABLE", bTempEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("bAWGVER_PlotEnable = ",  bTempEnable)

   OpvarString = "RAVEN_AWG_CAL_LEVEL";
   if (!GetCharParameter(OpvarString, calParameters.genLevel)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_CAL_LEVEL = ",  calParameters.genLevel)

   OpvarString = "RAVEN_AWG_CAL_TONE";
   if (!GetCharParameter(OpvarString, calParameters.calTone)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_CAL_TONE = ",  calParameters.calTone)

   OpvarString = "RAVEN_AWG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.awgSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_SAMPLERATE = ",  calParameters.awgSampleRate)

   OpvarString = "RAVEN_AWG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.awgNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_AWG_NUMSAMPLES = ",  calParameters.awgNumSamples)

   OpvarString = "RAVEN_DIG_SAMPLERATE";
   if (!GetCharParameter(OpvarString, calParameters.digSampleRate)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_SAMPLERATE = ",  calParameters.digSampleRate)

   OpvarString = "RAVEN_DIG_NUMSAMPLES";
   if (!GetCharParameter(OpvarString, calParameters.digNumSamples)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_NUMSAMPLES = ",  calParameters.digNumSamples)

   OpvarString = "RAVEN_DIG_NUM_AVERAGES";
   if (!GetCharParameter(OpvarString, calParameters.digNumAverages)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_NUM_AVERAGES = ",  calParameters.digNumAverages)

   OpvarString = "RAVEN_DIG_FILTER";
   if (!GetCharParameter(OpvarString, calParameters.digFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_DIG_FILTER = ",  calParameters.digFilter)

   OpvarString = "RAVEN_MSR_LOOFFSET";
   if (!GetCharParameter(OpvarString, calParameters.LoOffset)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_MSR_LOOFFSET = ",  calParameters.LoOffset)

   OpvarString = "RAVEN_MSR_FILTER";
   if (!GetCharParameter(OpvarString, calParameters.msrFilter)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_MSR_FILTER = ",  calParameters.msrFilter)


   OpvarString = "RAVEN_WAVEFORM_PHASE";
   if (!GetCharParameter(OpvarString, waveFormPhase)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   RAVEN_TRACE("RAVEN_WAVEFORM_PHASE = ",  waveFormPhase)





   if (RFDIAG.GetNumAWGs() != 0)
   {
      // SPR139307: RAVEN diagnostics must fail if the AutoLoadBoard fails it's Open API - RAVEN Checker, Cal & Verify: Fail ALB test, Run no additional cals/tests
      if (TaskSetupPassed == false) return;

      if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::DCVTaskExecute()" << endl;

      // task start time
      StartTaskTimeTrace();

      //Set to Serial measurement mode
      PreviousCalMode = EngineeringCalMode;  // LoadEngineeringCalMode(previousCalMode) in TaskCleanup
      pRAVENCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  //one pin at a time

      pDatalogger->useRegistry(localRegistry);
      // Use generic datalogger
      StringS rfTitle = "RAVENVerifyModulationAwg";
      pDatalogger->DLogTestTitle(rfTitle);

      RAVEN_AwgVerify();

      // mark task end time
      EndTaskTimeTrace();
   }

}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RAVENVerifyModulationAwg::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
   // Undo your hardware cleanup here. This function will be called in case of a user reset.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::TaskCleanup()" << endl;

   DSP.DeleteAllWaveforms();

   // restore cal mode
   pRAVENCalObj->LoadEngineeringCalMode(PreviousCalMode);
}

void RAVENVerifyModulationAwg::UpdateCharParams()         // Used to update Char parameters
{
   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   if (RavenTrace) cout << endl << "Executing -> " << GetInternalName() << "::UpdateCharParams()" << endl;
}



void RAVENVerifyModulationAwg::RAVEN_AwgVerify()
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
   BoolS           DlogBool;

   unsigned int    plotsize;
   FloatS1D        plotArray;
   FloatS2D        carrierArrayF1;
   FloatS2D        carrierArrayF2;
   FloatS2D        carrierArrayF3;
   FloatS2D        imageArrayF1;
   FloatS2D        imageArrayF2;
   FloatS2D        imageArrayF3;
   FloatS2D        levelArrayF1;
   FloatS2D        levelArrayF2;
   FloatS2D        levelArrayF3;

   StringS1D        plotLables;


   FloatS1D awgFilterArray(3);
   awgFilterArray[0] = 10e6;
   awgFilterArray[1] = 50e6;
   awgFilterArray[2] = 100e6;

   FloatS MeasureLevel = calParameters.genLevel - 10;
   FloatM1D dataArray;


   if (RavenTrace) cout << "Getting Port List" << endl;
   pCalList = pRAVENCalObj->GetPortList(RF_SOURCE_MOD, RF_AUTOCAL_THRU, RF_FREQUENCY_LIST_PER_PORT_GROUP); // TODO: new MapFFFfunction
   RFCalPortFreqList::iterator calListIter;
   calListIter = pCalList->begin();

   RF.Initialize();
   TIME.Wait(InitializeDelay);

   //frequency list
   TestFreqPortStructure calStruct = (*calListIter);
   FloatM1D msrFreqsM1D = calStruct.FrequencyList;
   int numFreqs = msrFreqsM1D.GetSize();
   RAVEN_TRACE("numFreqs",  numFreqs)

   int numBricks = RFDIAG.GetNumBricks();
   int numPlots= numBricks*8+1;

   carrierArrayF1.Resize(numPlots, numFreqs);
   carrierArrayF2.Resize(numPlots, numFreqs); 
   carrierArrayF3.Resize(numPlots, numFreqs);
   imageArrayF1.Resize(numPlots, numFreqs);
   imageArrayF2.Resize(numPlots, numFreqs);
   imageArrayF3.Resize(numPlots, numFreqs);
   levelArrayF1.Resize(numPlots, numFreqs);
   levelArrayF2.Resize(numPlots, numFreqs);
   levelArrayF3.Resize(numPlots, numFreqs);
   plotLables.Resize(numPlots);
   plotLables.Resize(numPlots);


   FloatS1D rfArray(10000);
   IntS freqIndex = 0;


   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);
   IntS hiIndex = 0;






   for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
   {

       TestFreqPortStructure calStruct = (*calListIter);

//**************** this limits testing to 1 port which should be ok   ************* 
      // calListIter = pCalList->end();
//***************************** *************************************************** 



      ++hiIndex;
      PinML   srcPorts = calStruct.Ports;
      UnsignedS numMsrPorts = srcPorts.GetNumPins();
      srcPin = srcPorts[0];
      PinML srcPinMl = srcPin;

      PinML msrPorts;
      msrPorts = calStruct.PairedPort;
      msrPin = msrPorts[0];

      if (RavenTrace)
         for (int n = 0; n < numMsrPorts; ++n)
         {
            cout << "srcPorts  " << srcPorts[n] << endl;
         }


      if (RavenTrace) cout << "srcPorts: " << srcPorts << "\tmsrPorts: " << msrPorts << endl;
      int maxNumFilters = 3;
      for (int awgFilterIndex = 0; awgFilterIndex < maxNumFilters; awgFilterIndex++)
      {
         calParameters.awgFilter = awgFilterArray[awgFilterIndex];
         //cout << "Awg filter: " << calParameters.awgFilter  << endl;
         
         for (int freqIndex = 0; freqIndex < numFreqs; ++freqIndex)
         {
            RfFreq = msrFreqsM1D[SITE_1][freqIndex];
            RAVEN_TRACE("Inside Freq Loop: ", RfFreq)

           // for (waveFormPhase = -.5; waveFormPhase <=0.5; waveFormPhase += 0.01)
            {




            for (RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_I_Q; ++modulationMode)
            {



               RAVEN_TRACE("Inside Modulation Mode Loop: ", modulationMode)
               //only test freqs that are in the filter range.
               if (calParameters.calTone > awgFilterArray[awgFilterIndex]) continue;

               //Get the Raven Temperatures
               if (bTempEnable) GetTemps();

               RF.DefineSetup("AWG_Setup", srcPin, RF_SOURCE_MOD);
               RF.DefineSetup("AWG_Setup", msrPin, RF_MEASURE);
               if (RavenTrace) cout <<  "Valid Pin. Resolve Setup " << endl;
               RF.ResolveSetup("AWG_Setup");

               //If setup resolved then verify AWG
               if (!RFDIAG.GetSetupResolved())
               {
                  cout << "Setup Not Resolved" << endl;
                  continue;
               }

               if (RavenTrace)  cout << "Dig SampleRate: " << calParameters.digSampleRate  << ".\tNumber of Dig Samples: " << calParameters.digNumSamples    << endl;

               RF.SelectSetup("AWG_Setup");

               RAVEN_TRACE("Set Measure User", "")
               RFDIAG.SetMeasureUser(msrPin, RF_RCV_PATH_3, RF_SCALAR, MeasureLevel, RfFreq, calParameters.LoOffset, RF_FILTER_LOW_PASS, calParameters.msrFilter, UTL_VOID);

               RAVEN_TRACE("Set Digitizer", "")
               RF.SetDigitizer(msrPin, calParameters.digSampleRate, calParameters.digNumSamples, calParameters.digFilter, RF_HIGH_PRECISION, calParameters.digNumAverages, RF_AVERAGE_UTP, 1, false);

               RAVEN_TRACE("Connect AutoCal Loadboard", "")
               RF.ConnectAutoCalLoadBoard(srcPin, RF_AUTOCAL_POWER_SENSOR);

               RAVEN_TRACE("Set Source", "")
               RF.SetSource(srcPinMl, calParameters.genLevel, RfFreq);

               RF_RCV_PATH path = RF_RCV_PATH_3;
               FloatS msrLevel = 0.0;

               RFFilterTypeS  filterType = RF_FILTER_LOW_PASS;
               PinML msrPorts;
               msrPorts = msrPin;

               //****************************************************************
               //***                          I and Q Quadature               ***
               //****************************************************************

               FloatM1D FrequencyM1D(1);
               FrequencyM1D[SITE_1] = RfFreq;

               FloatM1D zeroWave;
               zeroWave.Resize(calParameters.awgNumSamples);
               zeroWave = 0.0;

               //put Zero V on the output before starting
               RF.DefineWaveform("Zero WaveForm", srcPin, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
               RF.LoadWaveform("Zero WaveForm", zeroWave, zeroWave, RFToneS(RF_TONE_1));
               RF.SelectWaveform("Zero WaveForm", srcPin, RF_MODULATION_I_Q);
               RF.Prepare();
               RF.StartAWG(srcPin, RF_MODULATION_I_Q);
               TIME.Wait(0.01);
               RF.StopAWG(srcPin, RF_MODULATION_I_Q);

               RAVEN_TRACE("Create Waveforms", "")
               FloatS1D iat;
               FloatS1D qat;


//cout<<"Hard code Phase to: " << waveFormPhase   <<endl;
               iat = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.calTone, MATH.Rad(waveFormPhase));
               qat = MATH.SineFrequency(calParameters.awgSampleRate, calParameters.awgNumSamples, 1.0, calParameters.calTone, MATH.Rad(90.0));
               NormalizeToRss(iat, qat);
               FloatM1D iatM1D(iat);
               FloatM1D qatM1D(qat);

               switch (modulationMode)
               {
               case RF_MODULATION_I_Q:
                  RAVEN_TRACE("Define Waveform", "")
                  RF.DefineWaveform("WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
                  RAVEN_TRACE("Load Waveform", "")
                  RF.LoadWaveform("WaveForm", iatM1D, qatM1D, RFToneS(RF_TONE_1));
                  RAVEN_TRACE("Select Waveform", "")
                  RF.SelectWaveform("WaveForm", srcPinMl, RF_MODULATION_I_Q);
                  break;

               case RF_MODULATION_I:
                  qatM1D = 0;
                  RAVEN_TRACE("DefineWaveformI . Awg SampleRate:", calParameters.awgSampleRate)
                  RAVEN_TRACE("DefineWaveformI . Awg filter:", calParameters.awgFilter)
                  RF.DefineWaveform("WaveFormI", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
                  RAVEN_TRACE("Load WaveformI", "")
                  RF.LoadWaveform("WaveFormI", iatM1D, qatM1D, RFToneS(RF_TONE_1));
                  RAVEN_TRACE("Select WaveformI", "")
                  RF.SelectWaveform("WaveFormI", srcPinMl, RF_MODULATION_I_Q);
                  break;

               case RF_MODULATION_Q:
                  iatM1D = 0;
                  RAVEN_TRACE("DefineWaveformQ . Awg SampleRate:", calParameters.awgSampleRate)
                  RAVEN_TRACE("DefineWaveformQ. Awg filter:", calParameters.awgFilter)
                  RF.DefineWaveform("WaveFormQ", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
                  RAVEN_TRACE("Load WaveformQ", "")
                  RF.LoadWaveform("WaveFormQ", iatM1D, qatM1D, RFToneS(RF_TONE_1));
                  RAVEN_TRACE("Select WaveformQ ", "")
                  RF.SelectWaveform("WaveFormQ", srcPinMl, RF_MODULATION_I_Q);
                  break;


               default:
                  RAVEN_TRACE("DefineWaveform. Awg SampleRate:", calParameters.awgSampleRate)
                  RAVEN_TRACE("DefineWaveform. Awg filter:", calParameters.awgFilter)
                  RF.DefineWaveform("WaveForm", srcPinMl, calParameters.awgSampleRate, calParameters.awgFilter, RF_MODULATION_I_Q);
                  RAVEN_TRACE("Load Waveform", "")
                  RF.LoadWaveform("WaveForm", iatM1D, qatM1D, RFToneS(RF_TONE_1));
                  RAVEN_TRACE("Select Waveform", "")
                  RF.SelectWaveform("WaveForm", srcPinMl, RF_MODULATION_I_Q);
                  break;
               }

               RAVEN_TRACE("Enable Modulation", "")
               RF.EnableModulation(srcPin);

               RAVEN_TRACE("Connect AWG", "")
               RF.ConnectAWG(srcPin, RF_MODULATION_I_Q);
               TIME.Wait(0.03);

               RAVEN_TRACE("Prepare Modulation", "")
               RF.Prepare();

               TIME.Wait(0.03);

               RAVEN_TRACE("Start AWG", "")
               RF.StartAWG(srcPin, RF_MODULATION_I_Q);

               RAVEN_TRACE("Set Source", "")
               RF.SetSource(srcPinMl, calParameters.genLevel, RfFreq);

               FloatM SimData(0);
               FloatM power;
               FloatM1D lb_factors(0), sim_data(0);

               sim_data.Resize(8);
               lb_factors.Resize(8);

               TIME.Wait(0.1);

               RF.MeasureAutoCalLoadBoardPower(srcPin, calParameters.genLevel, RfFreq, power, SimData);
               if (RavenTrace)  cout << "RF Freq: " << RfFreq << "\tSet SourceLevel: " << calParameters.genLevel   << "\tPower Meter: " << power  << endl;

               FloatM PSError =  power - calParameters.genLevel;
               if (RavenTrace)  cout << "Power Meter error: " << PSError << endl;

               RF.ConnectAutoCalLoadBoard(srcPin, msrPin, RF_AUTOCAL_THRU_10DB);
               TIME.Wait(0.03);

               RAVEN_TRACE("Start Measure", "")
               RF.StartMeasure(msrPin);

               TIME.Wait(calParameters.digNumSamples / calParameters.digSampleRate * 1.1);

               dataArray.Resize(calParameters.digNumSamples / 2 + 1);
               RAVEN_TRACE("Read Frequency Domain", "")
               RF.ReadFrequencyDomain(msrPin, RF_LOG_DBM, RF_DATA_CALIBRATED, dataArray, UTL_VOID); 

               // check overrangeM1D
               BoolM1D overrangeM1D;
               RF.ReadDigitizerOverrangeFlag(msrPin, overrangeM1D, UTL_VOID);
               if (overrangeM1D.AnyEqual(true))
               {
                  int overRangeCount = 0;
                  for (int i = 0; i < overrangeM1D.GetSize(); ++i)
                  {
                     if (overrangeM1D[i] == true) ++overRangeCount;
                  }
                  cout << "WARNING : ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << endl;
               }

               FloatM1D LB_CalFactors(13);
               FloatM1D LBSimData(13);
               RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq, LB_CalFactors, LBSimData);
               FloatS carrierLbLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));  //RSS

               RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq  + calParameters.calTone, LB_CalFactors, LBSimData);
               FloatS usbLbLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));  //RSS

               RF.ReadAutoCalLoadBoardFactors(srcPin, msrPin, RF_AUTOCAL_THRU_10DB, RfFreq - calParameters.calTone, LB_CalFactors, LBSimData);
               FloatS lsbLbLoss = 20 * MATH.Log(pow(pow(LB_CalFactors[SITE_1][2], 2) + pow(LB_CalFactors[SITE_1][3], 2), 0.5));  //RSS

               if (RavenTrace)
               {
                  cout << "Carrier LB Loss: " << carrierLbLoss  << endl;
                  cout << "LSB LB Loss: " << lsbLbLoss  << endl;
                  cout << "USB LB Loss: " << usbLbLoss  << endl;
               }

               FloatS targetFreq;
               FloatS LSBFreq = calParameters.LoOffset - calParameters.calTone;
               FloatS USBFreq = calParameters.LoOffset + calParameters.calTone;
               FloatS carrierFreq =  calParameters.LoOffset;

               if (RavenTrace) cout << "LSB Freq: " << LSBFreq << "\tCarrier Freq: " << carrierFreq  << "\tUSB Frequency: " << USBFreq <<  endl;

               int upperSBBin = BinNumberReal(USBFreq, calParameters.digSampleRate, calParameters.digNumSamples);
               int lowerSBBin = BinNumberReal(LSBFreq, calParameters.digSampleRate, calParameters.digNumSamples);
               int carrierBin = BinNumberReal(carrierFreq, calParameters.digSampleRate, calParameters.digNumSamples);

               FloatS lowerSBPower = dataArray[SITE_1][lowerSBBin] - lsbLbLoss;
               FloatS upperSBPower = dataArray[SITE_1][upperSBBin] - usbLbLoss;
               FloatS carrierPower = dataArray[SITE_1][carrierBin] - carrierLbLoss;

               if (RavenTrace) cout << "Source Power: " <<  calParameters.genLevel << "\tUpper SB Power: " <<  upperSBPower <<  "\tCarrier Power: " << carrierPower  << "\tLower SB Power: " << lowerSBPower << endl;

               plotsize = int(calParameters.digNumSamples / 2) - 1;
               for (int n = 0; n < plotsize; n++)
               {
                  plotArray = dataArray[SITE_1];
               }

               if (bAWGVER_PlotEnable)
               {
                  if (RavenTrace) cout << "In Plot Freq domain." << endl;

                  RAVEN_TRACE("Plot setup", " Begin");
                  plotStruct plotFFT;
                  plotFFT.xDataArray.Resize(plotArray.GetSize() + 1);
                  RAVEN_TRACE("xDataArray[0] = 0", "");
                  plotFFT.xDataArray[0] = 0.0;

                  plotFFT.yDataArray.Resize(plotArray.GetSize() + 1);
                  for (int n = 0; n < plotArray.GetSize(); ++n)
                  {
                     plotFFT.xDataArray[n + 1] =  plotFFT.xDataArray[n] + calParameters.digSampleRate / (2 * (plotArray.GetSize() - 1));
                     plotFFT.yDataArray[n + 1] =  plotArray[n];
                  }
                  plotFFT.name = "Raven AWG Verify. Power FFT. RFFreq: " + CONV.FloatToString(RfFreq) + ". Tone: " + CONV.FloatToString(calParameters.calTone);
                  plotFFT.dataLables.Resize(1);
                  plotFFT.dataLables[0] = "Measure WaveForm";
                  plotFFT.xLabel = "Frequency";
                  plotFFT.yLabel = "dBm";
                  plotData(plotFFT);
                  RAVEN_TRACE("Plot setup", " End");
               } //If plot Enabled







                  FloatS carrierSupression = carrierPower - upperSBPower;
                  FloatS lSBSupression = lowerSBPower - upperSBPower;
                  FloatS carrierSupressionStdf = carrierPower - upperSBPower;
                  FloatS lSBSupressionStdf = lowerSBPower - upperSBPower;

                  //Limit suppressions for stdf file
                  if (carrierSupressionStdf < -45) 
                     carrierSupressionStdf = -45;

                  if (lSBSupressionStdf < -45) 
                     lSBSupressionStdf = -45;






               FloatS levelError;
               IntS portNum;
               switch (modulationMode)
               {
               case RF_MODULATION_I_Q:
                  {
                     levelError =  upperSBPower - calParameters.genLevel;
                     if (RavenTrace) cout << "Upper SB Power: " <<  upperSBPower <<  "\tCarrier Supression: " << carrierSupression  << "\tLower SB Supression: " << lSBSupression << endl;

                     //set plot data
                     carrierArrayF1[0][freqIndex] = RfFreq;
                     carrierArrayF2[0][freqIndex] = RfFreq;
                     carrierArrayF3[0][freqIndex] = RfFreq;
                     imageArrayF1[0][freqIndex] = RfFreq;
                     imageArrayF2[0][freqIndex] = RfFreq;
                     imageArrayF3[0][freqIndex] = RfFreq;
                     levelArrayF1[0][freqIndex] = RfFreq;
                     levelArrayF2[0][freqIndex] = RfFreq;
                     levelArrayF3[0][freqIndex] = RfFreq;
                     plotLables[hiIndex] = srcPin.GetName();
                     plotLables[0] = "Frequency";


                     if (awgFilterIndex == 0)
                     {
                        carrierArrayF1[hiIndex][freqIndex] = carrierSupression;
                        imageArrayF1[hiIndex][freqIndex] = lSBSupression;
                        levelArrayF1[hiIndex][freqIndex] = levelError;
                     } //filter index = 0
                     else if (awgFilterIndex == 1)
                     {
                        carrierArrayF2[hiIndex][freqIndex] = carrierSupression;
                        imageArrayF2[hiIndex][freqIndex] = lSBSupression;
                        levelArrayF2[hiIndex][freqIndex] = levelError;
                     } //filter index = 1
                     else if (awgFilterIndex == 2)
                     {
                        carrierArrayF3[hiIndex][freqIndex] = carrierSupression;
                        imageArrayF3[hiIndex][freqIndex] = lSBSupression;
                        levelArrayF3[hiIndex][freqIndex] = levelError;
                     } //filter index = 2

                     //datalog and save data
                     portNum = GetChanFromPinM(srcPin);
                     testID =  10000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG_USB_Level_Error, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, PSError[SITE_1],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);





                     portNum = GetChanFromPinM(srcPin);
                     testID = 20000000   +   1000000 * (awgFilterIndex + 1) +  int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_Carrier_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG_Carrier_Suppression, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);

                     //disable STDF for real suppression
                     DcvDlogControl::SetStdfEnable(false);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, carrierSupression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);
                     DcvDlogControl::SetStdfEnable(true);

                     //dlog the stdf version
                     IO.Print(commentString, "AWG_Carrier_Suppression_STDF, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, carrierSupressionStdf,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);






                     testID = 30000000   +   1000000 * (awgFilterIndex + 1) +  int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_LSB_Suppression", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG_ImageSupression, Pin %d,Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);

                     //TODO reenable when Modultaor issues are gone
                     //Disable real value logto stdf
                     DcvDlogControl::SetStdfEnable(false);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, lSBSupression,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);
                     DcvDlogControl::SetStdfEnable(true);

                     //stdf Version
                     IO.Print(commentString, "AWG_ImageSupression_STDF, Pin %d,Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, lSBSupressionStdf,  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                     pDatalogger->DLogTestMessage(0, "\n");
                     break;
                  }

               case RF_MODULATION_I:
                  {
                     if (RavenTrace) cout << "Upper SB Power: " <<  upperSBPower <<  "\tCarrier Supression: " << carrierSupression  << "\tLower SB Supression: " << lSBSupression << endl;

                     levelError =  upperSBPower - calParameters.genLevel;
                     if (RavenTrace) cout << "Dig Level Error: " <<  levelError << endl;
                     portNum = GetChanFromPinM(srcPin);
                     testID =  40000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG USB IMod I Level_Error, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, levelError,  -6,  -7,  -5, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                     levelError =  lowerSBPower - calParameters.genLevel;
                     if (RavenTrace) cout << "Dig Level Error: " <<  levelError << endl;
                     portNum = GetChanFromPinM(srcPin);
                     testID =  50000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG USB IMod Q Level_Error, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, levelError,  -6,  -7,  -5, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);
                     break;

                  }

               case RF_MODULATION_Q:
                  {
                     if (RavenTrace) cout << "Upper SB Power: " <<  upperSBPower <<  "\tCarrier Supression: " << carrierSupression  << "\tLower SB Supression: " << lSBSupression << endl;

                     levelError =  upperSBPower - calParameters.genLevel;
                     if (RavenTrace) cout << "Dig Level Error: " <<  levelError << endl;
                     portNum = GetChanFromPinM(srcPin);
                     testID =  60000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG USB QMod I Level_Error, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, levelError,  -6,  -7,  -5, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);

                     levelError =  lowerSBPower - calParameters.genLevel;
                     if (RavenTrace) cout << "Dig Level Error: " <<  levelError << endl;
                     portNum = GetChanFromPinM(srcPin);
                     testID =  70000000 +   1000000 * (awgFilterIndex + 1) + int(RfFreq / 1e5) + int(calParameters.calTone / 1e6);
                     GetTaskLimits("AWG_USB_Level_Error", limitTarget, limitLow, limitHigh, 0.0, 0.0, 0.0);
                     IO.Print(commentString, "AWG USB QMod Q Level_Error, Pin %d, Carrier Freq: %.4eHz, AWG Freq: %.4eHz, AWG Filter: %d", portNum, FloatS(RfFreq), calParameters.calTone, (IntS)awgFilterIndex);
                     DlogBool &= pDatalogger->DLog(testID, srcPin, levelError,  -6,  -7,  -5, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, numDigits, STDF_RATIO_LINEAR);
                     break;
                  }
               } //switch

               RF.DisableModulation(srcPin);
               RF.DisconnectAWG(srcPin);

            } //For modulation mode
            }//for phase
         } //For Carrier Index
      } //For AWG Filter
   } //For calListIter


   if (bAWGVER_PlotResults)
   {
      for (unsigned int i = 0; i < 18; ++i)
      {

         StringS plotName = "RavenModulationVerify_";
         plotName = plotName + CONV.UnsignedToString(i);
         GNUPlotSV   plotSV(plotName);
         plotSV.SetBinaryDataFileMode(false);
         plotSV.SetPersist(true);
         plotSV.SetLinesPointsStyle(0);
         StringS titleString = getenv("LTX_TESTER");
         plotSV.SetXLabel("Frequency");
         plotSV.SetYLabel("dBC");
         titleString += " Raven Modulation Verify.";

         switch (i)
         {
         case 0:
            {
               plotSV.SetTitle(titleString + ". Carrier Supression." + " 10MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(carrierArrayF1, plotLables);
               plotSV.Close();
               break;
            }
         case 1:
            {
               plotSV.SetTitle(titleString + ". Carrier Supression." +  " 50MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(carrierArrayF2, plotLables);
               plotSV.Close();
               break;
            }
         case 2:
            {
               plotSV.SetTitle(titleString + ". Carrier Supression." +  " 100MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(carrierArrayF3, plotLables);
               plotSV.Close();
               break;
            }
         case 3:
            {
               plotSV.SetTitle(titleString + ". Image Supression." + " 10MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(imageArrayF1, plotLables);
               plotSV.Close();
               break;
            }
         case 4:
            {
               plotSV.SetTitle(titleString + ". Image Supression." +  " 50MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(imageArrayF2, plotLables);
               plotSV.Close();
               break;
            }
         case 5:
            {
               plotSV.SetTitle(titleString + ". Image Supression." +  " 100MHz Filter.");
               plotSV.WriteToPipe("set yrange [-80:-40];");
               plotSV.PlotXY(imageArrayF3, plotLables);
               plotSV.Close();
               break;
            }
         case 6:
            {
               plotSV.SetTitle(titleString + ". Level Error." + " 10MHz Filter.");
               plotSV.WriteToPipe("set yrange [-1:1];");
               plotSV.PlotXY(levelArrayF1, plotLables);
               plotSV.Close();
               break;
            }
         case 7:
            {
               plotSV.SetTitle(titleString + ". Level Error." +  " 50MHz Filter.");
               plotSV.WriteToPipe("set yrange [-1:1];");
               plotSV.PlotXY(levelArrayF2, plotLables);
               plotSV.Close();
               break;
            }
         case 8:
            {
               plotSV.SetTitle(titleString + ". Level Error." +  " 100MHz Filter.");
               plotSV.WriteToPipe("set yrange [-1:1];");
               plotSV.PlotXY(levelArrayF3, plotLables);
               plotSV.Close();
               break;
            }
         } //Switch
         plotSV.Close();
      } //for Loop
   } //If plot Enabled
}


void RAVENVerifyModulationAwg::GetTemps()
{
   //Raven Temperatures
   int ravenBrick = 2;
   for (IntS ModuleNum = 1; ModuleNum <= 4; ModuleNum = ModuleNum + 1)
   {
      FloatS value = RFDIAG.ReadPortMonitor(ravenBrick, ModuleNum, RF_PORT_TEMP_1);
      cout << "Brick: " <<  ravenBrick << "\tPort Module: " <<   ModuleNum << "\tTemp: " <<  value << endl;
   }

   double  minTemp = 5.0;
   double  maxTemp = 70.0;
   double  expTemp = INFINITY;
   double  temp = 0;

   PinML dighbpins("ALL_DIGHB"); // All pins from adapter board.

   utl_IPinML iPins = UTL_GetInternalPinML(dighbpins);

   LTXC::DCVAPI::PinGroupFilter filterOnePinPerSlot(iPins, 2);
   utl_IPinML onePinPerSlot(filterOnePinPerSlot.PinMLGroup());
   SlotIPinMLMap onePinPerSlotMap(filterOnePinPerSlot.SlotPinMLGroupMap());

   int numDigits = 1;
   SlotIPinMLMap::iterator slotItr;
   for (slotItr = onePinPerSlotMap.begin(); slotItr != onePinPerSlotMap.end(); slotItr++)
   {
      int slot = (*slotItr).first;
      temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 0, 35.0);
      cout << "Temp. Slot: " << slot << "\tChan: 0" << "\tTemperature: " << temp << endl;
      temp = UTL_SYSTEMDIAG::GetTempSensor(slot, 1, 35.0);
      cout << "Temp. Slot: " << slot << "\tChan: 1" << "\tTemperature: " << temp << endl;

   }
} //Get Temperatures







IntS RAVENVerifyModulationAwg::BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples)
{
   double Nyquist = sample_rate / 2.0;
   double Fourier = sample_rate / FloatS((double)num_samples);
   double aliasfreq;

   int NyquistBand =  ((int)(MATH.Abs(signal_freq) / Nyquist));

   if ((NyquistBand % 2) == 0) aliasfreq = MATH.Abs(signal_freq.GetScalarValue()) - (((double)NyquistBand) * Nyquist);
   else aliasfreq = (((double)NyquistBand + 1) * Nyquist) - MATH.Abs(signal_freq.GetScalarValue());

   return (MATH.Round(FloatS(aliasfreq / Fourier)));
}

/*********************************************************************************/
/***************             Plot data from Struct_SaveData       ****************/
/*********************************************************************************/
void RAVENVerifyModulationAwg::plotData(plotStruct plotFFT)
{

   FloatS2D plotArray;
   StringS1D plotArrayLables;

   plotArray.Resize(2, plotFFT.yDataArray.GetSize() + 1);
   plotArrayLables.Resize(2);

   //for multiline plots use nested for
   plotArrayLables[0] = plotFFT.xLabel;
   plotArrayLables[1] = plotFFT.yLabel;
   for (int x = 0; x < plotFFT.yDataArray.GetSize(); ++x)
   {
      plotArray[0][x] = plotFFT.xDataArray[x];         //col 0 always x axis data
      plotArray[1][x] = plotFFT.yDataArray[x];
   }


   //RavenTrace("Raven AWG Cal", "Generate the plot");
   StringS TesterNameString = getenv("LTX_TESTER");
   GNUPlotSV   plotSV("Raven AWG Cal");
   plotSV.SetTitle(plotFFT.name);
   plotSV.SetBinaryDataFileMode(false);
   plotSV.SetPersist(true);
   plotSV.SetXLabel(plotFFT.xLabel);
   plotSV.SetYLabel("dBm");
   plotSV.SetLinesPointsStyle(0);
   plotSV.PlotXY(plotArray, plotArrayLables);
   plotSV.Close();

} //Plot data

void RAVENVerifyModulationAwg::NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array)
{
   FloatS peak;
   peak = MATH.Max(MATH.Sqrt((I_Array * I_Array) + (Q_Array * Q_Array)));
   I_Array = I_Array / peak;
   Q_Array = Q_Array / peak;

}


UDSTASK_CLASS(RAVENVerifyModulationAwg)

