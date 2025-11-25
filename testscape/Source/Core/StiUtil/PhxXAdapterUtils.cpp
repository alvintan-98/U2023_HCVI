//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
// Workfile: PhxXAdapterUtils.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2011 LTX-Credence
//

// This header file should be first, to detect unwanted dependencies on
// other header files.
#include "PhxXAdapterUtils.h"

#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/ThreadInfo.h"
#include "registers/PHX_XADAPTER.h"     // Phoenix adapter card registers
#include "registers/THCTL.h"            // THCTL Cal bus relay reg's
#include "testerbus/manager/TesterBusIf.h"
#include "manager/InstrumentTable.h"
#include "registers/CPINX_ONLY.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include <map>

using namespace LTXC;  // All runtime internal code should be in the LTXC namespace.

//#define DEBUG_PRINT (1)
#undef DEBUG_PRINT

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

namespace {
    std::map<unsigned int, unsigned int> XCAL_CSR_Map;

    bool hasXcalcsrValueChanged(const unsigned int slot, const unsigned int mask, const unsigned int data)
    {
        bool change = false;
        using namespace PHX_XADAPTER::SEG1::CPIX;
        std::map<unsigned int, unsigned int>::iterator XCAL_CSR_MapIter = XCAL_CSR_Map.find(slot);
        if (XCAL_CSR_MapIter != XCAL_CSR_Map.end()) {
            unsigned int cachedData = XCAL_CSR_MapIter->second;
            if (mask & XCAL_CSR_ABUS_WE) {
                if ((cachedData & XCAL_CSR_ABUS) != (data & XCAL_CSR_ABUS)) {
                    cachedData &= ~XCAL_CSR_ABUS;
                    cachedData |= (data & XCAL_CSR_ABUS);
                    change = true;
                }
            }
            if (mask & XCAL_CSR_G_WE) {
                if ((cachedData & XCAL_CSR_G) != (data & XCAL_CSR_G)) {
                    cachedData &= ~XCAL_CSR_G;
                    cachedData |= (data & XCAL_CSR_G);
                    change = true;
                }
            }
            if (mask & XCAL_CSR_LS_WE) {
                if ((cachedData & XCAL_CSR_LS) != (data & XCAL_CSR_LS)) {
                    cachedData &= ~XCAL_CSR_LS;
                    cachedData |= (data & XCAL_CSR_LS);
                    change = true;
                }
            }
            if (mask & XCAL_CSR_HS_WE) {
                if ((cachedData & XCAL_CSR_HS) != (data & XCAL_CSR_HS)) {
                    cachedData &= ~XCAL_CSR_HS;
                    cachedData |= (data & XCAL_CSR_HS);
                    change = true;
                }
            }
            if (mask & XCAL_CSR_LF_WE) {
                if ((cachedData & XCAL_CSR_LF) != (data & XCAL_CSR_LF)) {
                    cachedData &= ~XCAL_CSR_LF;
                    cachedData |= (data & XCAL_CSR_LF);
                    change = true;
                }
            }
            if (mask & XCAL_CSR_HF_WE) {
                if ((cachedData & XCAL_CSR_HF) != (data & XCAL_CSR_HF)) {
                    cachedData &= ~XCAL_CSR_HF;
                    cachedData |= (data & XCAL_CSR_HF);
                    change = true;
                }
            }
            if (change) { // Update the map with new value
                XCAL_CSR_MapIter->second = cachedData;
            }
        }
        else {
            // Add new value as initial value
            XCAL_CSR_Map.insert(std::pair<unsigned int, unsigned int>(slot, (data & mask)));
            change = true;
        }
        return change;
    }
};

//------------------------------------------------------------------------------

// In addition to register address, these read/write function overloads
// require slot number and bus segment as input arguments, and therefore are
// suitable for accessing registers in any Phoenix native board, for any bus
// segment.
void PhxXAdapterUtils::PhxWriteReg(unsigned int uiAddr,
      unsigned int slot,
      unsigned int segment,
      unsigned int data)
{
   // Convert DMD slot # (one based) to Testerbus slot number (zero based).
   // The backplane (UTL slot 0) is an exception to the rule.

   XDB::REG_ADDR_TYPE regAddr = uiAddr;

#if defined(DEBUG_PRINT)
   std::string regName = "??";
   std::cout << "PhxWriteReg (slot,seg,regaddr,regname,data) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      ", 0x" << std::hex << data <<
      std::endl;
#endif

   using namespace Core;
   Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
   if (instr) {
	   RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
	   HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
	   Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
	   reg.setRegisterBus( regBus );
	   reg.write(regAddr, data);
   }
   else {
	   std::stringstream detail;
	   detail<<"Slot="<<slot;
	   COSMOS_THROW(Cosmos::RuntimeError, 
					"testscape:PhxXUtils:PhxWriteReg instrument does not exist.", detail.str());
   }
}

