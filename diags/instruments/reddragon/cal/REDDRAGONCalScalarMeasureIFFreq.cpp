// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalScalarMeasureIFFreq.cpp
// Description: REDDRAGON DCV source file
//

#include "REDDRAGONCalScalarMeasureIFFreq.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "reddragon_cal_object.h"

using namespace DCV;
using namespace REDDRAGON;  // REDDRAGON idriver Namespace





void REDDRAGONCalScalarMeasureIFFreq::InitParams()
{               // Used to initialize Task data
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::InitParams", "ENTER")
   AddIFFCharParameters();
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::InitParams", "EXIT")
}

void REDDRAGONCalScalarMeasureIFFreq::TaskSetup() {                // Hardware setup
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::TaskSetup", "ENTER")
   
    //skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::TaskSetup", "EXIT");
        return;
    }

   GET_CHAR_PARAM_INT( SelectedFreqRange, 0, 0, 2)
   GET_CHAR_PARAM_BOOL( UseExtSourceAbove6GHz, false) 

   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::TaskSetup", "EXIT")
}

void REDDRAGONCalScalarMeasureIFFreq::DCVTaskExecute() {        // Used to execute a Task


   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::DCVTaskExecute", "ENTER")

   //skip if setup failed unless Continue on Fail is true or in simulator mode
   if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
   {
       REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::DCVTaskExecute", "EXIT");
       TaskPass = false;
       return;
   }

   // Set All RF Hardware to a know default condition
   RF.Initialize();
   IF_TESTER TIME.Wait(InitializeDelay);

   // Use generic datalogger
   pDatalogger->useRegistry(localRegistry);

   // Get Characterization Parameters
   GetIFFCharParameters();

   // Additional measurements for ModTest
   BoolS modTest = REDDRAGONBase::FactoryMode; 

   // Open the AutoCalLoadBoard for use if it is not open
   REDDRAGON_TRACE("AutoCalLbStatus=",  AutoCalLbStatus)
   IF_TESTER if (AutoCalLbStatus != RF_AUTOCAL_OK)
   {
      REDDRAGON_TRACE("OpenAutoCalLoadBoard", "")
      AutoCalLbStatus = RF.OpenAutoCalLoadBoard();
      REDDRAGON_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
   }
   IF_TESTER if (AutoCalLbStatus != RF_AUTOCAL_OK) throw TaskIncompleteException("CalScaMsrIFFreq Auto Cal Loadboard Not Open");

   pDatalogger->DLogTestTitle("REDDRAGONCalScalarMeasure_IF_DeltaFreq");

   // Set the REDDRAGON drivers to use Nominal Calfactors for all Measurements ( Everything else is assumed calibrated )
   //IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL_MSR);

   IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_ALL);

   RFFactorTypeS factorTypeS = (RF_CALIBRATION_COEFFICIENT_TYPE)REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN;
   
   //object containing rules to select a filter combo
   const FCParams * filterComboDecision = GetAllDigParams().paramsToDetermineFC;

    // Use Vaunix ALB source?
    BoolS useVaunix = false; // true on freqRngNum=2
    IntS maxFreqRngNum = 1;

    FloatS maxFreqRng2 = 8.0e9;
    FloatS maxMsrFreq = maxFreqRng2;
    REDDRAGON_TRACE_VAL(maxFreqRng2)
    
    REDDRAGON_TRACE_COUT << "RFDIAG.GetMaxMeasureFrequency();" << endl;
    IF_TESTER maxMsrFreq = RFDIAG.GetMaxMeasureFrequency();
    REDDRAGON_TRACE_VAL(maxMsrFreq)

    if( (maxMsrFreq == maxFreqRng2) || UseExtSourceAbove6GHz)
    {
        maxFreqRngNum = 2;
    }
    REDDRAGON_TRACE_VAL(maxFreqRngNum)

    // freqRng1 is 600MHz to 8.5GHz using 12GHz Gen
    // freqRng1 is 600MHz to 6.0GHz using 6GHZ Gen
    // freqRng2 is >6GHz to 8.0GHz using Vaunix Gen
    for( IntS freqRngNum = 1; freqRngNum<=maxFreqRngNum; ++freqRngNum)
    {
        // Vaunix
        if( freqRngNum==2)
        {
            useVaunix=true; // equivalent to freqRngNum==2
        }
        else
        {
            useVaunix=false; // equivalent to freqRngNum==1
        }
        REDDRAGON_TRACE_VAL(freqRngNum)
        REDDRAGON_TRACE_VAL(useVaunix)

        // Skip non-selected Freq Ranges
        REDDRAGON_TRACE_VAL(SelectedFreqRange)
        bool isSelectedFreqRange = (SelectedFreqRange == freqRngNum);
        REDDRAGON_TRACE_VAL(isSelectedFreqRange)
        if( SelectedFreqRange!=0  && !isSelectedFreqRange  )  // 0 = do all freq ranges
        {
            cout << "Skipping Non-Selected Frequency Range " << freqRngNum << endl;
            continue;
        }

        //---------------
	      // Get Port List
        //---------------

        if(useVaunix)
        {
            //Cal Vaunix first, it is using its own Port List and will overwrite the 1 port per module
            Get_6GhzTo8GhzSourceFactors(ForceExternalSourceCal, -30, 10, 1, 1, false); // calibrates the Vaunix starting at -30dBm to +10dBm in 1dB steps average 1. later GetVaunixCalFactor() is called to program the Vaunix accurately

	        REDDRAGON_TRACE_COUT << "GetPortList(RF_SETUP_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz);" << endl;
            pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_EXTERNAL_SOURCE, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModuleRemoveEqualBelow6GHzAbove8GHz);

            REDDRAGON_TRACE_COUT << "Get_6GhzTo8GhzSourceFactors();" << endl;
            //IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn(); // TODO: May be needed?
        }
        else
        {
            REDDRAGON_TRACE_COUT << "GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule)" << endl;
            pCalList = pREDDRAGONCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, RF_FREQUENCY_LIST_PER_PORT_GROUP, &MapFFFToOnePortPerModule); // fffMap (*myFuncPtr) (fffMap myFFFMaps)
        
            REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOff "  << std::endl;
            IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
        }

        RFCalPortFreqList::iterator calListIter;

        int numBricks = RFDIAG.GetNumBricks();
        if (ReddragonTrace)   cout << "Number of bricks:" << numBricks << endl;

        FloatS1D calFactors;
        FloatS2D plotArray;
        FloatS2D dumpData;
        StringS1D plotLables;

        //------------------
        // Filter Combo Loop
        //------------------
        // Get the appropriate filter combo indexs for WDSP or DIGHB
        FilterComboList calibratedFilterCombos = GetCalibratedFilterCombos();

