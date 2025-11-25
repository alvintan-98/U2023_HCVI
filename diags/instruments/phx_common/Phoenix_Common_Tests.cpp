/*************************************************************************\
* (c) Copyright 2010-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: Phoenix_Common_Tests.cpp
// Created: June 14, 2010
// Description:
//             Implementation of tests that will be eventually become common across
//             all native Phoenix instruments.  These tests will most likely be moved
//             to another file/directory at some point.
//
// History:
//	2010/06/14  -mpb- Created.
//	2012/12/19  -mfu- Implemented DMA Burst Write/Read Test
//	2012/11/15  -mfu- Implemented 
//	2013/04/18  Lew
//		Moved the instrument-specific Power Monitor port assignments into the
//		respective diag directories /vobs/diags/instrument/{sdu,thctl,gx1,mpt}.
//		The Power Monitor code is currently in /vobs/diags/libdiags/DcvMemory_Reg/.
//		Also removed the Board_ID_EEPROM_Test, which did nothing.
//		It is replaced by the Board_ID_Test in dcv_common.so
//	2013/04/24  Lew
//		Removed DcVBase wrapper layer from all tasks in this file.
//		Removed Calibration Data EEPROM Test, which did nothing.
//
//////////////////////////////////////////////////////////////////////////////////////

#include "Pgid.hxx"
#include "Phoenix_Common.h"
#include "genericDlog.h"        // for GenericDlog
#include "system/diag/SYSTEMDiag.h"                             // UTL_SYSTEMDIAG
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"  //for CPIN
#include "XDB/Phoenix/derived/registers/CPIQ_ONLY.h"  //for CPIN
#include "XDB/Phoenix/derived/registers/PHX_DADAPTER.h"
#include "utl_PinML.h"                                          // for utl_IPinML
#include "dev/PinGroupFilter.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/instrument_generic/spi/SpiFlash.h"
#include "cosmlib/time/CpuTickTime.h" // Cosmos::CpuTickTime::rawTickCount();
#include "UDSDiagSupport.h"           // DiagSupportLib::GetTaskParameter
#include "cap/area/CapArea.h"
#include "dev/Clipon_DcvUtil.h"
#include "EventBusTest.h" // /vobs/diags/include/EventBusTest.h used for DoTriggerTest

#include <iostream>             // for streams
#include <sstream>              // for ostringstream
#include <string>               // for std::string

using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace UTL;
using namespace std;

namespace
{
    void RegWrite(LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment, unsigned int data)
    {
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (instr) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
            reg.setRegisterBus( regBus );
            reg.write(regAddr, data);
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError, 
    		        "system_phx_diag::PhxWriteReg instrument does not exist.", detail.str());
        }
    }
    
    unsigned int RegRead(LTXC::XDB::REG_ADDR_TYPE regAddr, unsigned int slot, unsigned int segment, unsigned int simData)
    {
        static bool simMode = UTL_SYSTEMDIAG::IsSimulationMode();

        unsigned int data = 0;
        Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if (instr) {
            Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
            Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
            reg.setRegisterBus( regBus );
            data = (simMode == false) ? reg.read(regAddr) : simData;
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError, 
                "system_phx_diag:PhxReadReg instrument does not exist.", detail.str());
        }
        return data;
    }
}

static DiagRegistry Common_ck_Registry[]
= {
   //////////////////////////////////////////////////////////////////////////
   // Description                                         First           Last+1
   // ------------------------------------------          -----           ------
   { "CPI Temperature Sensor Test",                      200000,        300000 },
   { "CPI Data Sequencer Memory Test",                   400000,        500000 },
   { "CPI Internal Event Bus Test",                      500000,        600000 },
   { "DMA Burst Test",                                   700000,        800000 },
   { "CPI Load Port Test",                               800000,        900000 },
   { "CPID Phase Lock Chk",                              900000,        910000 },
   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

// The CPIN register addresses are always the same on every instrument
using namespace LTXC::CPIN_ONLY::SEG0::CPIN; // for CPIN::EV1DBG and SQR_BIST_CSR
using namespace LTXC::CPIN_ONLY::SEG1::CPIN; // for CPIN::EVRDBG
static int DLOG_INCREMENT = 10;


/*
** Cpi LoadPort Test
*/
DiagStatus Cpi_LoadPort_Test::Execute(utl_IPinML const &iPins)
{
  DCV::GenericDlog::useRegistry(Common_ck_Registry);
  DCV::GenericDlog::DLogTestTitle("CPI Load Port Test");

  // Get resource
  PinGroupFilter filtGrpBy1(iPins, 0);
  utl_IPinML testPins(filtGrpBy1.PinMLGroup());
  Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  //std::cout <<" \n Cpi_LoadPort_Test::Execute. groupRsrc = "<<groupRsrc<<std::endl;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);

   for (utl_IPinMLIter iPinsIter = testPins.Begin(); !iPinsIter.End(); iPinsIter++){
    
    int  slot = (*iPinsIter).GetBoardSlot();
    
    std::ostringstream dlogComment;
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    Core::Instrument *inst(iTbl.getInstrument(slot));
    
    Core::SpiFlash *codeFlash(dynamic_cast<Core::SpiFlash *>(inst->getBus().findEeprom("Code")));
    // Check if instrument CPI code FLASH is available

    if (UTL_SYSTEMDIAG::IsSimulationMode()) {
       DCV::GenericDlog::DLog(1, slot, 0,
			     true,
			     true, true, true,
			     DCV::DLOG_SCALE_NONE,
			     DCV::DLOG_UNIT_BOOL, "Cpi Code Flash Available (SIM)", 0);
    }
    else {
       DCV::GenericDlog::DLog(1, slot, 0,
			     (codeFlash) ? codeFlash->isAvailable(hwc) : false,
			     true, true, true,
			     DCV::DLOG_SCALE_NONE,
			     DCV::DLOG_UNIT_BOOL, "Cpi Code Flash Available", 0);
    }
  }
  return DIAGSTATUS_DONE;
}

