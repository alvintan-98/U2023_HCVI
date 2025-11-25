/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "phx_digitalUtils.h" // 1st include to assure can compile standalone.

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/SlotRsrcIter.h"

#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h" // Loadboard Instrument type.
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"

//#include "XDB/Phoenix/derived/registers/THCTL.h"	// THCTL Cal bus relay reg's
#include "XDB/Phoenix/derived/registers/SDU.h" // SDUH reg's to control MainStreet
#include "dev/DcvApiDiagSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info

//#define DEBUG_PRINT (1)
#undef DEBUG_PRINT

using namespace LTXC;  // All runtime internal code should be in the LTXC namespace.

namespace
{
};

// In addition to register address, these read/write function overloads
// require slot number and bus segment as input arguments, and therefore are
// suitable for accessing registers in any Phoenix native board, for any bus
// segment.
void Phx_digitalUtils::PhxWriteReg(XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data)
{
#if defined(DEBUG_PRINT)
   std::string regName = "??";
   std::cout << "PhxWriteReg (slot,seg,regaddr,regname,data) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      ", 0x" << std::hex << data <<
      std::endl;
#endif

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
					"Phx_digitalUtils::PhxWriteReg instrument does not exist.", detail.str());
   }
}

signed int Phx_digitalUtils::PhxReadReg(XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment)
{

   signed int retVal = 0;
#if defined(DEBUG_PRINT)
   std::string regName = "??";
   std::cout << "PhxReadReg (slot,seg,regaddr,regname) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      std::endl;
#endif

   Core::Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
   if (instr) {
	   Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	   Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	   reg.setRegisterBus( regBus );
	   retVal = reg.read(regAddr);
   }
   else {
	   std::stringstream detail;
	   detail<<"Slot="<<slot;
	   COSMOS_THROW(Cosmos::RuntimeError, 
					"Phx_digitalUtils::PhxReadReg instrument does not exist.", detail.str());
   }

   return retVal;
}  //PhxUtils::PhxReadReg

//__FIX_ME__  the 'MS_SDU_Module' argument is currently hard-coded to 0
//We need to be able to find the module for the current SDU slot.
//These are used for PhxWriteReg
static int MS_SDU_Slot[2] = {-5555, -5555}; // The real value is assigned by getMSSduSlot
// static int MS_SDU_Module = 0; must be a parameter passed to the calling function

//using namespace SDU::SEG1::SDU;

void Phx_digitalUtils::MsSduWriteReg
    (XDB::REG_ADDR_TYPE regAddr, unsigned int module,unsigned int data)
{
      static int MS_SDU_Seg = (Core::TesterBusIf().getSystemTypeName() == "VTAP")? 2 : 1;
    PhxWriteReg(regAddr,
                MS_SDU_Slot[module],
                MS_SDU_Seg,
                data);
}

// given the physical slot on the system (0~63).
// The codes will get the correct sdu slot the right loadBoard slot in this cage. 
void Phx_digitalUtils::connectMSReference(unsigned int slot, bool isClkRef50)
{
   using namespace SDU::SEG1::SDU;
   const int csrVal = (I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR 
                        | I2C_CSR_WR_ERR | I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | (1 << I2C_CSR_PORT_OFFSET) | I2C_CSR_SPEED_WE); //0x3D0454
   const int clk50RefVTAP = 30;
   const int MS_I2C_RW_Base = 0x3D006048;
   
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));

  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      //Connect slot to GLBSF relay tree
      MsSduWriteReg (PHX_VTAP::SEG2::VTMC::I2C_CSR, module, csrVal);

   //NOTE: The 0x6000 keeps the finger board power on
   //      The 0x0048 is the I2C write address for the
   //      reference MUX on the GLBSF
   int selVal=slotByModule - 1; // MainStreet is base 0

   if (isClkRef50) // connect the mux to Ref50 clk
     selVal = clk50RefVTAP; /*Phx_digitalUtils::clk50_ref;*/

   signed int wrVal = MS_I2C_RW_Base | (selVal << 8);

      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::I2C_WR, module, wrVal);
    }
  else{
      //Connect slot to GLBSF relay tree
      MsSduWriteReg (SDU::SEG1::SDU::I2C_CSR, module, csrVal);
      
      //NOTE: The 0x6000 keeps the finger board power on
      //      The 0x0048 is the I2C write address for the
      //      reference MUX on the GLBSF
      int selVal=slotByModule;
      
      if (isClkRef50) // connect the mux to Ref50 clk
        selVal = Phx_digitalUtils::clk50_ref;
      
      signed int wrVal = MS_I2C_RW_Base | (selVal << 8);
      
      MsSduWriteReg(SDU::SEG1::SDU::I2C_WR, module, wrVal);
  }

}

