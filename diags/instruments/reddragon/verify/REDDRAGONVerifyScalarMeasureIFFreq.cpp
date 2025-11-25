// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Michael Collins
// Date: Oct 30, 2019
// File: REDDRAGONVerifyScalarMeasureIFFreq.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONVerifyScalarMeasureIFFreq.h"
#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]
#include "reddragon_cal_object.h"

using namespace DCV;
using namespace REDDRAGON;  // REDDRAGON idriver Namespace





void REDDRAGONVerifyScalarMeasureIFFreq::InitParams()
{               // Used to initialize Task data
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::InitParams", "ENTER")
   AddIFFCharParameters();
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::InitParams", "EXIT")
}

void REDDRAGONVerifyScalarMeasureIFFreq::TaskSetup() {                // Hardware setup
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::TaskSetup", "ENTER")
   
   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::TaskSetup", "EXIT");
        return;
   }

   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::TaskSetup", "EXIT")
}

void REDDRAGONVerifyScalarMeasureIFFreq::DCVTaskExecute() {        // Used to execute a Task

   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::DCVTaskExecute", "ENTER")

   //skip if setup failed unless Continue on Fail is true
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
        REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
   }
   if (!using_sim) RF.Initialize();
   TIME.Wait(InitializeDelay);
 
   // Use generic datalogger
   pDatalogger->useRegistry(localRegistry);  

   //Get Characterization Parameters
   GetIFFCharParameters();

   // Open the AutoCalLoadBoard for use if it is not open
   REDDRAGON_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
   if (AutoCalLbStatus != RF_AUTOCAL_OK)
   {
      REDDRAGON_TRACE("OpenAutoCalLoadBoard", "")
      if (!using_sim) AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
      if (ReddragonTrace)	cout << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
   }
   if ((AutoCalLbStatus != RF_AUTOCAL_OK) && !using_sim) throw TaskIncompleteException("CalScaMsrIFFreq Auto Cal Loadboard Not Open");

   pDatalogger->DLogTestTitle("REDDRAGONVerifyScalarMeasure_IF_DeltaFreq");

   RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);
   
   for(int freqRangeIdx(0); freqRangeIdx < 2; ++freqRangeIdx){
     if((SelectedFreqRange != 0) && (SelectedFreqRange != freqRangeIdx+1))
       continue;

     bool useVaunix((freqRangeIdx == 1) ? true : false);
     REDDRAGON_TRACE_VAL(useVaunix);
     if (useVaunix){
       // Check for MaxMeasureFreq
       FloatS maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
       REDDRAGON_TRACE_VAL(maxMsrFreq);
       if ((maxMsrFreq != 8.0e9) && !UseExtSourceAbove6GHz)
         continue;
     }

     if (!useVaunix) {
       if (ReddragonTrace) cout << "pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule);." << endl;
       pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
     }
     else {
       REDDRAGONBase::Get_6GhzTo8GhzSourceFactors(ForceExternalSourceCal);     
       if (ReddragonTrace) cout << "pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule6GHzTo8GHz);." << endl;
       pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz); 
     }

     RFCalPortFreqList::iterator calListIter;
     int numBricks = RFDIAG.GetNumBricks();
     if (ReddragonTrace) cout << "Number of bricks:" << numBricks << endl;
     FloatS2D plotArray;
     StringS1D plotLables;

     BoolS modTest = REDDRAGONBase::FactoryMode;
     // Get the appropriate filter combo indexs for WDSP or DIGHB
     FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();
     const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;
     for(auto iffPath : calibratedFilterCombos)
     {

       if (iffPath == 0) continue;
       int fCNum = iffPath + 1;
       // Get the frequency list and set the path hardware settings
       // Note: GetFreqListIFFPath() also sets calParameters, used below
       FloatS1D freqList = GetFreqListIFFPath(iffPath);

       if(!modTest && fCNum == 1){
           REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
           continue;
       }


       for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
       {
           //frequency list
          FloatM1D rfFreqsM1D(10000,0);
          FloatM1D tmpFreqsM1D = (*calListIter).FrequencyList;
          int freqCount =0;
          for (int rfFreqIndex = 0; rfFreqIndex < tmpFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
          {
             if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(iffPath+1, double(tmpFreqsM1D[SITE_1][rfFreqIndex]), filterComboDecision))
                 continue;
             rfFreqsM1D[SITE_1][freqCount]=tmpFreqsM1D[SITE_1][rfFreqIndex];
             ++freqCount;
          }

         rfFreqsM1D.Resize(freqCount);

         calParameters.srcPin = (*calListIter).PairedPort[0];
         calParameters.msrPin = (*calListIter).Ports[0];

         IntS msrPortNum = IntS(GetChanFromPinM(calParameters.msrPin));
         if (!isPortSelected(msrPortNum)) {
             cout << "Measure Port " << msrPortNum << " not selected, skipping." << endl;
             continue;
         }

         if(useVaunix) {
           IF_TESTER RF.ConnectAutoCalLoadBoard(calParameters.msrPin, RF_AUTOCAL_EXTERNAL_SOURCE);
         }
         else {
           IF_TESTER RF.ConnectAutoCalLoadBoard(calParameters.srcPin, calParameters.msrPin, RF_AUTOCAL_THRU_10DB);
         }
         TIME.Wait(0.1);

         RF_PORT port = RF_PORT(GetChanFromPinM(calParameters.msrPin));
         RF_BRICK brick      =  REDDRAGON_BRICK_PORT(port);
         RF_MODULE module     = REDDRAGON_PORT_MOD(port);
         int moduleNum = (brick - 1) * 4 + module;

         if (ReddragonTrace) cout << "Path: " <<  iffPath << "\tsrcPin " << calParameters.srcPin << "\tmsrPin: " << calParameters.msrPin << "\tBrick: " << brick <<  "\tModule: " << module  << endl;

         for (int rfFreqIndex = 0; rfFreqIndex < rfFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
         {
           calParameters.msrFreq = calParameters.srcFreq = rfFreqsM1D[SITE_1][rfFreqIndex];

           if (calParameters.plotResultsBool)
           {
             plotArray.Resize(rfFreqsM1D[SITE_1].GetSize() + 1, freqList.GetSize());
             plotLables.Resize(rfFreqsM1D[SITE_1].GetSize() + 1);
             plotLables[0] = "Frequency";
             plotLables[rfFreqIndex+1] = "RF Freq: " + CONV.FloatToString(calParameters.msrFreq);
           }

           if(!useVaunix)
             RF.DefineSetup("IFF_Setup_CW", calParameters.srcPin, RF_SOURCE_CW);

           RF.DefineSetup("IFF_Setup_CW", calParameters.msrPin, RF_MEASURE);
           RF.ResolveSetup("IFF_Setup_CW");
           if (RFDIAG.GetSetupResolved() == false)
           {
             cout << "Resolve Failed. Port: " << calParameters.srcPin  << endl;
             return;
           }

           // Use Negative LO for filter combo 13 when LO generator frequency goes above 10GHz
           // Also use Negative LO for freq > 8.5GHz
           BoolS LowSideLO = ((calParameters.msrFreq > 7.2e9) && (fCNum == 13)) || (calParameters.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC); 

           RF.SetTimeout(1);
           RF.SelectSetup("IFF_Setup_CW");


           UnsignedS numUTPavgs = calParameters.digNumAverages; 
           FloatS SrcLevel = calParameters.sourceLevel;
           FloatS MsrLevel = calParameters.msrLevel;
           // msrLevel shouldn't be 0 for freq > 8.5Ghz
           if  (calParameters.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
           {
                MsrLevel = 10.0; // force the same msr path4 as freqs <= 8.5GHz
                SrcLevel = -10;
                numUTPavgs =  8;               // for decent SNR  > 8.5GHz
           }      
                
           RF.SetDigitizer(calParameters.msrPin, calParameters.digSampleRate, UTL_VOID, calParameters.digNumSamples, calParameters.hbFilterType, calParameters.hbFilterFreq, RFPrecisionS(RF_HIGH_PRECISION), numUTPavgs, RFAverageModeS(RF_AVERAGE_UTP), UnsignedS(1), BoolS(false), BoolS(false), BoolS(false));
           if (LowSideLO)
             RF.SetMeasureUser(calParameters.msrPin, RF_SCALAR, MsrLevel, calParameters.msrFreq, -calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);
           else 
             RF.SetMeasureUser(calParameters.msrPin, RF_SCALAR, MsrLevel, calParameters.msrFreq,  calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);

           // Changed OOO to set up measure before turning on source
           double desiredLevel(calParameters.sourceLevel);
           double calibratedVaunixLevel(0);
           double vaunixCalFactor(0);
           if(useVaunix) {
             REDDRAGONBase::GetVaunixCalFactor(desiredLevel, calParameters.srcFreq, calibratedVaunixLevel, vaunixCalFactor);
             if (ReddragonTrace) {
               cout << "DesiredLevel: " << desiredLevel 
                 << " Freq: " << calParameters.srcFreq 
                 << " calibratedVaunixLevel:" << calibratedVaunixLevel 
                 << " vaunixCalFactor: " << vaunixCalFactor 
                 << " ActualSourceLevel: " << desiredLevel - vaunixCalFactor
                 << endl;
             }
             // No need to apply vaunixCalFactor, this is a relative test, so close
             // to desired level is good enough
             RF.SetAutoCalLoadBoardExternalSource(calibratedVaunixLevel,calParameters.srcFreq); 
             RF.SetAutoCalLoadBoardExternalSourceOn();                      
             TIME.Wait(ExtSourceDelay);
           }
           else{
             RF.SetSource(calParameters.srcPin, SrcLevel, calParameters.srcFreq);
             TIME.Wait(SourceDelay);
           }

           RF.Prepare();
/*
           if (iffPath == 8)
           {
             RF_PORT port = RF_PORT(GetChanFromPinM(calParameters.msrPin));
             RF_BRICK brick      =  REDDRAGON_BRICK_PORT(port);
             RF_MODULE module     = REDDRAGON_PORT_MOD(port);
             RFDIAG.SetPortRcvIF(brick, module, RF_PORT_DIPLEXER_400MHZ, calParameters.ifDSA, RF_RD_FILTER_LP_1000MHZ);
             TIME.Wait(0.03);
           }


           if (iffPath == 16)
           {
              RF_PORT port = RF_PORT(GetChanFromPinM(calParameters.msrPin));
              RF_BRICK brick      =  REDDRAGON_BRICK_PORT(port);
              RF_MODULE module     = REDDRAGON_PORT_MOD(port);
              RFDIAG.SetIFFilter(brick, module, calParameters.msbFilter);
              RFDIAG.SetIFDSA(brick, module, calParameters.msbDSA);
              RFDIAG.SetPortRcvIF(brick, module, calParameters.diplexer, calParameters.ifDSA, calParameters.portFilter);
           }

*/
           if (LowSideLO)
             RF.SetMeasureLOFrequency(calParameters.msrPin, -calParameters.loOffset, calParameters.srcFreq);
           else
             RF.SetMeasureLOFrequency(calParameters.msrPin,  calParameters.loOffset, calParameters.srcFreq);
           IF_TESTER TIME.Wait( DigitizerDelay );

#if 0
           RF.StartMeasure(calParameters.msrPin);
           RF.Wait(calParameters.msrPin);

           FloatM1D fftArray(calParameters.digNumSamples / 2 + 1);
           FloatM1D simData(calParameters.digNumSamples / 2 + 1);
           RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, fftArray, simData);
           BoolS overRange = CheckOverRange(calParameters.msrPin);
           IntS binNum = BinNumberReal(calParameters.loOffset, calParameters.digSampleRate, calParameters.digNumSamples);
           FloatM refValue = fftArray[binNum];
#else // Need to add power averaging for the Vaunix source
           FloatS pAvgVal = 0.0;
           int pwrAvgs (useVaunix ? 8 : 1);
           FloatM1D freqArray;
           FloatM1D simData;
           freqArray.Resize(calParameters.digNumSamples / 2 + 1);
           simData.Resize(calParameters.digNumSamples / 2 + 1);
           //Get the Ref Value
           IntS loBin = BinNumberReal(calParameters.loOffset, calParameters.digSampleRate, calParameters.digNumSamples);
           REDDRAGON_TRACE_COUT << "LO Bin: " <<  loBin << endl;
           for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)
           {
             RF.StartMeasure(calParameters.msrPin);

             if (ReddragonTrace)
             {
               FloatM1D timeArray;
               FloatM1D simTimeArray;
               timeArray.Resize(calParameters.digNumSamples);
               simTimeArray.Resize(calParameters.digNumSamples);
               RF.ReadTimeDomain(calParameters.msrPin, RF_DATA_RAW, timeArray, simTimeArray);
               cout << "Ref TimeDomain Range : " << MATH.Max((timeArray) - MATH.Min(timeArray)) << endl;
             }

             REDDRAGON_TRACE_COUT << "ReadFrequencyDomain. Pin: " <<  calParameters.msrPin << endl;
             RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
         
             REDDRAGON_TRACE_COUT << "Check OverRange. Pin: " <<  calParameters.msrPin << endl;
             BoolS overRange = CheckOverRange(calParameters.msrPin);

             //dbm to mW to average
             FloatS dbmVal = freqArray[SITE_1][loBin];
             pAvgVal += MATH.Pow(10.0, (dbmVal/10.0)) ;
           }

           FloatM refValue = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm

//cout<<"Source Level: "<< calParameters.sourceLevel <<"\tMeasure Ref Value: "<< refValue <<endl;



#endif

           FloatS1D results(freqList.GetSize(), 0);
           for (int testFreqIndex = 0; testFreqIndex < freqList.GetSize(); ++testFreqIndex)
           {
             if (LowSideLO)
               RF.SetMeasureLOFrequency(calParameters.msrPin, -freqList[testFreqIndex], calParameters.srcFreq);
             else 
               RF.SetMeasureLOFrequency(calParameters.msrPin,  freqList[testFreqIndex], calParameters.srcFreq);
             TIME.Wait(3.0e-3);//  Always wait after setting frequency
             if (ReddragonTrace) DumpIFFVerifyParm(calParameters);
             loBin = BinNumberReal(freqList[testFreqIndex], calParameters.digSampleRate, calParameters.digNumSamples);             
#if 0
             RF.StartMeasure(calParameters.msrPin);
             RF.Wait(calParameters.msrPin);
             if (ReddragonTrace) CheckTimeDomain();
             RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, fftArray, simData);
             BoolS overRange = CheckOverRange(calParameters.msrPin);
             IntS binNum = BinNumberReal(freqList[testFreqIndex], calParameters.digSampleRate, calParameters.digNumSamples);

             FloatS testVal = fftArray[SITE_1][binNum];
#else // Need to add power averaging for the Vaunix source
           pAvgVal = 0.0;
           for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)
           {
             RF.StartMeasure(calParameters.msrPin);
             RF.ReadFrequencyDomain(calParameters.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
             BoolS overRange = CheckOverRange(calParameters.msrPin);

             //dbm to mW to average
             FloatS dbmVal = freqArray[SITE_1][loBin];
             pAvgVal += MATH.Pow(10.0, (dbmVal/10.0)) ;
           }
           
           FloatS testVal = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm
#endif
             FloatM calFactor;
             FloatM testFreq(freqList[testFreqIndex]);

             RF.ReadCalFactorsIF(calParameters.msrPin, testFreq, calFactor);

             if (ReddragonTrace) 
               cout<<"Bin Power: " <<  testVal <<  "\tCal Factor: " << calFactor[SITE_1]   <<"\tRef Value: " << refValue[SITE_1] <<endl; 

             IF_TESTER results[testFreqIndex] = testVal + calFactor[SITE_1] - refValue[SITE_1];

             //DataLog
             FloatS limitTol = REDDRAGONMeasureVerifyGetTolerance(calParameters.srcFreq, calParameters.msrLevel);

             REDDRAGON_TRACE_COUT << "ScaMsrTol = " << limitTol << endl;
             FloatS limitTarget;
             FloatS limitLow;
             FloatS limitHigh;

             limitTarget = 0; 
             FloatS ExtGenMeasureIff = 1.0;
             if (useVaunix)
                GetTaskParameter( "ExtGenMeasureIff", ExtGenMeasureIff, ExtGenMeasureIff);
             limitLow = limitTarget - (limitTol * ExtGenMeasureIff);
             limitHigh = limitTarget + (limitTol * ExtGenMeasureIff);

             StringS commentString;
             UnsignedS testID =  10000000 * iffPath + 100000 * testFreqIndex + calParameters.msrFreq / 1e6;
             commentString =  StringS("RD IFF Delta . FilterCombo: ") +    CONV.IntToString(iffPath+1) + StringS(". IFDSA: ") + CONV.FloatToString(calParameters.ifDSA) + StringS(". RFFreq: ") + CONV.FloatToString(calParameters.msrFreq / 1e6) +  StringS(" MHz. IFFreq: ") + CONV.FloatToString(freqList[testFreqIndex] / 1e6) +  StringS(" MHz.");
             if (calParameters.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
             {
                limitTarget = TR_NO_FLOAT;
                limitLow    = TR_NO_FLOAT;
                limitHigh   = TR_NO_FLOAT;
             }
             BoolS DlogBool;
             DlogBool &= pDatalogger->DLog(testID, calParameters.msrPin,  results[testFreqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, 3);

             if (ReddragonTrace) cout << "Filter Combo: : " << iffPath+1 << "\tRFFreq: " << calParameters.srcFreq << "\tTest Freq: " << testFreq << "\tDig Reading: " << testVal << "\tCal Factor: " << calFactor[SITE_1] <<"\tRef Value: "<< refValue   << "\tResult: " << results[testFreqIndex] << endl;

           } //For testFreqIndex           
           pDatalogger->DLogTestMessage(0, "\n");

           if (calParameters.plotResultsBool)
           {
             plotArray[0] = freqList;
             plotArray[rfFreqIndex+1] = results;
           }

           // Park the Vaunix and turn off source
           if(useVaunix) {
             RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,parkVaunixFreq); 
             TIME.Wait(ExtSourceDelay);              
             RF.SetAutoCalLoadBoardExternalSourceOff();
           }
           else {
             RF.SetSource(calParameters.srcPin, -119, 600e6);
             TIME.Wait(SourceDelay);              
           }

           RF.DeleteSetup("IFF_Setup_CW");                                 
         } //for RFFreq

         //Plot
         if (calParameters.plotResultsBool)
         {
           if (ReddragonTrace) cout << "Plotting results" << endl;
           StringS testerName = getenv("LTX_TESTER");
           plotInfo.xLabel = "Frequency";
           plotInfo.yLabel = "dBm";
           plotInfo.plotLimitString = "set yrange [-0.5:0.5];";  //If we sweep source level we will need to change this
           plotInfo.name = testerName + ". IFF Verify. Module: " +  CONV.IntToString(moduleNum) + ". RD Filter Combo: " + CONV.IntToString(iffPath + 1) + ". IF DSA: " + CONV.FloatToString(calParameters.ifDSA);
           plotResults(plotInfo, plotArray, plotLables);
         } //Plot
       } //for pin iter
     } //for iffPath.
   } // for freqRange
   // mark task end time
   EndTaskTimeTrace();

   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::DCVTaskExecute", "EXIT")

} // DCVTaskExecute