// Tailor_Cpi_LoadPort_Test is a wrapper for the Phx Common CPI Load Port test.
// Each wrapper member function calls the original (base class) member
// function, with the translated Clipon pin list.
void Tailor_Cpi_LoadPort_Test::InitParams(const utl_IPinML& iPins)
{
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    Cpi_LoadPort_Test::InitParams(clipon_iPins);
}

void Tailor_Cpi_LoadPort_Test::TaskSetup(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Cpi_LoadPort_Test::TaskSetup(clipon_iPins);
}

DiagStatus Tailor_Cpi_LoadPort_Test::Execute(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  DiagStatus status = Cpi_LoadPort_Test::Execute(clipon_iPins);

  return status;
};

void Tailor_Cpi_LoadPort_Test::TaskCleanup(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Cpi_LoadPort_Test::TaskCleanup(clipon_iPins);
}

void Tailor_Cpi_LoadPort_Test::UpdateCharParams(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Cpi_LoadPort_Test::UpdateCharParams(clipon_iPins);
}

// ======================================================================
// ========= Temp_Sensor_Test
// ======================================================================

DiagStatus Temp_Sensor_Test::Execute(const utl_IPinML& pinsToTest)
{
   int    testID = 0;

	DCV::GenericDlog::useRegistry(Common_ck_Registry);
	DCV::GenericDlog::DLogTestTitle("CPI Temperature Sensor Test");

	double expected_in_data(35.0);
	double lo_in_limit(15.0);
	double hi_in_limit(55.0);
	double expected_out_data(35.0);
	double lo_out_limit(15.0);
	double hi_out_limit(55.0);

	DiagSupportLib::GetTaskLimits("INLET_LIM",  expected_in_data,  lo_in_limit,  hi_in_limit,
												expected_in_data,  lo_in_limit,  hi_in_limit);
	DiagSupportLib::GetTaskLimits("OUTLET_LIM", expected_out_data, lo_out_limit, hi_out_limit,
												expected_out_data, lo_out_limit, hi_out_limit);

  // Obtain the hardware context for the current thread.
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  std::string instName = "";
   
  int prevSlot(-111);
  for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
    {
      int  slot = (*iPinsIter).GetBoardSlot();
      testID = 0;

	    if (prevSlot==slot) // do one slot per pin
	    	    continue;
	    else
	    	    prevSlot=slot;

	    FloatS temperature;
	    IntS tempCnt;
	    int maxTempSensor(2);

      instName = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);
      if ((instName == "PHX_VTREF")&&((slot==31)||(slot==63))){ // this is only for slot 31 and 63 (Vtref)
        std::ostringstream dlogComment;
        Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
        Core::Instrument *inst(iTbl.getInstrument(slot));
        temperature = inst->getModule("VTMC_REF").getTemp(hwc);
        
        dlogComment << "VREF (sensor 2)";
        DCV::GenericDlog::DLog(testID, slot, 0, temperature,
                               expected_out_data, lo_out_limit, hi_out_limit, DCV::DLOG_SCALE_NONE,
                               DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 1);
        return DIAGSTATUS_DONE;
      }


	    // TODO: Need to iterate through the segments for GX1
	    for (tempCnt = 0; tempCnt < maxTempSensor; ++tempCnt)
	    {
		std::ostringstream dlogComment;

 		//Temp sensor @ I2C addr 0 is board outlet sensor
 		//Temp sensor @ I2C addr 1 is board inlet sensor
		//
		if (tempCnt == 0)
		{
		    dlogComment << "Inlet temperature (sensor 1)";  // << tempCnt.GetScalarValue() << ")";
		    temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, tempCnt, expected_in_data);
		    DCV::GenericDlog::DLog(testID, slot, 0, temperature,
					   expected_in_data, lo_in_limit, hi_in_limit, DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 1);
		}
          else if (tempCnt == 1)
		{
		    dlogComment << "Outlet temperature (sensor 0)";// << tempCnt.GetScalarValue() << ")";
		    temperature = UTL_SYSTEMDIAG::GetTempSensor(slot, tempCnt, expected_out_data);
		    DCV::GenericDlog::DLog(testID, slot, 0, temperature,
					   expected_out_data, lo_out_limit, hi_out_limit, DCV::DLOG_SCALE_NONE,
					   DCV::DLOG_UNIT_DEGREE, dlogComment.str().c_str(), 1);
		}
            testID += DLOG_INCREMENT;
        }//for (tempCnt = 0; 
      
      
      testID += DLOG_INCREMENT;

	} // slot loop

	return DIAGSTATUS_DONE;
};