void Phx_digitalUtils::connectMSRelayTree(unsigned int slot, double cmpLvl)
{
  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
   //Relay connections for connecting phase detector on MainStreet
   //Combined values of first 32 CBITs
   //Write lower byte         | 0xFFFF0000 to CBIT000_OUT
   //Write (upper byte >> 16) | 0xFFFF0000 to CBIT016_OUT
   signed int MS_TCal_SlotSelects[] = {
   //              //K11, K10, K9, K8, K7, K6, K5, K4, K3, K2, K1
      0X0000,  //          Slot0 unused.
      0X0005,  //          K1, K2 (K4,K5) Slot1. CBIT1, CBIT3
      0X0004,  //          K2 (K5) Slot2.  CBIT3
      0X0000,  //          NONE Slot3. 
      0X0001,  //          K1 (K4) Slot4. CBIT1   
      0X0010,  //          K3 (K6) Slot5. CBIT5   
   };

   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));

   //Connect card to phase detector via MainStreet MUX
   signed int cbit00_wval = MS_TCal_SlotSelects[slotByModule] & 0xFFFF;
   signed int cbit16_wval = (MS_TCal_SlotSelects[slotByModule] & 0xFFFF0000) >> 16;

      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::CBIT000_OUT, module, cbit00_wval | 0xFFFF0000);

   //NOTE: Hard-coded phase detector compare of about +1.4V
   //Clear R/W error, OE, Port 1, Speed 6.25MHz
      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::SPI_CSR, module, 0x30DD5);

   //Set CS inactive - must be done before/after write to DAC
      MsSduWriteReg (PHX_VTAP::SEG2::VTMC::SPI_WR, module, 0x0);
   signed int regBits = int(cmpLvl / 0.000305176);

   int byte2 = (regBits & 0xFF) << 16;  //Shift lower byte to upper
   int byte1 = (regBits & 0xFF00);      //Get only middle byte
   int byte0 = 0x11;  //lower byte = phase comparator DAC address

   //OR all together along with control bits
   signed int dacBits = 0xF000000 | byte2 | byte1 | byte0;

   //Write DAC value
      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::SPI_WR, module, dacBits);

   //Set CS inactive
      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::SPI_WR, module, 0x0);
    }
  else
    {
      //Relay connections for connecting phase detector on MainStreet
      //Combined values of first 32 CBITs
      //Write lower byte         | 0xFFFF0000 to CBIT000_OUT
      //Write (upper byte >> 16) | 0xFFFF0000 to CBIT016_OUT
      signed int MS_TCal_SlotSelects[] = {
        //              //K11, K10, K9, K8, K7, K6, K5, K4, K3, K2, K1
        0X00010000,  //          K9
        0X00000000,  //none
        0X00010001,  //          K9,                             K1
        0X00000004,  //                                      K2
        0X00010401,  //          K9,         K6,                 K1
        0X00000404,  //                      K6,             K2
        0X00010400,  //          K9,         K6
        0X00000400,  //                      K6
        0X00051000,  //     K10, K9,     K7  
        0X00041000,  //     K10,         K7  
        0X00051010,  //     K10, K9,     K7,             K3
        0X00041040,  //     K10,         K7,         K4
        0X00050010,  //     K10, K9,                     K3
        0X00040040,  //     K10  K4
        0X00050000,  //     K10, K9
        0X00040000,  //     K10
        0X00100100,  //K11,                      K5
        0X00144100,  //K11, K10,     K8,         K5
        0X00100000,  //K11
        0X00144000   //K11, K10,     K8
      };
      
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
      
      //Connect card to phase detector via MainStreet MUX
      signed int cbit00_wval = MS_TCal_SlotSelects[slotByModule] & 0xFFFF;
      signed int cbit16_wval = (MS_TCal_SlotSelects[slotByModule] & 0xFFFF0000) >> 16;
            
      MsSduWriteReg(SDU::SEG1::SDU::CBIT000_OUT, module, cbit00_wval | 0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT016_OUT, module, cbit16_wval | 0xFFFF0000);
      
      //NOTE: Hard-coded phase detector compare of +1.5V
      //Clear R/W error, OE, Port 1, Speed 6.25MHz
      MsSduWriteReg(SDU::SEG1::SDU::SPI_CSR, module, 0x30DD5);
      
      //Set CS inactive - must be done before/after write to DAC
      MsSduWriteReg (SDU::SEG1::SDU::SPI_WR, module, 0x0);
      
      signed int regBits = int(cmpLvl / 0.000305176);
      
      int byte2 = (regBits & 0xFF) << 16;  //Shift lower byte to upper
      int byte1 = (regBits & 0xFF00);      //Get only middle byte
      int byte0 = 0x11;  //lower byte = phase comparator DAC address
      
      //OR all together along with control bits
      signed int dacBits = 0xF000000 | byte2 | byte1 | byte0;
      
      //Write DAC value
      MsSduWriteReg(SDU::SEG1::SDU::SPI_WR, module, dacBits);
      
      //Set CS inactive
      MsSduWriteReg(SDU::SEG1::SDU::SPI_WR, module, 0x0);
       
    }

}