void REDDRAGONVerifyScalarMeasureIFFreq::CheckTimeDomain()
{
   FloatM1D timeArray;
   FloatM1D simTimeArray;
   timeArray.Resize(calParameters.digNumSamples);
   simTimeArray.Resize(calParameters.digNumSamples);
   RF.ReadTimeDomain(calParameters.msrPin, RF_DATA_RAW, timeArray, simTimeArray);
   cout << "TimeDomain Range : " << MATH.Max((timeArray) - MATH.Min(timeArray)) << endl;
}



FloatS1D REDDRAGONVerifyScalarMeasureIFFreq::GetFreqListIFFPath(int iffPath)
{

   FloatS1D freqList;
   FloatS freqStart;
   FloatS freqStop;
   FloatS freqStep;
   
   bool isWdsp = REDDRAGONBase::GetDigSlots(WdspHwType).any();
   IFFilterCombo filterCombo = REDDRAGON::filterCombos[iffPath];
   FCDigSettings fcDigSettings = GetFilterComboSetups(iffPath);
   // Set calparameters
   calParameters.sourceLevel = -20;  //This may change in loops
   calParameters.msrLevel    = 0;  //This may change in loops

   calParameters.loOffset =  fcDigSettings.LOOffset;
                    
   calParameters.diplexerFreq = GetDiplexerFrequency(filterCombo.diplexer);
   calParameters.portFilter = filterCombo.portFilter;
   GetPortFilterValues(filterCombo.portFilter, calParameters.portFilterType, calParameters.portFilterFreq);
   calParameters.msbFilter = filterCombo.msbFilter;
   GetMSBFilterValues(filterCombo.msbFilter, calParameters.msbFilterType, calParameters.msbFilterFreq);
  
   calParameters.hbFilterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombos[iffPath].dspFilterType;
   calParameters.hbFilterFreq = isWdsp ? calParameters.msbFilterFreq : (FloatS)filterCombos[iffPath].dspFilterFrequency;

   switch (iffPath)
   {
     case 0: //FC 1
        freqStart =  fcDigSettings.LOOffset;  freqStop = freqStart; freqStep = 1;
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples;//48000; 
        calParameters.digNumAverages = 1;
       break;
   case 6: //FC 7
        freqStart = 720000;  freqStop = 212543750; freqStep = 1.25e6; 
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples;
        calParameters.digNumAverages = 1;
       break;
   case 7:  //FC 8
        freqStart = 200e6;  freqStop = 400896000; freqStep = 1.25e6; //TODO MC Work with Samples Below 
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples; //TODO MC to improve testtime reduce this make sure you hit your if freqStep 
        calParameters.digNumAverages = 1;
       break;
   case 8:  //FC 9
        freqStart = 720000;  freqStop = 425087500; freqStep = 1.25e6; //TODO MC Work withhSamples Below 
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples;//TODO MC to improve testtime reduce this make sure you hit your if freqStep 
        calParameters.digNumAverages = 1;
       break;
   case 9: //FC 10
        freqStart = 2e6;  freqStop = 906e6; freqStep = 8e6; 
        calParameters.digSampleRate = fcDigSettings.ConverterRate; 
        calParameters.digNumSamples = fcDigSettings.Samples;
        calParameters.digNumAverages = 1;
       break;
   case 12: //FC 13
        freqStart = 883.2e6;  freqStop = 2.432e9; freqStep = 20.0e6; 
        calParameters.digSampleRate = fcDigSettings.ConverterRate; 
        calParameters.digNumSamples = fcDigSettings.Samples;
        calParameters.digNumAverages = 1;
       break;
   case 16:  //FC 17
        freqStart = 200e3;  freqStop = 9e6; freqStep = 100e3;  //TODO MC Work with Samples Below
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples; //TODO MC to improve testtime reduce this make sure you hit your if freqStep
        calParameters.digNumAverages = 1;
       break;
   default:
        freqStart = 200e3;  freqStop = 9e6; freqStep = 100e3; 
        calParameters.digSampleRate = fcDigSettings.ConverterRate;
        calParameters.digNumSamples = fcDigSettings.Samples; 
        calParameters.digNumAverages = 1;
       break;

   } //Switch (iffPath)

   if (ReddragonTrace) cout << "freqStart: " <<  freqStart << "\tfreqStep: " <<  freqStep << "\tfreqStop: " << freqStop << endl;
   int index = 0;
   freqList.Resize((freqStop-freqStart)/freqStep + 1);
   for (FloatS freq  = freqStart; freq  <= freqStop; freq  += freqStep)
   {
      freqList[index] = freq;
      ++index;
   }

   if (ReddragonTrace) for (int i = 0; i < freqList.GetSize(); ++i) cout << "IFF Freq: " << freqList[i] << endl;
   return freqList;
} //GetFreqListIFFPath(int iffPath)