// ======================================================================
// ========= Data_Seq_Mem_Test
// ======================================================================

static bool runBIST(int slotNum, int testPat)
{
  int count = 0;
  int maxCount = 1000;  //Currently, a typical test finishes in about 345 loops
  int rdDat;

  RegWrite(SQR_BIST_CSR, slotNum, 0, (testPat<<SQR_BIST_CSR_DAT_SEL_OFFSET) | SQR_BIST_CSR_DAT_SEL_WE);  //Select BIST test pattern

  RegWrite(SQR_BIST_CSR, slotNum, 0, SQR_BIST_CSR_START);  //Execute test

  //Wait for test to finish
  do
  {
    TIME.QueueDelay("BIST POLL DELAY", 1e-3);
    TIME.Wait("BIST POLL DELAY");
    rdDat = RegRead(SQR_BIST_CSR, slotNum, 0, 0) & SQR_BIST_CSR_START;

#define FORCE_BIST_EXEC_ERROR 0

    if (FORCE_BIST_EXEC_ERROR)
      rdDat = 1;

    if (rdDat == 0)
    {
//      printf("BIST finished in %d counts with 1mS delay\n", count);
      return(true);
    }

    count++;
  } while (count < maxCount) ;

  return(false);
}


static std::string BIST_TestComment;

//Set supplied string to contain error address and data from BIST
static void BIST_ErrorData(int slotNum)
{
   char tmpBuf[128];
   int errAddr = 0;
   int errDat  = 0;

   BIST_TestComment += "    BIST Error ADDR = ";
   //Get error address from BIST engine
   errAddr = RegRead(SQR_BIST_EADR, slotNum, 0, 0);
   sprintf(tmpBuf, "0x%X ", errAddr);
   BIST_TestComment += tmpBuf;

   //Get error data from BIST engine
   BIST_TestComment += "  BIST Error DATA = ";
   errDat  = RegRead(SQR_BIST_EDAT, slotNum, 0, 0);
   sprintf(tmpBuf, "0x%X ", errDat);
   BIST_TestComment += tmpBuf;
}