void Phx_digitalUtils::msLoadboardPower(unsigned int module, bool onOff)
{
  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      signed int MS_SDU_PwrBits = PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_5V | PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_15V | PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_M15V;
      signed int MS_SDU_PwrWE = PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_5V_WE | PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_15V_WE | PHX_VTAP::SEG2::VTMC::LBPS_CSR_PWR_EN_M15V_WE;
      
      if (onOff)
        {
          //Power up MainStreet board.
          //Enable power supplies
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::LBPS_CSR, module, MS_SDU_PwrBits | MS_SDU_PwrWE);
          
          //Master enable
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::LB_CSR, module, PHX_VTAP::SEG2::VTMC::LB_CSR_PS_EN | PHX_VTAP::SEG2::VTMC::LB_CSR_PS_EN_WE);
          
          Cosmos::MicroSecDelay::wait(100000); // wait 100ms
          
          //Set up SDU CBITs to connect phase detector.
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::I2C_DIAG, module, 0x2AA);  //Reset DIAG mode
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::I2C_CSR, module, 0x300454);  //Clear errors, set 400KHz operation
          
          Cosmos::MicroSecDelay::wait(100000); // wait 100ms
        }  //ON
      else
        {
          //Master enable
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::LBPS_CSR, module, PHX_VTAP::SEG2::VTMC::LB_CSR_PS_EN_WE);
          
          MsSduWriteReg(PHX_VTAP::SEG2::VTMC::LBPS_CSR, module, MS_SDU_PwrWE);
          
          Cosmos::MicroSecDelay::wait(1000); // wait 1ms
        }  //OFF
      
    }
  else
    {

      signed int MS_SDU_PwrBits = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5V | SDU::SEG1::SDU::LBPS_CSR_PWR_EN_15V | SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M15V;
      signed int MS_SDU_PwrWE = SDU::SEG1::SDU::LBPS_CSR_PWR_EN_5V_WE | SDU::SEG1::SDU::LBPS_CSR_PWR_EN_15V_WE | SDU::SEG1::SDU::LBPS_CSR_PWR_EN_M15V_WE;

   if (onOff)
   {
      //Power up MainStreet board via SDU.
      //Enable SDU internal 48V power - this should not be needed after the latest FPGA update.
          MsSduWriteReg(SDU::SEG1::SDU::LBPS_CSR, module, SDU::SEG1::SDU::LBPS_CSR_PWR_ENA | SDU::SEG1::SDU::LBPS_CSR_PWR_ENA_WE);

      Cosmos::MicroSecDelay::wait(1000000); // wait 1S for 48V to come up

      //Enable power supplies
          MsSduWriteReg(SDU::SEG1::SDU::LBPS_CSR, module, MS_SDU_PwrBits | MS_SDU_PwrWE);

      //Master enable
          MsSduWriteReg(SDU::SEG1::SDU::LB_CSR, module, SDU::SEG1::SDU::LB_CSR_PS_EN | SDU::SEG1::SDU::LB_CSR_PS_EN_WE);

      Cosmos::MicroSecDelay::wait(100000); // wait 100ms

      //Set up SDU CBITs to connect phase detector.
          MsSduWriteReg(SDU::SEG1::SDU::I2C_DIAG, module, 0x2AA);  //Reset DIAG mode
          MsSduWriteReg(SDU::SEG1::SDU::I2C_CSR, module, 0x300454);  //Clear errors, set 400KHz operation

      Cosmos::MicroSecDelay::wait(100000); // wait 100ms
   }  //ON
   else
   {
      //Master enable
          MsSduWriteReg(SDU::SEG1::SDU::LBPS_CSR, module, SDU::SEG1::SDU::LB_CSR_PS_EN_WE);

          MsSduWriteReg(SDU::SEG1::SDU::LBPS_CSR, module, MS_SDU_PwrWE);

      Cosmos::MicroSecDelay::wait(1000); // wait 1ms
   }  //OFF

    }

}
Core::Instrument *Phx_digitalUtils::getMainStreet (int module)
{
    Core::Resource handlerRsrc("LoadBoardHandler");

    if (handlerRsrc.empty())
    {
        std::cout << "No LoadBoardHandler found" << std::endl;
        return NULL;
    }
    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    Core::Instrument *lbrd = NULL;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    for(Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr)
    {
        CommonSys::LoadBoard *lb(dynamic_cast<CommonSys::LoadBoard*> (&sltItr.getInstrument()));
        if ( !lb) {
            continue; // Can't happen; even a "NotPresent" loadboard is a LoadBoard
        }
        CommonSys::LoadBoard::HwInterface &lbrdIf (lb->getHwInterface());
        int mod;
        translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);
        if (mod != module) {
                continue;
        }

        // Redetect, in case the loadboard(s) were changed recently
        Core::Instrument *inst(&lbrdIf.getHandler());
        CommonSys::LoadBoardHandler *handler(dynamic_cast<CommonSys::LoadBoardHandler*>(inst));
        Core::HWContext::ResourcePusher HandlerPusher(hwc, handlerRsrc);
        handler->initialize(hwc);

        Core::HWContext::ResourcePusher LoadboardPusher(hwc, *sltItr);
        if (lbrdIf.isLbrdPresent(hwc)) {
            lbrd = lb;
        }
        break;
    }
    if (!lbrd)
    {
        std::cout << "No loadboard detected for module " << module << std::endl;
        return NULL;
    }

    std::string lbName = lbrd->getName();

    if (lbName.find("MAINSTREET") != std::string::npos)  //look for occurrence of substring "MAINSTREET"
        return lbrd;

    std::cout
        << "Found the wrong loadboard on module " << module << std::endl
        << " Detected: " <<  lbrd->getId() << std::endl
        << " Expected: " << "MAINSTREET" << std::endl;
    return NULL;
}