unsigned int PhxXAdapterUtils::PhxReadReg(unsigned int uiAddr,
      unsigned int slot,
      unsigned int segment)
{
    XDB::REG_ADDR_TYPE regAddr = uiAddr;
    unsigned int retVal = 0;

#if defined(DEBUG_PRINT)
    std::string regName = "??";
    std::cout << "PhxReadReg (slot,seg,regaddr,regname) " <<
      std::dec << slot << ", " << segment <<
      ", 0x" << std::hex << regAddr << " " << regName <<
      std::endl;
#endif

    using namespace Core;
    Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
    if (instr) {
 	    RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
 	    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
 	    Register  &reg(hwc.getRegister()); // Get register which could be a capture buffer.
 	    reg.setRegisterBus(regBus);
	    retVal = reg.read(regAddr);
    }
    else
    {
        std::stringstream detail;
        detail<<"Slot="<<slot;
        COSMOS_THROW(Cosmos::RuntimeError,
 		             "testscape:PhxXUtils:PhxReadReg instrument does not exist.", detail.str());
    }
    return retVal;
}


bool PhxXAdapterUtils::isPhoenixSystem (void)
{
    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());

    return testerType == "PHX";
}

// Open or close the cal bus relays on the Phoenix adapter card, if present.
//      slot :  DMD instrument slot number
//      state:  true==closed, false==open
void PhxXAdapterUtils::controlXAdapterCalRelays(unsigned int slot, bool state)
{
    using namespace PHX_XADAPTER::SEG1::CPIX;
    using namespace CPINX_ONLY::SEG0::CPIN;
    const unsigned int seg0 = 0;
    const unsigned int seg1 = 1;

    if (isPhoenixSystem()) {
        // If running on a Phoenix tester, we must also open or close the
        // relays on the X adapter card.  The CPIx FPGA provides individual
        // control for each relay, but here, it is sufficient to control all 5
        // relays in parallel.  Note that the adapter card has a guard trace
        // and relay, while most of the legacy X instruments do not.
        unsigned int WE_mask = (
            XCAL_CSR_G_WE |
            XCAL_CSR_LS_WE |
            XCAL_CSR_HS_WE |
            XCAL_CSR_LF_WE |
            XCAL_CSR_HF_WE
        );
        // Thes following 5 bits represent the "closed" (connected) state for
        // each relay.
        unsigned int data = (
            XCAL_CSR_G |
            XCAL_CSR_LS |
            XCAL_CSR_HS |
            XCAL_CSR_LF |
            XCAL_CSR_HF
        );

        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            //std::cout << "Name: " << name.getName() << std::endl;
            if(name.getName() == "CPInx") {
                WE_mask = (
                    CALBUS_G_WE |
                    CALBUS_LS_WE |
                    CALBUS_HS_WE |
                    CALBUS_LF_WE |
                    CALBUS_HF_WE
                );

                data = (
                    CALBUS_G |
                    CALBUS_LS |
                    CALBUS_HS |
                    CALBUS_LF |
                    CALBUS_HF
                );
            }
            if (state == false) {
                data = 0;
            }
            if(name.getName() != "CPInx") { // CPIx
                PhxXAdapterUtils::PhxWriteReg(XCAL_CSR, slot, seg1, (WE_mask | data));
                if (hasXcalcsrValueChanged(slot, WE_mask, data)) { // Post delay only if change is made to Xcalcsr
                    // Post a relayWait condition into the HWContext. (SPR155102)
                    // Relays switching time is 0.3 ms;
                    // Recommended adding additional 2 msec wait to insure discharge
                    // so total delay is 2.3 ms
                    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                    Core::Register &reg(hwc.getRegister());
                    hwc.usDelay() |= reg.getTag(2300).get();        // Use a 2.3 ms delay
                }
            }
            else { //CPInx
                PhxXAdapterUtils::PhxWriteReg(CALBUS, slot, seg0, (WE_mask | data));
            }
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "testscape:PhxXUtils:controlXAdapterCalRelays instrument does not exist.", detail.str());
        }
    }
}

