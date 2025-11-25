//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Source_DC_Connect_Tests.cxx
// Created: May 14, 2008
// Description:
//

#include "Source_DC_Connect_Tests.hxx"
#include "dctm_lib.hxx"


//------------------------------------------------------------------------------
// Method: 			DC_Source
// Description:		Calibrates or Verifies the DC Source
//                  Parameters:
//                      -Coarse DAC Diff Offset Cal
//                      -Coarse DAC Diff Gain Cal
//                      -Fine Matching DAC Diff Gain Cal
//                      -Coarse DAC Pseudo-Diff Offset Cal
//                      -Coarse DAC Pseudo-Diff Gain Cal
//                      -Fine Matching DAC Pseudo-Diff Gain Cal
//                      -Source Diff Offset Verify
//                      -Source Diff Gain Verify
//                      -Source Pseudo-Diff Offset Verify
//                      -Source Pseudo-Diff Gain Verify
//                      -Source Diff Multi-Point Linearity Accuracy Verify
//                      -Source Pseudo-Diff Multi-Point Linearity Accuracy Verify
//                      -Source Diff Two Channel All Codes Linearity Verify
//                      -Source Pseudo-Diff Two Channel All Codes Linearity Verify
// Preconditions:   BoardInit()
//                  Test_ChanNum
//                  Test_SlotNum
//                  UserSelected_Enable_DC_Source
// Inputs:          None
// Return:          true = All Prarmeters Passed
//                  false = A Parameter has failed
// Notes:
//------------------------------------------------------------------------------
// boolean dctm_char_tests::DC_Source()

static const int METER_BOX_GPIB_ADDR = 22;
static int valMR = 0;
static double plotArray1[65538][16];
static double plotArray[65538][16];

   
////***************************************************************************////            
////******    Debug loop defs                                            ******////
////***************************************************************************////  
static const char *BP_PGL1 = {
   " At breakpoint for Source to DUT relay. This test is used\n\
  to test the delay close to DUT from  source circuitry\n\n\
  Loop1 = Setect & Deselect Loop1 Button to set\n\n\
          next Current (I) value. Loop rolls around.\n\
	  so user can manually set all test set values\n\
  Loop2 = Select & Deselect Loop2 Button to have\n\
          PPMU measure current (I) value on selected channel"

};

// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024

