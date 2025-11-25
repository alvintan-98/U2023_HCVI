//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Source_DC_NoneZeroNoise.cxx
// Created: Oct 01, 2008
// Description:
//

#include "Source_DC_NoneZeroNoise.hxx"
#include "dctm_lib.hxx"
#include "TestExecApi.h"

// Local file variables

static const int METER_BOX_GPIB_ADDR = 20;
static int valMR = 0;

//TODO dynamically allocate this memory
static double dataArray[65536][2][4];   //65536 Meter,Source,Range,Channel

static double plotArray[65536][16];
static double plotArray1[65536][16];

static int brdSerialNum;
static unsigned int chicklet_status;
static unsigned int chicklet_slot;

static unsigned short HOV_cpld_reg[24] =
{
  3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024

void Source_DC_NoneZeroNoise(Opvar_struct opvar, local_struct local, int &noTest, int &noFails)
{
   diagDlogHelper* pDlog;
   GnuPlot*        pPlot;
   DiagCriteriaFlt dlogF;
   boolean rtnBool = true;                 // AND the dlogBool result with this for each parameter
   boolean dlgBool = false;                // true=pass from dlogF between function
   boolean passBool = false;               // pass/fail test result
   int parameterRangeNum = 1;
   int parameterRangeMax = 4;
   char rangeString[512];
   char message2[1024];
   UINT  OviSlot;
   UINT  SbaSlot;
   
   //Set the relay variables
    // relay logic special IO
   unsigned long long IO_slaveRelays =  
      DCTM_CONN_RELAY_DSHS_DMHP |
      DCTM_CONN_RELAY_DMLD_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      0  |
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS |
      0;
   unsigned long long bp_slaveRelays =  
      DCTM_CONN_RELAY_DSHS_DMHP |
      DCTM_CONN_RELAY_DSLS_DMLP |
      DCTM_CONN_RELAY_BMH_DMHD  |
      DCTM_CONN_RELAY_BML_DMLD  |
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS |
      DCTM_CONN_RELAY_DSDZ_BDZ;
   unsigned long long IO_masterRelays =  
      DCTM_CONN_RELAY_DMHD_DMHP |
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      DCTM_CONN_RELAY_DMLD_DMLP |
      DCTM_CONN_RELAY_DSLF_DSLS |
      0  |
      0  |
      0  |
      0;
   unsigned long long bp_masterRelays =  
      DCTM_CONN_RELAY_DMHD_DMHP |
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      DCTM_CONN_RELAY_DMLD_DMLP |
      DCTM_CONN_RELAY_DSLF_BLF  |
      DCTM_CONN_RELAY_DSLS_BLS  |
      DCTM_CONN_RELAY_DSHS_BHS  |
      DCTM_CONN_RELAY_DSHF_BHF  |
      DCTM_CONN_RELAY_DSDZ_BDZ;
   
   unsigned long long meterRelays, sourceForceDUTRelays, sourceSenseDUTRelays, sourceDUTRelays;
   unsigned long long masterRelays, slaveRelays;
   //read meter parameters
   unsigned int SampleSize = local.Samplesize != 0 ? local.Samplesize : 65536;            // num of samples per trigger.
   double sampleWait;                                                                   // amout of time to wait for sampling to end.
   unsigned int sampleSize = local.MtrMode == 0 ? local.NoOfTrigger : ( local.MtrMode == 1 ? SampleSize*local.NoOfTrigger : SampleSize);
   double highMeterArray[MAX_SAMPLE_SIZE], lowMeterArray[MAX_SAMPLE_SIZE], diffMeterArray[MAX_SAMPLE_SIZE];
   double highMeterArrayAC[MAX_SAMPLE_SIZE], lowMeterArrayAC[MAX_SAMPLE_SIZE];
   double diffMeterArrayAC[MAX_SAMPLE_SIZE];
   double freqFloatArray[MAX_SAMPLE_SIZE];
   double sourceValRet[MAX_SAMPLE_SIZE];                                                       //returns the value of the source during meter read
   boolean overrangeflag[MAX_SAMPLE_SIZE];
   double highMeterAverage = 0, lowMeterAverage = 0, meterOffset = 0;
   //noise calculation variables 
   double highMeterRMSNoise = 0, lowMeterRMSNoise = 0, highMeterPKNoise = 0, lowMeterPKNoise = 0, diffMeterRMSNoise = 0, diffMeterPKNoise = 0;
   double highMeterNoiseDensity, lowMeterNoiseDensity, averageDiffNoise, sourceDiffNoiseDensity, sourceHighNoiseDensity, sourceLowNoiseDensity;
   //reporting parameters
   double sourceNoiseUpperLimit = 0;     
   double sourceNoiseLowerLimit = 0;     
   const double sourceNoiseTarget = 0;    
   double sourceOffsetUpperLimit  = 0;    
   double sourcemeterOffsetLowerLimit = 0;    
   const double sourceOffsetTarget    = 0;       
   double sourceLowFregNoiseLowerLimit = 0;
   double sourceLowFregNoiseUpperLimit = 0;
   double sourceRMSNoiseLowerLimit = 0;
   double sourceRMSNoiseUpperLimit = 0;
   double sourceNoiseDensityLowerLimit = 0;
   double sourceNoiseDensityUpperLimit = 0;
   double beforeDelay, betweenDelay; 
   long unsigned long average;
   long unsigned int noofAverages;
   
   StiFlashHeader eeprom;
   const char *eepromString;
   unsigned char cage_number;
   int result;
   unsigned char pogo_section, dc_chan; 
   char message[256];
   const char *strRes;
   
   //Set the noise Limits             range      11V        20mv,     100mV,    200mV,     11V
   //Hydra meter Specs  sheet values             157uV      27uV ,    29uV,   31uV       157uV
   const double meterNoiseLowerLimitArray[] = {-0.000157, -0.000027,-0.000029,-0.000031,-0.000157};  
   const double meterNoiseUpperLimitArray[] = { 0.000157,  0.000027, 0.000029, 0.000031, 0.000157}; 
   
   const double meterOffsetLowerLimitArray[]= {-0.0117,   -0.000142,-0.000493,-0.000690,-0.0117};
   const double meterOffsetUpperLimitArray[]= { 0.0117,    0.000142, 0.000493, 0.000690, 0.0117};
   //Set the noise Limits             range                     11V            1.375V,      2.75V,       5.5V,        11V
   const double FullDiff_sourceLowFregNoiseLowerLimitArray[] = {-0.000010,    -0.000001,   -0.000003,   -0.000005,   -0.000010};  
   const double FullDiff_sourceLowFregNoiseUpperLimitArray[] = { 0.000010,     0.000001,    0.000003,    0.000005,    0.000010}; 

   const double Pseudo_sourceLowFregNoiseLowerLimitArray[]   = {-0.000005,    -0.000001,   -0.000001,   -0.000003,   -0.000005};  
   const double Pseudo_sourceLowFregNoiseUpperLimitArray[]   = { 0.000005,     0.000001,    0.000001,    0.000003,    0.000005}; 
   
   
   const double SPIO_sourceRMSNoiseLowerLimitArray[]         = {-0.000020,    -0.000010,   -0.000010,   -0.000013,   -0.000020};  
   const double SPIO_sourceRMSNoiseUpperLimitArray[]         = { 0.000020,     0.000010,    0.000010,    0.000013,    0.000020}; 
   
   const double SPIO_sourceNoiseDensityLowerLimitArray[]     = {-0.000000060, -0.000000030,-0.000000030,-0.000000040,-0.000000060};  
   const double SPIO_sourceNoiseDensityUpperLimitArray[]     = { 0.000000060,  0.000000030, 0.000000030, 0.000000040, 0.000000060}; 

   const double BP_sourceRMSNoiseLowerLimitArray[]           = {-0.000080,    -0.000080,   -0.000080,   -0.000080,   -0.000080};  
   const double BP_sourceRMSNoiseUpperLimitArray[]           = { 0.000080,     0.000080,    0.000080,    0.000080,    0.000080}; 
   
   const double BP_sourceNoiseDensityLowerLimitArray[]       = {-0.000000200, -0.000000200,-0.000000200,-0.000000200,-0.000000200};  
   const double BP_sourceNoiseDensityUpperLimitArray[]       = { 0.000000200,  0.000000200, 0.000000200, 0.000000200, 0.000000200}; 
   
   const double sourceOffsetLowerLimitArray[]                = {-0.000040,    -0.000030,   -0.000020,   -0.000015,   -0.000040};
   const double sourceOffsetUpperLimitArray[]                = { 0.000040,     0.000030,    0.000020,    0.000015,    0.000040};
   
   //set up string array for reporting
   char *MeterrangeStringArray[] = {
                              (char *)"11V Range", 
                              (char *)"20mV Range",
                              (char *)"100mV Range",
                              (char *)"200mV Range",
                              (char *)"11V Range"
   };
   //set up string array for reporting
   char *SourcerangeStringArray[] = {
                              (char *)"11V Range", 
                              (char *)"1.375V Range",
                              (char *)"2.75V Range",
                              (char *)"5.5V Range",
                              (char *)"11V Range"
   };

   char *SourceMode[] = {
                         (char *)"Pseudo-diff",
                         (char *)"Full-diff"
   };

   char *DuthPathStringArray[] = {
                              (char *)"SPIO",
                              (char *)"Backplane"
   };
   char *MeterFilterStringArray[] = {
                              (char *)"FILTER_LOWPASS_200KHZ",
                              (char *)"FILTER_BYPASS",
                              (char *)"FILTER_NUM",
                              (char *)"FILTER_UNKNOWN"
   };

//    double rangeValueArray[5] = {0.02,0.099,0.199,11.0};
   char parameterString[512];
   
   
   pDlog = new diagDlogHelper( (char*)"", 4 /*numChans*/, 12 /*column width*/, 6 /*precision*/);
   pDlog->SetSimulationAsPass();
   pDlog->SimulatedDataIsNotAvailable();
   pDlog->Program_SingleStepMode = opvar.SingleStepMode;
   pDlog->Program_BreakInTestNum = opvar.BreakInTestNum;
   //pUtil = new diagTestUtils;
   pPlot = new GnuPlot();
   
  
   // Get pointer to instrument drivers
   pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
   pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
   pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
   if( pDctmDriver == NULL )
   {
      dlogF.printf( "Internal Software Error: Could not get pointer to Instrument Driver\n");
      return;
   }
   
   pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", 0, 0,  (char*)"_CHX", (char*)"_CH");
   pDlog->DataLogTestTitle(); 

   int masterSlot = 0, masterPin = 0, slaveSlot = 0, slavePin = 0;
   boolean notest = FALSE; 
   if (local.Slave_Slot == 0) 
   {  // assigned the first available board as slave.
      for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
      {
         if (StiIDriver::GetBoardType(slotNum) == TH_SLOT_DCTM) 
         {
            slaveSlot = slotNum;
            slavePin = 1;
            SbaSlot = SbaSlotForCageSlot(slaveSlot);
            pSbaDriver->BoardInit(SbaSlot);
            pSbaDriver->SyncBusInit(SbaSlot);
            StiIDriver::WaitWithSlotWrite(50, slaveSlot);
            pDctmDriver->BoardInit( slaveSlot );
            StiIDriver::WaitmSec(25);
            break;
         }
      }
      if ( slaveSlot == 0)
      {
         printf("\n      No receiving board is available.\n");
         notest = TRUE;
      }   
   }
   else 
   {
      if (StiIDriver::GetBoardType(local.Slave_Slot) == TH_SLOT_DCTM)
      {
         slaveSlot = local.Slave_Slot;
         SbaSlot = SbaSlotForCageSlot(slaveSlot);
         pSbaDriver->BoardInit(SbaSlot);
         pSbaDriver->SyncBusInit(SbaSlot);
         StiIDriver::WaitWithSlotWrite(50, slaveSlot);
         if (local.Slave_Pin == 0) slavePin = 1;
         else slavePin = local.Slave_Pin;
         pDctmDriver->BoardInit( slaveSlot );
         StiIDriver::WaitmSec(25);
      }
      else 
      {
         printf("\n      Driving board at slot number %d is not available.\n", local.Master_Slot);
         notest = TRUE;
      }
   }
   if (local.Master_Slot == 0)
   { // assigned the second available board as master.
      for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
      {
         if ((slotNum != slaveSlot) && (StiIDriver::GetBoardType(slotNum) == TH_SLOT_DCTM)) 
         {
            masterSlot = slotNum;
            SbaSlot = SbaSlotForCageSlot(masterSlot);
            pSbaDriver->BoardInit(SbaSlot);
            pSbaDriver->SyncBusInit(SbaSlot);
            StiIDriver::WaitWithSlotWrite(50, masterSlot);
            pDctmDriver->BoardInit( masterSlot );
            StiIDriver::WaitWithSlotWrite(25, masterSlot);
            break;
         }
      }
      if ( masterSlot == 0)
      {
         printf("\n      No driving board is available.\n");
         notest = TRUE;
      }

   }
   else 
   {
      if (StiIDriver::GetBoardType(local.Master_Slot) == TH_SLOT_DCTM)
      {
         masterSlot = local.Master_Slot;
         SbaSlot = SbaSlotForCageSlot(masterSlot);
         pSbaDriver->BoardInit(SbaSlot);
         pSbaDriver->SyncBusInit(SbaSlot);
         StiIDriver::WaitWithSlotWrite(50, masterSlot);
         if (local.Master_Pin != 0) masterPin = local.Master_Pin;
         else masterPin = local.Master_Pin;
         pDctmDriver->BoardInit( masterSlot );
         StiIDriver::WaitWithSlotWrite(25, masterSlot);
         pDctmDriver -> ReadEEPromHeader(masterSlot, eeprom);
         eepromString = eeprom.GetSerialNumber();
         brdSerialNum = atoi(eepromString);      }
      else 
      {
         printf("\n      Receiving board at slot number %d is not available.\n", local.Slave_Slot);
         notest = TRUE;
      }
   }
      
   // Main test
   if (!notest)
   {
      int ChannelSelect = 1;
      int ChannelUT, Channel_to_plot;
      int Max_channel = 5;
      char message[256];
      char attribute[256];

      if (!masterPin) 
      {Max_channel = Channel_to_plot = 5;ChannelSelect =  1;}
      else 
      {Max_channel = masterPin + 1; ChannelSelect = Channel_to_plot = masterPin;}
      if ( local.debugCode)
         pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
      // setting up for master slot and pin
      // close relay on Meter
      switch  (local.Meter_to_DUT_Path) {
         case 0:  // SPIO
         {
            slaveRelays  = IO_slaveRelays;
//             meterRelays = IO_meterRelays;
            break;
         }
         case 1:  // BP
         {
            slaveRelays  = bp_slaveRelays;
            break;
         }
         default: 
         {
            printf( "Wrong DUT Meter connections \n"); 
            return;
         }
      }
      switch  (local.Source_to_DUT_Path) {
         case 0:  // SPIO
         {
            masterRelays = IO_masterRelays;
            sourceRMSNoiseLowerLimit = SPIO_sourceRMSNoiseLowerLimitArray[local.SrcRange];
            sourceRMSNoiseUpperLimit = SPIO_sourceRMSNoiseUpperLimitArray[local.SrcRange];
            sourceNoiseDensityLowerLimit = SPIO_sourceNoiseDensityLowerLimitArray[local.SrcRange];
            sourceNoiseDensityUpperLimit = SPIO_sourceNoiseDensityUpperLimitArray[local.SrcRange];
            break;
         }
         case 1:  // BP
         {
            masterRelays = bp_masterRelays;
            sourceRMSNoiseLowerLimit = BP_sourceRMSNoiseLowerLimitArray[local.SrcRange];
            sourceRMSNoiseUpperLimit = BP_sourceRMSNoiseUpperLimitArray[local.SrcRange];
            sourceNoiseDensityLowerLimit = BP_sourceNoiseDensityLowerLimitArray[local.SrcRange];
            sourceNoiseDensityUpperLimit = BP_sourceNoiseDensityUpperLimitArray[local.SrcRange];
            break;
         }
         default: 
         {
            printf( "Wrong DUT Source connections \n"); 
            return;
         }
      }

      switch  (local.SrcMode) {
         case 0:  // Pseudo-diff
         {
            sourceLowFregNoiseLowerLimit = Pseudo_sourceLowFregNoiseLowerLimitArray[local.SrcRange];
            sourceLowFregNoiseUpperLimit = Pseudo_sourceLowFregNoiseUpperLimitArray[local.SrcRange];
         }
         break;
         case 1: // Full-diff
         {
            sourceLowFregNoiseLowerLimit = FullDiff_sourceLowFregNoiseLowerLimitArray[local.SrcRange];
            sourceLowFregNoiseUpperLimit = FullDiff_sourceLowFregNoiseUpperLimitArray[local.SrcRange];
         }
         break;
         default: 
         {
            printf( "Wrong Source Mode \n"); 
            return;
         }
      }
      pDctmDriver->SetDefault(slaveSlot, slavePin, DCTM_STAGE_DC);
      StiIDriver::WaitmSec(1);
      sprintf(message,"Break after set default, channel %d, slot %d", slavePin, slaveSlot);
      sprintf(attribute,"DC noise none zero test");
      breakInTest(message, attribute);
      
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++){
      
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
       
         pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", masterSlot, ChannelUT,  (char*)"_CHX", (char*)"_CH");
         printf("Master Slot: %d, Master Pin: %d, Slave Slot: %d, Slave Pin: %d\n", masterSlot, ChannelUT, slaveSlot, slavePin);  
         for ( unsigned int n = 0;  n < sampleSize ;  n++ )
         {
            diffMeterArray[n] = 0.0;
            highMeterArray[n] = 0.0;
            lowMeterArray[n]  = 0.0;
         }
         pDctmDriver->SetDefault(masterSlot, ChannelUT, DCTM_STAGE_DC);
         StiIDriver::WaitmSec(1);
         sprintf(message,"Break after set default, channel %d, slot %d", ChannelUT, masterSlot);
         sprintf(attribute,"DC noise none zero test");
         breakInTest(message, attribute);

         pDctmDriver->DisconnectDC( slaveSlot, slavePin, DCTM_DC_CONN_MASK);
         pDctmDriver->DisconnectDC( masterSlot, ChannelUT, DCTM_DC_CONN_MASK);
         pDctmDriver->WaitmSec(1);

         pDctmDriver->ConnectDC(masterSlot, ChannelUT,masterRelays);
         sprintf(message,"Break after connecting masterRelays, channel %d, slot %d", ChannelUT, masterSlot);
         sprintf(attribute,"DC Noise none zero test");
         breakInTest(message, attribute);
         StiIDriver::WaitWithSlotWrite(1000, masterSlot);
         // Sets the stable source range in volts
         pDctmDriver->SetDCSrcRange (masterSlot, ChannelUT, SrcRng[local.SrcRange]*0.90);
         StiIDriver::WaitWithSlotWrite(1000, masterSlot);
         // Set DC source to Pseudo
         pDctmDriver->SetDCSrcDiffMode(masterSlot, ChannelUT, SrcDiffMode[local.SrcMode]);
         StiIDriver::WaitWithSlotWrite(1000, masterSlot);
         // set dc source common mode offset         
         if (!local.SrcCMOffsetMode) // DAC
            pDctmDriver->SetDCSrcOffset (masterSlot, ChannelUT, local.SrcComOffset);
         else  // GND
            pDctmDriver->SetDCSrcOffsetToGround(masterSlot, ChannelUT);
         // set source to 0V
         StiIDriver::WaitWithSlotWrite(1000, masterSlot);
         pDctmDriver->SetDCSrcOutput (masterSlot, ChannelUT, local.SrcVolt);
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(1000, masterSlot);
         sprintf(message,"Break after setting source output, channel %d, slot %d", ChannelUT, masterSlot);
         sprintf(attribute,"DC noise none zero test");
         breakInTest(message, attribute);
 
         pDctmDriver->ConnectDC(slaveSlot,slavePin,slaveRelays);
         sprintf(message,"Break after connecting Meter relay, channel %d, slot %d", slavePin, slaveSlot);
         sprintf(attribute,"DC noise none zero test");
         breakInTest(message, attribute);
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);

         // Sets the stable source range in volts
         pDctmDriver->SetDCSrcRange (slaveSlot,slavePin, SrcRng[local.SrcRange]*0.90);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         // Set DC source to Pseudo
         pDctmDriver->SetDCSrcDiffMode(slaveSlot, slavePin, SrcDiffMode[local.SrcMode]);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         // set dc source common mode offset         
         if (!local.SrcCMOffsetMode) // DAC
            pDctmDriver->SetDCSrcOffset (slaveSlot, slavePin, local.SrcComOffset);
         else  // GND
            pDctmDriver->SetDCSrcOffsetToGround(slaveSlot, slavePin);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         // set source to 0V
         pDctmDriver->SetDCSrcOutput (slaveSlot, slavePin, local.SrcVolt);
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         sprintf(message,"Break after setting source output, channel %d, slot %d", slavePin, slaveSlot);
         sprintf(attribute,"DC noise none zero test");
         breakInTest(message, attribute);
         
         //set the sampling parameters 
         beforeDelay = local.DelaybforeSample;
         average = SampleSize;      
         noofAverages = local.NoOfTrigger == 0 ? 1 : local.NoOfTrigger;     
//          betweenDelay = (average+beforeDelay)*1.04;
         betweenDelay = (average*1.02+beforeDelay)*1.2;
//          sampleWait =int( betweenDelay*noofAverages*1.04)*1.2;  // Total amount of time needs to be used for the whole operation.
         sampleWait =int( betweenDelay*noofAverages*1.04)*1.2;  // Total amount of time needs to be used for the whole operation.
         beforeDelay = beforeDelay * 1e-6;  
         betweenDelay = betweenDelay * 1e-6;
         
         //set DCTM measure range
         pDctmDriver->SetDCMsrRange (slaveSlot, slavePin, MtrRng[local.MtrRange]);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         // Set meter filter
         pDctmDriver->SetDCMsrFilter(slaveSlot, slavePin, MtrFilt[local.MtrFilter]);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         // set meter mode
//          pDctmDriver->SetDebug(DCTM_DEBUG_ON);
         pDctmDriver->SetDCMsrCapture (slaveSlot, slavePin, sampleSize, MtrMd[local.MtrMode], average, beforeDelay);
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         pDctmDriver->StartDCMsr(slaveSlot, slavePin, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);//noofaverages here is no of triggers       
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
         sprintf(message,"Break after setting meter, channel %d, slot %d", slavePin, slaveSlot);
         sprintf(attribute,"DC noise none zero test");
         breakInTest(message, attribute);
         pDctmDriver->GenerateDCSelfTestTriggers(slaveSlot,slavePin);
         StiIDriver::WaitWithSlotWrite(3000, slaveSlot);
         STISTATUS warning = pDctmDriver->ReadDCMsrCapture(slaveSlot, slavePin,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0]/*,sampleWait*1e-6*/);
//          pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
         
         if (warning == STISTATUS_WARNING)
         {
            printf("\n Time out occurs\n");
         }
         StiIDriver::WaitWithSlotWrite(1000, slaveSlot);
 
         for ( unsigned int n = 0;  n < sampleSize ;  n++ )
         {
            diffMeterArray[n] = highMeterArray[n] - lowMeterArray[n];
         }
         pDctmDriver->DisconnectDC( slaveSlot,slavePin, DCTM_DC_CONN_MASK);
         pDctmDriver->DisconnectDC( masterSlot,ChannelUT, DCTM_DC_CONN_MASK);
                 
         //pDctmDriver->StopDCMsr(slaveSlot, slavePin);
         sprintf(rangeString," Data Read Back (Range:%d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",local.MtrRange,highMeterArray[0],lowMeterArray[0] );
         //pDlog->BreakWhenSelected(rangeString);
         
                  
         for ( unsigned int n = 0;  n < sampleSize ;  n++ )
         {
            switch (local.PlotDataSource){
               case 0: // Hi Low
               {
                  dataArray[n][0][ChannelUT-1] = highMeterArray[n];
                  dataArray[n][1][ChannelUT-1] = lowMeterArray[n]; 
               }
               break;
               case 1: // Differential
               {
                  dataArray[n][0][ChannelUT-1] = diffMeterArray[n];
               }
               break;
               default: 
                  printf("Wrong data source selection for plotting\n");
                  break;         
            }
            highMeterArrayAC[n] = highMeterArray[n];
            lowMeterArrayAC[n] = lowMeterArray[n];
            diffMeterArrayAC[n] = diffMeterArray[n];
         }
         
        
         //get the peak to peak noise
         highMeterPKNoise = ArrayPeak_to_Peak(&highMeterArray[0],sampleSize);
         lowMeterPKNoise = ArrayPeak_to_Peak(&lowMeterArray[0],sampleSize);
         sprintf(rangeString, " Peak Noise ( Meter:%s, Source:%s)\n High Meter Peak Noise = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange], highMeterPKNoise);
         pDlog->DefineParameter( (char*)"DS_NH P_P", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( highMeterPKNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
         sprintf(rangeString, " Peak Noise ( Meter:%s, Source:%s)\n Low Meter Peak Noise = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange], lowMeterPKNoise );
         pDlog->DefineParameter( (char*)"DS_NL P_P", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( lowMeterPKNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
       
         //remove the DC from array and return average and ac arrays
         highMeterAverage=ArrayRemoveDC(&highMeterArrayAC[0],sampleSize);
         lowMeterAverage=ArrayRemoveDC(&lowMeterArrayAC[0],sampleSize);
         sprintf(rangeString," Offset ( Meter:%s, Source:%s)\n High Meter Average = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],highMeterAverage );
         pDlog->DefineParameter( (char*)"DS_OH", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( highMeterAverage, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
         sprintf(rangeString," Offset ( Meter:%s, Source:%s)\n Low Meter Average = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],lowMeterAverage );
         pDlog->DefineParameter( (char*)"DS_OL", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( lowMeterAverage, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
              
         //get the rms noise
         highMeterRMSNoise=ArrayRMS(&highMeterArrayAC[0],sampleSize);
         highMeterNoiseDensity = highMeterRMSNoise/sqrt((double)200000);
         lowMeterRMSNoise=ArrayRMS(&lowMeterArrayAC[0],sampleSize);
         lowMeterNoiseDensity  = lowMeterRMSNoise/sqrt((double)200000);      

         sprintf(rangeString, " RMS Noise (Meter:%s, Source:%s)\n High Meter RMS Noise = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],highMeterRMSNoise );
        
         // High Source Noise -------------------1----------------------
         pDlog->DefineParameter( (char*)"DS_NH RMS", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceRMSNoiseLowerLimit, sourceRMSNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
 
         sprintf(rangeString, " RMS Noise (Meter:%s, Source:%s)\n Low Meter RMS Noise = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],lowMeterRMSNoise );
        
         // Low Source Noise -------------------1----------------------
         pDlog->DefineParameter( (char*)"DS_NL RMS", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceRMSNoiseLowerLimit, sourceRMSNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( lowMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
         
         // High Source Noise -------------------2----------------------
         sprintf(parameterString,"Density Noise,Meter:%s,Source:%s,High,DC,Source", MeterFilterStringArray[local.MtrFilter],SourcerangeStringArray[local.SrcRange]); 
         pDlog->DefineParameter( (char*)"DS_NDH ", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceNoiseDensityLowerLimit, sourceNoiseDensityUpperLimit,parameterString, (char*)"DiagSignalName1");
         // Dlog Parameter
         if(!pDlog->DataLogParameterAndBreakOnFail( highMeterNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;

          // Low Source Noise -------------------2----------------------
         sprintf(parameterString,"Density Noise,Meter:%s,Source:%s,Low,DC,Source", MeterFilterStringArray[local.MtrFilter],SourcerangeStringArray[local.SrcRange]); 
         pDlog->DefineParameter( (char*)"DS_NDL ", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceNoiseDensityLowerLimit, sourceNoiseDensityUpperLimit,parameterString, (char*)"DiagSignalName1");
         // Dlog Parameter
         if(! pDlog->DataLogParameterAndBreakOnFail( lowMeterNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
         // Diff noise bandwidth
         if (local.BW_Upper != local.BW_Lower)
         {
            sourceDiffNoiseDensity = ArrayBW(&diffMeterArray[0],local.BW_Upper, local.BW_Lower, sampleSize,local.SampleFreq,local.PlotDCRemoved);
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_Diff_ND BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( sourceDiffNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;
	    diffMeterRMSNoise  = sourceDiffNoiseDensity*sqrt((double)local.BW_Upper - (double)local.BW_Lower);      
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_Diff_RMS BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( diffMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;           
            sourceHighNoiseDensity = ArrayBW(&highMeterArray[0],local.BW_Upper, local.BW_Lower, sampleSize,local.SampleFreq,local.PlotDCRemoved);
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_High_ND BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( sourceHighNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;
	    highMeterRMSNoise  = sourceHighNoiseDensity*sqrt((double)local.BW_Upper - (double)local.BW_Lower);      
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_High_RMS BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;           
            sourceLowNoiseDensity = ArrayBW(&lowMeterArray[0],local.BW_Upper, local.BW_Lower, sampleSize,local.SampleFreq,local.PlotDCRemoved);
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_Low_ND BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( sourceLowNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;
	    lowMeterRMSNoise  = sourceLowNoiseDensity*sqrt((double)local.BW_Upper - (double)local.BW_Lower);      
            sprintf(parameterString, " Bandwidth Noise ( Lower:%dHz, Upper:%dHz)\n ",(int)local.BW_Lower,(int)local.BW_Upper );
            pDlog->DefineParameter( (char*)"DS_Low_RMS BW", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
            if(!pDlog->DataLogParameterAndBreakOnFail( lowMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
               noFails++;
            noTest++;           
         }
         // Diff noise peak to peak
         diffMeterPKNoise = ArrayPeak_to_Peak(&diffMeterArray[0],sampleSize);
         sprintf(parameterString, " Peak Noise ( Meter:%s, Source:%s)\n Diff Peak Noise = %lfV \n ",MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange], highMeterPKNoise);
         pDlog->DefineParameter( (char*)"DS_ND P_P", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceLowFregNoiseLowerLimit, sourceLowFregNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         if(!pDlog->DataLogParameterAndBreakOnFail( diffMeterPKNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
         // Diff noise RMS
         averageDiffNoise = ArrayRemoveDC(&diffMeterArrayAC[0],sampleSize);
         diffMeterRMSNoise = ArrayRMS(&diffMeterArrayAC[0],sampleSize);
         sourceDiffNoiseDensity  = diffMeterRMSNoise/sqrt((double)200000);      
         sprintf(parameterString,"RMS Differential Noise,Meter:%s,Source:%s,DC,Source", MeterFilterStringArray[local.MtrFilter],SourcerangeStringArray[local.SrcRange]); 
         pDlog->DefineParameter( (char*)"DS_Diff RMS ", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceRMSNoiseLowerLimit, sourceRMSNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
         // Dlog Parameter
         if(! pDlog->DataLogParameterAndBreakOnFail( diffMeterRMSNoise, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;
          // Diff Source Noise -------------------2----------------------
         sprintf(parameterString,"Density Differential,Meter:%s,Source:%s,Diff,DC,Source", MeterFilterStringArray[local.MtrFilter],SourcerangeStringArray[local.SrcRange]); 
         pDlog->DefineParameter( (char*)"DS_Diff_ND ", parameterRangeNum, sourceNoiseTarget, (char*)"V", between, sourceNoiseDensityLowerLimit, sourceNoiseDensityUpperLimit,parameterString, (char*)"DiagSignalName1");
         // Dlog Parameter
         if(! pDlog->DataLogParameterAndBreakOnFail( sourceDiffNoiseDensity, FloatFormat)) // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
            noFails++;
         noTest++;

         if ( local.raw_data_dump || local.PlotEnable == 2)
         {
            char buff[1024];
            if (local.PlotDCRemoved)
            {
               snprintf(buff, sizeof(buff),"SourceVal_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &sourceValRet[0],sampleSize)) printf("Unsuccessfully saves RawSourceVal.dat \n"); 
               snprintf(buff, sizeof(buff),"DataHi_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &highMeterArrayAC[0],sampleSize)) printf("Unsuccessfully saves RawDataHigh.dat \n"); 
               snprintf(buff, sizeof(buff),"DataLo_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &lowMeterArrayAC[0],sampleSize)) printf("Unsuccessfully saves RawDataLow.dat \n"); 
               snprintf(buff, sizeof(buff),"DataDif_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &diffMeterArrayAC[0],sampleSize)) printf("Unsuccessfully saves RawDataDifferential.dat \n"); 
            }
            else 
            {
               snprintf(buff, sizeof(buff),"SourceVal_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &sourceValRet[0],sampleSize)) printf("Unsuccessfully saves RawSourceVal.dat \n"); 
               snprintf(buff, sizeof(buff),"DataHi_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &highMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataHigh.dat \n"); 
               snprintf(buff, sizeof(buff),"DataLo_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &lowMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataLow.dat \n"); 
               snprintf(buff, sizeof(buff),"DataDif_Slot%d_Channel%d.dat",masterSlot,masterPin);
               if (!pPlot->SaveData(buff, &diffMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataDifferential.dat \n"); 
            }
         }
         
//          pDctmDriver->SetDefault(slaveSlot, slavePin,DCTM_STAGE_DC);
//          pDctmDriver->SetDefault(masterSlot, ChannelUT,DCTM_STAGE_DC);
//          StiIDriver::WaitWithSlotWrite(200, slaveSlot); // slaveSlot or masterSlot will be selected depend on which slot executed "SetDefault"
//          sprintf(message,"Break after set default before getting to next channel, channel %d, slot %d", slavePin, slaveSlot);
//          sprintf(attribute,"DC Noise Test");
//          breakInTest(message, attribute);
      } // end of for (channel)

      switch (local.PlotEnable){
         case 0: break;
         case 1:
         {
            switch (local.PlotDataSource){
            case 0: // Hi Low
            {
               //**********            for GNU plot     ************************
               char fileName[1024] = "HiLoGnuPlot.Dat";
               char* plotNames[16];
               char plotTitle[1024];
               long int sampleFreq = noofAverages == 1 ? 980000 : local.SampleFreq;
               unsigned int numOfPlots = Channel_to_plot > 4 ? 8 : 2;
               char buff[512];
               char buff1[512];
               snprintf(plotTitle, sizeof(plotTitle),"Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  Sampling Rate: %ldHz. # of Samples:%d", 
                        DuthPathStringArray[local.Source_to_DUT_Path],brdSerialNum,masterSlot,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleFreq,sampleSize);
               
               if (Channel_to_plot > 4)
               {
                  plotNames[0]= (char*)"Ch 1 Hi Source"; 
                  plotNames[1]= (char*)"Ch 1 Lo Source"; 
                  plotNames[2]= (char*)"Ch 2 Hi Source"; 
                  plotNames[3]= (char*)"Ch 2 Lo Source";
                  plotNames[4]= (char*)"Ch 3 Hi Source"; 
                  plotNames[5]= (char*)"Ch 3 Lo Source";
                  plotNames[6]= (char*)"Ch 4 Hi Source"; 
                  plotNames[7]= (char*)"Ch 4 Lo Source";
               }
               else
               {    
                  snprintf(buff, sizeof(buff),"Ch %d Hi Source", Channel_to_plot);
                  plotNames[0]= (char*)buff; 
                  snprintf(buff1, sizeof(buff1),"Ch %d Lo Source", Channel_to_plot);
                  plotNames[1]= (char*)buff1; 
               }
               unsigned int firstchannel = Channel_to_plot > 4 ? 0 : Channel_to_plot - 1; 
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                  for ( unsigned int m = firstchannel;  m < (Channel_to_plot > 4 ? 4 : Channel_to_plot);  m++ )
                  {
                     plotArray[n][m*2]   = dataArray[n][0][m];
                     plotArray[n][m*2+1] = dataArray[n][1][m];
                  }
               pPlot->PlotFFTData(TRUE, local.PlotDCRemoved,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);
//                pPlot->PlotBWFFTData(local.PlotEnable, local.PlotDCRemoved,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);
//               pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, 0.0, 0.0,1.0e-10,1.0e-5);
               
               double floatArray[65538];
               double doubleArray[65538];
               float average;
               double plotFFTArray[65538][17]; 
//                float retFloatArray[65538];
               EVM_SineCosinePair retFloatArray[65538];
               double maxNoise, noise;
               char message[1024];
               //do the fft
               for ( unsigned int m=0; m<numOfPlots; m++)
               {
                  maxNoise = 1e-12;
                  for (unsigned int n = 0;n < sampleSize; n++)
                  { 
                     floatArray[n]=plotArray[n][m];
                  }
                  
                  if (local.PlotDCRemoved ==true)
                  {  
                     average = EVM_AveArray(floatArray,sampleSize);
                     for (unsigned int n = 0;n < sampleSize; n++)
                     {
                        floatArray[n]=plotArray[n][m]-average; 
                        doubleArray[n]=(double)(plotArray[n][m]-average); 
                     }
                     if ( local.raw_data_dump )
                     {
                        char buff[1024];
                        snprintf(buff, sizeof(buff),"Plot%d_RemovedAverage_Slot%d_Channel%d.dat",m,masterSlot,masterPin);
                        if (!pPlot->SaveData(buff, &doubleArray[0],sampleSize)) printf("Unsuccessfully saves RemovedAverage.dat \n"); 
                     }
                  }
//                   EVM_MagFFT(retFloatArray,floatArray,sampleSize);
                  EVM_FFT(retFloatArray,floatArray,sampleSize);
                  for (unsigned int n = 0;n < sampleSize/2; n++)
                  { 
		    if ( local.raw_data_dump )
		      {
			printf("Sine #%d : %f\n",n,retFloatArray[n].Sine);
			printf("Cosine #%d : %f\n",n,retFloatArray[n].Cosine);
		      }
		    noise = (double)(sqrt(retFloatArray[n].Cosine * retFloatArray[n].Cosine + retFloatArray[n].Sine * retFloatArray[n].Sine)/(sqrt(2.0)*(double)(sampleSize/2)));
                     maxNoise = noise > maxNoise ?  noise : maxNoise;
                     
                  }
                  snprintf(message, sizeof(message),"        Max noise of %s : %eV\n", plotNames[m], maxNoise);
                  printf(message);
               }
            }
            break; 
            case 1: // Differential
            {
               //**********            for GNU plot     ************************
               char fileName[1024] = "DiffGnuPlot.Dat";
               char* plotNames[16];
               char plotTitle[1024];
               long int sampleFreq = noofAverages == 1 ? 980000 : local.SampleFreq;
               unsigned int numOfPlots = Channel_to_plot > 4 ? 4 : 1;
               char buff[512];
               char buff1[512];
               snprintf(plotTitle, sizeof(plotTitle),"Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  Sampling Rate: %ldHz. # of Samples:%d", 
                        DuthPathStringArray[local.Source_to_DUT_Path],brdSerialNum,masterSlot,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleFreq,sampleSize);
               
               if (Channel_to_plot > 4)
               {
                  plotNames[0]= (char*)"Ch 1 Diff Source"; 
                  plotNames[1]= (char*)"Ch 2 Diff Source"; 
                  plotNames[2]= (char*)"Ch 3 Diff Source"; 
                  plotNames[3]= (char*)"Ch 4 Diff Source";
               }
               else
               {    
                  snprintf(buff, sizeof(buff),"Ch %d Diff Source", Channel_to_plot);
                  plotNames[0]= (char*)buff; 
               }
               unsigned int firstchannel = Channel_to_plot > 4 ? 0 : Channel_to_plot - 1; 
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               for ( unsigned int n = 0;  n < sampleSize ;  n++ )
                  for ( unsigned int m = firstchannel;  m < (Channel_to_plot > 4 ? 4 : Channel_to_plot);  m++ )
                  {
                     plotArray[n][m]   = dataArray[n][0][m];
                  }
               pPlot->PlotFFTData(TRUE, local.PlotDCRemoved,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);
//                pPlot->PlotBWFFTData(local.PlotEnable, local.PlotDCRemoved,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);
//               pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, 0.0, 0.0,1.0e-10,1.0e-5);
               
               double doubleArray[65538];
               double floatArray[65538];
               float average;
               double plotFFTArray[65538][17]; 
//                float retFloatArray[65538];
               EVM_SineCosinePair retFloatArray[65538];
               double maxNoise, noise;
               char message[1024];
               //do the fft
               for ( unsigned int m=0; m<numOfPlots; m++)
               {
                  maxNoise = 1e-12;
                  for (unsigned int n = 0;n < sampleSize; n++)
                  { 
                     floatArray[n]=plotArray[n][m];
                  }
                  
                  if (local.PlotDCRemoved ==true)
                  {  
                     average = EVM_AveArray(floatArray,sampleSize);
                     for (unsigned int n = 0;n < sampleSize; n++)
                     {
                        floatArray[n]=plotArray[n][m]-average; 
                        doubleArray[n]=(double)(plotArray[n][m]-average); 
                     }
                     if ( local.raw_data_dump )
                     {
                        char buff[1024];
                        snprintf(buff, sizeof(buff),"Diff_RemovedAverage_Slot%d_Channel%d.dat",masterSlot,masterPin);
                        if (!pPlot->SaveData(buff, &doubleArray[0],sampleSize)) printf("Unsuccessfully saves RemovedAverage.dat \n"); 
                     }
                  }
//                   EVM_MagFFT(retFloatArray,floatArray,sampleSize);
                  EVM_FFT(retFloatArray,floatArray,sampleSize);
                  for (unsigned int n = 0;n < sampleSize/2; n++)
                  { 
		    if ( local.raw_data_dump )
		      {
			printf("Sine #%d : %f\n",n,retFloatArray[n].Sine);
			printf("Cosine #%d : %f\n",n,retFloatArray[n].Cosine);
		      }
		    noise = (double)(sqrt(retFloatArray[n].Cosine * retFloatArray[n].Cosine + retFloatArray[n].Sine * retFloatArray[n].Sine)/(sqrt(2.0)*(double)(sampleSize/2)));
                     maxNoise = noise > maxNoise ?  noise : maxNoise;
                     
                  }
//                   for (unsigned int n = 0;n < sampleSize/2; n++)
//                   { 
//                      maxNoise = double(retFloatArray[n]) > maxNoise ?  double(retFloatArray[n]) : maxNoise;
                     
//                   }
                  snprintf(message, sizeof(message),"        Max noise of %s : %eV\n", plotNames[m], maxNoise);
                  printf(message);
               }
               
            }
            break;
            default: 
               printf("Wrong data source selection for plotting\n");
               break;         
         }
         }
         break;
         case 2:
         {
            for ( masterPin = ChannelSelect; masterPin < Max_channel; masterPin++){
               char fileName[1024];
               char plotNames[1024];
               char plotTitle[1024];
               char fileName1[1024];
               char plotNames1[1024];
               char plotTitle1[1024];
               char fileName2[1024];
               char plotNames2[1024];
               char plotTitle2[1024];
               char buff[1024];
               char XLabel[1024];
               char YLabel[1024];
               snprintf(XLabel,sizeof(XLabel),"Number of Sample"); 
               snprintf(YLabel,sizeof(YLabel),"Noise"); 
               snprintf(plotTitle, sizeof(plotTitle), "Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  # of Samples:%d", 
                       DuthPathStringArray[local.Source_to_DUT_Path],brdSerialNum,masterSlot,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleSize);
               snprintf(fileName,sizeof(fileName), "DataHi_Slot%d_Channel%d.dat",masterSlot,ChannelUT);
               snprintf(plotNames,sizeof(plotNames), "DataHi_Slot%d_Channel%d",masterSlot,ChannelUT);
               pPlot->PlotData( TRUE, static_cast<const char*>(fileName),  static_cast<const char*>(plotTitle),  static_cast<const char*>(XLabel), 0.0, (double)sampleSize, local.ScaleX,  static_cast<const char*>(YLabel), local.Plot_yMin, local.Plot_yMax,  local.ScaleY,  static_cast<const char*>(plotNames) );
               snprintf(plotTitle1,sizeof(plotTitle1), "Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  # of Samples:%d", 
                        DuthPathStringArray[local.Source_to_DUT_Path],brdSerialNum,masterSlot,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleSize);
               snprintf(fileName1,sizeof(fileName1), "DataLo_Slot%d_Channel%d.dat",masterSlot,ChannelUT);
               snprintf(plotNames1,sizeof(plotNames1), "DataLo_Slot%d_Channel%d",masterSlot,ChannelUT);
               pPlot->PlotData( TRUE,  static_cast<const char*>(fileName1),  static_cast<const char*>(plotTitle1),  static_cast<const char*>(XLabel), 0.0, (double)sampleSize, local.ScaleX,  static_cast<const char*>(YLabel), local.Plot_yMin, local.Plot_yMax, local.ScaleY,  static_cast<const char*>(plotNames1) );
               snprintf(plotTitle2,sizeof(plotTitle2), "Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  # of Samples:%d", 
                        DuthPathStringArray[local.Source_to_DUT_Path],brdSerialNum,masterSlot,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleSize);
               snprintf(fileName2,sizeof(fileName2), "DataDif_Slot%d_Channel%d.dat",masterSlot,ChannelUT);
               snprintf(plotNames2,sizeof(plotNames2), "DataDif_Slot%d_Channel%d",masterSlot,ChannelUT);
               pPlot->PlotData( TRUE,  static_cast<const char*>(fileName2),  static_cast<const char*>(plotTitle2),  static_cast<const char*>(XLabel), 0.0, (double)sampleSize, local.ScaleX,  static_cast<const char*>(YLabel), local.Plot_yMin, local.Plot_yMax,  local.ScaleY,  static_cast<const char*>(plotNames2) );
            }
         }
         break;
         default: break;
      }

      
   } // end of for (slot)
   pDlog->DataLogTestEnd();
   if ( local.debugCode) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);
   if (pDlog != NULL)
      delete (pDlog);
   if (pPlot != NULL)
      delete (pPlot);
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