// This overload of controlXAdapterCalRelays() allows individual control of
// each relay, for those instruments which might require that.  All relay 5
// states must be specified; there is no "don't care" state.
// For all bool arguments:
//              true  == close the relay / switch
//              false == open the relay / switch
void PhxXAdapterUtils::controlXAdapterCalRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi   // There is no guard_low on Phoenix cal bus
      )
{
    using namespace PHX_XADAPTER::SEG1::CPIX;
    using namespace CPINX_ONLY::SEG0::CPIN;
    const unsigned int seg0 = 0;
    const unsigned int seg1 = 1;

    // determine tester type
    // must be called only after board inventory in UTLDriverManager::bootTP()
    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the
        // relays on the X adapter card.  Note that the adapter card has a
        // guard trace and relay, while most of the legacy X series instruments
        // do not.
        unsigned int WE_mask = (
            XCAL_CSR_G_WE |
            XCAL_CSR_LS_WE |
            XCAL_CSR_HS_WE |
            XCAL_CSR_LF_WE |
            XCAL_CSR_HF_WE
        );
        // Thes following 5 bits represent the "closed" (connected) state for
        // each relay.  The "!!" expression ensures that the resulting
        // boolean value is either zero (0) or one (1).  If this seems puzzling,
        // please read http://www.cplusplus.com/forum/beginner/4844/
        unsigned int data = (
            (!! guard_hi)  << XCAL_CSR_G_OFFSET |
            (!! sense_low) << XCAL_CSR_LS_OFFSET |
            (!! sense_hi)  << XCAL_CSR_HS_OFFSET |
            (!! force_low) << XCAL_CSR_LF_OFFSET |
            (!! force_hi)  << XCAL_CSR_HF_OFFSET
        );

        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            //std::cout << "Name: " << name.getName() << std::endl;
            if(name.getName() == "CPInx") {
                WE_mask = (
                    CALBUS_G_WE |
                    CALBUS_LS_WE |
                    CALBUS_HS_WE |
                    CALBUS_LF_WE |
                    CALBUS_HF_WE
                );

                data = (
                    (!! guard_hi)  << CALBUS_G_OFFSET |
                    (!! sense_low) << CALBUS_LS_OFFSET |
                    (!! sense_hi)  << CALBUS_HS_OFFSET |
                    (!! force_low) << CALBUS_LF_OFFSET |
                    (!! force_hi)  << CALBUS_HF_OFFSET
                );
            }
            if(name.getName() != "CPInx") { // CPIx
                PhxXAdapterUtils::PhxWriteReg(XCAL_CSR, slot, seg1, (WE_mask | data));
                if (hasXcalcsrValueChanged(slot, WE_mask, data)) { // Post delay only if change is made to Xcalcsr
                    // Post a relayWait condition into the HWContext. (SPR155102)
                    // Relays switching time is 0.3 ms;
                    // Recommended adding additional 2 msec wait to insure discharge
                    // so total delay is 2.3 ms
                    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                    Core::Register &reg(hwc.getRegister());
                    hwc.usDelay() |= reg.getTag(2300).get();        // Use a 2.3 ms delay
                }
            }
            else { //CPInx
                PhxXAdapterUtils::PhxWriteReg(CALBUS, slot, seg0, (WE_mask | data));
            }
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "testscape:PhxXUtils:controlXAdapterCalRelays instrument does not exist.", detail.str());
        }
    }
}