DiagStatus Data_Seq_Mem_Test::Execute(const utl_IPinML& pinsToTest)
{
  const unsigned int   segment     = 0;


  int          rdDat       = 0;
  int          expDat      = 0;
  const int    READ_REG    = SQR_BIST_CSR;

  std::string bistError = "Data sequencer BIST engine did not finish!!!!!";

  DCV::GenericDlog::useRegistry(Common_ck_Registry);
  DCV::GenericDlog::DLogTestTitle("CPI Data Sequencer Memory Test");

  std::set <int >slotsToTest;
  for (utl_IPinMLIter iPinsIter = pinsToTest.Begin(); !iPinsIter.End(); iPinsIter++)
  {
    int slotNum = (*iPinsIter).GetBoardSlot();
    slotsToTest.insert(slotNum); // Ok to insert the same slot more than once
  }

#define FORCE_BIST_DATA_ERROR 0

  std::set <int > ::iterator slot_iter;
  for (slot_iter = slotsToTest.begin(); slot_iter != slotsToTest.end(); )
  {
    int testID = 0;
    int slotCnt = (*slot_iter++);

    int rdStat = (RegRead(SEG0_STATU, slotCnt, segment, 0xC0) & SEG0_STATU_SQR_STAT) & 0xE0;
    if (rdStat != 0xC0)
    {
      std::stringstream sqramError;
      sqramError << "Sqram controller error!! Expected 0xC0, Read 0x" << std::hex << rdStat;
      DCV::GenericDlog::DLogFailMessage(slotCnt, 0, testID, sqramError.str().c_str(), "");
      continue;
    }
    // TODO: Need to iterate through the segments for GX1

    // Select maximum depth for the test
    RegWrite(SQR_BIST_DPTH, slotCnt, segment, SQR_BIST_DPTH_DEPTH);  //Select maximum depth for memory test

    // ***** Run alternating 1/0 pattern BIST *****
    if (!runBIST(slotCnt, 0))  //Start BIST and wait for engine to finish
    {
      DCV::GenericDlog::DLogFailMessage(slotCnt, 0, testID, bistError.c_str(), "");
      continue;
    }

    BIST_TestComment = "BIST using alternating 1/0 pattern";

    rdDat = RegRead(READ_REG, slotCnt, segment, 0) & SQR_BIST_CSR_ERR;   //Read status - 0 = PASS, 1 = FAIL

    if (FORCE_BIST_DATA_ERROR)
      rdDat = 1;

    //If BIST test fails, add the contents of the data and address
    //registers to the test comment.
    if (rdDat != 0)
    {
      BIST_ErrorData(slotCnt);
//      DCV::GenericDlog::printf(BIST_ErrorText.c_str());
    }

    DCV::GenericDlog::DLog(testID, slotCnt, 0,
                           rdDat, expDat, expDat, expDat,
                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                           BIST_TestComment.c_str(),  0);

    testID += DLOG_INCREMENT;

    // ***** Run LFSR pattern BIST *****
    if (!runBIST(slotCnt, 1))  //Start BIST and wait for engine to finish
    {
      DCV::GenericDlog::DLogFailMessage(slotCnt, 0, testID, bistError.c_str(), "");
      continue;
    }

    BIST_TestComment = "BIST using LFSR pattern";

    rdDat = RegRead(READ_REG, slotCnt, segment, 0) & SQR_BIST_CSR_ERR;

    //If BIST test fails, add the contents of the data and address
    //registers to the test comment.
    if (rdDat != 0)
      BIST_ErrorData(slotCnt);

    DCV::GenericDlog::DLog(testID, slotCnt, 0,
                           rdDat, expDat, expDat, expDat,
                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                           BIST_TestComment.c_str(),  0);
    testID += DLOG_INCREMENT;

    // ***** Run all 1s pattern BIST *****
    if (!runBIST(slotCnt, 2))  //Start BIST and wait for engine to finish
    {
      DCV::GenericDlog::DLogFailMessage(slotCnt, 0, testID, bistError.c_str(), "");
      //BIST engine didn't go non-busy
      continue;
    }

    BIST_TestComment = "BIST using 1s pattern";

    rdDat = RegRead(READ_REG, slotCnt, segment, 0) & SQR_BIST_CSR_ERR;

    //If BIST test fails, add the contents of the data and address
    //registers to the test comment.
    if (rdDat != 0)
      BIST_ErrorData(slotCnt);

    DCV::GenericDlog::DLog(testID, slotCnt, 0,
                           rdDat, expDat, expDat, expDat,
                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                           BIST_TestComment.c_str(),  0);

    testID += DLOG_INCREMENT;

    // ***** Run all 0s pattern BIST *****
    if (!runBIST(slotCnt, 3))  //Start BIST and wait for engine to finish
    {
      DCV::GenericDlog::DLogFailMessage(slotCnt, 0, testID, bistError.c_str(), "");
      //BIST engine didn't go non-busy
      continue;
    }

    BIST_TestComment = "BIST using all 0s pattern";

    rdDat = RegRead(READ_REG, slotCnt, segment, 0) & SQR_BIST_CSR_ERR;

    //If BIST test fails, add the contents of the data and address
    //registers to the test comment.
    if (rdDat != 0)
      BIST_ErrorData(slotCnt);

    DCV::GenericDlog::DLog(testID, slotCnt, 0,
                           rdDat, expDat, expDat, expDat,
                           DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                           BIST_TestComment.c_str(),  0);
  } // slot loop
 
  return DIAGSTATUS_DONE;
};


// Tailor_Data_Seq_Mem_Test is a wrapper for the Phx Common Data_Seq_Mem_Test.
// Each wrapper member function calls the original (base class) member
// function, with the translated Clipon pin list.

void Tailor_Data_Seq_Mem_Test::InitParams(const utl_IPinML& iPins)
{
    utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
    Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
    Data_Seq_Mem_Test::InitParams(clipon_iPins);
}

void Tailor_Data_Seq_Mem_Test::TaskSetup(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Data_Seq_Mem_Test::TaskSetup(clipon_iPins);
}

DiagStatus Tailor_Data_Seq_Mem_Test::Execute(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  DiagStatus status = Data_Seq_Mem_Test::Execute(clipon_iPins);

  return status;
};

void Tailor_Data_Seq_Mem_Test::TaskCleanup(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Data_Seq_Mem_Test::TaskCleanup(clipon_iPins);
}

void Tailor_Data_Seq_Mem_Test::UpdateCharParams(const utl_IPinML& iPins)
{
  utl_IPinML clipon_iPins = utl_IPinML::NullIPinML();
  Clipon_DcvUtil::getCliponTestPins(iPins, clipon_iPins);
  Data_Seq_Mem_Test::UpdateCharParams(clipon_iPins);
}


// ======================================================================
// ========= Internal_Event_Bus_Test
// ======================================================================

