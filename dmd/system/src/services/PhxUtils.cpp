/*************************************************************************\
* (c) Copyright 2011-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "PhxUtils.h" // 1st include to assure can compile standalone.

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "DIBUCardImp.h" // For trigger line info.
#include <vector>
#include <map>

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "XDB/Phoenix/derived/registers/PHX_DADAPTER.h" // Adapter Cal bus relay reg's
#include "XDB/Phoenix/derived/registers/THCTL.h"	// THCTL Cal bus relay reg's
#include "XDB/Phoenix/derived/registers/PHX_VTAP.h"                  //for VTAP XDB info
#include "XDB/Phoenix/derived/registers/SDU.h" // SDUH reg's to control MainStreet
#include "dev/DcvApiDiagSupport.h"

//#define DEBUG_PRINT (1)
#undef DEBUG_PRINT

using namespace LTXC;  // All runtime internal code should be in the LTXC namespace.

// This table is used to convert relay names (given as strings) to register
// addresses and bit field locations.
typedef struct {
   std::string               relayName;
   unsigned int              segment;
   XDB::REG_ADDR_TYPE  regAddr;
   XDB::REG_MASK_TYPE  writeEnable;
   unsigned int              relayBitOffset;
   unsigned int              closeValue;
   unsigned int              openValue;
}relayInfoType;

// In addition to register address, these read/write function overloads
// require slot number and bus segment as input arguments, and therefore are
// suitable for accessing registers in any Phoenix native board, for any bus
// segment.
void PhxUtils::PhxWriteReg(XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data)
{
   // Convert DMD slot # (one based) to Testerbus slot number (zero based).
   // The backplane (UTL slot 0) is an exception to the rule.

#if defined(DEBUG_PRINT)
   std::string regName = "??";
   std::cout << "PhxWriteReg (slot,seg,regaddr,regname,data) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      ", 0x" << std::hex << data <<
      std::endl;
#endif

   Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
   if (instr) {
	   Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	   Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	   reg.setRegisterBus( regBus );
	   reg.write(regAddr, data);
   }
   else {
		std::stringstream detail;
		detail << "In DmdServices:PhxUtils:PhxWriteReg("
			<< "0x" << std::hex << regAddr << "," << std::dec << slot << "," << segment
			<< ",0x" << std::hex << data << "):";
		COSMOS_THROW(Cosmos::RuntimeError, detail.str(), "Requested Instrument does not exist.");
   }
}

signed int PhxUtils::PhxReadReg(XDB::REG_ADDR_TYPE regAddr,
      unsigned int slot,
      unsigned int segment)
{

   signed int retVal = 0;

   // Convert DMD slot # (one based) to Testerbus slot number (zero based).
   // The backplane (UTL slot 0) is an exception to the rule.

#if defined(DEBUG_PRINT)
   std::string regName = "??";
   std::cout << "PhxReadReg (slot,seg,regaddr,regname) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      std::endl;
#endif

   Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
   if (instr) {
	   Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	   Core::Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	   reg.setRegisterBus( regBus );
	   retVal = reg.read(regAddr);
   }
   else {
		std::stringstream detail;
		detail << "In DmdServices:PhxUtils:PhxReadReg("
			<< "0x" << std::hex << regAddr << "," << std::dec << slot << "," << segment << "):";
		COSMOS_THROW(Cosmos::RuntimeError, detail.str(), "Requested Instrument does not exist.");
	}

   return retVal;
}  //PhxUtils::PhxReadReg

bool PhxUtils::isPhoenixSystem (void)
{
    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());

    return testerType == "PHX";
}

bool PhxUtils::isVtapSystem (void)
{
    // determine tester type (Vthctl or Thctl)
  std::string sysType(Core::TesterBusIf().getSystemTypeName());
  if (sysType.compare("VTAP") ==0)
    return true;

  return false;

}

// Open or close the cal bus relays on the Phoenix adapter card, if present.
//      slot :  DMD instrument slot number
//      state:  true==closed, false==open
void PhxUtils::controlPhoenixAdapterRelays(unsigned int slot, bool state)
{
    using namespace PHX_DADAPTER::SEG1::CPID;
    const unsigned int seg1 = 1;

    if (isPhoenixSystem()) {
        // If running on a Phoenix tester, we must also open or close the
        // relays on the D adapter card.  The CPId FPGA provides individual
        // control for each relay, but here, it is sufficient to control all 5
        // relays in parallel.  Note that the adapter card has a guard trace
        // and relay, while most of the legacy Diamond instruments do not.
        const unsigned int WE_mask = (
            CAL_CSR_R_HG_WE |
            CAL_CSR_R_LS_WE |
            CAL_CSR_R_HS_WE |
            CAL_CSR_R_LF_WE |
            CAL_CSR_R_HF_WE
        );
        // Thes following 5 bits represent the "closed" (connected) state for
        // each relay.
        unsigned int data = (
            CAL_CSR_R_HG |
            CAL_CSR_R_LS |
            CAL_CSR_R_HS |
            CAL_CSR_R_LF |
            CAL_CSR_R_HF
        );

        if (state == false) {
            data = WE_mask | 0;
        }
        else {
            data = WE_mask | data;
        }
        PhxUtils::PhxWriteReg(CAL_CSR, slot, seg1, data);
    }
}

// This overload of controlPhoenixAdapterRelays() allows individual control of
// each relay.  VIS16 driver code requires this.  All relay 5 states must be
// specified; there is no "don't care" state.
// For all bool arguments:
//              true  == close the relay / switch
//              false == open the relay / switch
void PhxUtils::controlPhoenixAdapterRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi   // There is no guard_low on Phoenix cal bus
      )
{
    using namespace PHX_DADAPTER::SEG1::CPID;
    const unsigned int seg1 = 1;

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the
        // relays on the D adapter card.  Note that the adapter card has a
        // guard trace and relay, while most of the legacy Diamond instruments
        // do not.
        const unsigned int WE_mask = (
            CAL_CSR_R_HG_WE |
            CAL_CSR_R_LS_WE |
            CAL_CSR_R_HS_WE |
            CAL_CSR_R_LF_WE |
            CAL_CSR_R_HF_WE
        );
        // Thes following 5 bits represent the "closed" (connected) state for
        // each relay.  The "!!" expression ensures that the resulting
        // boolean value is either zero (0) or one (1).  If this seems puzzling,
        // please read http://www.cplusplus.com/forum/beginner/4844/
        unsigned int data = (
            (!! guard_hi)  << CAL_CSR_R_HG_OFFSET |
            (!! sense_low) << CAL_CSR_R_LS_OFFSET |
            (!! sense_hi)  << CAL_CSR_R_HS_OFFSET |
            (!! force_low) << CAL_CSR_R_LF_OFFSET |
            (!! force_hi)  << CAL_CSR_R_HF_OFFSET
        );

        data = WE_mask | data;
        PhxUtils::PhxWriteReg(CAL_CSR, slot, seg1, data);
    }
}

// Open or close the DVM to cal bus relays on the THCTL card.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlDVMRelays(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

    relayInfoType relayInfoArray[] = {
       { "R_BHG_DHG",    2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
       { "R_BLF_DLF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
       { "R_BHF_DHF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
       { "O_BLS_DLS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
       { "O_BHS_DHS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
    };

    // TODO: modify the following namespaces
    const relayInfoType relayInfoArrayVThctl[] = {
      { "R_BHG_DHG",    2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
       { "R_BLF_DLF",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
       { "R_BHF_DHF",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
       { "O_BLS_DLS_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
       { "O_BHS_DHS_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
    };

    const unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
      
        // If running on a Phoenix tester, we must also open or close the DVM
        // to cal bus relays on the THCTL card.  The THC FPGA provides
        // individual control for each relay, but here, it is sufficient to
        // control all 5 relays in parallel.
        // Notes:
        // 1.  the Phoenix cal bus card has a guard trace and relay, while
        // most of the legacy Diamond instruments do not.  Here, we use the
        // guard anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.

      // thctl is always in Slot30 with IMA crate
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }

      for (unsigned int i=0; i<relayInfoArraySize; i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

#if defined(DEBUG_PRINT)
         std::cout << "Write relay reg" << std::hex << "0x" << relayInfoArray[i].regAddr
                   << " slot " << thctlSlot << " seg " << relayInfoArray[i].segment
                   << " data " << std::hex << "0x" << data << std::endl;
#endif
         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}


// Open or close the DVM to cal bus relays on the THCTL card.
// This overload of controlDVMRelays() allows individual control of
// each relay.  VIS16 driver code requires this.  All relay 5 states must be
// specified; there is no "don't care" state.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
// For all bool arguments:
//              true  == close the relay / switch
//              false == open the relay / switch
void PhxUtils::controlDVMRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi   // There is no guard_low on Phoenix cal bus
      )
{
  //using namespace THCTL::SEG2::THC;

    relayInfoType relayInfoArray[] = {
       { "R_BHG_DHG",    2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
       { "R_BLF_DLF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
       { "R_BHF_DHF",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
       { "O_BLS_DLS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
       { "O_BHS_DHS_N", 2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
    };

    // TODO: modify the following namespaces
    const relayInfoType relayInfoArrayVThctl[] = {
       { "R_BHG_DHG",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
       { "R_BLF_DLF",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
       { "R_BHF_DHF",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
       { "O_BLS_DLS_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
       { "O_BHS_DHS_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
    };

    const unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // order of bools int he 'state' array must match the order of the relays
    // in relayInfoArray.
    const bool state[5] = {
       guard_hi,
       force_low,
       force_hi,
       sense_low,
       sense_hi };
    const unsigned int numStates = sizeof(state) / sizeof(state[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the DVM
        // to cal bus relays on the THCTL card.
        // Notes:
        // 1.  the Phoenix cal bus card has a guard trace and relay, while
        // most of the legacy Diamond instruments do not.  Here, we use the
        // guard anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.


      // thctl is always in Slot30 with IMA crate
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }

      for (unsigned int i=0; (i<relayInfoArraySize) && (i<numStates); i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state[i]) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

#if defined(DEBUG_PRINT)
         std::cout << "Write relay reg" << std::hex << "0x" << relayInfoArray[i].regAddr
                   << " slot " << thctlSlot << " seg " << relayInfoArray[i].segment
                   << " data " << std::hex << "0x" << data << std::endl;
#endif
         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}

// Open or close the relays to use DVM to measure current source accuracy of THCTL card.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlDvmMIRelay(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

    relayInfoType relayInfoArray[] = {
   	   { "R_BLF_DLF",   2, THCTL::SEG2::THC::TH_DC_DMM,   THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BLF_DLF_OFFSET,   1, 0 },
       { "R_BHF_DHI",   2, THCTL::SEG2::THC::TH_DC_DMM,   THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHF_DHI_OFFSET,   1, 0 },
       { "R_BLF_GND",   2, THCTL::SEG2::THC::TH_DC_GLBL,  THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_WE,THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_OFFSET,  1, 0 },
    };

    const relayInfoType relayInfoArrayVThctl[] = {
   	   { "R_BLF_DLF",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM,   PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BLF_DLF_OFFSET,   1, 0 },
       { "R_BHF_DHI",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM,   PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHI_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHF_DHI_OFFSET,   1, 0 },
       { "R_BLF_GND",   2, PHX_VTAP::SEG2::VTREF::TH_DC_GLBL,  PHX_VTAP::SEG2::VTREF::TH_DC_GLBL_R_BLF_GND_WE,PHX_VTAP::SEG2::VTREF::TH_DC_GLBL_R_BLF_GND_OFFSET,  1, 0 },
    };

    unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the DVM
        // to cal bus relays on the THCTL card.  The THC FPGA provides
        // individual control for each relay, but here, it is sufficient to
        // control all 5 relays in parallel.
        // Notes:
        // 1.  the Phoenix cal bus card has a guard trace and relay, while
        // most of the legacy Diamond instruments do not.  Here, we use the
        // guard anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.

      // thctl is always in Slot30 with IMA crate
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }


      for (unsigned int i=0; i<relayInfoArraySize; i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

#if defined(DEBUG_PRINT)
         std::cout << "Write relay reg" << std::hex << "0x" << relayInfoArray[i].regAddr
                   << " slot " << thctlSlot << " seg " << relayInfoArray[i].segment
                   << " data " << std::hex << "0x" << data << std::endl;
#endif
         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}

// Open or close the relays to use DVM to measure voltage of load resistor of the target instrument.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlDvmMVRelay(unsigned int slot, bool state)
{
  // using namespace THCTL::SEG2::THC;

    relayInfoType relayInfoArray[] = {
       { "R_BLF_GND",   2, THCTL::SEG2::THC::TH_DC_GLBL,  THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_WE, THCTL::SEG2::THC::TH_DC_GLBL_R_BLF_GND_OFFSET,  1, 0 },
       { "O_BLS_DLF_N", 2, THCTL::SEG2::THC::TH_DC_DMM,   THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BLS_DLF_OFFSET,   1, 0 },
       { "O_BHS_DHF_N", 2, THCTL::SEG2::THC::TH_DC_DMM,   THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_WE, THCTL::SEG2::THC::TH_DC_DMM_O_BHS_DHF_OFFSET,   1, 0 },
    };

    const relayInfoType relayInfoArrayVThctl[] = {
       { "R_BLF_GND",   2, PHX_VTAP::SEG2::VTREF::TH_DC_GLBL,  PHX_VTAP::SEG2::VTREF::TH_DC_GLBL_R_BLF_GND_WE, PHX_VTAP::SEG2::VTREF::TH_DC_GLBL_R_BLF_GND_OFFSET,  1, 0 },
       { "O_BLS_DLF_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM,   PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BLS_DLF_OFFSET,   1, 0 },
       { "O_BHS_DHF_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM,   PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_O_BHS_DHF_OFFSET,   1, 0 },
    };
   unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the DVM
        // to cal bus relays on the THCTL card.  The THC FPGA provides
        // individual control for each relay, but here, it is sufficient to
        // control all 5 relays in parallel.
        // Notes:
        // 1.  the Phoenix cal bus card has a guard trace and relay, while
        // most of the legacy Diamond instruments do not.  Here, we use the
        // guard anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.

      // thctl is always in Slot30 with IMA crate
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }

      for (unsigned int i=0; i<relayInfoArraySize; i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

#if defined(DEBUG_PRINT)
         std::cout << "Write relay reg" << std::hex << "0x" << relayInfoArray[i].regAddr
                   << " slot " << thctlSlot << " seg " << relayInfoArray[i].segment
                   << " data " << std::hex << "0x" << data << std::endl;
#endif
         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}

// Open or close the Ref resistor Mux relays on the THCTL card.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlRefMuxRelays(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

    relayInfoType relayInfoArray[] = {
   		{ "O_RHG_BHG_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RHG_BHG_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RHG_BHG_OFFSET, 1, 0 },
   		{ "R_RLF_BLF",    2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_R_RLF_BLF_WE, THCTL::SEG2::THC::TH_DC_REFR_R_RLF_BLF_OFFSET, 1, 0 },
   		{ "R_RHF_BHF",    2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_R_RHF_BHF_WE, THCTL::SEG2::THC::TH_DC_REFR_R_RHF_BHF_OFFSET, 1, 0 },
   		{ "O_RLS_BLS_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RLS_BLS_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RLS_BLS_OFFSET, 1, 0 },
   		{ "O_RHS_BHS_N",  2, THCTL::SEG2::THC::TH_DC_REFR, THCTL::SEG2::THC::TH_DC_REFR_O_RHS_BHS_WE, THCTL::SEG2::THC::TH_DC_REFR_O_RHS_BHS_OFFSET, 1, 0 },
    };

    const relayInfoType relayInfoArrayVThctl[] = {
   		{ "O_RHG_BHG_N",  2, PHX_VTAP::SEG2::VTREF::TH_DC_REFR, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RHG_BHG_WE, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RHG_BHG_OFFSET, 1, 0 },
   		{ "R_RLF_BLF",    2, PHX_VTAP::SEG2::VTREF::TH_DC_REFR, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_R_RLF_BLF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_R_RLF_BLF_OFFSET, 1, 0 },
   		{ "R_RHF_BHF",    2, PHX_VTAP::SEG2::VTREF::TH_DC_REFR, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_R_RHF_BHF_WE, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_R_RHF_BHF_OFFSET, 1, 0 },
   		{ "O_RLS_BLS_N",  2, PHX_VTAP::SEG2::VTREF::TH_DC_REFR, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RLS_BLS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RLS_BLS_OFFSET, 1, 0 },
   		{ "O_RHS_BHS_N",  2, PHX_VTAP::SEG2::VTREF::TH_DC_REFR, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RHS_BHS_WE, PHX_VTAP::SEG2::VTREF::TH_DC_REFR_O_RHS_BHS_OFFSET, 1, 0 },
    };
    const unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the DVM
        // to cal bus relays on the THCTL card.  The THC FPGA provides
        // individual control for each relay, but here, it is sufficient to
        // control all 5 relays in parallel.
        // Notes:
        // 1.  the Phoenix cal bus card has a guard trace and relay, while
        // most of the legacy Diamond instruments do not.  Here, we use the
        // guard anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.

      // thctl is always in Slot30 with IMA crate
      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }

      for (unsigned int i=0; i<relayInfoArraySize; i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}

// Open or close the K1 relay 
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlK1Relay(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

  relayInfoType relayInfoArray =
      { "R_BHG_DHG",   2, THCTL::SEG2::THC::TH_DC_DMM, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_WE, THCTL::SEG2::THC::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 };
  
  const relayInfoType relayInfoArrayVThctl =
      { "R_BHG_DHG",   2, PHX_VTAP::SEG2::VTREF::TH_DC_DMM, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_WE, PHX_VTAP::SEG2::VTREF::TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 };

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {

      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        relayInfoArray = relayInfoArrayVThctl;
      }

      unsigned int on_off = 0;
      if (state) {
         on_off = (relayInfoArray.closeValue);
      }
      else {
         on_off = (relayInfoArray.openValue);
      }
      unsigned int data   = on_off << (relayInfoArray.relayBitOffset);

      //  Set the corresponding write-enable bit.
      data |= relayInfoArray.writeEnable;

      //  Write to register in the specified slot.
      PhxWriteReg(relayInfoArray.regAddr, thctlSlot,
            relayInfoArray.segment, data);

    }  // if PHX
}

// Open or close the K16 relay 
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlK16Relay(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

  relayInfoType relayInfoArray =
   		{ "O_IHG_BHG_N", 2, THCTL::SEG2::THC::TH_DC_ISRC, THCTL::SEG2::THC::TH_DC_ISRC_O_IHG_BHG_WE, THCTL::SEG2::THC::TH_DC_ISRC_O_IHG_BHG_OFFSET, 1, 0 };

  const relayInfoType relayInfoArrayVThctl =
   		{ "O_IHG_BHG_N", 2, PHX_VTAP::SEG2::VTREF::TH_DC_ISRC, PHX_VTAP::SEG2::VTREF::TH_DC_ISRC_O_IHG_BHG_WE, PHX_VTAP::SEG2::VTREF::TH_DC_ISRC_O_IHG_BHG_OFFSET, 1, 0 };

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {

      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        relayInfoArray = relayInfoArrayVThctl;
      }

      unsigned int on_off = 0;
      if (state) {
         on_off = (relayInfoArray.closeValue);
      }
      else {
         on_off = (relayInfoArray.openValue);
      }
      unsigned int data   = on_off << (relayInfoArray.relayBitOffset);

      //  Set the corresponding write-enable bit.
      data |= relayInfoArray.writeEnable;

      //  Write to register in the specified slot.
      PhxWriteReg(relayInfoArray.regAddr, thctlSlot,
            relayInfoArray.segment, data);

    }  // if PHX
}


// Open or close the K47& K5 relay 
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxUtils::controlK47K5Rlay(unsigned int slot, bool state)
{
  //using namespace THCTL::SEG2::THC;

  relayInfoType relayInfoArray[] =
	{
   		{ "O_MLF_BLF_N", 2,  THCTL::SEG2::THC::TH_DC_VMTR,  THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_BLF_WE,  THCTL::SEG2::THC::TH_DC_VMTR_O_MLF_BLF_OFFSET, 1, 0 },
   		{ "O_MHF_BHF_N", 2,  THCTL::SEG2::THC::TH_DC_VMTR,  THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHF_WE,  THCTL::SEG2::THC::TH_DC_VMTR_O_MHF_BHF_OFFSET, 1, 0 },
	};

    const relayInfoType relayInfoArrayVThctl[] =
	{
   		{ "O_MLF_BLF_N", 2,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR_O_MLF_BLF_WE,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR_O_MLF_BLF_OFFSET, 1, 0 },
   		{ "O_MHF_BHF_N", 2,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR_O_MHF_BHF_WE,  PHX_VTAP::SEG2::VTREF::TH_DC_VMTR_O_MHF_BHF_OFFSET, 1, 0 },
	};

    const unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {

      LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
      int module;
      translator.systemSlot2physicalCageSlot(slot, module);
      unsigned int thctlSlot = translator.physicalCageSlot2systemSlot(module, 30);

      if (isVtapSystem()){
        thctlSlot++; // Slot 31 or 63 contains the RefCard and the DC resources. 
        for (int i=0; i<relayInfoArraySize; i++)
          relayInfoArray[i] = relayInfoArrayVThctl[i];
      }

      for (unsigned int i=0; i<relayInfoArraySize; i++) {
         //  Write 1 or 0 for "on" or "off" into bit field, and shift left into the
         //  appropriate position for that relay.
         unsigned int on_off = 0;
         if (state) {
            on_off = (relayInfoArray[i].closeValue);
         }
         else {
            on_off = (relayInfoArray[i].openValue);
         }
         unsigned int data   = on_off << (relayInfoArray[i].relayBitOffset);

         //  Set the corresponding write-enable bit.
         data |= relayInfoArray[i].writeEnable;

         //  Write to register in the specified slot.
         PhxWriteReg(relayInfoArray[i].regAddr, thctlSlot,
            relayInfoArray[i].segment, data);
      }   // for relayInfoArraySize

    }  // if PHX
}


PhxUtils::TriggerType PhxUtils::whatTrigger(void)
{
    if (isPhoenixSystem())
        return trig_phoenix;
    if(CSC::Services::Dibu::DIBUCardImp::bpTriggerLinesAreStar())
        return trig_d10_star;
    else
        return trig_d10_bus;
}

//__FIX_ME__
// Should get rid of MS_SDU_Slot[2], MsSduWriteReg() and MsSduReadReg()
// Meanwhile, default to first slot in each module
static int MS_SDU_Slot[2] = {0, 0};

using namespace SDU::SEG1::SDU;

void PhxUtils::MsSduWriteReg
    (XDB::REG_ADDR_TYPE regAddr, unsigned int module,unsigned int data)
{
    static int MS_SDU_Seg = 1;
    PhxWriteReg(regAddr,
                MS_SDU_Slot[module],
                MS_SDU_Seg,
                data);
}

signed int PhxUtils::MsSduReadReg
    (XDB::REG_ADDR_TYPE regAddr, unsigned int module)
{
    static int MS_SDU_Seg = 1;
    return PhxReadReg(regAddr,
                MS_SDU_Slot[module],
                MS_SDU_Seg);
}

void PhxUtils::connectMSReference(unsigned int slot)
{
   // Note slot may also be clk50_ref = 21 + mod offset. Below code still works as long as slotByModule < 32
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));

   //Connect slot to GLBSF relay tree
   MsSduWriteReg (I2C_CSR, module, 0x3D0454);

   //NOTE: The 0x6000 keeps the finger board power on
   //      The 0x0048 is the I2C write address for the
   //      reference MUX on the GLBSF
   int MS_I2C_RW_Base = 0x3D006048;

   signed int wrVal = MS_I2C_RW_Base | (slotByModule << 8);

   MsSduWriteReg(I2C_WR, module, wrVal);
}

void PhxUtils::connectMSRelayTree(unsigned int slot, bool tVer)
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

   if (tVer)
      cbit16_wval |= 0x100;  //Close K13 for TVer

   MsSduWriteReg(CBIT000_OUT, module, cbit00_wval | 0xFFFF0000);
   MsSduWriteReg(CBIT016_OUT, module, cbit16_wval | 0xFFFF0000);

   //NOTE: Hard-coded phase detector compare of +1.5V
   //Clear R/W error, OE, Port 1, Speed 6.25MHz
   MsSduWriteReg(SPI_CSR, module, 0x30DD5);

   //Set CS inactive - must be done before/after write to DAC
   MsSduWriteReg (SPI_WR, module, 0x0);

   signed int regBits = int(1.5 / 0.000305176);

   int byte2 = (regBits & 0xFF) << 16;  //Shift lower byte to upper
   int byte1 = (regBits & 0xFF00);      //Get only middle byte
   int byte0 = 0x11;  //lower byte = phase comparator DAC address

   //OR all together along with control bits
   signed int dacBits = 0xF000000 | byte2 | byte1 | byte0;

   //Write DAC value
   MsSduWriteReg(SPI_WR, module, dacBits);

   //Set CS inactive
   MsSduWriteReg(SPI_WR, module, 0x0);
}

void PhxUtils::msLoadboardPower(unsigned int module, bool onOff)
{

   signed int MS_SDU_PwrBits = LBPS_CSR_PWR_EN_5V | LBPS_CSR_PWR_EN_15V | LBPS_CSR_PWR_EN_M15V;
   signed int MS_SDU_PwrWE = LBPS_CSR_PWR_EN_5V_WE | LBPS_CSR_PWR_EN_15V_WE | LBPS_CSR_PWR_EN_M15V_WE;

   if (onOff)
   {
      //Power up MainStreet board via SDU.
      //Enable SDU internal 48V power - this should not be needed after the latest FPGA update.
      MsSduWriteReg(LBPS_CSR, module, LBPS_CSR_PWR_ENA | LBPS_CSR_PWR_ENA_WE);

      Cosmos::MicroSecDelay::wait(1000000); // wait 1S for 48V to come up

      //Enable power supplies
      MsSduWriteReg(LBPS_CSR, module, MS_SDU_PwrBits | MS_SDU_PwrWE);

      //Master enable
      MsSduWriteReg(LB_CSR, module, LB_CSR_PS_EN | LB_CSR_PS_EN_WE);

      Cosmos::MicroSecDelay::wait(100000); // wait 100ms

      //Set up SDU CBITs to connect phase detector.
      MsSduWriteReg(I2C_DIAG, module, 0x2AA);  //Reset DIAG mode
      MsSduWriteReg(I2C_CSR, module, 0x300454);  //Clear errors, set 400KHz operation

      Cosmos::MicroSecDelay::wait(100000); // wait 100ms
   }  //ON
   else
   {
      //Master enable
      MsSduWriteReg(LBPS_CSR, module, LB_CSR_PS_EN_WE);

      MsSduWriteReg(LBPS_CSR, module, MS_SDU_PwrWE);

      Cosmos::MicroSecDelay::wait(1000); // wait 1ms
   }  //OFF
}

void PhxUtils::setupPaddleBoard(unsigned int slot,
                               unsigned long long chanSelect)
{
   LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
   int module;
   int slotByModule(translator.systemSlot2physicalCageSlot(slot, module));

   unsigned int selectBase = 0x3D000000; //RD_RST, START, STOP, WR_SHFT, 2-byte shift
   unsigned int byte0 = 0xE0 | (int(slotByModule / 8) * 2);
   unsigned int byte1 = ((1 << (slotByModule % 8)) << 8);

   unsigned int selectBits = selectBase | byte1 | byte0;
   unsigned int resetBits = selectBase | byte0;

   //NOTE: 0x300000 = clear COL_ERR and NAK_ERR bits
   //      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
   //      0x   400 = 24nS SDA_DLY
   //      0x    50 = select PORT = 1
   //      0x     4 = select SPEED = 400KHz
   unsigned int I2CCSR_INIT = 0x3D0454;

   //printf("PhxUtils::connectTVerChan select bits = 0x%x\n", selectBits);

    MsSduWriteReg(I2C_CSR, module, I2CCSR_INIT);  //Clear errors, select user I2C bus
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS
    
    MsSduWriteReg(I2C_WR, module, selectBits);    //Set up I2C MUX
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS
    
    MsSduWriteReg(I2C_WR, module, 0x3D00FF30);    //Start with all GPIO bits high
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS
    
    MsSduWriteReg(I2C_WR, module, 0x3D00BF30);    //Toggle RST bit low
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS
    
    MsSduWriteReg(I2C_WR, module, 0x3D00FF30);    //Put RST bit back high
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS
    
    MsSduWriteReg(I2C_WR, module, 0x3D00F730);   //Put CS low to start 56 bit transfer
    Cosmos::MicroSecDelay::wait(1000); // wait 1mS

   //Shift out all bits in the stream
   for (int bitCnt = 55; bitCnt >= 0; bitCnt--)
   {
      unsigned long long maskBit = 1ULL << bitCnt;
//      unsigned long long wrBit = chanSelect & maskBit;

      if ((chanSelect & maskBit) != 0ULL)
      {
        MsSduWriteReg(I2C_WR, module, 0x3D00E730); //CLK low, DATA high to close relay
        Cosmos::MicroSecDelay::wait(1000); // wait 1mS
        MsSduWriteReg(I2C_WR, module, 0x3D00F730);  //CLK high to clock data out
        Cosmos::MicroSecDelay::wait(1000); // wait 1mS
//         printf("Setting bit %d ON\n", bitCnt);
      }
      else
      {
        MsSduWriteReg(I2C_WR, module, 0x3D00C730);  //CLK low, DATA low to open relay
        Cosmos::MicroSecDelay::wait(1000); // wait 1mS
        MsSduWriteReg(I2C_WR, module, 0x3D00D730);  //CLK high to clock data out
        Cosmos::MicroSecDelay::wait(1000); // wait 1mS
//         printf("Setting bit %d OFF\n", bitCnt);

      }
   }  //bit loop

   //Set CS/ back to high to latch 56 bit data 
   MsSduWriteReg(I2C_WR, module, 0x3D00FF30);

   MsSduWriteReg(I2C_WR, module, resetBits);    //Clear I2C MUX

}

// Fills in MS_SDU_Slot[], for subsequent use by MsSduWriteReg() and MsSduReadReg()
void PhxUtils::setMSSduSlot (Core::Instrument &inst)
{
	CommonSys::LoadBoard *lbrd(dynamic_cast<CommonSys::LoadBoard*>(&inst));
	if (lbrd)
	{
		int slot = lbrd->getHwInterface().getProvider().getSlotId();
		LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
		int module;
		translator.systemSlot2physicalCageSlot(slot, module);
		MS_SDU_Slot[module] = slot;
    }
}

Core::Instrument *PhxUtils::getMainStreet (int module)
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

int PhxUtils::fingerDashNum = 0;

// Step 1 of phasing out duplicate code is replacing the implementation of
// this function with a call to the function in DiagSupportLib that has the
// one remaining real implementation.
// Step 2 would be to eliminate this altogether, and revise the diag code to
// call DiagSupportAPI directly.
bool PhxUtils::rightFingerBoard (Core::Instrument *inst, int slot, std::string fbName)
{
	return LTXC::DCVAPI::DiagSupportAPI::rightFingerBoard(inst, slot, fbName);
}

void PhxUtils::DmdBus_waitMicroSecDly(int slot, int waitMicroSec)
{
	LTXC::Core::TesterBus::InstrumentTable &iTbl(LTXC::Core::TesterBus::InstrumentTable::getInstrumentTable());
	LTXC::Core::Instrument *inst(iTbl.getInstrument(slot));
	LTXC::Core::HWContext    &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext()); 
	if (inst)
	{
		hwc.getRegister().setRegisterBus(inst->getBus().getRegisterBus("DmdBus"));
		hwc.usDelay().wait(hwc.getRegister().getTag(waitMicroSec).get()); 
	}
}

void PhxUtils::DmdBus_waitMilliSecDly(int slot, double waitMilliSec)
{

	DmdBus_waitMicroSecDly(slot, (int)(waitMilliSec * 1.0e3));
}

void PhxUtils::DmdBus_waitSecDly(int slot, double waitSec)
{
	DmdBus_waitMicroSecDly(slot, (int)(waitSec * 1.0e6));
}