//        bool isWdsp = REDDRAGONBase::GetDigSlots(WdspHwType).any();

        for(auto fCIndex : calibratedFilterCombos)
        {
            int fCNum = fCIndex + 1;
            REDDRAGON_TRACE_VAL(fCNum)

            int iffPath = fCIndex;
            REDDRAGON_TRACE_VAL(iffPath)

            //if ((isWdsp) &&  (fCNum==1)) continue;

            // Skip FC1 unless in Factory Mode
            if(!modTest && fCNum == 1){

                REDDRAGON_TRACE_COUT << "Not in Factory Mode, Skipping FilterCombo Number " << IntS(fCNum) << endl;
                continue;
            }


            // Skip non-selected IF Path. 0 means all IF Path
            if( (calParameters.iffPath!=0) && (calParameters.iffPath!=fCNum) )
            {
                REDDRAGON_TRACE_COUT << "Skipping Non-Selected IF Path Number " << fCNum << endl;
                continue;
            }

            FCDigSettings fcDigSettings = GetFilterComboSetups(fCIndex);
            calParameters.refIFFreq = fcDigSettings.LOOffset;;

           // IF Freq List
           FloatS1D freqList = GetFreqListIFFPath(iffPath);
           calFactors.Resize( freqList.GetSize(), 0.0);
           SetParametersIFFPath(iffPath);

           for (calListIter = pCalList->begin(); calListIter != pCalList->end(); calListIter++)
           {
              FloatM1D rfFreqsM1D(10000,0);
              FloatM1D tmpFreqsM1D = (*calListIter).FrequencyList;
              int freqCount =0;
              for (int rfFreqIndex = 0; rfFreqIndex < tmpFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
              {
                 if (!REDDRAGON_SUPPORT::DoesFCSupportThisFreq(fCNum, double(tmpFreqsM1D[SITE_1][rfFreqIndex]), filterComboDecision))
                     continue;
                 rfFreqsM1D[SITE_1][freqCount]=tmpFreqsM1D[SITE_1][rfFreqIndex];
                 ++freqCount;
              }

              rfFreqsM1D.Resize(freqCount);

              calParameters.srcPin = (*calListIter).PairedPort[0];
              calParameters.msrPin = (*calListIter).Ports[0];

              RF_PORT port = RF_PORT(GetChanFromPinM(calParameters.msrPin));
              RF_BRICK brick      =  REDDRAGON_BRICK_PORT(port);
              RF_MODULE module     = REDDRAGON_PORT_MOD(port);
              int moduleNum = (brick - 1) * 4 + module;

              REDDRAGON_TRACE_COUT << "Path: " <<  iffPath    << "\tsrcPin " << calParameters.srcPin << "\tmsrPin: " << calParameters.msrPin << "\tBrick: " << brick <<  "\tModule: " << module  << endl;
              
              if( !REDDRAGONBase::isPortSelected(port) )
              {
                 cout << "Skipping Module " << moduleNum << endl;
                 continue;
              }
                
              for (int rfFreqIndex = 0; rfFreqIndex < rfFreqsM1D[SITE_1].GetSize(); ++rfFreqIndex)
              {
                 calParameters.msrFreq = calParameters.srcFreq = rfFreqsM1D[SITE_1][rfFreqIndex];             
                 plotArray.Resize(rfFreqsM1D[SITE_1].GetSize() + 1, freqList.GetSize());
                 plotLables.Resize(rfFreqsM1D[SITE_1].GetSize() + 1);
                 plotLables[0] = "Frequency";
                 plotLables[rfFreqIndex + 1] = "RF Freq: " + CONV.FloatToString(calParameters.msrFreq);
                 // Use Negative LO for filter combo 13 when LO generator frequency goes above 10GHz
                 // Also use Negative LO for freq > 8.5GHz
                 BoolS NegativeLO = ((calParameters.msrFreq > 7.2e9) && (fCNum == 13)) || (calParameters.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC); 

                 for ( calParameters.ifDSA = 0; calParameters.ifDSA <=31.75; calParameters.ifDSA = calParameters.ifDSA + 0.25)
                 {
                    if (calParameters.ifDSA != 3) continue;
        
                    for ( calParameters.msbDSA = 0; calParameters.msbDSA <= 31.75; calParameters.msbDSA =calParameters.msbDSA + 0.25)
                    {
                       if (calParameters.msbDSA != 0) continue;

                       if (ReddragonTrace) DumpIFFCalParm(calParameters);
                       calFactors = 0.0;

                       
                       // Use zero calfactors for filter combo 1
                       if(iffPath != 0) 
                       {
                         // Measure the IFF response
                         calFactors = CharacteriseIFFPaths(calParameters, freqList, useVaunix, NegativeLO);
                       }
                       else
                       {
                         // Zero out the calfactors
                         calFactors.Resize( freqList.GetSize(), 0.0); 
                       }
                       
                       //DataLog and Set CalFactors
                       BoolS DlogBool;
                       for (int freqIndex = 0; freqIndex <  freqList.GetSize(); ++freqIndex)
                       {
                           // DLog Test ID
                           UnsignedS testID =  (calParameters.msrFreq/1e6)-1 + freqIndex*1e4 + iffPath*1e7;

                          // DLog Comment
                          StringS commentString ="";
                          commentString +=  
                              StringS("Cal Msr Scalar IFF dGain: ") 
                                 + StringS(" FC") + CONV.IntToString(iffPath+1)
                                 + StringS(" RF") + IntS(rfFreqIndex+1).GetText() + StringS("=") + CONV.FloatToString(calParameters.msrFreq / 1e6)  +  StringS("MHz")
                                 + StringS(" IF") + IntS(freqIndex+1).GetText() + StringS("=") + CONV.FloatToString(freqList[freqIndex] / 1e6) + StringS("MHz") 
                                 + StringS(" IFDSA") + StringS("=") + CONV.FloatToString(calParameters.ifDSA) 
                                 + StringS(" MSBDSA") +StringS("=")+ CONV.FloatToString(calParameters.msbDSA);


                          //TODO Get Limits for Each path
                          //Limits from SVM for +/- 90MHZ Path 8.
                          //IFF filter path spec needs +/-16
                          FloatS  limitTarget = 0;
                          FloatS  limitLow = -20.0;
                          FloatS  limitHigh = +16.0;
                          // spr194092 - limits wide open for freq > 8.5GHz
                          if (calParameters.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
                          {
                            limitTarget = TR_NO_FLOAT;
                            limitLow = TR_NO_FLOAT;
                            limitHigh = TR_NO_FLOAT;
                          }

                          DlogBool &= pDatalogger->DLog(testID, calParameters.msrPin,  calFactors[freqIndex],  limitTarget,  limitLow,  limitHigh, DLOG_SCALE_NONE,  DLOG_UNIT_DB,  commentString, 3);

                       } ///end of dLog

                       pDatalogger->DLogTestMessage( 0, "" );// blank line after IF freq loop

                       //interleve frequency and calfactor
                       std::vector<double> calFactorArray;
                       
                       for (int i=0; i<1000; ++i)
                           calFactorArray.push_back(0);

                       int index =0;
                       for (int freqIndex = 0; freqIndex <  freqList.GetSize(); ++freqIndex)
                       {
                          calFactorArray[index] = freqList[freqIndex];
                          if (ReddragonTrace)  cout << "CalFactorArray. Frequency: " << calFactorArray[index];
                          ++index;
                          calFactorArray[index] = calFactors[freqIndex];
                          if (ReddragonTrace)  cout << "\tCalFactor: " << calFactorArray[index] << endl;
                          ++index;
                       }

                       //get the cafile index
                       //The Driver always reads msbDSAKEY, ifDSAKey = 1
                       IntS msbDSACFIndex = 1; //calParameters.msbDSA / 0.25 + 1 ;
                       IntS ifDSACFIndex = 1; //calParameters.ifDSA / 0.25 + 1 ;


                       //SetCalFactors
                       REDDRAGON_TRACE_COUT << "CalFactor Keys for IFF Path: " << iffPath   << "\tModule: " << moduleNum  << "\tIF DSA index: " << ifDSACFIndex    << "\tDiplexer: " << calParameters.diplexer + 1 << "\tIF Port Filter: " << calParameters.portFilter + 1 << "\tMSB DSA: " << msbDSACFIndex << "\tMSB Filter: " << calParameters.msbFilter + 1 << "\tHB Filter: " << calParameters.hbFilter << "\tHB Converter: " <<  calParameters.hbConverter << "\tRF Freq: " << calParameters.msrFreq << "\tCalFactorArray[0]: " << calFactorArray[0] << endl;
                       //cout << "CalFactor Keys for Module: "<< moduleNum <<"\tIFF Path: " << iffPath << "\tIF DSA index: " << ifDSACFIndex    << "\tDiplexer: " << calParameters.diplexer + 1 << "\tIF Port Filter: " << calParameters.portFilter + 1 << "\tMSB DSA: " << msbDSACFIndex << "\tMSB Filter: " << calParameters.msbFilter + 1 << "\tHB Filter: " << calParameters.hbFilter  << "\tHB Converter: " <<  calParameters.hbConverter << "\tRF Freq: " << calParameters.msrFreq << "\tCalFactorArray[0]: " << calFactorArray[0] << endl;
                       pREDDRAGONCalObj->Set(factorTypeS, moduleNum, ifDSACFIndex, calParameters.diplexer + 1, calParameters.portFilter + 1, msbDSACFIndex , calParameters.msbFilter + 1,  calParameters.hbFilter , calParameters.hbConverter, calParameters.msrFreq, calFactorArray);

                       //get and print calfactors
                       if (ReddragonTrace)
                       {
                          double *calfileIFFData = pREDDRAGONCalObj->Get(factorTypeS, moduleNum, ifDSACFIndex, calParameters.diplexer + 1, calParameters.portFilter + 1, msbDSACFIndex , calParameters.msbFilter + 1, calParameters.hbFilter, calParameters.hbConverter+1, calParameters.msrFreq);
                          int index = 0;
                          for (int freqIndex = 0; freqIndex <  freqList.GetSize(); ++freqIndex)
                          {
                             cout << "Returned CalFactorArray. Frequency: " << calFactorArray[index];
                             ++index;
                             cout << "\tCalFactor: " << calFactorArray[index] << endl;
                             ++index;
                          }
                       }
                       //Set the plot data for this Module and Path
                       plotArray[0] = freqList;
                       plotArray[rfFreqIndex+1] = calFactors;

                    } //For msbDSA

                 } //For ifDSA

              } //for RFFreq
                //Plot
              if (calParameters.plotResultsBool)
              {
                 REDDRAGON_TRACE_COUT << "Plotting results" << endl;
                 StringS testerName = getenv("LTX_TESTER");
                 plotInfo.xLabel = "Frequency";
                 plotInfo.yLabel = "dBm";
                 plotInfo.plotLimitString = "set yrange [-20:6];";   //+/- 8db isfrom the functional spec of +/- 90Mhz Path 8
                 plotInfo.name = testerName + ". Module: " +  CONV.IntToString(moduleNum) + ". RD Filter Combo: " + CONV.IntToString(iffPath + 1);
                 plotResults(plotInfo, plotArray, plotLables);
              } //Plot
           } //for pin iter
        } //for iffPath.
   }
     // restore cal mode
   pREDDRAGONCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);

   // mark task end time
   EndTaskTimeTrace();

   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::DCVTaskExecute", "EXIT")

} // DCVTaskExecute