DiagStatus Internal_Event_Bus_Test::Execute(const utl_IPinML& iPins)
{
    bool status = true;
    DCV::TriggerReg_t trigReg;
    std::string instName = "";

    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType != "PHX")
        return DIAGSTATUS_NO_STATUS;  //Don't run this test on non-Phoenix systems

    DCV::GenericDlog::useRegistry(Common_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("CPI Internal Event Bus Test");

    // Get pin resource
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    const Core::Resource iPinRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotIter(iPinRsrc); !slotIter.atEnd(); ++slotIter)
    {
        int seg = 1; // start at segment 1

        for (LTXC::Core::SegmentRsrcIter segItr(*slotIter); !segItr.atEnd(); ++segItr)
        {
            int slot = segItr.getSlotId();
            instName = UTL_SYSTEMDIAG::GetInstrumentNameForSlot(slot);

            Core::HWContext::ResourcePusher pushit(hwc,*segItr );
            reg.setResource(hwc.getResource());

            switch (seg) {
                case 1: // Segment 1
                    //------------------------------
                    // from CPIN to segment 1 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = EV1DBG;
                    trigReg.srcXdatOffset = EV1DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EV1DBG_FRC_WE;
                    trigReg.srcFrc        = EV1DBG_FRC;

                    trigReg.desName       = "Segment-1-FPGA";
                    trigReg.desSegNum     = 1;
                    trigReg.desAddr       = EVRDBG;
                    trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from segment 1 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-1-FPGA";
                    trigReg.srcSegNum     = 1;
                    trigReg.srcAddr       = EVRDBG;
                    trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EVRDBG_FRC_WE;
                    trigReg.srcFrc        = EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = EV1DBG;
                    trigReg.desXdatOffset = EV1DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 2: // Segment 2

                    //------------------------------
                    // from CPIN to segment 2 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = EV2DBG;
                    trigReg.srcXdatOffset = EV2DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EV2DBG_FRC_WE;
                    trigReg.srcFrc        = EV2DBG_FRC;

                    trigReg.desName       = "Segment-2-FPGA";
                    trigReg.desSegNum     = 2;
                    trigReg.desAddr       = EVRDBG;
                    trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from segment 2 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-2-FPGA";
                    trigReg.srcSegNum     = 2;
                    trigReg.srcAddr       = EVRDBG;
                    trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EVRDBG_FRC_WE;
                    trigReg.srcFrc        = EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = EV2DBG;
                    trigReg.desXdatOffset = EV2DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 3: // Segment 3
                    //------------------------------
                    // from CPIN to segment 3 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = CPIQ_ONLY::SEG0::CPIN4::EV3DBG;
                    trigReg.srcXdatOffset = CPIQ_ONLY::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = CPIQ_ONLY::SEG0::CPIN4::EV3DBG_FRC_WE;
                    trigReg.srcFrc        = CPIQ_ONLY::SEG0::CPIN4::EV3DBG_FRC;

                    trigReg.desName       = "Segment-3-FPGA";
                    trigReg.desSegNum     = 3;
                    trigReg.desAddr       = EVRDBG;
                    trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from segment 3 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-3-FPGA";
                    trigReg.srcSegNum     = 3;
                    trigReg.srcAddr       = EVRDBG;
                    trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EVRDBG_FRC_WE;
                    trigReg.srcFrc        = EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = CPIQ_ONLY::SEG0::CPIN4::EV3DBG;
                    trigReg.desXdatOffset = CPIQ_ONLY::SEG0::CPIN4::EV3DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;
                case 4: //Segment 4

                    //------------------------------
                    // from CPIN to segment 4 FPGA
                    //------------------------------
                    trigReg.srcName       = "CPIN";
                    trigReg.srcSegNum     = 0;
                    trigReg.srcAddr       = CPIQ_ONLY::SEG0::CPIN4::EV4DBG;
                    trigReg.srcXdatOffset = CPIQ_ONLY::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = CPIQ_ONLY::SEG0::CPIN4::EV4DBG_FRC_WE;
                    trigReg.srcFrc        = CPIQ_ONLY::SEG0::CPIN4::EV4DBG_FRC;

                    trigReg.desName       = "Segment-4-FPGA";
                    trigReg.desSegNum     = 4;
                    trigReg.desAddr       = EVRDBG;
                    trigReg.desXdatOffset = EVRDBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);

                    //------------------------------
                    // from segment 4 FPGA to the CPIN
                    //------------------------------
                    trigReg.srcName       = "Segment-4-FPGA";
                    trigReg.srcSegNum     = 4;
                    trigReg.srcAddr       = EVRDBG;
                    trigReg.srcXdatOffset = EVRDBG_XDAT_OFFSET;
                    trigReg.srcFrcWe      = EVRDBG_FRC_WE;
                    trigReg.srcFrc        = EVRDBG_FRC;

                    trigReg.desName       = "CPIN";
                    trigReg.desSegNum     = 0;
                    trigReg.desAddr       = CPIQ_ONLY::SEG0::CPIN4::EV4DBG;
                    trigReg.desXdatOffset = CPIQ_ONLY::SEG0::CPIN4::EV4DBG_XDAT_OFFSET;

                    status &= EventBusTest::DoTriggerTest(slot, reg, trigReg);
                    break;

                default: break;
            } // switch (seg)
            ++seg;
        } // (LTXC::Core::SegmentRsrcIter segItr(*slotIter); !segItr.atEnd(); ++segItr)
    } // (Core::SlotRsrcIter slotIter(iPinRsrc); !slotIter.atEnd(); ++slotIter)

    return DIAGSTATUS_DONE;
};