void PhxXAdapterUtils::controlXAdapterAbusRelays(unsigned int slot,
      bool analog_1,
      bool analog_2,
      bool analog_3,
      bool analog_4)
{
    using namespace PHX_XADAPTER::SEG1::CPIX;
    using namespace CPINX_ONLY::SEG0::CPIN;
    const unsigned int seg0 = 0;
    const unsigned int seg1 = 1;

    // determine tester type -- We do not want to talk to X Adapter registers
    // unless running on PHX hardware.
    // This must be called only after board inventory in
    // UTLDriverManager::bootTP()
    std::string const
    &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    if (testerType == "PHX") {
        // If running on a Phoenix tester, we must also open or close the
        // relays on the X adapter card.  Note that the adapter card has a
        // guard trace and relay, while most of the legacy X series instruments
        // do not.
        using namespace Core;
        Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
        if(instr) {
            InstrumentBusSM &name(instr->getBus());
            if(name.getName() != "CPInx") {
                const unsigned int WE_mask = (
                    XCAL_CSR_ABUS_WE 
                );
                // Thes following 5 bits represent the "closed" (connected) state for
                // each relay.  The "!!" expression ensures that the resulting
                // boolean value is either zero (0) or one (1).  If this seems puzzling,
                // please read http://www.cplusplus.com/forum/beginner/4844/
                unsigned int data = (
                    (!! analog_1)  << (XCAL_CSR_ABUS_OFFSET + 0) |
                    (!! analog_2)  << (XCAL_CSR_ABUS_OFFSET + 1) |
                    (!! analog_3)  << (XCAL_CSR_ABUS_OFFSET + 2) |
                    (!! analog_4)  << (XCAL_CSR_ABUS_OFFSET + 3)
                );

                PhxXAdapterUtils::PhxWriteReg(XCAL_CSR, slot, seg1, (WE_mask | data));

                if (hasXcalcsrValueChanged(slot, WE_mask, data)) { // Post delay only if change is made to Xcalcsr
                    // Post a relayWait condition into the HWContext. (SPR155102)
                    // Relays switching time is 0.3 ms;
                    // Recommended adding additional 2 msec wait to insure discharge
                    // so total delay is 2.3 ms
                    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
                    Core::Register &reg(hwc.getRegister());
                    hwc.usDelay() |= reg.getTag(2300).get();        // Use a 2.3 ms delay
                }
            }
        }
        else {
            std::stringstream detail;
            detail<<"Slot="<<slot;
            COSMOS_THROW(Cosmos::RuntimeError,
                         "testscape:PhxXUtils:controlXAdapterAbusRelays instrument does not exist.", detail.str());
        }
    }
}


// Find the associated THCTL slot for the given instrument slot.
static unsigned int getThctlSlotForSlot(unsigned int slot)
{
      // handle multiple IMA crates (1 IMA crate = 32 logical slots),
      // thctl is always in Slot30 within the IMA crate
      // The following formula will always yield a thctlSlot = 30 or 62, etc.
      unsigned int thctlSlot = (slot / 32) * 32 + 30; // TesterBus zero-based slot numbering
      return thctlSlot;
}

// Open or close the DVM to cal bus relays on the THCTL card.
// This overload opens all (or closes all) DVM relays with one call.  It is
// implemented via a call to another overload that offers individual relay
// controls.
//      slot :  DMD instrument slot number (this implies THCTL in the same cage)
//      state:  true==closed, false==open
void PhxXAdapterUtils::controlDVMRelays(unsigned int slot, bool state)
{
    using namespace THCTL::SEG2::THC;

    PhxXAdapterUtils::controlDVMRelays(slot,
      state, state, state, state, state);

}