FloatS1D  REDDRAGONCalScalarMeasureIFFreq::CharacteriseIFFPaths(structCalParameters calParameters, FloatS1D freqList, BoolS useVaunix, BoolS NegativeLO)
{

   REDDRAGON_TRACE_COUT << "Entering CharacteriseIFFPaths " <<  endl;
//make a copy of cal parameters
   structCalParameters IFFCalParm = calParameters;

   FloatM1D freqArray;
   FloatM1D simData;
   freqArray.Resize(IFFCalParm.digNumSamples / 2 + 1);
   simData.Resize(IFFCalParm.digNumSamples / 2 + 1);
   FloatS1D calArray;
   calArray.Resize(freqList.GetSize());
   
   int pwrAvgs = 1;
   int sumBins = 0; //This is for non-coherent fix of external source

   if( useVaunix )
   {
     REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard(IFFCalParm.msrPin, RF_AUTOCAL_EXTERNAL_SOURCE)" << endl;
     IF_TESTER RF.ConnectAutoCalLoadBoard(IFFCalParm.msrPin, RF_AUTOCAL_EXTERNAL_SOURCE);
     pwrAvgs = 8;
     sumBins = 5;  //+-sumBins from carrier
   }
   else
   {
     REDDRAGON_TRACE_COUT << "RF.ConnectAutoCalLoadBoard(IFFCalParm.srcPin, IFFCalParm.msrPin, RF_AUTOCAL_THRU_10DB)" << endl;
     IF_TESTER RF.ConnectAutoCalLoadBoard(IFFCalParm.srcPin, IFFCalParm.msrPin, RF_AUTOCAL_THRU_10DB);
   }
   IF_TESTER TIME.Wait( ALBConnectDelay ); 

   if( !useVaunix )
     RF.DefineSetup("IFF_Setup_CW", IFFCalParm.srcPin, RF_SOURCE_CW);

   REDDRAGON_TRACE_COUT << "DefineSetup. IFF_Setup_CW  msrPorts: " <<  IFFCalParm.msrPin    << endl;
   RF.DefineSetup("IFF_Setup_CW", IFFCalParm.msrPin, RF_MEASURE);

   REDDRAGON_TRACE_COUT << "Resolve Setup. IFF_Setup_CW" << endl;
   RF.ResolveSetup("IFF_Setup_CW");

   if ( IS_TESTER && RFDIAG.GetSetupResolved() == false)
   {
      cout << "Resolve Failed. Port: " << IFFCalParm.srcPin  << endl;
      calArray = 0;
      return (calArray);
   }
   REDDRAGON_TRACE_COUT << "SelectSetup: IFF_Setup_CW." << endl;
   RF.SelectSetup("IFF_Setup_CW");

   FloatS SrcLevel = -20;
   REDDRAGON_TRACE_COUT << "RF SetSource. Pin: " << IFFCalParm.srcPin   << "\tSrcLevel: " << SrcLevel << "\tRF Frequency: " << IFFCalParm.srcFreq  << endl;

   REDDRAGON_TRACE_COUT << "RF.SetTimeout(1); "<< endl;
   RF.SetTimeout(1);

   UnsignedS numUTPavgs = IFFCalParm.digNumAverages; //1
   // msrLevel shouldn't be 0 for freq > 8.5Ghz
   if  (IFFCalParm.msrFreq > REDDRAGON_MAX_FREQUENCY_SPEC)
   {
        calParameters.msrLevel = 10.0; // force the same msr path4 as freqs <= 8.5GHz
        SrcLevel = -10;
        numUTPavgs =  8;               // for decent SNR  > 8.5GHz
   }      
   else
        calParameters.msrLevel = calParameters.sourceLevel; 
   
   REDDRAGON_TRACE_COUT << "SetDigitizer. msrPin: " <<  IFFCalParm.msrPin << endl;
   RF.SetDigitizer(IFFCalParm.msrPin, IFFCalParm.digSampleRate, UTL_VOID, IFFCalParm.digNumSamples, IFFCalParm.hbFilterType, IFFCalParm.hbFilterFreq, RFPrecisionS(RF_HIGH_PRECISION), numUTPavgs, RFAverageModeS(RF_AVERAGE_UTP), UnsignedS(1), BoolS(false), BoolS(false), BoolS(false));


    
   REDDRAGON_TRACE_COUT << "SetMeasureUser. msrPin: " <<  IFFCalParm.msrPin << endl;
   if(NegativeLO)
     RF.SetMeasureUser(calParameters.msrPin, RF_SCALAR, calParameters.msrLevel, calParameters.msrFreq, -calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);
   else
     RF.SetMeasureUser(calParameters.msrPin, RF_SCALAR, calParameters.msrLevel, calParameters.msrFreq,  calParameters.loOffset, calParameters.portFilterType, calParameters.portFilterFreq, calParameters.diplexerFreq);

   REDDRAGON_TRACE_COUT << "RF.Prepare();"  << endl;
   RF.Prepare();

   //Now we can safely program the source to the expected level
   double calibratedVaunixLevel = 0;
   double vaunixCalFactor = 0;
   if( useVaunix )
   {
       GetVaunixCalFactor(SrcLevel, IFFCalParm.srcFreq, calibratedVaunixLevel, vaunixCalFactor);

       REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSource (" << calibratedVaunixLevel << "," << IFFCalParm.srcFreq << ") "  << std::endl;
       IF_TESTER RF.SetAutoCalLoadBoardExternalSource (calibratedVaunixLevel, IFFCalParm.srcFreq);
       REDDRAGON_TRACE_COUT << "RF.SetAutoCalLoadBoardExternalSourceOn "  << std::endl;
       IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOn();
       IF_TESTER TIME.Wait( ExtSourceDelay );
   }
   else
   {
       REDDRAGON_TRACE_COUT << "RF.SetSource(IFFCalParm.srcPin, SrcLevel, IFFCalParm.srcFreq)" << endl;
       RF.SetSource(IFFCalParm.srcPin, SrcLevel, IFFCalParm.srcFreq);
       IF_TESTER TIME.Wait( 3.0e-3 );
   }
   


//**************************************************************
//Ref Measurement
//TODO Sort this out
   //FloatS refIFFreq = 288e6;
   FloatS refIFFreq = calParameters.refIFFreq;
   if(NegativeLO) 
     RF.SetMeasureLOFrequency(IFFCalParm.msrPin, -refIFFreq, IFFCalParm.srcFreq); //Use negative LO for filter combo 13 (all freqs) and for all FCs > 8.5GHz 
   else 
     RF.SetMeasureLOFrequency(IFFCalParm.msrPin,  refIFFreq, IFFCalParm.srcFreq); //Use positive LO for others. 

   REDDRAGON_TRACE_COUT << "REF IF Frequency: " << refIFFreq << endl;

   IF_TESTER TIME.Wait( DigitizerDelay + 0.02 );
   REDDRAGON_TRACE_COUT << "Start Measure" << endl;

   FloatS pAvgVal = 0.0;
   
   for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)
   {

        RF.StartMeasure(IFFCalParm.msrPin);
        
        if (ReddragonTrace)
        {
          FloatM1D timeArray;
          FloatM1D simTimeArray;
          timeArray.Resize(IFFCalParm.digNumSamples);
          simTimeArray.Resize(IFFCalParm.digNumSamples);
          IF_TESTER 
          {
          RF.ReadTimeDomain(IFFCalParm.msrPin, RF_DATA_RAW, timeArray, simTimeArray);
          }
          else
          {
              timeArray = simTimeArray;
          }
          cout << "Ref TimeDomain Range : " << MATH.Max((timeArray) - MATH.Min(timeArray)) << endl;
        }
        
        
        
        REDDRAGON_TRACE_COUT << "ReadFrequencyDomain. Pin: " <<  IFFCalParm.msrPin << endl;
        IF_TESTER
        {
           RF.ReadFrequencyDomain(IFFCalParm.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
        }
        else
        {
           freqArray = simData;
        }
        
        REDDRAGON_TRACE_COUT << "Check OverRange. Pin: " <<  IFFCalParm.msrPin << endl;
        BoolS overRange = CheckOverRange(IFFCalParm.msrPin);
        
        
        //Get the Ref Value
        IntS loBin  = BinNumberReal(refIFFreq, IFFCalParm.digSampleRate, IFFCalParm.digNumSamples);
        REDDRAGON_TRACE_COUT << "LO Bin: " <<  loBin << endl;

        //dbm to mW to average
        FloatS dbmVal = freqArray[SITE_1][loBin];
        FloatS mWVal  = MATH.Pow(10.0, (dbmVal/10.0));
        
        for (int binItr = 1; binItr <= sumBins; ++binItr)
        {
            FloatS lowerdBmVal = freqArray[SITE_1][loBin-binItr];
            FloatS upperdBmVal = freqArray[SITE_1][loBin+binItr];
            
            mWVal += MATH.Pow(10.0, (lowerdBmVal/10.0));  //Fc - bin#
            mWVal += MATH.Pow(10.0, (upperdBmVal/10.0));  //FC + bin#
        }
        pAvgVal += mWVal; //MATH.Pow(10.0, (dbmVal/10.0)) ;
   }

   FloatS refValue = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm
   REDDRAGON_TRACE_COUT << "IF Ref Frequency : " <<  refIFFreq  << "\tRef Value: " <<  refValue << endl;
   //cout <<"SrcLevel: "<< SrcLevel << "IF Ref Frequency : " <<  refIFFreq  << "\tRef Value: " <<  refValue << endl;
//End of refFrequency

//*****************************************************
   if (ReddragonTrace) DumpIFFCalParm(IFFCalParm);

   for (int freqIndex = 0; freqIndex < freqList.GetSize(); ++freqIndex)
   {
      IFFCalParm.loOffset = freqList[freqIndex];
      REDDRAGON_TRACE_COUT << "Set LO Frequency: " << IFFCalParm.loOffset << endl;
      if (NegativeLO) 
        RF.SetMeasureLOFrequency(IFFCalParm.msrPin, -IFFCalParm.loOffset, IFFCalParm.srcFreq);
      else
        RF.SetMeasureLOFrequency(IFFCalParm.msrPin,  IFFCalParm.loOffset, IFFCalParm.srcFreq);
      TIME.Wait(3.0e-3);//  Always wait after setting frequency

      IntS loBin  = BinNumberReal(IFFCalParm.loOffset, IFFCalParm.digSampleRate, IFFCalParm.digNumSamples);

      pAvgVal = 0.0;       
      for (int avgIter = 0; avgIter <pwrAvgs; ++avgIter)
        {
          RF.StartMeasure(IFFCalParm.msrPin);
          IF_TESTER RF.ReadFrequencyDomain(IFFCalParm.msrPin, RF_LOG_DBM, RF_DATA_RAW, freqArray, simData);
          BoolS overRange = CheckOverRange(IFFCalParm.msrPin);
              
        //dbm to mW to average
        FloatS dbmVal = freqArray[SITE_1][loBin];
        FloatS mWVal  = MATH.Pow(10.0, (dbmVal/10.0));
        
        for (int binItr = 1; binItr <= sumBins; ++binItr)
        {
            FloatS lowerdBmVal = freqArray[SITE_1][loBin-binItr];
            FloatS upperdBmVal = freqArray[SITE_1][loBin+binItr];
            
            mWVal += MATH.Pow(10.0, (lowerdBmVal/10.0));  //Fc - bin#
            mWVal += MATH.Pow(10.0, (upperdBmVal/10.0));  //FC + bin#
        }
        pAvgVal += mWVal; //MATH.Pow(10.0, (dbmVal/10.0)) ;

    }
       calArray[freqIndex] = 10.0 * MATH.Log( pAvgVal/pwrAvgs );  //mW to dBm
        
      //REDDRAGON_TRACE_COUT 
      REDDRAGON_TRACE_COUT << "IF Frequency : " <<  IFFCalParm.loOffset  << "\tLO Bin: " <<  loBin << "\tCal Value: " <<  calArray[freqIndex] << endl;

      if (IFFCalParm.plotEnable)
      {
         FloatS2D fftPlotData;
         StringS1D plotLables(2);
         plotLables[0] = "Frequency";
         plotLables[1] = "FFT";

         fftPlotData.Resize(2, IFFCalParm.digNumSamples / 2 + 2);
         FloatS fftFreq = 0;
         FloatS stepSize = IFFCalParm.digSampleRate / IFFCalParm.digNumSamples; //Frequency steps
         for (int fftFreqIndex = 0; fftFreqIndex <  IFFCalParm.digNumSamples / 2 + 1; ++fftFreqIndex)
         {
            fftPlotData[0][fftFreqIndex + 1] = fftFreq;
            fftPlotData[1][fftFreqIndex + 1] = freqArray[SITE_1][fftFreqIndex];
            fftFreq += stepSize;
         }

         StringS testerName = getenv("LTX_TESTER");
         plotInfo.xLabel = "Frequency";
         plotInfo.yLabel = "dbm";
         plotInfo.plotLimitString = "set yrange [-120:0];";
         plotInfo.name = testerName + ". Reddragon IFF Cal. FFT. " + CONV.FloatToString(IFFCalParm.loOffset);
         plotResults(plotInfo, fftPlotData, plotLables);
      } //If Plot enabled
   } //FreqIndex

   calArray -= refValue;

   // Park the Vaunix and turn off source
   if(useVaunix) {
     IF_TESTER RF.SetAutoCalLoadBoardExternalSource(parkVaunixLevel,parkVaunixFreq); 
     IF_TESTER RF.SetAutoCalLoadBoardExternalSourceOff();
   }

   RF.DeleteSetup("IFF_Setup_CW");
   return (calArray);
} //CharacteriseIFFPaths