// ======================================================================
// ========= Dma_Burst_Test
// ======================================================================


#define DIAG_DEBUG(x, y)                                        \
do {                                                            \
    if (verbose) {                                              \
        cout << left << setw(20) << (x) << ": " << (y) << endl; \
    }                                                           \
} while(false)


/*
** DCVTaskExecute()
*/
DiagStatus Dma_Burst_Test::Execute(const utl_IPinML& iPins)
{
    int   verbose=0, slot=0, addrSeed=0x0, debugAddrSeed=0, hydrantNum=0;
    char  dlogMsg[256];
    bool  status=true, simMode=false;

    // Get test mode
    simMode = UTL_SYSTEMDIAG::IsSimulationMode();

	DCV::GenericDlog::useRegistry(Common_ck_Registry);
	DCV::GenericDlog::DLogTestTitle("DMA Burst Test");

    // Get task parameters
    DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("AddrSeed", debugAddrSeed);

    // Obtain the hardware context for the current thread.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // Create a register object tied to the hardware context.
    Core::Register  &reg=hwc.getRegister();

#ifdef DEBUG_IPINS_PROBLEM
    for (utl_IPinMLIter iPinsIter = iPins.Begin(); 
        !iPinsIter.End(); iPinsIter++) 
    {
        int slotNum = (*iPinsIter).GetBoardSlot();
        cout << "slotNum   = " << slotNum << endl;
    }
#endif

    // Get resource
    utl_IPinML testPins = iPins;
    PinGroupFilter filtGrpBy1(iPins, 1);
    testPins = filtGrpBy1.PinMLGroup();
    Core::Resource groupRsrc(testPins.GetFilteredTesterBusResource());

    // Loop on all resources
    for(Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {

        slot = sItr.getSlotId();
        Core::Instrument &instr1(sItr.getInstrument());
        Core::Resource instrRsrc(instr1.getRsrcId());
        Core::HWContext::ResourcePusher slotPush(hwc, instrRsrc);
        //Core::HWContext::ResourcePusher slotPush(hwc, *sItr);    

        DIAG_DEBUG("instrument", instr1);
        DIAG_DEBUG("groupRsrc", groupRsrc);
        DIAG_DEBUG("instrRsrc", instrRsrc);

        // get the list of all hydrants and iterate on them.
        const Core::TestSupport::HydrantSet &hList(instr1.getTestHydrants());
        for(Core::TestSupport::HydrantSet::const_iterator 
            hItr(hList.begin()); hItr != hList.end(); ++hItr)
        {
            //We are only interested with the LFSR hydrants
            if (!(hItr->isLfsr())) continue;

            if (debugAddrSeed >= 0) {
                // Get address seed from SMC+
                addrSeed = debugAddrSeed;
            } else {
                // Get a random address seed
                addrSeed = Cosmos::CpuTickTime::readCpuClockCount() & 0xffffffff;
            }
            int baseData = addrSeed;

            // Initialize the Array
            const Core::TestSupport::BaseHydControlReg *lfsrCtl(hItr->lfsrControl());
            unsigned int wrSize(0xFFFF);
            unsigned int rdSize = wrSize;            
            int *wrBuff = new int[wrSize];
            int *rdBuff = new int[rdSize];            
            int *buff = wrBuff;
            for (int i=wrSize; --i >= 0; 
                *buff++ = baseData = lfsrCtl->nextValue(baseData)
            );

            hydrantNum++;
            snprintf(dlogMsg, sizeof(dlogMsg), "Hydrant %d: "
                "Name=%s, Size=0x%x, addrSeed=0x%x", hydrantNum,
                hItr->getName().c_str(), wrSize, addrSeed);
            DCV::GenericDlog::DLogSubtitle(dlogMsg);

            ////////////////////////////////////////////////////////////
            ////////  Iterate for each instance (ie: seg1/2 or Fpga) ///
            ////////////////////////////////////////////////////////////
            const Core::ResourceItem *rItm(&Core::ResourceManager::Reference().getNullResourceItem());
            Core::Resource hydRsrc(hItr->getRsrcId());

            DIAG_DEBUG("hydRsrc", hydRsrc); 
            DIAG_DEBUG("hwc.getResource()", hwc.getResource()); 

            hydRsrc &= hwc.getResource();
            DIAG_DEBUG("hydRsrc", hydRsrc);             

            while(true)
            {
                rItm = &hItr->getNextRsrcItem(hydRsrc, *rItm);
                if (rItm->getMask().empty()) break;

                Core::Resource testRsrc(*rItm);
                Core::HWContext::ResourcePusher testPush(hwc, testRsrc);

                int channel = testRsrc.getInstrRelativeId();
                DIAG_DEBUG("testRsrc", testRsrc);

				// If the channel does not exist then assign it to 0.
				if (channel < 0) channel=0;

                ////////////////////////////////////////////////
                ///////// WRITE HYDRANT ////////////////////////
                ////////////////////////////////////////////////

                // Set address seed
                hItr->writePort().selectBus(reg, hwc.getResource());
                hItr->initForTest(reg, addrSeed, true);

                const Cosmos::ConstArrayOfInt wrData(wrBuff,wrSize,false);
                const Core::TestSupport::RegisterObj &writePort(hItr->writePort());

                if (hItr->getControl().needsControlledWr(true)) {
                    // true for DMA request
                    hItr->getControl().doControlledWr(reg, true, wrData);
                } else {
                    // DMA write
                    reg.dmaWrite(writePort.getAddr(), wrData);
                }
                if (verbose) {
                    for (int i=0; i<10; ++i) {
                        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: "
                            "wrBuff[%2d]=0x%08x, wrData[%2d]=0x%08x",
                            slot, i, wrBuff[i], i, wrData[i]);
                        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
                    }
                }

                // Check DMA Write error status
                int wrExpErr = 0x0;
                int wrErrStatus = lfsrCtl->getErrorStatus(reg);
                snprintf(dlogMsg, sizeof(dlogMsg), "DMA Write %s: ErrStatus", hItr->getName().c_str());
                status &= DCV::GenericDlog::DLog(1, slot, channel,
                    wrErrStatus,
                    wrExpErr, wrExpErr, wrExpErr,
                    DCV::DLOG_SCALE_NONE, 
                    DCV::DLOG_UNIT_HEX32, dlogMsg, 0);

                ////////////////////////////////////////////////
                ///////// READ HYDRANT /////////////////////////
                ////////////////////////////////////////////////

                // Do dma read only if dma write is ok
                if (wrErrStatus) continue;

                // Reset address seed
                hItr->readPort().selectBus(reg, hwc.getResource());
                hItr->initForTest(reg, addrSeed, true);

                Cosmos::ArrayOfInt rdData(rdBuff, rdSize, false);
                const Core::TestSupport::RegisterObj &readPort(hItr->readPort());

                if (hItr->getControl().needsControlledRd(true)) {
                    // true for DMA request
                    hItr->getControl().doControlledRd(reg, true, rdData);
                } else {
                    // DMA read
                    reg.dmaRead(readPort.getAddr(), rdData);
                }
                if (verbose) {
                    for (int i=0; i<10; ++i) {
                        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: "
                            "rdBuff[%2d]=0x%08x, rdData[%2d]=0x%08x",
                            slot, i, rdBuff[i], i, rdData[i]);
                        DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
                    }
                }

                // Check DMA Read
                int goodReadCnt(0);
                int badReadCnt(0);
                int printMax = 10;
                unsigned int baseMask(0xffff0000);
                Cosmos::ulong64 mask(readPort.getMask());
                if (!(baseMask & mask)) {
                    baseMask = 0xfffffc00;
                }

                baseData = addrSeed;
                unsigned int patBase(baseData);
                unsigned int sizeMask(hItr->getControl().maxMemSize());
                unsigned int chgPoint(sizeMask+1);

                if (rdSize > chgPoint) {
                    patBase  += (rdSize-chgPoint) & ~sizeMask;
                    baseData  = patBase;
                    if (rdSize & sizeMask) {
                        baseData += chgPoint;
                        chgPoint  = (rdSize & sizeMask) - 1;
                    }
                    else {
                        chgPoint  = sizeMask;
                    }
                }

                for (unsigned int i=0, printCnt=0; i<rdSize; ++i) {
                    unsigned int rData = rdData[i] & static_cast<unsigned int>(mask);
                    unsigned int eData = baseData & static_cast<unsigned int>(mask);

                    // Compare the data
                    if (simMode) {
                        rData = eData;
                    }
                    if (rData != eData) {
                        badReadCnt++;
                    } else {
                        goodReadCnt++;
                    }

                    // Only print a few lines if failed
                    if ((badReadCnt) || (verbose)) {
                        if (printCnt++ < printMax) {
                            snprintf(dlogMsg, sizeof(dlogMsg), 
                                "DMA Read  %s: Index %d", hItr->getName().c_str(), i);
                            status &= DCV::GenericDlog::DLog(2, slot, channel, 
                                rData, eData, eData, eData,
                                DCV::DLOG_SCALE_NONE, 
                                DCV::DLOG_UNIT_HEX32, dlogMsg, 0);
                        }
                    }

                    baseData = lfsrCtl->nextValue(baseData);
                }

                int totalReadCnt = goodReadCnt + badReadCnt;
                snprintf(dlogMsg, sizeof(dlogMsg), "DMA Read  %s: PassCount", hItr->getName().c_str());
                status &= DCV::GenericDlog::DLog(3, slot, channel,
                    goodReadCnt, totalReadCnt, totalReadCnt, totalReadCnt, DCV::DLOG_SCALE_NONE,
                    DCV::DLOG_UNIT_HEX32, dlogMsg, 0);
            } // while

            ////////////////////////////////////////////////
            ///////// Clean up /////////////////////////////
            ////////////////////////////////////////////////
            if (wrBuff) delete[](wrBuff);
            if (rdBuff) delete[](rdBuff);

        }// for(Core::TestSupport::HydrantSet
    } // loop on all hydrants for this slot

	return DIAGSTATUS_DONE;
}