void DC_Source_Connect_Test(Opvar_struct opvar, local_struct local, int &noTests, int &noFails){

   diagDlogHelper* pDlog;
   GnuPlot*        pPlot;
   UINT  OviSlot;
   UINT  SbaSlot;
   double rangeValueArray[] = {0.02,0.10,0.20,11.0};
   double voltageSetup[] = {0.0,1.0};

   // relay logic special IO
   unsigned long long IO_meterRelays_close =  
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      0  |
      0  |
      DCTM_CONN_RELAY_DSDZ_GND;
   unsigned long long IO_sourceSenseRelays_close =  
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS;
   unsigned long long IO_sourceForceDUTRelays_close =  
      0  |
      0;
   unsigned long long IO_sourceSenseDUTRelays_close =  
      0  |
      0;
   //unsigned long long IO_sourceRelays_open =  
   //   DCTM_CONN_RELAY_DSHF_CHF  |
   //   DCTM_CONN_RELAY_DSLF_CLF;
   //backplane relay
   unsigned long long bp_meterRelays_close =  
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      DCTM_CONN_RELAY_BMH_DMHD  |
      DCTM_CONN_RELAY_BML_DMLD  |
      DCTM_CONN_RELAY_DSDZ_GND;
   unsigned long long bp_sourceSenseRelays_close =  
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS;
   unsigned long long bp_sourceForceDUTRelays_close =  
      DCTM_CONN_RELAY_DSHF_BHF  |
      DCTM_CONN_RELAY_DSLF_BLF;
   unsigned long long bp_sourceSenseDUTRelays_close =  
      DCTM_CONN_RELAY_DSHS_BHS  |
      DCTM_CONN_RELAY_DSLS_BLS;
   //unsigned long long bp_sourceRelays_open =  
   //   DCTM_CONN_RELAY_DSHF_BHF  |
   //   DCTM_CONN_RELAY_DSLF_BLF;   
   //unsigned long long meterRelays_close, sourceSenseRelays_close, sourceForceDUTRelays_close, sourceSenseDUTRelays_close, sourceRelays_open, sourceDUTRelays_close;
   unsigned long long meterRelays_close, sourceSenseRelays_close, sourceForceDUTRelays_close, sourceSenseDUTRelays_close, sourceDUTRelays_close;
   //set the sampling parameters 
   const unsigned long sampleSize = local.Samplesize != 0 ? local.Samplesize : 500; 
   double beforeDelay = 0;     
   int    average = 1;
   int    noofAverages = 1;
   double betweenDelay = sampleSize*1.02*1e-6 + 0.1*1e-3;//(average+beforeDelay)*1.04; time between trigger
   int    sampleWait = int(betweenDelay*noofAverages * 1.04);
   double highMeterArray[MAX_SAMPLE_SIZE];
   double lowMeterArray[MAX_SAMPLE_SIZE];
   double sourceValRet[MAX_SAMPLE_SIZE];                //returns the value of the source during meter read
   beforeDelay = beforeDelay * 1e-6;  
   boolean closeBeforeMeasure = FALSE;
   int RelayMeasureOrder = 2;
   int ConnectDisconnect = 2;
   int IO_BP             = 2;
   int ForceSense        = 2;
   int j, i, ii, iii, iiii;
   StiFlashHeader eeprom;
   const char *eepromString;


   // datalogger class
   const double sourceVoltageLowTarget = local.SrcVolt;
   const double sourceVoltageHighTarget = local.SrcVolt + local.SrcComOffset;

  //set up string array for reporting
   char *rangeStringArray[4] = {(char *)"20mV Range",(char *)"100mV Range",(char *)"200mV Range",(char *)"11V Range"};
   char parameterString[512];
   double highDutConnec90Percent, lowDutConnec90Percent;
   double highDutConnec90Percent_limit = 1.0e-3, lowDutConnec90Percent_limit = 0.0, highDutConnec90Percent_target = (highDutConnec90Percent_limit + lowDutConnec90Percent_limit)/2;

   DiagCriteriaFlt dlogF;
   pDlog = new diagDlogHelper( (char*)"", 4 /*numChans*/, 22 /*column width*/, 6 /*precision*/);
   pDlog->SetSimulationAsPass();
   pDlog->SimulatedDataIsNotAvailable();
   pDlog->Program_SingleStepMode = opvar.SingleStepMode;
   pDlog->Program_BreakInTestNum = opvar.BreakInTestNum;
   pPlot = new GnuPlot();
   double dataArray[65536][2][4][4];   //sample size, Meter,Range,Channel
   double plotArray[65536][16];

   // Get pointer to instrument drivers
   pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
   pOviDriver =  (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
   pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
   pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
   
   if ( pDctmDriver == NULL )
   {
      dlogF.printf( "Internal Software Error: Could not get pointer to Instrument Driver\n");
      return;
   }
   pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", 0, 0,  (char*)"_CHX", (char*)"_CH");
   pDlog->DataLogTestTitle(); 

   for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
   {
      // Skip Slots not selected
      if (!IsUserSelectedSlot(opvar.SlotNums, slotNum) ) continue; 
      // Skip Slots without the correct Board Type
      if (StiIDriver::GetBoardType(slotNum) != TH_SLOT_DCTM) continue;
      
      pDctmDriver -> ReadEEPromHeader(slotNum, eeprom);
      eepromString = eeprom.GetSerialNumber();
      int BoardSerialNum = atoi(eepromString);
      if ( local.debugCode)
         printf("\n      Board Serial Number %d\n",BoardSerialNum);

      SbaSlot = SbaSlotForCageSlot(slotNum);
      pSbaDriver->BoardInit(SbaSlot);
      StiIDriver::WaitmSec(20);
      if (StiIDriver::GetBoardType(slotNum) != TH_SLOT_DCTM) 
      {
         dlogF.printf( "Instrument Error: Could not initialize board slot: %d\n", opvar.SlotNums);
         return;
      }
      
      // Get the ovi slot and intialize for the board being tested
      OviSlot = OviSlotForCageSlot(slotNum);
      pOviDriver->BoardInit(OviSlot);
      StiIDriver::WaitmSec(20);
      
      // Get the sba slot and intialize for the board being tested
      SbaSlot = SbaSlotForCageSlot(slotNum);
      pSbaDriver->BoardInit(SbaSlot);
      StiIDriver::WaitmSec(20);
      
      // Initilize the Board ( skip slots that can not be initialized)
      boolean isOK = !pDctmDriver->BoardInit( slotNum );
      StiIDriver::WaitmSec(20);
      if ( isOK == false )
      {
         dlogF.printf( "Instrument Error: Could not initialize board slot: %d\n", opvar.SlotNums);
         return;
      }
      pSbaDriver->SyncBusInit(SbaSlot);
      StiIDriver::WaitmSec(25);
      
      int ChannelSelect = 1;
      int ChannelUT;
      int Max_channel = 5;
      char message[256];
      char attribute[256];

      if (!opvar.ChannelNums) 
      {Max_channel = 5;ChannelSelect = 1;}
      else 
      {Max_channel = opvar.ChannelNums + 1; ChannelSelect = opvar.ChannelNums;}
      if ( local.debugCode)
         pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
      
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++){
         
        
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         
         pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", slotNum, ChannelUT,  (char*)"_CHX", (char*)"_CH");
         pDlog->TestIDIncrement(1);
         for ( i = 0; i < RelayMeasureOrder; i++){
            
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            
            
            for ( ii = 0; ii < ConnectDisconnect; ii++){ 
               
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               
               
               for ( iii = 0; iii < IO_BP; iii++){
                  
                  if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                  
                  if (iii == 0) {
                     meterRelays_close = IO_meterRelays_close;
                     sourceSenseRelays_close = IO_sourceSenseRelays_close;
                     sourceForceDUTRelays_close = IO_sourceForceDUTRelays_close;
                     sourceSenseDUTRelays_close = IO_sourceSenseDUTRelays_close;
                     // sourceRelays_open = IO_sourceRelays_open;
                  }
                  else {
                     meterRelays_close = bp_meterRelays_close;
                     sourceSenseRelays_close = bp_sourceSenseRelays_close;
                     sourceForceDUTRelays_close = bp_sourceForceDUTRelays_close;
                     sourceSenseDUTRelays_close = bp_sourceSenseDUTRelays_close;
                     // sourceRelays_open = bp_sourceRelays_open;
                  }
                  for ( iiii = 0; iiii < ForceSense; iiii++){
                     
                     if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                     
                     if (iiii == 0){ 
                        sourceDUTRelays_close = sourceForceDUTRelays_close;
                     }
                     else {
                        sourceDUTRelays_close = sourceSenseDUTRelays_close;
                     }  
                     pDctmDriver->SetDefault(slotNum, ChannelUT, DCTM_STAGE_DC);
                     StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     sprintf(message,"Break after set default, channel %d, slot %d", ChannelUT, slotNum);
                     sprintf(attribute,"DC_DUT_Test");
                     breakInTest(message, attribute);
                     // close relay on Meter
                     pDctmDriver->ConnectDC(slotNum,ChannelUT,meterRelays_close);
                     sprintf(message,"Break after connecting Meter relay");
                     sprintf(attribute,"DC_DUT_Test");
                     breakInTest(message, attribute);
                     // wait 1ms
                     StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     //set DCTM measure range
                     pDctmDriver->SetDCMsrRange (slotNum, ChannelUT, MtrRng[local.MtrRange]);
                     // Set meter no filter
                     pDctmDriver->SetDCMsrFilter(slotNum, ChannelUT, MtrFilt[local.MtrFilter]);
                     // set meter to aquire mode
                     pDctmDriver->SetDCMsrCapture (slotNum, ChannelUT, noofAverages, MtrMd[local.MtrMode], sampleSize, beforeDelay);
                     // close sense relay on source
                     pDctmDriver->ConnectDC(slotNum,ChannelUT,sourceSenseRelays_close);
                     sprintf(message,"Break after connecting source sense relay");
                     sprintf(attribute,"DC_DUT_Test");
                     breakInTest(message, attribute);
                     // wait 1ms
                     StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     // Sets the stable source range in volts
                     pDctmDriver->SetDCSrcRange (slotNum,ChannelUT, SrcRng[local.SrcRange]);
                     // Set DC source to Pseudo
                     pDctmDriver->SetDCSrcDiffMode(slotNum, ChannelUT, SrcDiffMode[local.SrcMode]);
                     // set dc source common mode offset to 0V
                     pDctmDriver->SetDCSrcOffset (slotNum, ChannelUT, local.SrcComOffset);
                     // set source to 0V
                     pDctmDriver->SetDCSrcOutput (slotNum, ChannelUT, local.SrcVolt);
                     // wait 1ms
                     StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     sprintf(message,"Break after setting source output");
                     sprintf(attribute,"DC_DUT_Test");
                     breakInTest(message, attribute);
                     if ( i || ii ) // close relay on source
                     {
                        pDctmDriver->ConnectDC(slotNum,ChannelUT,sourceDUTRelays_close);
                        sprintf(message,"Break after connect source to DUT relay");
                        sprintf(attribute,"DC_DUT_Test");
                        breakInTest(message, attribute);
                     }
                     if ( ii )  
                        StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     
                     if ( i && ii )
                     {
                        pDctmDriver->DisconnectDC(slotNum,ChannelUT,sourceDUTRelays_close);
                        sprintf(message,"Break after disconnect source to DUT relay");
                        sprintf(attribute,"DC_DUT_Test");
                        breakInTest(message, attribute);
                     }
                     
                     // start sample
                     pDctmDriver->StartDCMsr(slotNum, ChannelUT, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers       
                     // generate self trigger
                     pDctmDriver->GenerateDCSelfTestTriggers(slotNum,ChannelUT);
                     
                     if (( i == 0) && (ii == 0)) // close relay on source
                     {
                        pDctmDriver->ConnectDC(slotNum,ChannelUT,sourceDUTRelays_close);
                        sprintf(message,"Break after connect source to DUT relay.");
                        sprintf(attribute,"DC_DUT_Test");
                        breakInTest(message, attribute);
                     }
                     if ( ii )  
                     {
                        pDctmDriver->DisconnectDC(slotNum,ChannelUT,sourceDUTRelays_close);
                        sprintf(message,"Break after disconnect source to DUT relay.");
                        sprintf(attribute,"DC_DUT_Test");
                        breakInTest(message, attribute);
                     }

                     // wait 1ms
                     StiIDriver::WaitWithSlotWrite(1000, slotNum);
                     // dump 1000 sample result
                     pDctmDriver->ReadDCMsrCapture(slotNum, ChannelUT,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0]);
                     // open relay from source
                     pDctmDriver->SetDefault(slotNum, ChannelUT, DCTM_STAGE_DC);
                     // Setup output here
                     
                     noTests++;
                     snprintf(parameterString, sizeof(parameterString), "Source to DUT relay: %s %s %s %s",
                              ( i == 0 ) ? "Measure before" : "Measure after",
                              ( ii == 0 ) ? "relay to DUT closed": "relay to DUT opened", 
                              ( iii == 0 ) ? "through special IO" : "through backplane",
                              ( iiii == 0 ) ? "on force line." : "on sense line.");
                     if ( ii == 0 )
                     { 
                        pDlog->DefineParameter( (char*)"High source connect time @ 90%  ", 0 /*11V*/, highDutConnec90Percent_target, (char*)"S", between, sourceVoltageLowTarget, sourceVoltageHighTarget,parameterString, (char*)" ");
                        highDutConnec90Percent = ArrayConnect90Percent(&highMeterArray[0],sampleSize, highDutConnec90Percent_target);
                        if (!pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat))
                           noFails++;
                        pDlog->DefineParameter( (char*)"Low source connect time @ 90%   ", 0 /*11V*/, highDutConnec90Percent_target, (char*)"S", between, sourceVoltageLowTarget, sourceVoltageHighTarget,parameterString, (char*)" ");
                        lowDutConnec90Percent  = ArrayConnect90Percent(&lowMeterArray[0],sampleSize, highDutConnec90Percent_target);
                        if (!pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat))
                           noFails++;
                     }
                     else
                     {
                        pDlog->DefineParameter( (char*)"High source disconnect time @ 10%", 0 /*11V*/, highDutConnec90Percent_target, (char*)"S", between, sourceVoltageLowTarget, sourceVoltageHighTarget,parameterString, (char*)" ");
                        highDutConnec90Percent = ArrayDisconnect10Percent(&highMeterArray[0],sampleSize, highDutConnec90Percent_target);
                        if (!pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat))
                           noFails++;
                        pDlog->DefineParameter( (char*)"Low source disconnect time @ 10% ", 0 /*11V*/, highDutConnec90Percent_target, (char*)"S", between, sourceVoltageLowTarget, sourceVoltageHighTarget,parameterString, (char*)" ");
                        lowDutConnec90Percent  = ArrayDisconnect10Percent(&lowMeterArray[0],sampleSize, highDutConnec90Percent_target);
                        if (!pDlog->DataLogParameterAndBreakOnFail( highDutConnec90Percent, FloatFormat))
                           noFails++;
                     }
                     if ( local.raw_data_dump )
                     {
                        printf( "Channel %d, slot %d Source voltage %fV Common voltage %fV. \n", ChannelUT, slotNum, local.SrcVolt, local.SrcComOffset );
                        printf( "Measurement of %d sample : \n", sampleSize);
                        printf( "%s \n",parameterString);

                        for ( j =0 ; j < sampleSize; j++)
                           printf(" Sample number %d:  HiMeas: %fV   LowMeas: %fV  Source: %fV\n", j, highMeterArray[j], lowMeterArray[j], sourceValRet[j] ); 
                     }
                     // Plot data here
                     if (local.PlotEnable )
                     {
                        int sampleFreq = 980000;
                        int numOfPlots = 2;
                        char fileName[1024] = "GnuPlot.Dat";
                        char* plotNames[16];
                        char plotTitle[1024];
                        plotNames[0]=(char*) "Ch 1 Hi Source"; 
                        plotNames[1]= (char*)"Ch 1 Lo Source"; 
//                         plotNames[2]= (char*)"Ch 2 Hi Source"; 
//                         plotNames[3]= (char*)"Ch 2 Lo Source";
//                         plotNames[4]= (char*)"Ch 3 Hi Source"; 
//                         plotNames[5]= (char*)"Ch 3 Lo Source";
//                         plotNames[6]= (char*)"Ch 4 Hi Source"; 
//                         plotNames[7]= (char*)"Ch 4 Lo Source";    
                        
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                        {
                           dataArray[n][0][0][ChannelUT-1] =highMeterArray[n];
                           dataArray[n][1][0][ChannelUT-1] =lowMeterArray[n]; 
                        }
                        for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                           for ( unsigned int m = 0;  m < 4 ;  m++ )
                           {
                              plotArray[n][m*2] = dataArray[n][0][0][m];
                              plotArray[n][m*2+1] = dataArray[n][1][0][m];
                           }
                        sprintf(plotTitle, "Source connect/ disconnect to DUT relay. Board S/N : %d. %s. %f.V  Meter Filter Rate:%dHz. # of Samples:%d", BoardSerialNum,local.MtrFilter==0?"200KHZ":"BYPASS",MtrRng[local.MtrRange],sampleFreq,sampleSize);
                        pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq);
                        
                     }
                  }
               }
            }
         }
         pDlog->TestIDIncrement(0);
      }
      
   }  
   pDlog->DataLogTestEnd();
   if ( local.debugCode) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
 
   if (pDlog != NULL)
      delete pDlog;
   if (pPlot != NULL)
    delete pPlot;
} // DC_Source() */} 


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