void REDDRAGONCalScalarMeasureIFFreq::SetParametersIFFPath(int iffPath)
{
   bool isWdsp = REDDRAGONBase::GetDigSlots(WdspHwType).any();
   calParameters.diplexer = filterCombos[iffPath].diplexer;
   calParameters.diplexerFreq = GetDiplexerFrequency(calParameters.diplexer);
   calParameters.portFilter = filterCombos[iffPath].portFilter;
   GetPortFilterValues(calParameters.portFilter, calParameters.portFilterType, calParameters.portFilterFreq);


   calParameters.msbFilter = filterCombos[iffPath].msbFilter;
   GetMSBFilterValues(calParameters.msbFilter, calParameters.msbFilterType, calParameters.msbFilterFreq);

   calParameters.hbFilterType = isWdsp ? DSP_FILTER_LOW_PASS : filterCombos[iffPath].dspFilterType;
   calParameters.hbFilterFreq = isWdsp ? calParameters.msbFilterFreq : (FloatS)filterCombos[iffPath].dspFilterFrequency;
                       
   //Used as cal key
   if (calParameters.hbFilterType == DSP_FILTER_BANDPASS && calParameters.hbFilterFreq == 300e6)
       calParameters.hbFilter =  HB_FILTER_BP_300MHZ;
   else if (calParameters.hbFilterType == DSP_FILTER_BANDPASS && calParameters.hbFilterFreq == 150e6)
       calParameters.hbFilter = HB_FILTER_BP_150MHZ;
   else
      calParameters.hbFilter = HB_FILTER_BYPASS;

   calParameters.hbConverter = HB_CONVERTER_400MHZ; //only key used by RD today

}









