//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Meter_DC_Stability.cxx
// Created: Sept 11, 2008
// Description:
//

#include "Meter_DC_Stability.hxx"
#include "dctm_lib.hxx"
#include "TestExecApi.h"

// Local file variables

static const int METER_BOX_GPIB_ADDR = 20;
static int valMR = 0;
static double dataArray[1310072][2][4];   //65536 Meter,Source,Range,Channel
static double dataArray1[1310072][2][4];   //65536 Meter,Source,Range,Channel

static double plotArray[1310072][16];

static int brdSerialNum;
static unsigned int chicklet_status;
static unsigned int chicklet_slot;

static unsigned short hvlb_cpld_reg[24] =
{
  3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024

void DC_Meter_Stability(Opvar_struct opvar, local_struct local, int &noTest, int &noFails)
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
   unsigned long long IO_meterRelays =  
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      0  |
      0;
   unsigned long long sourceSenseInternalRelays =  
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS;
   unsigned long long IO_sourceForceDUTRelays =  
      0  |
      0  |
      0;
   unsigned long long IO_sourceSenseDUTRelays =  
      0  |
      0  |
      0;
   //backplane relay
   unsigned long long bp_meterRelays =  
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      DCTM_CONN_RELAY_BMH_DMHD  |
      DCTM_CONN_RELAY_BML_DMLD;
   unsigned long long bp_sourceForceDUTRelays =  
      DCTM_CONN_RELAY_DSHF_BHF  |
      DCTM_CONN_RELAY_DSLF_BLF  |
      DCTM_CONN_RELAY_DSDZ_BDZ;
   unsigned long long bp_sourceSenseDUTRelays =  
      DCTM_CONN_RELAY_DSHS_BHS  |
      DCTM_CONN_RELAY_DSLS_BLS  |
      DCTM_CONN_RELAY_DSDZ_BDZ;
   unsigned long long meter_input_relays = 
      0  |
      DCTM_CONN_RELAY_DMHD_DMHP |
      DCTM_CONN_RELAY_DMLD_DMLP |
      0  |
      0;
   
   unsigned long long meterRelays, sourceForceDUTRelays, sourceSenseDUTRelays, sourceDUTRelays;
   //read meter parameters
   int SampleDepth = local.genericInt != 0 ? local.genericInt : 65536; 
   unsigned int SampleSize = local.Samplesize != 0 ? local.Samplesize : 65536;            // num of samples per trigger.
   double sampleWait;                                                                   // amout of time to wait for sampling to end.
   unsigned int sampleSize = local.MtrMode == 0 ? local.NoOfTrigger : ( local.MtrMode == 1 ? SampleSize*local.NoOfTrigger : SampleSize);
   double highMeterArray[MAX_SAMPLE_SIZE], lowMeterArray[MAX_SAMPLE_SIZE], diffMeterArray[MAX_SAMPLE_SIZE];
   double highMeterArrayAC[MAX_SAMPLE_SIZE], lowMeterArrayAC[MAX_SAMPLE_SIZE], diffMeterArrayAC[MAX_SAMPLE_SIZE];
   double freqFloatArray[MAX_SAMPLE_SIZE];
   double sourceValRet[MAX_SAMPLE_SIZE];                                                       //returns the value of the source during meter read
//TODO dynamically allocate this memory
//    double dataArray[MAX_SAMPLE_SIZE][2][4];   //65536 Meter,Source,Range,Channel
//    double dataArray1[MAX_SAMPLE_SIZE][2][4];   //65536 Meter,Source,Range,Channel

//     double plotArray[MAX_SAMPLE_SIZE][16];
//    double plotArray1[MAX_SAMPLE_SIZE][16];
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
  
   for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
   {
      // Skip Slots not selected
      if (!IsUserSelectedSlot(opvar.SlotNums, slotNum) ) continue; 
      // Skip Slots without the correct Board Type
      if (StiIDriver::GetBoardType(slotNum) != TH_SLOT_DCTM) continue;
      
      result = pDctmDriver -> ReadEEPromHeader(slotNum, eeprom);
      eepromString = eeprom.GetSerialNumber();
      int BoardSerialNum = atoi(eepromString);
      if ( local.debugCode)
         printf("\n      Board Serial Number %d\n",BoardSerialNum);
      
      SbaSlot = SbaSlotForCageSlot(slotNum);
      pSbaDriver->BoardInit(SbaSlot);
      pSbaDriver->SyncBusInit(SbaSlot);
      StiIDriver::WaitWithSlotWrite(50, slotNum);
      int ChannelSelect = 1;
      int ChannelUT=1;
      int Channel_to_plot;
      int Max_channel = 5;
      char message[256];
      char attribute[256];
      
      if (!opvar.ChannelNums) 
      {Max_channel = Channel_to_plot = 5;ChannelSelect =  1;}
      else 
      {Max_channel = opvar.ChannelNums + 1; ChannelSelect = Channel_to_plot = opvar.ChannelNums;}
      if ( local.debugCode)
         pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
      
      
      pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", slotNum, ChannelUT,  (char*)"_CHX", (char*)"_CH");
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++)
      {         
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         pDctmDriver->SetDefault(slotNum, ChannelUT,DCTM_STAGE_DC);
         pDctmDriver->DisconnectDC( slotNum, ChannelUT, DCTM_DC_CONN_MASK);         // Disconnect all relays
         StiIDriver::WaitWithSlotWrite(200, slotNum);
      }
      sprintf(message,"Break after set default, channel %d, slot %d", ChannelUT, slotNum);
      sprintf(attribute,"DC noise test");
      breakInTest(message, attribute);
      // close relay on Meter
      switch  (local.Meter_to_DUT_Path) {
         case 0:  // SPIO
         {
            meterRelays = IO_meterRelays;
               break;
         }
         case 1:  // BP
         {
            meterRelays = bp_meterRelays;
            break;
         }
         default: 
         {
            printf( "Wrong DUT Meter connections \n"); 
            return;
         }
      }
       
      //set the sampling parameters 
      beforeDelay = local.DelaybforeSample;
      average = SampleSize;      
      noofAverages = local.NoOfTrigger == 0 ? 1 : local.NoOfTrigger;     
      betweenDelay = (average*1.02+beforeDelay)*1.20;
      beforeDelay = beforeDelay * 1e-6;  
      betweenDelay = betweenDelay * 1e-6;
      sampleWait = betweenDelay*noofAverages*1.04;  // Total amount of time needs to be used for the whole operation.
      
      //set DCTM measure range
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         pDctmDriver->SetDCMsrRange (slotNum, ChannelUT, MtrRng[local.MtrRange]);
         StiIDriver::WaitWithSlotWrite(1000, slotNum);
         // Set meter filter
         pDctmDriver->SetDCMsrFilter(slotNum, ChannelUT, MtrFilt[local.MtrFilter]);
         // set meter mode
         pDctmDriver->SetDCMsrCapture (slotNum, ChannelUT, sampleSize, MtrMd[local.MtrMode], average, beforeDelay);
         pDctmDriver->StartDCMsr(slotNum, ChannelUT, SYNCBUS_LINE_DISABLED,sampleSize,betweenDelay);//noofaverages here is no of triggers       
         StiIDriver::WaitWithSlotWrite(1000, slotNum);
            sprintf(message,"Break after setting meter");
            sprintf(attribute,"DC noise test");
            breakInTest(message, attribute);
      }
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         pDctmDriver->ConnectDC(slotNum,ChannelUT,meterRelays);
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(1000, slotNum);
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         pDctmDriver->GenerateDCSelfTestTriggers(slotNum,ChannelUT);
         pDctmDriver->ReadDCMsrCapture(slotNum, ChannelUT,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0],sampleWait);
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         pDctmDriver->GenerateDCSelfTestTriggers(slotNum,ChannelUT);
         pDctmDriver->ReadDCMsrCapture(slotNum, ChannelUT,&diffMeterArray[0],sampleWait);// need to check for overange flag here using overrangeflag
         noTest++;
         pDctmDriver->DisconnectDC( slotNum, ChannelUT, DCTM_DC_CONN_MASK);         // Disconnect all relays
         sprintf(message,"Break after disconnect all relay on channel %d and before getting to next channel, slot %d", ChannelUT, slotNum);
         sprintf(attribute,"DC Meter Stability Test");
         breakInTest(message, attribute);
         if ( local.raw_data_dump )
         {
            char buff[1024];
            snprintf(buff, sizeof(buff),"DataHi_Slot%d_Channel%d.dat",slotNum,ChannelUT);
            if (!pPlot->SaveData(buff, &highMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataHigh.dat \n"); 
            snprintf(buff, sizeof(buff),"DataLo_Slot%d_Channel%d.dat",slotNum,ChannelUT);
            if (!pPlot->SaveData(buff, &lowMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataLow.dat \n"); 
            snprintf(buff, sizeof(buff),"DataDif_Slot%d_Channel%d.dat",slotNum,ChannelUT);
            if (!pPlot->SaveData(buff, &diffMeterArray[0],sampleSize)) printf("Unsuccessfully saves RawDataDifferential.dat \n"); 
         }
         for ( int n = 0;  n < sampleSize ;  n++ )
         {
            dataArray[n][0][ChannelUT-1] = highMeterArray[n];
            dataArray[n][1][ChannelUT-1] = lowMeterArray[n]; 
            dataArray1[n][0][ChannelUT-1] = diffMeterArray[n];
         }
      }

       if (local.PlotEnable)
       {
          char* plotNames[16];
          char plotTitle[1024];
          unsigned int n, m;
          char buff[512];
          char buff1[512];
          unsigned int firstchannel;
          //**********            for GNU hi/low plot     ************************
          char fileName[1024] = "HiLoGnuPlot.Dat";
          long int sampleFreq = noofAverages == 1 ? 980000 : local.SampleFreq;
          unsigned int numOfPlots = Channel_to_plot > 4 ? 8 : 2;
          snprintf(plotTitle, sizeof(plotTitle),"Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  Sampling Rate: %ldHz. # of Samples:%d", 
                   DuthPathStringArray[local.Source_to_DUT_Path],BoardSerialNum,slotNum,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleFreq,sampleSize);
          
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
          firstchannel = Channel_to_plot > 4 ? 0 : Channel_to_plot - 1; 
          if (tr_sp->reset_flag != EVs_RUN_MODE) break;
          for ( n = 0;  n < sampleSize ;  n++ )
             for ( m = firstchannel;  m < (Channel_to_plot > 4 ? 4 : Channel_to_plot);  m++ )
             {
                plotArray[n][m]   = dataArray[n][0][m];
                plotArray[n][m+1] = dataArray[n][1][m];
             }
          pPlot->PlotFFTData(local.PlotEnable, local.PlotDCRemoved,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);

          //**********            for GNU diff plot     ************************
          char fileName1[1024] = "DiffGnuPlot.Dat";
          sampleFreq = noofAverages == 1 ? 980000 : local.SampleFreq;
          numOfPlots = Channel_to_plot > 4 ? 4 : 1;
          snprintf(plotTitle, sizeof(plotTitle),"Source Noise HVLB. Path : %s, Board S/N : %d. Slot : %d. Meter Filter : %s. Meter Range: %s. Source Range: %s. Source Mode: %s.  Sampling Rate: %ldHz. # of Samples:%d", 
                   DuthPathStringArray[local.Source_to_DUT_Path],BoardSerialNum,slotNum,MeterFilterStringArray[local.MtrFilter],MeterrangeStringArray[local.MtrRange],SourcerangeStringArray[local.SrcRange],SourceMode[local.SrcMode],sampleFreq,sampleSize);
          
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
          firstchannel = Channel_to_plot > 4 ? 0 : Channel_to_plot - 1; 
          if (tr_sp->reset_flag != EVs_RUN_MODE) break;
          for ( n = 0;  n < sampleSize ;  n++ )
             for ( m = firstchannel;  m < (Channel_to_plot > 4 ? 4 : Channel_to_plot);  m++ )
             {
                plotArray[n][m]   = dataArray1[n][0][m];
             }
          pPlot->PlotFFTData(local.PlotEnable, local.PlotDCRemoved,fileName1,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq, local.Plot_xMin, local.Plot_xMax,local.Plot_yMin, local.Plot_yMax, local.ScaleX, local.ScaleY);
          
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