/*
** DCVTaskExecute()
*/
// Enable or Disable the override for the PHX backplane DUT_SITE_ON signal.
// This allows diags to establish instrument connection paths without an
// actual loadboard present.
// This is a utility task; it does not datalog, and does not issue a test
// title.
DiagStatus DutSiteOn::Execute(const utl_IPinML& iPins)
{
	int   slot=0;
	bool  status=true;
	const char  *override(0);

	// Get task parameters
	DiagSupportLib::GetTaskParameter("DutSiteOverride", override, "Force0" /*default*/);
	// Copy string to a local buffer.  See SPR 154210.
	char buff[256];
	strncpy(buff, override, sizeof(buff));

	// Obtain the hardware context for the current thread.
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	Cosmos::CapArea::Pointer adapterBoard = Cosmos::CapArea::rootArea("AdapterBoard");
	// This will force the signal to a 0 or 1 regardless of loadboard state.
	adapterBoard->setS("DutSiteEnable", buff);

	// SPR157056. Need to store the status for all selected slots in the file PDB
	// so SMC+ could calculate the time since the last calibration.
	std::vector<int> vSlot;
	// Get Slot of the board being tested
	DiagSupportLib::GetTargetLocation(vSlot);
	for (int i = 0; i < vSlot.size(); ++ i)
	{
		int slot = vSlot[i];
		DCV::GenericDlog::DLogPassMessage(slot, 0,0,"","");
	}

	return DIAGSTATUS_DONE;
}