FloatS1D REDDRAGONCalScalarMeasureIFFreq::GetFreqListIFFPath(int iffPath)
{

   FloatS1D freqList(10000, 0);
   FloatS freqStart;
   FloatS freqStop;
   FloatS freqStep;



   FCDigSettings fcDigSettings = GetFilterComboSetups(iffPath);  

   switch (iffPath)
   {
   case 0: // FC7 1
       freqStart =  fcDigSettings.LOOffset;  freqStop = freqStart; freqStep = 1;
       calParameters.digSampleRate = fcDigSettings.ConverterRate;
       calParameters.digNumSamples = 48000; 
       calParameters.digNumAverages = 1;
      break;
   case 6: //FC7 7
      freqStart = 720000;  freqStop = 212543750; freqStep = 1.25e6; 
      calParameters.digSampleRate = fcDigSettings.ConverterRate; 
      calParameters.digNumSamples = fcDigSettings.Samples;
      calParameters.digNumAverages = 1;
      break;
   case 7:  //FC7 8
      freqStart = 199296000;  freqStop = 400896000; freqStep = 1008000;
      calParameters.digSampleRate = fcDigSettings.ConverterRate;
      calParameters.digNumSamples = 48000;
      calParameters.digNumAverages = 1;
      break;
   case 8: //FC7 9
      freqStart = 720000;  freqStop = 425087500; freqStep = 1.25e6; 
      calParameters.digSampleRate = fcDigSettings.ConverterRate; 
      calParameters.digNumSamples = fcDigSettings.Samples;
      calParameters.digNumAverages = 1;
      break;
   case 9: //FC7 10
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
   case 16: //FC7 17
      freqStart = 200e3;  freqStop = 9e6; freqStep = 100e3; 
      calParameters.digSampleRate = fcDigSettings.ConverterRate; 
      calParameters.digNumSamples = fcDigSettings.Samples;
      calParameters.digNumAverages = 1;
      break;
   } //Switch
   
   //MK added 5/11/2021 to setup LO correctly in SetMeasureUser() before starting IF sweep 
   calParameters.loOffset =  fcDigSettings.LOOffset; 
   
   REDDRAGON_TRACE_COUT << "freqStart: " <<  freqStart << "\tfreqStep: " <<  freqStep << "\tfreqStop: " << freqStop << endl;
   int index = 0;
   for (FloatS freq  = freqStart; freq  <= freqStop; freq  += freqStep)
   {
      freqList[index] = freq;
      ++index;
   }
   freqList.Resize(index, UTL::SV_CONTENT_KEEP);
   if (ReddragonTrace) for (int i = 0; i < freqList.GetSize(); ++i) cout << "IFF Freq: " << freqList[i] << endl;
   return freqList;
} //GetFreqListIFFPath(int iffPath)