// Open or close the DVM to cal bus relays on the THCTL card.
// This overload of controlDVMRelays() allows individual control of each
// relay, for those instruments which require this.  All relay 5 states must
// be specified; there is no "don't care" state.
//      slot :  X-series instrument slot number (this implies THCTL in the same cage)
// For all bool arguments:
//              true  == close the relay / switch
//              false == open the relay / switch
void PhxXAdapterUtils::controlDVMRelays(unsigned int slot,
      bool force_hi,
      bool sense_hi,
      bool force_low,
      bool sense_low,
      bool guard_hi   // There is no guard_low on Phoenix cal bus
      )
{
    using namespace THCTL::SEG2::THC;

    // Definitions for DMM related relays on the THCTL board.
    static  const relayInfoType relayInfoArray[] = {
       { "R_BHG_DHG",   2, TH_DC_DMM, TH_DC_DMM_R_BHG_DHG_WE, TH_DC_DMM_R_BHG_DHG_OFFSET, 1, 0 },
       { "R_BLF_DLF",   2, TH_DC_DMM, TH_DC_DMM_R_BLF_DLF_WE, TH_DC_DMM_R_BLF_DLF_OFFSET, 1, 0 },
       { "R_BHF_DHF",   2, TH_DC_DMM, TH_DC_DMM_R_BHF_DHF_WE, TH_DC_DMM_R_BHF_DHF_OFFSET, 1, 0 },
       { "O_BLS_DLS_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLS_DLS_WE, TH_DC_DMM_O_BLS_DLS_OFFSET, 1, 0 },
       { "O_BHS_DHS_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHS_DHS_WE, TH_DC_DMM_O_BHS_DHS_OFFSET, 1, 0 },
    // { "O_BLF_DLF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLF_DLF_WE, TH_DC_DMM_O_BLF_DLF_OFFSET, 1, 0 },
    // { "O_BHF_DHF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHF_DHF_WE, TH_DC_DMM_O_BHF_DHF_OFFSET, 1, 0 },
    // { "O_BLS_DLF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BLS_DLF_WE, TH_DC_DMM_O_BLS_DLF_OFFSET, 1, 0 },
    // { "O_BHS_DHF_N", 2, TH_DC_DMM, TH_DC_DMM_O_BHS_DHF_WE, TH_DC_DMM_O_BHS_DHF_OFFSET, 1, 0 },
    // { "R_BHF_DHI",   2, TH_DC_DMM, TH_DC_DMM_R_BHF_DHI_WE, TH_DC_DMM_R_BHF_DHI_OFFSET, 1, 0 },
    };
    static  const unsigned int relayInfoArraySize = sizeof(relayInfoArray) / sizeof(relayInfoArray[0]);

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
        // most of the legacy X-series instruments do not.  Here, we control
        // the guard relay anyway.
        // 2.  The phoenix cal bus offers a choice of relays or opto-FETs for
        // the Force High and Force Low lines.  For now, we control only the
        // relays.  TODO:  offer the caller a choice of relays or opto-FET's.

      unsigned int thctlSlot = getThctlSlotForSlot(slot);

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

      // Post a relayWait condition into the HWContext. (SPR155102)
      // Relays switching time is 0.5 ms;
      // Recommended adding additional 2 msec wait to insure discharge
      // so total delay is 2.5 ms
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      hwc.usDelay() |= reg.getTag(2500).get();		// Use a 2.5 ms delay
    }  // if PHX
}

void PhxXAdapterUtils::controlSync(unsigned int slot, unsigned int line, bool receive, bool enable)
{
    if(line > 7)
        return; 

    if(PhxXAdapterUtils::isPhoenixSystem()) {

        // XSYNCEN
        // BIT FIELD R/W RESET DESCRIPTION
        // --------- --- ----- ---------------------------------------
        // [31]      WE  0     S8_WE: 
        // [30:28]   RW  0     S8: SYN8 Select (See SYN1 for codeing)
        // [27]      WE  0     S7_WE: 
        // [26:24]   RW  0     S7: SYN7 Select (See SYN1 for codeing)
        // [23]      WE  0     S6_WE: 
        // [22:20]   RW  0     S6: SYN6 Select (See SYN1 for codeing) 
        // [19]      WE  0     S5_WE: 
        // [18:16]   RW  0     S5: SYN5 Select (See SYN1 for codeing)
        // [15]      WE  0     S4_WE: 
        // [14:12]   RW  0     S4: SYN4 Select (See SYN1 for codeing)
        // [11]      WE  0     S3_WE: 
        // [10:8]    RW  0     S3: SYN3 Select (See SYN1 for codeing)
        // [7]       WE  0     S2_WE: 
        // [6:4]     RW  0     S2: SYN2 Select (See SYN1 for codeing)
        // [3]       WE  0     S1_WE: 
        // [2:0]     RW  0     S1: SYN1 Select
        //                     0,1,6,7: Both directions TX and RX for SYN1 is off
        //                     2: SYN1 trigger to x-instrument is enabled (RX) normal mode
        //                     3: SYN1 trigger from x-instrument is enabled (TX) normal mode
        //                     4: Future version only: SYN1 trigger to x-instrument is enabled (RX) use BASEV (async)
        //                     5: SYN1 trigger from x-instrument is enabled (TX) use BASEV (async)
        //
        using namespace PHX_XADAPTER::SEG1::CPIX;
        const unsigned int seg1 = 1;
        int wdata(0);
        if (enable) {
            if (receive) wdata = 2;
            else         wdata = 3;
        }
        wdata |= XSYNCEN_S1_WE;
        wdata <<= (line<<2); // Shift to correct position.
        PhxXAdapterUtils::PhxWriteReg(XSYNCEN, slot, seg1, wdata);
#if 0
        std::cout<<"PhxXAdapterUtils::controlSync:"
                 <<" slot:"<<slot<<", line:"<<line<<", receive:"<<receive<<", enable:"<<enable
                 <<", wdata: 0x"<<std::hex<<wdata<<std::dec<<std::endl;
#endif
    }
}

void PhxXAdapterUtils::generateEvant( unsigned int slot,unsigned int wdata)
{
	 if(PhxXAdapterUtils::isPhoenixSystem()) {
		using namespace PHX_XADAPTER::SEG1::CPIX;
        const unsigned int seg1 = 1;
        PhxXAdapterUtils::PhxWriteReg(EVGEN, slot, seg1, 0x10000 | wdata);
	 }
}
