//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Harrison Chu
// Module: Source_DC_loop.cxx
// Created: Jun 27, 2008
// Description:
//

#include <Source_DC_loop.hxx>

void DC_Source_loop (Opvar_struct opvar, local_struct local, int &noTests, int &noFails)
{

   diagDlogHelper* pDlog;
   GnuPlot*        pPlot;
   UINT  OviSlot;
   UINT  SbaSlot;
   unsigned long long IO_meterRelays_close =  
      DCTM_CONN_RELAY_DMHP_DMLP |
      DCTM_CONN_RELAY_DMLP_GND  |
      0  |
      0  |
      DCTM_CONN_RELAY_DSDZ_GND;
   unsigned long long sourceInternalSenseRelays =  
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS;
   unsigned long long IO_sourceForceDUTRelays_close =  
      0  |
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
      DCTM_CONN_RELAY_DSDZ_BDZ;
   unsigned long long bp_sourceSenseRelays_close =  
      DCTM_CONN_RELAY_DSHF_DSHS |
      DCTM_CONN_RELAY_DSLF_DSLS;
   unsigned long long bp_sourceForceDUTRelays_close =  
      DCTM_CONN_RELAY_DSHF_BHF  |
      DCTM_CONN_RELAY_DSLF_BLF  |
      DCTM_CONN_RELAY_DSDZ_BDZ;
   unsigned long long bp_sourceSenseDUTRelays_close =  
      DCTM_CONN_RELAY_DSHS_BHS  |
      DCTM_CONN_RELAY_DSLS_BLS;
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
   StiFlashHeader eeprom;
   const char *eepromString;

  // datalogger class
   const double sourceVoltageLowTarget = local.SrcVolt;
   const double sourceVoltageHighTarget = local.SrcVolt + local.SrcComOffset;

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
      { 
         sprintf(message, "Please enter channel number into Operation Variables list.\n\n");
         Popup(message,ERR_CONTINUE);
         return;
      }
      else 
      {Max_channel = opvar.ChannelNums + 1; ChannelSelect = opvar.ChannelNums;}
      if ( local.debugCode)
         pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
      
      for ( ChannelUT = ChannelSelect; ChannelUT < Max_channel; ChannelUT++){
         
        
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         
         pDlog->DefineTest((char*)local.testname,  (char*)"912-1123-00F00", slotNum, ChannelUT,  (char*)"_CHX", (char*)"_CH");
         pDlog->TestIDIncrement(1);
         pDctmDriver->SetDefault(slotNum, ChannelUT, DCTM_STAGE_DC);
         StiIDriver::WaitWithSlotWrite(1000, slotNum);
         sprintf(message,"Break after set default, channel %d, slot %d", ChannelUT, slotNum);
         sprintf(attribute,"DC_DUT_Test");
         breakInTest(message, attribute);
         if (local.Source_to_DUT_Path)  // bplan
         {
            sourceForceDUTRelays_close = bp_sourceForceDUTRelays_close;
            sourceSenseDUTRelays_close = bp_sourceSenseDUTRelays_close;
         }
         else
         {
            sourceForceDUTRelays_close = IO_sourceForceDUTRelays_close;
            sourceSenseDUTRelays_close = IO_sourceSenseDUTRelays_close;
         }
         pDctmDriver->DisconnectDC(slotNum,ChannelUT,sourceInternalSenseRelays);
         pDctmDriver->DisconnectDC(slotNum,ChannelUT,DCTM_CONN_RELAY_DSDZ_GND);
        // connect source relay
         pDctmDriver->ConnectDC(slotNum,ChannelUT,sourceForceDUTRelays_close);
         pDctmDriver->ConnectDC(slotNum,ChannelUT,sourceSenseDUTRelays_close);
         sprintf(message,"Break after connect source to DUT relay");
         sprintf(attribute,"DC_DUT_Test");
         breakInTest(message, attribute);
           // Sets the stable source range in volts
         pDctmDriver->SetDCSrcRange (slotNum,ChannelUT, SrcRng[local.SrcRange]);
         // Set DC source to Pseudo
         pDctmDriver->SetDCSrcDiffMode(slotNum, ChannelUT, SrcDiffMode[local.SrcMode]);
         // set dc source common mode offset to 0V
         pDctmDriver->SetDCSrcOffset (slotNum, ChannelUT, local.SrcComOffset);
         // set source to 0V
         pDctmDriver->SetDCSrcOutput (slotNum, ChannelUT, local.SrcVolt);
         // wait 1ms
         StiIDriver::WaitWithSlotWrite(local.genericInt, slotNum);

         while ( local.genericbool)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;
            sprintf(message,"Break after setting source output");
            sprintf(attribute,"DC_DUT_Test");
            breakInTest(message, attribute);
            if (SrcRng[local.SrcRange2] != SrcRng[local.SrcRange])
               // Sets the stable source range in volts
               pDctmDriver->SetDCSrcRange (slotNum,ChannelUT, SrcRng[local.SrcRange2]);
            if (local.SrcComOffset2 != local.SrcComOffset)
               // set dc source common mode offset to 0V
               pDctmDriver->SetDCSrcOffset (slotNum, ChannelUT, local.SrcComOffset2);
            if (local.SrcVolt2 != local.SrcVolt)
               // set source to 0V
               pDctmDriver->SetDCSrcOutput (slotNum, ChannelUT, local.SrcVolt2);
            // wait 1ms
            StiIDriver::WaitWithSlotWrite(local.genericInt, slotNum);
            // Sets the stable source range in volts
            if (SrcRng[local.SrcRange2] != SrcRng[local.SrcRange])
               pDctmDriver->SetDCSrcRange (slotNum,ChannelUT, SrcRng[local.SrcRange]);
            // set dc source common mode offset
            if (local.SrcComOffset2 != local.SrcComOffset)
               pDctmDriver->SetDCSrcOffset (slotNum, ChannelUT, local.SrcComOffset);
            // set source
            if (local.SrcVolt2 != local.SrcVolt)
               pDctmDriver->SetDCSrcOutput (slotNum, ChannelUT, local.SrcVolt);
            // wait 1ms
            StiIDriver::WaitWithSlotWrite(local.genericInt, slotNum);
         }

      }
   }
   noTests = 0;
   noFails = 0;
}


// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