void REDDRAGONCalScalarMeasureIFFreq::DumpIFFCalParm(structCalParameters IFFCalParm)
{
   cout << endl;
   cout << "IFF Setup Info." << endl;
   cout << "Source Port: " << IFFCalParm.srcPin << endl;
   cout << "Source Path: " << IFFCalParm.sourcePath << endl;
   cout << "Source Level: " << IFFCalParm.sourceLevel << endl;
   cout << "Source Freq: " << IFFCalParm.srcFreq << endl;
   cout << endl;

   cout << "Measure Port: " << IFFCalParm.msrPin << endl;
   cout << "Measure Path: " << IFFCalParm.msrPath << endl;
   cout << "Measure Level: " << IFFCalParm.msrLevel << endl;
   cout << "Measure Freq: " << IFFCalParm.msrFreq << endl;
   cout << endl;


   cout << "IFF Path: " << IFFCalParm.iffPath << endl;
   cout << "Port Diplexer: " << IFFCalParm.diplexer << endl;
   cout << "Port Diplexer: " << IFFCalParm.diplexerFreq << endl;
   cout << "Port Filter Type: " << IFFCalParm.portFilterType << endl;
   cout << "Port Filter Freq: " << IFFCalParm.portFilterFreq << endl;
   cout << "Port IF DSA: " <<  IFFCalParm.ifDSA << endl;
   cout << endl;

   cout << "MSB Filter: " << IFFCalParm.msbFilter << endl;
   cout << "MSB Filter Type: " << IFFCalParm.msbFilterType << endl;
   cout << "MSB Filter Freq: " <<  IFFCalParm.msbFilterFreq << endl;
   cout << "MSB DSA: " <<  IFFCalParm.msbDSA << endl;
   cout << endl;

   cout << "Dig Sample Rate: " << IFFCalParm.digSampleRate << endl;
   cout << "Dig Num Samples: " << IFFCalParm.digNumSamples << endl;
   cout << "Dig Num Averages: " << IFFCalParm.digNumAverages << endl;
   cout << "Dig FilterType " << IFFCalParm.hbFilterType << endl;
   cout << "Dig FilterFreq: " << IFFCalParm.hbFilterFreq << endl;
   cout << endl;

}


