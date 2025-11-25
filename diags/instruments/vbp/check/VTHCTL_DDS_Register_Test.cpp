//////////////////////////////////////////////////////////////////////////////////////
//                                                                                  //
//    Confidential and Proprietary.                                                 //
//    Copyright 2016 by LTX-Credence, Milpitas, California.                         //
//                                                                                  //
//    Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                                                                                  //
//    LTX-Credence reserves all rights, title and interest with respect to copying, //
//    modification or the distribution of such software programs and associated     //
//    documentation.                                                                //
//                                                                                  //
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: VTHCTL_DDS_Register_Test.cpp
// Created: Mar 11, 2016
// Description:
//             Implementation of class for VTHCTL DUT board reference clock functionality test.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_DDS_Register_Test.h"
#include "TestIDRegistry.h"         
#include "system/diag/SYSTEMDiag.h"                             //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "DCVDatalog/diagSummary.hxx"                           // for DiagSummaryReport::Abort()


//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTREF;

namespace 
{
  
  //------------------------------------------------------------------------
  // Print debug info
  //------------------------------------------------------------------------
#define verbose 0
#define DIAG_DEBUG(x, y)                                         \
  do {                                                           \
    if (verbose) {                                               \
      cout << left << setw(30) << (x) << ": " << (y) << endl;    \
    }                                                            \
  } while(false)
  
  
  /*
  ** Load data and instruction to DDS
  */
  static bool SetDDS(int slot, int segNum, int dataLSB,
                     int dataMSB,int inst)
  {
    char strMsg[256];
    
    // set dds data bits 31:0
    UTL_SYSTEMDIAG::WriteRegister(DDSDAT0, slot, segNum, dataLSB);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
             "wrData=0x%08X", slot,DDSDAT0,dataLSB);
    DIAG_DEBUG("Set DDS data bits 31:0", strMsg);
    
    // set dds data bits 63:32
    UTL_SYSTEMDIAG::WriteRegister(DDSDAT1, slot, segNum, dataMSB);
    
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
             "wrData=0x%08X", slot,DDSDAT1,dataMSB);
    DIAG_DEBUG("Set DDS data bits 63:32", strMsg);
    
    // set dds instruction
    UTL_SYSTEMDIAG::WriteRegister(DDSINST, slot, segNum, inst);
    snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, "
             "wrData=0x%08X", slot,DDSINST,inst);
    DIAG_DEBUG("Set DDS instruction", strMsg);
    
    return true;
  }
  
  
  /*
  ** Clock Register Test
  */
  static bool TestClockReg(int slot, int segNum)
  {
    bool status=true;
    int  channel=0;
    int  readData, writeData, expected;
    char dlogMsg[128];
    int  DDS_INST_RW_CTRL = 0x80;
    
    int dataToWriteLSB[] = {
      0x00004010,/*0x00313001*/ 0x00790017, 0x00000000, 0x00000000, 0x00000000,
      0x00000000,/*0x00000000*/ 0x68000000, 0x00000000, 0x00000000, 0x00000000,
      0x00000000,               0x00000000, 0x00000000, 0x00000000
    };
    
    int dataToWriteMSB[] = {
      0x00000000,               0x00000000, 0x00000000, 0x00000000, 0x00000000,
      0x00000000,/*0x00000C00*/ 0x00000989, 0x00000000, 0x00000000, 0x00000000,
      0x00000000,               0x00000000, 0x00000000, 0x00000000
    };
    
    int dataDefaulted[] = {
      false,      false,      true,       true,       true,
      true ,      false,      true,       true,       true,
      true ,      true ,      true,       true
    };
    
    int dataToWriteLen = sizeof(dataToWriteLSB)/sizeof(dataToWriteLSB[0]);
    
    channel = 0;
    
    // Load data and instructions to DDS
    for (int inst=0; inst<dataToWriteLen; inst++) {
      
      // Do not write the defaulted data
      if (dataDefaulted[inst]) continue;
      int instWr = inst | DDSINST_SEL_WE | DDSINST_INST_WE; // Select Reference DDS and perform a DDS write transaction
      // Load data and instruction to DDS
      SetDDS(slot, segNum,  dataToWriteLSB[inst],
             dataToWriteMSB[inst], instWr);
      TIME.Wait(100e-6);   // Wait 100us
    }
    
    // Read back the data
    for (int inst=0; inst<dataToWriteLen; inst++) {
      
      // Skip the defaulted data
      if (dataDefaulted[inst])
        continue;
      
      // Send the instruction
      writeData = DDSINST_RW | DDSINST_INST_WE | inst; //perform a read transaction
      UTL_SYSTEMDIAG::WriteRegister(DDSINST, slot, segNum, writeData);
      
      // Wait 100us
      TIME.Wait(100e-6);
      
      // Read data LSB
      expected = dataToWriteLSB[inst];
      readData= (UTL_SYSTEMDIAG::ReadRegister(DDSDAT0, slot, segNum, expected)) ;
      snprintf(dlogMsg, sizeof(dlogMsg), "DDS LSB @ Inst# 0x%02X",
               inst);
      status &= DCV::GenericDlog::DLog(-1, NULL, readData, expected,
                                       expected, U_HEX32, dlogMsg, slot, 0);
      
      // Read data MSB
      expected = dataToWriteMSB[inst];
      readData= (UTL_SYSTEMDIAG::ReadRegister(DDSDAT1, slot, segNum, expected)) ;
      snprintf(dlogMsg, sizeof(dlogMsg), "DDS MSB @ Inst# 0x%02X",
               inst);
      status &= DCV::GenericDlog::DLog(-1, NULL, readData, expected,
                                       expected, U_HEX32, dlogMsg, slot, 0);
    }
    
    return status;
 }
};

void VTHCTL_DDS_Register_Test::InitParams()
{
}

void VTHCTL_DDS_Register_Test::TaskSetup()
{
}

//extern DMDTesterApi *tester;

void VTHCTL_DDS_Register_Test::DCVTaskExecute()
{
  int    segNum(2);
  m_dlog->useRegistry(localRegistry);
  m_dlog->DLogTestTitle("DDS Register test");
  
  //Get all pins that match the Hardware Type Attribute in Task Description
  const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
  SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.
  
  for (int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt++)
    {
      if (TestSlot(slotCnt))  // Slot 60 does not have a a refClock and therefore no DDS.
        {
          if ( (slotCnt==31) || (slotCnt==63) )
            TestClockReg(slotCnt, segNum);   
          else // the second vthctl is selected. Display a message and skip this slot.
            {
              char dlogMsg[256];
              snprintf(dlogMsg, sizeof(dlogMsg), "\nSlot %d does not have a refCard. This test is Not Applicable for this slot. \n \n",
                       slotCnt);
              DCV::GenericDlog::DLogTestMessage(0, dlogMsg);
              DCV::DiagSummaryReport::create()->setSlotState(slotCnt, DCV::DiagNotApplicable); // Set the summary for slot 62 to Not Applicable
            }
        } // if (TestSlot(slotCnt))
    } // slot loop
 
}  //VTHCTL_DDS_Register_Test::DCVTaskExecute


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DDS_Register_Test::TaskCleanup(bool /*is_reset*/)
{
  
}


void VTHCTL_DDS_Register_Test::UpdateCharParams()
{
}