void REDDRAGONVerifyScalarMeasureIFFreq::DumpIFFVerifyParm(structCalParameters IFFCalParm)
{
   cout << endl;
   cout << "IFF Setup Info." << endl;
   cout << "Source Port: " << IFFCalParm.srcPin << endl;
   cout << "Source Level: " << IFFCalParm.sourceLevel << endl;
   cout << "Source Freq: " << IFFCalParm.srcFreq << endl;
   cout << endl;

   cout << "Measure Port: " << IFFCalParm.msrPin << endl;
   cout << "Measure Level: " << IFFCalParm.msrLevel << endl;
   cout << "Measure Freq: " << IFFCalParm.msrFreq << endl;
   cout << " LO Offset: " <<   IFFCalParm.loOffset << endl;
   cout << endl;


   cout << "IFF Path: " << IFFCalParm.iffPath << endl;
   cout << "Port Diplexer: " << IFFCalParm.diplexerFreq << endl;
   cout << "Port Filter Type: " << IFFCalParm.portFilterType << endl;
   cout << "Port Filter Freq: " << IFFCalParm.portFilterFreq << endl;
   cout << endl;

   cout << "MSB Filter: " << IFFCalParm.msbFilter << endl;
   cout << "MSB Filter Freq: " <<  IFFCalParm.msbFilterFreq << endl;
   cout << endl;

   cout << "Dig Sample Rate: " << IFFCalParm.digSampleRate << endl;
   cout << "Dig Num Samples: " << IFFCalParm.digNumSamples << endl;
   cout << "Dig Num Averages: " << IFFCalParm.digNumAverages << endl;
   cout << "Dig FilterType " << IFFCalParm.hbFilterType << endl;
   cout << "Dig FilterFreq: " << IFFCalParm.hbFilterFreq << endl;
   cout << endl;

}