void REDDRAGONCalScalarMeasureIFFreq::AddIFFCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONBase::AddModCharParameters", "EXIT")
   // characterization parameters added here.
   REDDRAGON_TRACE_COUT << endl << "Executing -> " << GetInternalName() << "::InitParams()" << endl;

   // Change name to be consistent with other tasks
   // AddCharParameter("IFF PATH", "IFF PATH", IntS(8));
   AddCharParameter("SelectedFilterCombo", "0 = All Combos, Num = ComboNum", IntS(0));
   AddCharParameter( "SelectedFreqRange", "0 = AllFreqRanges, 1 = 600MHz..8.5GHz(12GHzGen), 1 = 600MHz..6.0GHz(6GHzGen), 2 = >6.0GHz..8.0GHz(6GHzGen+ExtSrc)", IntS(0));
   AddCharParameter("PLOT FFT", "Plot FFT", BoolS(false));
   AddCharParameter("PLOT RESULTS", "PLOT RESULTS", BoolS(false));
   AddCharParameter("UseExtSourceAbove6GHz", "True=Cal using 6GHz Genenerator with External Source", BoolS(false));    

  // AddCharParameter("IF DSA",  "IF DSA", FloatS(12.0));
 //  AddCharParameter("MSB DSA", "MSB DSA", FloatS(0.0));

   REDDRAGON_TRACE("REDDRAGONBase::AddModCharParameters", "EXIT")



}