// 
// The test is used to test the stability of CPID's phase lock loop.
// The test checks the phase lock loop status every 3 uS within 150 uS period.
// If any one of the check point sees the phase is unclocked, that means the 
// phase lock loop is not stable and should call out the problem.
DiagStatus Pll_Status_Test::Execute(const utl_IPinML& iPins)
{
    std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType != "PHX")
        return DIAGSTATUS_NO_STATUS;  //Don't run this test on non-Phoenix systems

    DCV::GenericDlog::useRegistry(Common_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("CPID Phase Lock Chk");

	PinGroupFilter 			filtSlot(iPins, 1);
	SlotIPinMLMap 			slotPinMap(filtSlot.SlotPinMLGroupMap());

	SlotIPinMLMap::iterator slotItr = slotPinMap.begin();
	for (slotItr = slotPinMap.begin(); slotItr != slotPinMap.end(); slotItr++)
	{
        int     slot   = (*slotItr).first;
        int     locked = 1;
        
        for (int n = 0; n < 50; n++)
        {
            // Delay 3 uS
            DCVAPI::DiagSupportAPI::microSecDly(slot, 3);

            if ((RegRead(LTXC::PHX_DADAPTER::SEG1::CPID::INST_CSR, slot, 1, LTXC::PHX_DADAPTER::SEG1::CPID::INST_CSR_PLL_LOCK) &
                                             LTXC::PHX_DADAPTER::SEG1::CPID::INST_CSR_PLL_LOCK) == 0)
            {
                locked = 0;
                break;
            }
        }

        DCV::GenericDlog::DLog(10, slot, TR_NO_INT, 
                            locked, 1, 1, 1,
                            DCV::DLOG_SCALE_NONE, 
                            DCV::DLOG_UNIT_INT, "Phase lock status", 0);
    }

	return DIAGSTATUS_DONE;
}

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function
// which is called from the Dispatcher, when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<DcvTaskBase>& taskFactory)
{
    taskFactory.Register<Cpi_LoadPort_Test>       ("Cpi_LoadPort_Test");
    taskFactory.Register<Tailor_Cpi_LoadPort_Test>("Tailor_Cpi_LoadPort_Test");

    taskFactory.Register<Temp_Sensor_Test>("Temp_Sensor_Test");

    taskFactory.Register<Data_Seq_Mem_Test>       ("Data_Seq_Mem_Test");
    taskFactory.Register<Tailor_Data_Seq_Mem_Test>("Tailor_Data_Seq_Mem_Test");

    taskFactory.Register<Internal_Event_Bus_Test>("Internal_Event_Bus_Test"); 

    taskFactory.Register<Dma_Burst_Test>("Dma_Burst_Test");  

    taskFactory.Register<DutSiteOn>("DutSiteOn");  

    taskFactory.Register<Pll_Status_Test>("Pll_Status_Test");

    return true;
}

extern "C" bool OnLibraryUnLoad()
{
  return true;
}

