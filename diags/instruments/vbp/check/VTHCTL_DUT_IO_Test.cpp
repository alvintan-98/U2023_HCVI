/*************************************************************************\
* (c) Copyright 2011-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////////////////
//
// Module: VTHCTL_DUT_IO_Test.cpp
// Created: Mar 10, 2016
// Description:
//             Class implementation related to VTHCTL DUT board I/O testing.
//
//
//////////////////////////////////////////////////////////////////////////////////////

#include "VTHCTL_DUT_IO_Test.h"
#include <math.h>
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "dev/DcvApiDiagSupport.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"

#if !defined(PIN_GROUP_ID_HXX)
#endif 

#include "TestIDRegistry.h"
#include "system/diag/SYSTEMDiag.h"  //for UTL_SYSTEMDIAG access
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "core/testerbus/manager/ThreadInfo.h"
#include "config/phx_lbrd_mainstreet/MainStreetLoadboard.h"

#define FIRST_MSSDU_SLOT     0
#define SECOND_MSSDU_SLOT   32

//Define where the registers live to shorten the names being used
using namespace LTXC::PHX_VTAP::SEG2::VTMC;
using namespace std;
using namespace LTXC;

void VTHCTL_DUT_IO_Test::InitParams()
{
}

void VTHCTL_DUT_IO_Test::TaskSetup()
{
}

namespace{

  const bool VTHCTL_DUTIO_DEBUG_PRINT = 0;
  std::string _lbName;
  LTXC::Phoenix::LoadBoard * _lbrdObj;
  Core::Resource _currSlotRsrc;

  const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
  const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
  const unsigned int I2C_CSR_SETUP_SYS = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x20 | I2C_CSR_SPEED_WE;
//Initialize value for I2C bus.  To be written to I2C_CSR register.
//NOTE - the above currently result in:
//      0x300000 = clear COL_ERR and NAK_ERR bits
//      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
//      0x   400 = 24nS SDA_DLY
//      0x    50 = select PORT = 1, i.e. user I2C
//      0x     4 = select SPEED = 400KHz
//      0x3D0454;

  const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.
  const int32 I2C_INIT_SYS = I2C_CSR_NACKBITS | I2C_CSR_SETUP_SYS;  //Select system I2C bus.

  const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET);

  const unsigned int MS_GPIO_ADDR_ABUS = 0x4A;

// return THCTL system slot number
  signed int getThctlSlot(signed int slotNum)
  {
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(slotNum, module);
    return translator.physicalCageSlot2systemSlot(module, 30);
  }

//=====================================================

  const char * I2C_DlyName = "I2C_Dly";
  const double I2C_DlyVal = 100e-3;

// ===================================================

//NOTE: Get_CBIT_Status and WrCbit are common with the CBIT checker
//Need to make a common file for these and maybe others.

//Get_CBIT_Status
//Returns the status of all SDU cbits for a given slot.
  void Get_CBIT_Status(int slotNum,
		       unsigned int &cbitVal,
		       unsigned int &expect  )
  {
    cbitVal = UTL_SYSTEMDIAG::ReadRegister(CBIT000_IN, slotNum, 2, expect);  //CBITS   1 -  32

  }


void WrCbit(int slotNum, int regNum, unsigned int wrVal)
{
   switch (regNum)
   {
      case 0: UTL_SYSTEMDIAG::WriteRegister(CBIT000_OUT, slotNum, 2, wrVal);  break;
      case 1: UTL_SYSTEMDIAG::WriteRegister(CBIT016_OUT, slotNum, 2, wrVal);  break;
   }
}


const char * Reg_DlyName = "WriteRegDly";
const double Reg_DlyVal = 500e-6;

const char * Relay_DlyName = "RelayRegDly";
const double Relay_DlyVal = 100e-3;

const char * PMU_DlyName = "PMU_Dly";
const double PMU_DlyVal = 50e-6;

double thctlFIMV(signed int testSlot, double iVal, double iRng, bool guardTest)
{
   double measVal;
   signed int thctlSlot = getThctlSlot(testSlot);

   g_pmu->gate_off(thctlSlot, 1);
   g_pmu->set_measure_mode_voltage(thctlSlot, 1, 1.0);

   //Program THCTL to force current
   g_pmu->force(thctlSlot, 1, 0.0, 1.0, iVal, iRng, DcvPmu::ForceCurrent);
   if (guardTest)
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_IHG_BHG_N", true);  //Close IHF_BHG relay AFTER force
   else
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);  //Close IHF_BHF relay AFTER force

   g_pmu->gate_on(testSlot, 1);
   TIME.QueueDelay(PMU_DlyName, PMU_DlyVal); //  Wait(50e-6);
   TIME.Wait(PMU_DlyName);

   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MLF_GND_N", true);  //Ground meter low
   if (guardTest)
   {
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", false);   //Disconnect meter high to HighForce
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", true);   //Connect meter high to HighGuard
   }
   else
   {
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHF_N", true);   //Connect meter high to HighForce
      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "O_MHF_BHG_N", false);  //Disconnect meter high from Guard
   }

   TIME.QueueDelay(Relay_DlyName, Relay_DlyVal);
   TIME.Wait(Relay_DlyName);

   g_pmu->measure(thctlSlot, 1, &measVal);  //measure resulting voltage with CLOSED path

   return(measVal);
}

void thctlTearDown(signed int thctlSlot)
{
      //Force minimal current through path, shunt it to ground on the THCTL, then open all relay
      g_pmu->force(thctlSlot, 1, 0.0, 1.0, 1.0e-6, 10.0e-3, DcvPmu::ForceCurrent);
      g_pmu->gate_off(thctlSlot, 1);

      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);
      TIME.QueueDelay(Reg_DlyName, Reg_DlyVal);
      TIME.Wait(Reg_DlyName);

      UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", true);
      TIME.QueueDelay(Reg_DlyName, Reg_DlyVal);
      TIME.Wait(Reg_DlyName);

}

// =======================================================

typedef struct
{
      const char *cbusName;            //Name of line being tested
      vector<const char *> sduRlys;    //SDU bus relays to close
      vector<const char *> thctlRlys;  //THCTL bus relays to close
      int bitVal;                      //Bit to close ABUS relay on MainStreet
      int cbitNum;                      //CBit to close CALBUS relay on MainStreet
      bool guardTest;                   //Are we testing the guard path?
} sdu_calbus;

typedef struct
{
      int psMuxNum;
      double psNomVal;
      double psScaleFact;
      signed int psEnable;
      signed int psWE;
      double psLim;
      double psDelay;    //Time to wait after turning on
      bool leaveEnabled;
} sdu_dut_ps;

}  //namespace

//=====================================================

bool VTHCTL_DUT_IO_Test::FindFingerBoards(std::string &errMsg)
{
   using namespace LTXC;
   using namespace Cosmos;
   using namespace Core;

   errMsg = "";

   Core::Resource lbrdHndlrs("LoadBoardHandler");
   if (lbrdHndlrs.empty()) {
      errMsg = "LoadBoardHandler resource not found. Are there VTHCTLs installed?";
      return(false);
   }

   if (VTHCTL_DUTIO_DEBUG_PRINT)
      cout << "Number of loadboards handlers = " << lbrdHndlrs.getNumResourceItems() << endl;

   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   //Iterate through all loadboard slots and call the reset function.
   for(Core::SlotRsrcIter sltItr(lbrdHndlrs); !sltItr.atEnd(); ++sltItr)
   {
      Core::Resource currLbrd = sltItr.getFirstResourceItem();

      //This code is to ensure that we are talking to the loadboard handler object
      Core::InstrumentBase *iBase(currLbrd.currInstrumentBase());
      if (!iBase)
      {
         errMsg = "Instrument base empty!";
         return(false);
      }
   
      const Core::InstrumentList &iList(iBase->accessInstrInfo().getTypeInfo().getInstrumentList());

      for(int i(0); i< iList.size(); i++) {
         Core::Instrument &instr(*iList[i]);
         Core::Resource iRsrc(instr.getRsrcId());
         Core::HWContext::ResourcePusher push(hwc, iRsrc);
         instr.fullReset(hwc);
      }
   }  //Loadboard iterator

   Core::Resource lbrdRsrc("LoadBoard");

   if ((lbrdRsrc.empty()) && (! LTXC::Core::TesterBusIf().isSimMode()))
   {
      errMsg = "LoadBoard resource not found. Is a LoadBoard installed?";
      return(false);
//      UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, msg.c_str(), NO_SITES, component, __FILE__, __LINE__);
   }

   int crateNum = 0;
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());

   //Iterate through all loadboard slots and inventory the finger boards.
   for(Core::SlotRsrcIter sltItr(lbrdRsrc); !sltItr.atEnd(); ++sltItr)
   {
      Core::Resource currSlot = sltItr.getFirstResourceItem();
      Core::HWContext::ResourcePusher hwPush(hwc, currSlot);  //Push lbrdRsrc into hwc

      Phoenix::LoadBoard &lbrdObj(*dynamic_cast<Phoenix::LoadBoard*>(&currSlot.getInstrument()));
      
      lbrdObj.fullReset(hwc);  //Reset loadboard to force inventory of fingers

      std::string lbName = lbrdObj.getId().getFullName();
      _lbName = lbName;

      if (VTHCTL_DUTIO_DEBUG_PRINT)
      {
         cout << "Found loadboard " << lbName << endl;
         cout << "    PN# " << lbrdObj.getId().partNum() << endl;
         cout << "    SN# " << lbrdObj.getId().serialNum() << endl;
         cout << "    VRev " << lbrdObj.getId().getFullVRev() << endl;
      }

      {
         // Get list of modules for this instrument. Omit the bus module
         Core::Instrument::InstrModList modList(lbrdObj.listModules(false));

         _lbrdObj = &lbrdObj;
         _currSlotRsrc =  currSlot;
         int lbSlot = lbrdObj.getSlotId();
         int busSlot = lbrdObj.getHwInterface().getParent().getSlotId();  //Get slot of VTHCTL that talks to LB

         if (VTHCTL_DUTIO_DEBUG_PRINT)
         {
            std::cout << "Loadboard slot = " << lbSlot << std::endl;
            std::cout << "Bus slot = " << busSlot << std::endl;
         }

         masterSDUs.push_back(busSlot);  //Set global VTHCTL slot number

         //Iterate through all modules in LB object and find the names of
         //the installed fingerboards.  If an VTHCTL finger board is found,
         //check to see if it is the MainStreet interface.
         for (Core::Instrument::InstrModList::iterator modIter(modList.begin()); modIter != modList.end(); modIter++)
         {
            Core::InstrumentId const &iId((*modIter)->getId());

            //Get fingerboard name
            std::string fbName = iId.getFullName();

            //This returns FingerSlot0, FingerSlot1, etc
            std::string modName = (*modIter)->getName();
            std::string modType = modName.substr(0, 10);
            if (modType == "FingerSlot")
            {
               //Parse module name to get slot number that the
               //fingerboard is installed in.
               int numLen = modName.length() - 10;
               std::string strNum = modName.substr(10, numLen);
               translator.systemSlot2physicalCageSlot(busSlot, crateNum);
               int slotNum = translator.physicalCageSlot2systemSlot(crateNum, atoi(strNum.c_str()));

               if (VTHCTL_DUTIO_DEBUG_PRINT)
                  cout << "Slot " << slotNum << " has finger board " << fbName << endl;
            
            }  //if modType == "FingerSlot"
         }  //Module iterator
      }
   }  //Slot iterator

   return(true);
}


bool VTHCTL_DUT_IO_Test::CheckForFingerBoard(int testSlot, std::string &errMsg)
{
   stringstream strstr;
   errMsg = "NoErr";
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module=0;
   translator.systemSlot2physicalCageSlot(testSlot, module);
   Core::Instrument *mainStreetInstr = Phx_digitalUtils::getMainStreet(module);

   // In VTAP we have a different finger card name for the master SDU which
   // is on logical slot 0 (the motherboard)
   std::string fbName = "LTXC_FB_SDU3";
   bool status = DCVAPI::DiagSupportAPI::rightFingerBoard(mainStreetInstr,
      testSlot, fbName);
   if (status)
     return(true);
   else {
    // rightFingerBoard will display expected and actual if there is a
    // mismatch.
    strstr << "Slot " << testSlot << " has been selected for VTHCTL DUT I/O testing but no fingerboard found" << endl;
    errMsg = strstr.str();
    return(false);
   }

   return(true);
}


//Is this VTHCTL driving MainStreet?
bool VTHCTL_DUT_IO_Test::IsMasterSDU(int testSlot)
{
  // Master is always in slot 0 or 32 for VTAP: 
  if ( (testSlot==FIRST_MSSDU_SLOT) || (testSlot==SECOND_MSSDU_SLOT) )
    return(true);

  return false;

}


//=====================================================
//
//VTHCTL_DUT_IO_Test::TestCBITs
//
//This test will check the connectivity of the CBIT lines
//from the SDU up through the SDU finger board.
//
//Each CBIT is looped back on the SDU finger board to 
//CBIT + 1.
//
void VTHCTL_DUT_IO_Test::TestCBITs(int testSlot)
{
   unsigned int cbitData1;
   unsigned int expData1 = 0xFFFFFFFF;  //CBIT reads back '1' unless enabled (Open collector)
   unsigned int expVal = 0;
   unsigned int wrVal = 0;
   int regNum = 0;

   char dlogComment[256];

   const int DLOG_INCREMENT = 10;
   unsigned int testID = 1000;

   const char * CBIT_DlyName = "CBIT_Dly";
   double CBIT_DlyVal = 100e-6;

  //Reset all CBITs
   for (int regCnt = 0; regCnt < 2; regCnt++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      WrCbit(testSlot, regCnt, 0xFFFF0000);
   }

   for (signed int cbitNum = 0; cbitNum < 32; cbitNum += 2)
   {
      //CBITs reads back '1' unless enabled (Open collector)
      expVal = 3 << (cbitNum % 32);

      if ( (testSlot == FIRST_MSSDU_SLOT)||(testSlot == SECOND_MSSDU_SLOT) ){
        expData1 = 0xCFFFFFFF; // 2 bits reserved for Mainstreet.
        if (cbitNum != 28)
          expData1 -= expVal;
      }
      else{
        expData1 = 0xFFFFFFFF; 
        expData1 -= expVal;
      }
      wrVal = 0xFFFF0000 | (1 << (cbitNum % 16));
      regNum = cbitNum / 16;
      WrCbit(testSlot, regNum, wrVal);

      TIME.QueueDelay(CBIT_DlyName, CBIT_DlyVal);
      TIME.Wait(CBIT_DlyName);

      Get_CBIT_Status(testSlot, cbitData1, expData1);

      int rdReg = (cbitNum & 0x60) >> 5;  //div 32
      
      //datalog results of all 4 cbitDataX value here
      sprintf(dlogComment, "Testing CBIT %d / %d - Reading CBIT0000_IN", cbitNum, cbitNum + 1); 
      m_dlog->DLog(testID, testSlot, rdReg,
                   cbitData1, expData1, expData1, expData1,
                   DCV::DLOG_SCALE_NONE,
                   DCV::DLOG_UNIT_HEX32,
                   dlogComment, 0);

      WrCbit(testSlot, regNum, 0xFFFF0000);  //Clear out CBITs
   }
}

//=====================================================

//
//ReadTestGPIO
//  This funciton returns the value of the finger board
//  TST_GPIO bits 0 - 7.
//
//  0x47 (71) is the read address of the TST_GPIO on the
//  SDU finger board.  The lower TST_GPIO bits (0 - 7) are on
//  the user I2C bus.  The user bus is currenly selected by
//  I2C_INIT_USR.
//
//  NOTE:  The I2C bus for this GPIO comes through each SDU
//  so we need to talk to the SDU being tested.
//
//  NOTE: The upper TST_GPIO bits (8 - 15) are at the same
//  address on the system I2C bus These bits are currently
//  not connected to anything on the SDU finger board.
//  If these bits are needed then we need to select the
//  system I2C bus by using I2C_INIT_SYS.
//
//  NOTE: The TST_GPIO lines float to a high level if not connected.
//
signed int VTHCTL_DUT_IO_Test::ReadTestGPIO(signed int testSlot,  signed int rdMask,  signed int simVal)
{
   UTL_SYSTEMDIAG::WriteRegister(I2C_CSR, testSlot, 1, I2C_INIT_USR);

   unsigned int wrVal = I2C_WR_START | I2C_WR_MODE | 0x47;
   //START, WR_SHFT, 1 byte shifted, read addr 0x47
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, wrVal);  //0x14000047
   wrVal = I2C_WR_RD_RST | I2C_WR_STOP;
   //RD_RST, STOP, RD_SHIFT, 1 byte shifted
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, wrVal);  //0x28000000
      
   signed int regBits = UTL_SYSTEMDIAG::ReadRegister(I2C_RD, testSlot, 1, simVal);
   regBits &= rdMask;

   return(regBits);
}


//=====================================================

//
//VTHCTL_DUT_IO_Test::TestSPIBus
//
//This test will check the connectivity of the user DUT board
//SPI bus from the SDU up through the SDU finger board.
//
//All 4 SPI control lines are mapped to TST_GPIO bits through
//a 1K resistor on the SDU finger board:
// LB_SPI_SCLK -> TST_GPIO_3
// LB_SPI_CS_N -> TST_GPIO_4
// LB_SPI_MOSI -> TST_GPIO_5
// LB_SPI_MISO -> TST_GPIO_6
//
//The test sequence is to force each line high one at a time
//using the SDU being tested and then read the status back
//using the TST_GPIO bits.
//
//The exception to this is the MISO line on the master SDU.
//On the master SDU this line is hooked to the data output
//pin on the MainStreet board DAC so to test it we need to
//write a value to the DAC via the SPI bus and then read it
//back.
//
void VTHCTL_DUT_IO_Test::TestSPIBus(int testSlot)
{
   const int WRITE_REG = SPI_DIAG;
   const int READ_REG = SPI_DIAG;

   const int ALL_BITS_WE = SPI_DIAG_FRC_MISO_WE | SPI_DIAG_FRC_MOSI_WE | SPI_DIAG_FRC_CSN_WE | SPI_DIAG_FRC_SCLK_WE;

   const int SPI_MASK = 0x38;  //Look at bits 3, 4, and 5.

   unsigned int rdDat = 0;
   unsigned int wrDat = 0;
   unsigned int expDat = 0;

   const int DLOG_INCREMENT = 10;
   unsigned int testID = 3000;

   //Enable diagnostic mode
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_DIAG_EN_WE | SPI_DIAG_FRC_DIAG_EN);

   //Clear out all force bits
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, ALL_BITS_WE);

   
   //--------------
   //Clear all bits and read back.  The TST_GPIO lines float high if disconnected
   //so we need to check if they read low

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, ALL_BITS_WE);

   //--------------
   //Test SPI SCLK

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_SCLK | SPI_DIAG_FRC_SCLK_WE);

   expDat = 0x8;  //TST_GPIO_3
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus SCLK signal set",  0);

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_SCLK_WE);  //Clear bit

   expDat = 0x0;  //check for bit reset
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus SCLK signal reset",  0);

   //--------------
   //Test SPI CSN

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_CSN | SPI_DIAG_FRC_CSN_WE);

   expDat = 0x10;  //TST_GPIO_4
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus CSN signal set",  0);

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_CSN_WE);  //Clear bit

   expDat = 0x0;  //check for bit reset
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus CSN signal reset",  0);

   //--------------
   //Test SPI MOSI

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_MOSI | SPI_DIAG_FRC_MOSI_WE);

   expDat = 0x20;  //TST_GPIO_5
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus MOSI signal set",  0);

   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_MOSI_WE);  //Clear bit

   expDat = 0x0;  //check for bit reset
   rdDat = ReadTestGPIO(testSlot, SPI_MASK, expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board SPI bus MOSI signal reset",  0);

   //--------------
   //Test SPI MISO

   if (IsMasterSDU(testSlot))
   {
      //This big complicated-looking block is to write a value to
      //the DAC on MainStreet and read it back, thus verifying the
      //connectivity of the MISO line to the SDU pogo pin on the
      //master SDU.
      //
      //The reason we need to do this differently is that MISO signal
      //on the master SDU is tied to the DAC on MainStreet.

      const char * SPI_DlyName = "SPI_Dly";
      double SPI_DlyVal = 100e-6;

      unsigned int SPI_MODE_VAL = SPI_CSR_MODE_WE | (2 << SPI_CSR_MODE_OFFSET);
      unsigned int SPI_GLBL_VAL = SPI_CSR_GLBL_WE | SPI_CSR_GLBL_OE;

      //Select loadboard user SPI
      unsigned int SPI_PORT_SEL = SPI_CSR_PORT_WE | (1 << SPI_CSR_PORT_OFFSET);

      //6.25MHz
      unsigned int SPI_SPEED_SEL = SPI_CSR_SPEED_WE | 1;

      //Should be 0x30DD5
      //Reset errors, select mode 2, select LB user SPI, speed = 6.25MHz
      unsigned int SPI_CSR_INIT = SPI_CSR_RD_ERR | SPI_CSR_WR_ERR | SPI_MODE_VAL | SPI_GLBL_VAL | SPI_PORT_SEL | SPI_SPEED_SEL;

      //Should be 0x0F000000
      //Reset RD, set CS active, select 3 byte shift
      unsigned int SPI_WR_BASE = SPI_WR_RD_RST | SPI_WR_CS | (3 << SPI_WR_SHFT_CNT_OFFSET);

      //Disable diagnostic mode
      UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_DIAG_EN_WE);

      //Init SPI bus
      UTL_SYSTEMDIAG::WriteRegister(SPI_CSR, testSlot, 1, 0x30DD5);
    
      //Set CS inactive - must be done before/after write to DAC
      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, 0);

      //Delay between CS change and next write
      TIME.QueueDelay(SPI_DlyName, SPI_DlyVal);
      TIME.Wait(SPI_DlyName);

      //Program DAC to 1.0V
      unsigned int wrBits = 0xCCC;  //int(1.0 / 0.000305176);

      signed int byte2 = (wrBits & 0xFF) << 16;  //Shift lower byte
      signed int byte1 = (wrBits & 0xFF00);
      signed int byte0 = 0x10;  //Select ABUS DAC on MainStreet

      unsigned int dacBits = SPI_WR_BASE | byte2 | byte1 | byte0;  //0x0FCC0C10

      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, dacBits);

      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, 0);  //Set CS inactive

      //Delay between CS change and next write
      TIME.QueueDelay(SPI_DlyName, SPI_DlyVal);
      TIME.Wait(SPI_DlyName);

      //Dummy write to shift out bits
      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, SPI_WR_BASE | 0x90);

      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, 0);  //Set CS inactive

      //This is needed due to the way that the DAC shifts out the data
      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, SPI_WR_BASE);

      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, 0);  //Set CS inactive

      //Delay between CS change and read-back
      TIME.QueueDelay(SPI_DlyName, SPI_DlyVal);
      TIME.Wait(SPI_DlyName);

      //Look for written data without select, i.e. 0xCC0C00
      expDat = dacBits & 0xFFFF00;

      //We should read back what we wrote
      rdDat = UTL_SYSTEMDIAG::ReadRegister(SPI_RD, testSlot, 1, expDat) & 0xFFFF00;

      UTL_SYSTEMDIAG::WriteRegister(SPI_WR, testSlot, 1, 0);  //Set CS inactive


      testID += DLOG_INCREMENT;
      m_dlog->DLog(testID, testSlot, 0,
                   rdDat, expDat, expDat, expDat,
                   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                   "Testing primary SDU DUT board SPI bus MISO signal",  0);
   }
   else
   {
      testID += DLOG_INCREMENT;  //Ensure unique test ID

      //Enable diagnostic mode
      UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_DIAG_EN_WE | SPI_DIAG_FRC_DIAG_EN);

      //Set MISO bit in SDU FPGA
      UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_MISO | SPI_DIAG_FRC_MISO_WE);

      UTL_SYSTEMDIAG::WriteRegister(I2C_CSR, testSlot, 1, I2C_INIT_USR);

      signed int I2C_WR_Base = I2C_CTL_BITS | 0x46;  //Address of TST_GPIO
      signed int wrDat = I2C_WR_Base;

      wrDat = I2C_WR_Base | (0xFF << I2C_WR_BYTE1_OFFSET);
      //Set all GPIO bits high
      UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, wrDat);

      wrDat = I2C_WR_Base | (0xBF << I2C_WR_BYTE1_OFFSET);
      //Set TST_GPIO bit 6 low - this should force the MSIO diag bit low
      //as seen by the SDU FPGA
      UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, wrDat);
      TIME.QueueDelay(I2C_DlyName, I2C_DlyVal);
      TIME.Wait(I2C_DlyName);

      expDat = 0;
      rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, testSlot, 2) & SPI_DIAG_MISO_RB;

      testID += DLOG_INCREMENT;
      m_dlog->DLog(testID, testSlot, 0,
                   rdDat, expDat, expDat, expDat,
                   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                   "Testing DUT board SPI bus MISO signal reset",  0);

      wrDat = I2C_WR_Base | (0xFF << I2C_WR_BYTE1_OFFSET);
      //Set all GPIO bits high
      UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, wrDat);
      TIME.QueueDelay(I2C_DlyName, I2C_DlyVal);
      TIME.Wait(I2C_DlyName);

      expDat = SPI_DIAG_MISO_RB;
      rdDat = UTL_SYSTEMDIAG::ReadRegister(READ_REG, testSlot, 2) & SPI_DIAG_MISO_RB;

      testID += DLOG_INCREMENT;
      m_dlog->DLog(testID, testSlot, 0,
                   rdDat, expDat, expDat, expDat,
                   DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                   "Testing DUT board SPI bus MISO signal set",  0);

      //Clear MISO diag bit
      UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_MISO_WE);

      //Disable diagnostic mode
      UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, SPI_DIAG_FRC_DIAG_EN_WE);
   }
}

//VTHCTL_DUT_IO_Test::TestCalBus
//
//Test cal bus connectivity to DUT
//
//All 5 Cal Bus lines are individually connected through a
//4.99K resistor to ground on the SDU finger board.
//
//Test sequence:
//  Connect cal bus line to THCTL through the SDU
//  Connect THCTL ISource
//  Force 500uA using generic PMU
//  Measure Voltage using generic PMU and datalog
//  Disconnect cal bus line
//
void VTHCTL_DUT_IO_Test::TestCalBus(int testSlot)
{
   std::string boardVersion("");
   boardVersion = UTL_SYSTEMDIAG::ReadBoardVersion(testSlot);
   int brdVer = atoi(boardVersion.c_str());

   vector<sdu_calbus> SDU_CALBUS_Info;
   sdu_calbus tmpCal;

   tmpCal.sduRlys.clear();
   tmpCal.thctlRlys.clear();

   tmpCal.cbusName = "CAL_HF";
   tmpCal.guardTest = false;
   tmpCal.bitVal = 1;
   tmpCal.cbitNum = 13; // cbit 13
   //Path to meter / ISRC
   //  R_SHF_LHF->R_BHF_SHF->R_MHF_BHF
   //tmpCal.sduRlys.push_back("R_BHF_SHF_VT"); // Register Adapted from SDU
   tmpCal.sduRlys.push_back("R_SHF_LHF_VT"); // Register Adapted from SDU

   SDU_CALBUS_Info.push_back(tmpCal);

   tmpCal.sduRlys.clear();
   tmpCal.thctlRlys.clear();

   tmpCal.cbusName = "CAL_HS";
   tmpCal.guardTest = false;
   tmpCal.bitVal = 0x8;
   tmpCal.cbitNum = 19; // cbit 19
   //Path to meter / ISRC
   //  R_SHS_LHS->R_BHS_SHS->R_BHS_BHF->R_MHF_BHF
   //tmpCal.sduRlys.push_back("R_BHS_SHS_VT"); // Register Adapted from SDU
   tmpCal.sduRlys.push_back("R_SHS_LHS_VT"); // Register Adapted from SDU
   tmpCal.thctlRlys.push_back("R_BHS_BHF");  //Connect HS to HF

   SDU_CALBUS_Info.push_back(tmpCal);

   tmpCal.sduRlys.clear();
   tmpCal.thctlRlys.clear();

   tmpCal.cbusName = "CAL_LF";
   tmpCal.guardTest = false;
   tmpCal.bitVal = 0x1;
   tmpCal.cbitNum = 15; // cbit 15
   //Path to meter / ISRC
   //  R_SLF_LLF->R_BLF_SLF->O_BHF_BLF->R_MHF_BHF
   //tmpCal.sduRlys.push_back("R_BLF_SLF_VT"); // Register Adapted from SDU
   tmpCal.sduRlys.push_back("R_SLF_LLF_VT"); // Register Adapted from SDU
   tmpCal.thctlRlys.push_back("O_BHF_BLF_N");  //Connect LF to HF

   SDU_CALBUS_Info.push_back(tmpCal);

   tmpCal.sduRlys.clear();
   tmpCal.thctlRlys.clear();

   tmpCal.cbusName = "CAL_LS";
   tmpCal.guardTest = false;
   tmpCal.bitVal = 0x00;
   tmpCal.cbitNum = 0; // no CBIT. this one connects to GND
   //Path to meter / ISRC
   //  R_SLS_LLS->R_BLS_SLF->R_BLS_BLF->O_BLF_BHF->R_MHF_BHF
   //tmpCal.sduRlys.push_back("R_BLS_SLS_VT"); // Register Adapted from SDU
   tmpCal.sduRlys.push_back("R_SLS_LLS_VT"); // Register Adapted from SDU
   tmpCal.thctlRlys.push_back("R_BLS_BLF");    //Connect LS to LF
   tmpCal.thctlRlys.push_back("O_BHF_BLF_N");  //Connect LF to HF

   SDU_CALBUS_Info.push_back(tmpCal);

   tmpCal.sduRlys.clear();
   tmpCal.thctlRlys.clear();

   tmpCal.cbusName = "CAL_HGD";
   tmpCal.guardTest = true;
   tmpCal.bitVal = 0; // No bit to set 
   tmpCal.cbitNum = 0; // no CBIT. this one connects straight to the finger card
   //Path to meter / ISRC
   //  R_SHG_LHG->R_BHG_SHG->O_IHG_BHG->O_MHF_BHG
   //tmpCal.sduRlys.push_back("R_BHG_SHG_VT"); // Register Adapted from SDU
   tmpCal.sduRlys.push_back("R_SHG_LHG_VT"); // Register Adapted from SDU
   tmpCal.thctlRlys.push_back("R_BHF_20K");
   tmpCal.thctlRlys.push_back("R_BLF_GND");

   SDU_CALBUS_Info.push_back(tmpCal);

   double measVal;
   double expVal;
   double measLim = 100e-3;
   char dlogMsg[256];
 
   const int DLOG_INCREMENT = 10;
   unsigned int testID = 5000;
   unsigned int wrVal = 0;
   int regNum = 0;

   unsigned int thctlSlot = getThctlSlot(testSlot);

   //Base address of MainStreet GPIO for closing ABUS relays
   signed int I2C_WR_Base = I2C_CTL_BITS | 0x4A;
   ///signed int wrBase = 0x1F << I2C_WR_BYTE1_OFFSET;  //Relays are active LOW so start with all 1s
   signed int wrBase = I2C_WR_BYTE1 ;  //Relays are active LOW so start with all 1s

   g_pmu->init(thctlSlot);  //

   //Open cal bus relays for VSource and ISource
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "VHF_BHF", false);
   UTL_SYSTEMDIAG::SetRelay(thctlSlot, "IHF_BHF", false);

   //Force 10uA - part of g_pmu init
   g_pmu->force(thctlSlot, 1, 0.0, 1.0, 10e-6, 1.0e-3, DcvPmu::ForceCurrent);

   vector<sdu_calbus>::iterator calItr;
   vector<const char *>::iterator rlyItr; 

   for (calItr = SDU_CALBUS_Info.begin(); calItr != SDU_CALBUS_Info.end(); calItr++)
   {

     if (!strcmp((*calItr).cbusName, "CAL_LS")){
       UTL_SYSTEMDIAG::WriteRegister(I2C_CSR, testSlot, 2, 0x3D0454);
       int MS_I2C_RW_Base = 0x3D006048;  
       ///signed int wrBase1 = I2C_WR_BYTE1;  //Relays are active LOW so start with all 1s  
       unsigned int wrVal = MS_I2C_RW_Base | (wrBase - (0x80 << I2C_WR_BYTE1_OFFSET)); // connect DRV_CALLS_AB2 (should have a 0 in IO7) TP18
       // unsigned int wrVal = MS_I2C_RW_Base | ((0x0 << I2C_WR_BYTE1_OFFSET)); // connect DRV_CALLS_AB2 (should have a 0 in IO7) TP18
       UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 2, wrVal);
     }
     else {
       wrVal = 0xFFFF0000 | (1 << ((*calItr).cbitNum % 16));
       regNum = (*calItr).cbitNum / 16;
       WrCbit(testSlot, regNum, wrVal);
       
       UTL_SYSTEMDIAG::WriteRegister(I2C_CSR, testSlot, 2, I2C_INIT_USR);
       unsigned int wrVal = I2C_WR_Base | (wrBase - ((*calItr).bitVal << I2C_WR_BYTE1_OFFSET));
       UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 2, wrVal);
     }
     

      //Close all SDU relays in list
      for (rlyItr = (*calItr).sduRlys.begin(); rlyItr != (*calItr).sduRlys.end(); rlyItr++)
         UTL_SYSTEMDIAG::SetRelay(testSlot, *rlyItr, true);

      //Close all THCTL relays in list (if any)
      for (rlyItr = (*calItr).thctlRlys.begin(); rlyItr != (*calItr).thctlRlys.end(); rlyItr++)
         UTL_SYSTEMDIAG::SetRelay(thctlSlot, *rlyItr, true);

      TIME.QueueDelay(Relay_DlyName, Relay_DlyVal);
      TIME.Wait(Relay_DlyName);

      //IFVM
      if ((*calItr).guardTest)
         measVal = thctlFIMV(testSlot, 137.5e-6, 1e-3,( *calItr).guardTest);
      else
         measVal = thctlFIMV(testSlot, 500e-6, 1e-3,(*calItr).guardTest);

      if ((IsMasterSDU(testSlot)) && (!strcmp((*calItr).cbusName, "CAL_LS")))
      {
         sprintf(dlogMsg, "Testing1 primary SDU %s connection to ground on MainStreet", (*calItr).cbusName);
         expVal = 0.101;
         testID += 100;  //Make sure test ID is unique
      }
      else if (!strcmp((*calItr).cbusName, "CAL_HGD"))
        {
          sprintf(dlogMsg, "Testing %s connection through 4.99K to ground", (*calItr).cbusName);
          expVal = 2.495;  //500uA * 4.99K = 2.495V expected
        }
      else
      {
         sprintf(dlogMsg, "Testing %s connection through 1K to ground", (*calItr).cbusName);
         expVal = 0.5;  //500uA * 1K = 0.5V expected

      }

      if (LTXC::Core::TesterBusIf().isSimMode())
        measVal=expVal;

      m_dlog->DLog(testID, testSlot, 0, measVal, expVal, expVal - measLim, expVal + measLim,
		   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, 
		   dlogMsg, 3);

      testID += DLOG_INCREMENT;

      if ((IsMasterSDU(testSlot)) && (!strcmp((*calItr).cbusName, "CAL_LS")))
      {
         testID -= 100;
      }

      //OPEN all SDU relays in list
      for (rlyItr = (*calItr).sduRlys.begin(); rlyItr != (*calItr).sduRlys.end(); rlyItr++)
         UTL_SYSTEMDIAG::SetRelay(testSlot, *rlyItr, false);

      //Close all THCTL relays in list (if any)
      for (rlyItr = (*calItr).thctlRlys.begin(); rlyItr != (*calItr).thctlRlys.end(); rlyItr++)
         UTL_SYSTEMDIAG::SetRelay(thctlSlot, *rlyItr, false);

      TIME.QueueDelay(Relay_DlyName, Relay_DlyVal);
      TIME.Wait(Relay_DlyName);

      thctlTearDown(thctlSlot);
   }
}

// =======================================================

//
//VTHCTL_DUT_IO_Test::MeasPMonMUX(int testSlot, int muxSel, string *monName)
//
//This function will:
//1) Set up the power monitor MUX on the finger board to
//   measure the specified MUX select.
//   NOTE: The MUX is accessed to through the 'slot' I2C bus
//         that comes from MS so we need to talk through
//         the I2C bus on the master SDU.
//2) Connect ABUS2 through the master SDU to the backplane.
//   This might seem counter-intuitive but the ABUS is connected
//   ONLY to the master SDU via MainStreet.
//3) Set up the THCTL bus to measure the resulting voltage.
//4) Use the generic PMU to measure the voltage and return the value.
//
//The mesaurement path through the finger board and MainStreet to
//the THCTL is:
//
//  SDU:        SDU_Pogo->          DUT utility power pin(s)
//  Finger/MS:  SDU_Finger->
//              Finger_PSMUX->
//              Finger_ABUS2->
//              MS_ABUS2->
//              MS_SDU_Cable->
//              SDU_Finger->

//
//NOTE: The power moitor 
//
double VTHCTL_DUT_IO_Test::MeasPMonMUX(int testSlot, int muxSel, string *monName)
{
   double retVal = -999.0;
   if (LTXC::Core::TesterBusIf().isSimMode())
      return retVal;

	   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
     Core::HWContext::ResourcePusher hwPush(hwc, _currSlotRsrc);  //Push lbrdRsrc into hwc
     Phoenix::MainStreetLbrdVtap5 &mainStreet(*dynamic_cast<Phoenix::MainStreetLbrdVtap5*>(&_currSlotRsrc.getInstrument()));

     retVal = mainStreet.readSupply(hwc, muxSel);

     *monName = mainStreet.getSupplyName(muxSel);

   return(retVal);
}  //MeasPMonMUX

//=====================================================

//
//VTHCTL_DUT_IO_Test::TestMisc
//
//This test will check the connectivity of the misc. user
//DUT board signals from the SDU up through the SDU finger
//board.
//
//LB_HVAUTHZD is looped back through a 1K resistor
//to TST_GPIO_2 on the SDU finger board.
//
//LB_EVENT_A is looped back through a 1K resistor
//
//LB_SCOPE_TP0 is looped back to SCOPE_TP0_SENSE and
//LB_SCOPE_TP1 is looped back to SCOPE_TP1_SENSE on
//the SDU finger board.  These are linked through the
//power monitor MUX to ABUS2
//
//LB_PRESENT is grounded on the finger board so each SDU
//should see this signal as being there
void VTHCTL_DUT_IO_Test::TestMisc(int testSlot)
{
   unsigned int rdDat = 0;
   unsigned int wrDat = 0;
   unsigned int expDat = 0;
   char dlogMsg[256];

   double RegWR_Delay = 500e-6;
   const char *Reg_Delay_Name ="Reg_Delay";

   const int DLOG_INCREMENT = 10;
   unsigned int testID = 6000;

   //NOTE: For HVAUTHZD bit testing we'll need to force the signal using the GPIO
   //bit on the SDU finger board and read back the signal on SDU.  This is 
   //done differently for this bit due to the circuit restrictions that cause
   //the output of the SDU FPGA to not be able to force the HVAUTHZD signal to 
   //a low enough level at the TST_GPIO on the SDU finger board.

   //NOTE: The HVAUTZD is a negative logic signal so forcing a 0 from the GPIO
   //will cause the signal to be read back high in LB_CSR on the SDU.

   //Check HVAUTHZD bit

   //Make sure we're not forcing HVAUTHZD bit and DIAG mode
   wrDat = LB_CSR_HVAUTHZD_WE | LB_CSR_DIAG_MODE_WE;
   UTL_SYSTEMDIAG::WriteRegister(LB_CSR, testSlot, 2,  wrDat);

   UTL_SYSTEMDIAG::WriteRegister(I2C_CSR, testSlot, 1, I2C_INIT_USR);

   //Force HVAUTHZD bit low
   //NOTE:  0x00 is the bit field and 0x46 is the GPIO address on 
   //the SDU finger board
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, I2C_CTL_BITS | 0x0046);

   TIME.QueueDelay(Reg_Delay_Name, RegWR_Delay);
   TIME.Wait(Reg_Delay_Name);

 
   expDat= LB_CSR_HVAUTHZD_RB;

   //Look for HVAUTHZD bit to be reset
   rdDat= UTL_SYSTEMDIAG::ReadRegister(LB_CSR, testSlot, 2, expDat) & LB_CSR_HVAUTHZD_RB;

   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board HVAUTHZD signal reset",  0);

   //Force HVAUTHZD bit high
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, I2C_CTL_BITS | 0x0446);

   TIME.QueueDelay(Reg_Delay_Name, RegWR_Delay);
   TIME.Wait(Reg_Delay_Name);

   expDat= 0x0;

   //Look for HVAUTHZD bit to be set
   rdDat= UTL_SYSTEMDIAG::ReadRegister(LB_CSR, testSlot, 2, expDat) & LB_CSR_HVAUTHZD_RB;

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0,
                rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32,
                "Testing DUT board HVAUTHZD signal set",  0);

   //Write all GPIO bits high - this MUST be done in order to read
   //back anything from them.  If this is NOT done then the lines 
   //that were written low at the start of this section will NOT
   //read back properly and this test will fail on the next run if
   //it is looped.
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, I2C_CTL_BITS | 0xFF46);

   //-------------

   //Check EVENT bus connections
   unsigned int WRITE_REG = EVNTO_CSR;
   unsigned int READ_REG = EVNTI_CSR;

   const unsigned int ALL_OE   = EVNTO_CSR_OE0 | EVNTO_CSR_OE0_WE | EVNTO_CSR_OE1 | EVNTO_CSR_OE1_WE;

   const unsigned int ALL_DIAG_WE = EVNTO_CSR_DIAG0_WE | EVNTO_CSR_DIAG1_WE;

   //Enable diagnostic mode
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, EVNTO_CSR_DIAG_EN | EVNTO_CSR_DIAG_EN_WE);

   //Set EVENT 0 line = 1, EVENT 1 output is disabled
   //If both event lines are connected both should read back a 1.
   //enable EVNT0 output disable EVNT1 output
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, EVNTO_CSR_OE0 | EVNTO_CSR_OE0_WE | EVNTO_CSR_OE1_WE);

   unsigned int expMask = 0x2;
   expDat = 0x2;
   
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, EVNTO_CSR_DIAG0 | ALL_DIAG_WE);  //Write 1 to EVENT 0

   rdDat = ReadTestGPIO(testSlot, expMask, expDat); //dummy read
   rdDat = ReadTestGPIO(testSlot, expMask, expDat);
   sprintf(dlogMsg, "Expect 0x%X after write EVENT 0 = 1", expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0, rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                dlogMsg, 0);
                
                
   expDat = 0x0;
   
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, ALL_DIAG_WE);  //Write 0 to EVENT 0

   rdDat = ReadTestGPIO(testSlot, expMask, expDat); //dummy read
   rdDat = ReadTestGPIO(testSlot, expMask, expDat);
   sprintf(dlogMsg, "Expect 0x%X after write EVENT 0 = 0", expDat);

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0, rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                dlogMsg, 0);
                
   //clear enables and DIAG mode
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, EVNTO_CSR_OE0_WE | EVNTO_CSR_OE1_WE | ALL_DIAG_WE);
   
   //Write all GPIO bits high - this MUST be done in order to read
   //back anything from them.  If this is NOT done then the lines 
   //that were written low at the start of this section will NOT
   //read back properly and fail DUT BOARD SPI test.
   UTL_SYSTEMDIAG::WriteRegister(I2C_WR, testSlot, 1, I2C_CTL_BITS | 0xFF46);

   //-------------

   //Disable diagnostic mode
   UTL_SYSTEMDIAG::WriteRegister(WRITE_REG, testSlot, 2, EVNTO_CSR_DIAG_EN_WE);

   //Test to see if LB_PRESENT signal is being asserted.  All SDUs
   //with finger boards should see this signal as being asserted.
   //There is nothing to set as the finger board grounds this signal.
   expDat = LB_CSR_LB_PRESENT;
   rdDat = UTL_SYSTEMDIAG::ReadRegister(LB_CSR, testSlot, 2, expDat);
   rdDat &= LB_CSR_LB_PRESENT;

   testID += DLOG_INCREMENT;
   m_dlog->DLog(testID, testSlot, 0, rdDat, expDat, expDat, expDat,
                DCV::DLOG_SCALE_NONE, DCV::DLOG_UNIT_HEX32, 
                "Expect LB_PRESENT signal to be TRUE", 0);
}


//=====================================================

//
//VTHCTL_DUT_IO_Test::TestDUTPower
//
//This test will check the connectivity of the DUT board 
//uitlity power supplies from the SDU up through the SDU
//finger board.
//
//Most DUT utility power supplies have multiple pogo-pins
//that are wire-ORed on the SDU finger board through a
// resistor per pogo-pin.  All power levels are divided
//down with different gain factors per supply.
//
//The supplies are routed through a measurement
//MUX which is addressed using the GPIO on the SDU
//finger board.  The measurement MUX output is put
//out on the ABUS2 line to be routed back to the
//THCTL for measurement.
//
//NOTE: The divided down values listed in the table below
//are the result of, in all cases except P5V, multiple
//pogo pins each connecting through a resistor to ground.
//The P5V test point is simply a div 2 circuit.
//The 15V and M15 supplies have multiple pogo pins but they
//are all tied together on the figer board so if one pogo
//pin is not contacting we won't know it.
//
//NOTE: The P5V, 15V, and M15V supplies must be left enabled
//Also, these supplies have multiple pogo pins but they are
//all tied together on the figer board so if one pogo pin is
//not contacting we won't know it.
//
//NOTE: All 5V supplies are set at 5.2V to deal with loading
//
// MUX   | PS      |  Nom   | Scale  | Divided down
// Input | Name    |  Val   | Factor | values
// ------+---------+--------+--------+----------
//  0    | NC      |  N/A   |  N/A   | 
//  1    | P5V     |  5.173 | 0.5000 |  2.6V
//  5    | 15V     | 15.000 | 0.2500 |  3.75V
//  6    | M15V    |-15.000 | 0.2500 | -3.75V

void VTHCTL_DUT_IO_Test::TestDUTPower(int testSlot)
{
   vector<sdu_dut_ps> SDU_DUT_PS_Info;

   sdu_dut_ps tmpPs;

   //tmpPs.psName = "15V";
   tmpPs.psMuxNum = 0;
   tmpPs.psNomVal = 15.00;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = LBPS_CSR_PWR_EN_15V;
   tmpPs.psWE = LBPS_CSR_PWR_EN_15V_WE;
   tmpPs.psLim = 0.065;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P15V_FNGR";
   tmpPs.psMuxNum = 1;
   tmpPs.psNomVal = 15.00;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.065;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P5V"; 
   tmpPs.psMuxNum = 2;
   tmpPs.psNomVal = 5.173;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = LBPS_CSR_PWR_EN_5V;
   tmpPs.psWE = LBPS_CSR_PWR_EN_5V_WE;
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P5V_RLY";
   tmpPs.psMuxNum = 3;
   tmpPs.psNomVal = 5.173;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   // tmpPs.psName = "P5V_FNGR";
   tmpPs.psMuxNum = 4;
   tmpPs.psNomVal = 5.173;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P3V6_FNGR";
   tmpPs.psMuxNum = 5;
   tmpPs.psNomVal = 3.60;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P3V3";
   tmpPs.psMuxNum = 6;
   tmpPs.psNomVal = 3.30;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P3V3_ID";
   tmpPs.psMuxNum = 7;
   tmpPs.psNomVal = 3.30;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "P3V3_FNGR";
   tmpPs.psMuxNum = 8;
   tmpPs.psNomVal = 3.30;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "M5V";
   tmpPs.psMuxNum = 9;
   tmpPs.psNomVal = -5.0;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.05;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "M15V";
   tmpPs.psMuxNum = 10;
   tmpPs.psNomVal = -15.00;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = LBPS_CSR_PWR_EN_M15V;
   tmpPs.psWE = LBPS_CSR_PWR_EN_M15V_WE;
   tmpPs.psLim = 0.065;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   //tmpPs.psName = "M15V_FNGR";
   tmpPs.psMuxNum = 11;
   tmpPs.psNomVal = -15.0;
   tmpPs.psScaleFact = 1;
   tmpPs.psEnable = 0;// don't write anything to LBPS
   tmpPs.psWE = 0; // don't write anything to LBPS
   tmpPs.psLim = 0.065;
   tmpPs.psDelay = 100e-3;
   tmpPs.leaveEnabled = true;

   SDU_DUT_PS_Info.push_back(tmpPs);

   char dlogMsg[256];

   const int DLOG_INCREMENT = 10;
   unsigned int testID = 7000;

   double measVal = 0.0;
   double expVal = 0.0;
   double limVal = 0.0;
   unsigned int thctlSlot = getThctlSlot(testSlot);

   double PS_Enable_Delay = 100e-3;
   const char *PS_Delay_Name ="PS_Delay";

   //Enable diag mode
   UTL_SYSTEMDIAG::WriteRegister(LB_CSR, testSlot, 2, LB_CSR_DIAG_MODE | LB_CSR_DIAG_MODE_WE);

   vector<sdu_dut_ps>::iterator psItr;
   vector<sdu_dut_ps>::pointer psPtr;

   for (psItr = SDU_DUT_PS_Info.begin(); psItr != SDU_DUT_PS_Info.end(); psItr++)
   {
      //Enable supply being tested
      int psWrVal = (*psItr).psEnable | (*psItr).psWE;
      UTL_SYSTEMDIAG::WriteRegister(LBPS_CSR, testSlot, 2, psWrVal);
      TIME.QueueDelay(PS_Delay_Name, (*psItr).psDelay);
      TIME.Wait(PS_Delay_Name);
      string monName;
      measVal = MeasPMonMUX(testSlot, (*psItr).psMuxNum, &monName);  //Get THCTL measurement

      sprintf(dlogMsg, "Testing %s DUT utility PS connection Port %d", monName.c_str(), (*psItr).psMuxNum);
      expVal = (*psItr).psNomVal * (*psItr).psScaleFact;
      limVal = fabs(expVal * (*psItr).psLim);

      if (LTXC::Core::TesterBusIf().isSimMode())
        measVal=expVal;

      m_dlog->DLog(testID, testSlot, 0, measVal, expVal, expVal - limVal, expVal + limVal,
                   DCV::DLOG_SCALE_AUTO, DCV::DLOG_UNIT_VOLT, 
                   dlogMsg, 4 );

      testID += DLOG_INCREMENT;

      //Disable supply being tested if not Master SDU or not leaveEnabled
      if ((!IsMasterSDU(testSlot)) || (!(*psItr).leaveEnabled))
      {
         UTL_SYSTEMDIAG::WriteRegister(LBPS_CSR, testSlot, 2, (*psItr).psWE);
         TIME.QueueDelay(PS_Delay_Name, 100e-3);
         TIME.Wait(PS_Delay_Name);
      }
   }

   //Disable diag mode
   UTL_SYSTEMDIAG::WriteRegister(LB_CSR, testSlot, 2, LB_CSR_DIAG_MODE_WE);
}


//=====================================================
//=====================================================
//=====================================================

void VTHCTL_DUT_IO_Test::DCVTaskExecute()
{
   std::string errMsg;
   vector<signed int> testSlots;
   vector<signed int>::iterator slotItr;

   masterSDUs.clear();

   m_dlog->useRegistry(localRegistry);
   m_dlog->DLogTestTitle("DUT Board IO Test");

   if (!FindFingerBoards(errMsg))
   {
      m_dlog->DLogFailMessage(0, 0, 0, errMsg.c_str(), "");
      return;
   }

   //Get all pins that match the Hardware Type Attribute in Task Description
   const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();
   SetSlotsToTest(taskConfiguredIPinML);  //Get slots to test from input pins.

   //Check to see if all slots to test have SDU finger boards
   for (signed int slotCnt = 0; slotCnt < MAX_PHX_SLOTS; slotCnt+=32)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (TestSlot(slotCnt))
      {

        if ((!CheckForFingerBoard(slotCnt, errMsg))&& (! LTXC::Core::TesterBusIf().isSimMode()))
         {
            m_dlog->DLogFailMessage(slotCnt, 0, 0, errMsg.c_str(), "");
         }
         else
            testSlots.push_back(slotCnt);
      }
   }
   
    // Initialize the Master SDU array in Phx_digitalUtils
    Core::TesterBus::UserSystemTranslator const & xlator(Core::TesterBusIf().getUserSystemTranslator());
    int module = (testSlots[0] < xlator.getMaxLogicalSlotsPerCage() ? 0 : 1);   
    
    Core::Instrument *lbInstr = Phx_digitalUtils::getMainStreet(module);
    if ((!lbInstr) && (!LTXC::Core::TesterBusIf().isSimMode()))
        COSMOS_THROW(Cosmos::RuntimeError, "Mainstreet Instr not found!", "");
    int MS_SDU_Slot = Phx_digitalUtils::getMSSduSlot(*lbInstr);
    
    Phx_digitalUtils::connectMSRelayTree(testSlots[0], 1.0);
    
    //Initialize Mainstreet Phase Detector Mux
    Phx_digitalUtils::connectMSReference(testSlots[0], /*isClkRef50*/ true);

   // ----------
   if (VTHCTL_DUTIO_DEBUG_PRINT)
      m_dlog->printf("  SubTest: SDU DUT Board CBITs I/O Test\n");

   for (slotItr = testSlots.begin(); slotItr != testSlots.end(); slotItr++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      TestCBITs(*slotItr);
   }

   // ----------
   if (VTHCTL_DUTIO_DEBUG_PRINT)
      m_dlog->printf("  SubTest: SDU DUT Board SPI Bus I/O Test\n");
   for (slotItr = testSlots.begin(); slotItr != testSlots.end(); slotItr++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      TestSPIBus(*slotItr);
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return;
   // ----------
   if (VTHCTL_DUTIO_DEBUG_PRINT)
      m_dlog->printf("  SubTest: SDU DUT Board CAL BUS I/O Test\n");
   for (slotItr = testSlots.begin(); slotItr != testSlots.end(); slotItr++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      TestCalBus(*slotItr);
   }

   // ----------
   if (VTHCTL_DUTIO_DEBUG_PRINT)
      m_dlog->printf("  SubTest: SDU DUT Board Misc. Signal I/O Test\n");
   for (slotItr = testSlots.begin(); slotItr != testSlots.end(); slotItr++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      TestMisc(*slotItr);
   }

   // ----------
   if (VTHCTL_DUTIO_DEBUG_PRINT)
      m_dlog->printf("  SubTest: SDU DUT Board Utility Power I/O Test\n");
   for (slotItr = testSlots.begin(); slotItr != testSlots.end(); slotItr++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      TestDUTPower(*slotItr);
   }
}


// Hardware teardown
// The parameter is commented out to avoid compiler warnings re: unused args.
void VTHCTL_DUT_IO_Test::TaskCleanup(bool /*is_reset*/)
{
}


void VTHCTL_DUT_IO_Test::UpdateCharParams()
{
}