void REDDRAGONCalScalarMeasureIFFreq::GetIFFCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONBase::GetIFFCharParameters", "ENTER")
   StringS OpvarString  = "PLOT FFT";
   if (!GetCharParameter("PLOT FFT", calParameters.plotEnable)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotEnable = ",  calParameters.plotEnable)

   OpvarString  = "PLOT RESULTS";
   if (!GetCharParameter("PLOT RESULTS", calParameters.plotResultsBool)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.plotResultsBool)

   // Change name to be consistent with other tasks
   // OpvarString  = "IFF PATH";
   // if (!GetCharParameter("IFF PATH", calParameters.iffPath)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   // REDDRAGON_TRACE("plotResults = ",  calParameters.iffPath)

   OpvarString  = "SelectedFilterCombo";
   if (!GetCharParameter("SelectedFilterCombo", calParameters.iffPath)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("plotResults = ",  calParameters.iffPath)

/*
   OpvarString  = "IF DSA";
   if (!GetCharParameter("IF DSA", calParameters.ifDSA)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("IF DSA = ",  calParameters.ifDSA)


   OpvarString  = "MSB DSA";
   if (!GetCharParameter("MSB DSA", calParameters.msbDSA)) cout << "Internal Error: Characaterization Parameter " << OpvarString << endl;
   REDDRAGON_TRACE("MSB DSA = ",  calParameters.msbDSA)
*/

} //GetModCharParameters()



// The parameter is commented out to avoid compiler warnings re: unused args.
void REDDRAGONCalScalarMeasureIFFreq::TaskCleanup(bool is_reset) { // Cleanup hardware setup
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::TaskCleanup", "ENTER")

   // Undo your hardware cleanup here. This function will be called in case of a user reset.

   pREDDRAGONCalObj->LoadEngineeringCalMode(PreviousCalMode);


   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::TaskCleanup", "EXIT")
}

void REDDRAGONCalScalarMeasureIFFreq::UpdateCharParams() {         // Used to update Char parameters
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::UpdateCharParams", "ENTER")

   // This function is called when the characterization parameters are
   // modified and should be used to validate the input values for the
   // characterization parameters.
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::UpdateCharParams", "EXIT")
}

void REDDRAGONCalScalarMeasureIFFreq::GetCharParameters()
{
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::GetCharParameters", "ENTER")

   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::GetCharParameters", "EXIT")
} // GetCharParameters()

void REDDRAGONCalScalarMeasureIFFreq::GetTaskParameters() {    // Encapsulates getting all of the Task Parameters used in this task
   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::GetTaskParameters", "ENTER")

   REDDRAGON_TRACE("REDDRAGONCalScalarMeasureIFFreq::GetTaskParameters", "EXIT")
} // GetTaskParameters()



UDSTASK_CLASS(REDDRAGONCalScalarMeasureIFFreq)