void REDDRAGONVerifyScalarMeasureIFFreq::AddIFFCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONBase::AddModCharParameters", "EXIT")
   // characterization parameters added here.
   if (ReddragonTrace) cout << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   AddCharParameter("PLOT RESULTS", "PLOT RESULTS", BoolS(false));
   AddCharParameter("IF DSA", "IF DSA", FloatS(3.0));
   AddCharParameter("SelectedFreqRange", "0 = All Freq Ranges, 1 = <=MaxSourceFreq, 2 = 6GHz to 8GHz", IntS(0));
   AddCharParameter("UseExtSourceAbove6GHz", "True=Cal using External Source for 6GHz to 8 GHz", BoolS(false));

   REDDRAGON_TRACE("REDDRAGONBase::AddModCharParameters", "EXIT")
}


void REDDRAGONVerifyScalarMeasureIFFreq::GetIFFCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONBase::GetIFFCharParameters", "ENTER")
   StringS OpvarString  = "PLOT FFT";
   //  if (!GetCharParameter("PLOT FFT", calParameters.plotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   // REDDRAGON_TRACE("plotEnable = ",  calParameters.plotEnable)

   OpvarString  = "PLOT RESULTS";
   if (!GetCharParameter("PLOT RESULTS", calParameters.plotResultsBool)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.plotResultsBool)

   OpvarString  = "IF DSA";
   if (!GetCharParameter("IF DSA", calParameters.ifDSA)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("IF DSA = ",  calParameters.ifDSA)

   OpvarString  = "SelectedFreqRange";
   if (!GetCharParameter("SelectedFreqRange", SelectedFreqRange)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("SelectedFreqRange = ",  SelectedFreqRange)

   OpvarString  = "UseExtSourceAbove6GHz";
   if (!GetCharParameter("UseExtSourceAbove6GHz", UseExtSourceAbove6GHz)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("UseExtSourceAbove6GHz = ",  UseExtSourceAbove6GHz)
/*
   OpvarString  = "IFF PATH";
   if (!GetCharParameter("IFF PATH", calParameters.iffPath)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.iffPath)

*/
} //GetModCharParameters()


// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONVerifyScalarMeasureIFFreq::TaskCleanup(bool is_reset) { // Cleanup hardware setup
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::TaskCleanup", "ENTER")

   // Undo your hardware cleanup here. This function will be called in case of a user reset.

   pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);


   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::TaskCleanup", "EXIT")
}

void REDDRAGONVerifyScalarMeasureIFFreq::UpdateCharParams() {         // Used to update Char parameters
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::UpdateCharParams", "ENTER")

   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::UpdateCharParams", "EXIT")
}

void REDDRAGONVerifyScalarMeasureIFFreq::GetCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::GetCharParameters", "ENTER")

   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::GetCharParameters", "EXIT")
} // GetCharParameters()

void REDDRAGONVerifyScalarMeasureIFFreq::GetTaskParameters() {    // Encapsulates getting all of the Task Parameters used in this task
   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::GetTaskParameters", "ENTER")

   REDDRAGON_TRACE("REDDRAGONVerifyScalarMeasureIFFreq::GetTaskParameters", "EXIT")
} // GetTaskParameters()



UDSTASK_CLASS(REDDRAGONVerifyScalarMeasureIFFreq)