int Phx_digitalUtils::getMSSduSlot (Core::Instrument &inst)
{
	Phoenix::LoadBoard *lbrd(dynamic_cast<Phoenix::LoadBoard*>(&inst));
    if (lbrd)
    {
        int slot = lbrd->getHwInterface().getProvider().getSlotId();
        LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
        int module;
        translator.systemSlot2physicalCageSlot(slot, module);
        MS_SDU_Slot[module] = slot;
        return slot;
     }
    
    return -200;
}

//int Phx_digitalUtils::fingerDashNum = 0;

// Step 1 of phasing out duplicate code is replacing the implementation of
// this function with a call to the function in DiagSupportLib that has the
// one remaining real implementation.
bool Phx_digitalUtils::rightFingerBoard (Core::Instrument *inst, int slot, std::string fbName)
{
	return LTXC::DCVAPI::DiagSupportAPI::rightFingerBoard(inst, slot, fbName);
}



bool Phx_digitalUtils::isPhaseDetectHi (int slot)
{
  int MS_SDU_Seg(1);
  if (Core::TesterBusIf().getSystemTypeName() == "VTAP"){
    MS_SDU_Seg=2;
    return  ((PhxReadReg(PHX_VTAP::SEG2::VTMC::CBIT000_IN, slot, MS_SDU_Seg) &  0x10000000) == 0x10000000); 
  }

  return  ((PhxReadReg(SDU::SEG1::SDU::CBIT032_IN, slot, MS_SDU_Seg) &  0x0400) == 0x400);
}

void Phx_digitalUtils::resetCbits(unsigned int slot)
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int module;
  int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
  
  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::CBIT000_OUT, module, 0xFFFF0000);
      MsSduWriteReg(PHX_VTAP::SEG2::VTMC::CBIT016_OUT, module, 0xFFFF0000);
    }
  else
    {
      MsSduWriteReg(SDU::SEG1::SDU::CBIT000_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT016_OUT, module,  0xFFFF0000);      
      MsSduWriteReg(SDU::SEG1::SDU::CBIT032_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT048_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT064_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT080_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT096_OUT, module,  0xFFFF0000);
      MsSduWriteReg(SDU::SEG1::SDU::CBIT112_OUT, module,  0xFFFF0000);
    }
}

void Phx_digitalUtils::pwrDownLoadBoard(unsigned int slot)
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int module;
  int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));
  
  if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
    {
      using namespace PHX_VTAP::SEG2;
      MsSduWriteReg(VTMC::LBPS_CSR, module, VTMC::LBPS_CSR_PWR_EN_5V_WE | VTMC::LBPS_CSR_PWR_EN_15V_WE | VTMC::LBPS_CSR_PWR_EN_M15V_WE);
      MsSduWriteReg(VTMC::LB_CSR, module, VTMC::LB_CSR_PS_EN_WE);
    }
  else
    {
     using namespace  LTXC::SDU::SEG1::SDU;
     unsigned int data_LBPS =  LBPS_CSR_PWR_EN_5V_WE | LBPS_CSR_PWR_EN_M5V_WE | LBPS_CSR_PWR_EN_5VR_WE |
       LBPS_CSR_PWR_EN_12V_WE | LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V_WE |
       LBPS_CSR_PWR_EN_48V_WE | LBPS_CSR_PWR_ENA_WE;
      MsSduWriteReg(LBPS_CSR, module, data_LBPS);
      MsSduWriteReg(LB_CSR, module, LB_CSR_PS_EN_WE);
    }
}

