 /*************************************************************************
 * (c) Copyright 2018-2019, Cohu, Inc.                                     *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu.                   *
 *   All Rights Reserved.                                                  *
 *************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_DiagUtil.cpp
//
// Purpose: Utility functions for use by PRISM diags.
//
// History:
//          10/05/2018 Sukhjot Bassi  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "PRISM_DiagUtil.h"
#include "testerbus/manager/TesterBusIf.h"           // for getThreadInfo()
#include "testerbus/manager/ThreadInfo.h"            // for getHWContext()
#include "testerbus/manager/InstrumentTable.h"       // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "instrument_generic/generic/Instrument.h"   // for LTXC::Core::Resource
#include "testerbus/resource/SegmentRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "dev/PinGroupFilter.h"
#include "dev/PinSupport.h"                // for utl_IPinML, etc.
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"              // PRISM registers
#include "support_lib/prism/config/prismChannelIter.h"
#include "support_lib/prism/config/prismConfigSupport.h"
#include "DcvPmu.h"
#include "libdiags/phx_DcvUtil/phx_thctl.h"                       // for systemThctl
#include "UDSDiagSupport.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "DCVDatalog/genericDlog.h"
#include <iomanip>
#include <string>
#include "system/diag/SYSTEMDiag.h"          // UTL_SYSTEMDIAG


//#define PRISM_DEBUG
#ifdef PRISM_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

namespace {

    // This value represents the largest of the switch settling delays on PRISM.
    // unsigned settlingDelay = 1000;  // usec

}

using namespace LTXC;
using namespace LTXC::PHX_PRISM;
using namespace UTL;
using namespace DCVAPI;
using namespace std;

// Globally visible string names for various enums in the header file.
char const *PRISMDcvUtil::connectNames[] = { "SE+", "SE-", "diff" };
char const *PRISMDcvUtil::termNames[] = { "HiZ", "LoZ", "termPlus", "termMinus" };
char const *PRISMDcvUtil::connectPathNames[] = { "awgLoop", "digLoop", "fullLoop" };
char const *PRISMDcvUtil::awgVcmNames[] = { "awgVcmDisconnect", "awgVcmConnectBoth", "awgVcmDacOnly", "awgVcmMBOnly" };
char const *PRISMDcvUtil::digVcmNames[] = { "digVcmDisconnect", "digVcmConnect", "digVcmDacOnly", "digVcmTermBalOnly" };
char const *PRISMDcvUtil::ddsRangeNames[] = { "bypass", "-6dB", "-20dB", "ddsDisconnect" };
char const *PRISMDcvUtil::digRangeNames[] = { "gain1 ", "gain2 ", "gain5 ", "gain10" };

namespace {

// Struct to save/restore the state of the GPIO register for each PRISM slot.
// Key is slot, second is register data.
std::map<int, unsigned> previousGpioState;

}

// Put the cal bus in "safe state:"  CAL_REL hi and low relays closed, and
// shorted to ground via GPIO3, 4, and 5.
void PRISMDcvUtil::safeState(int slot)
{
    using namespace LTXC::PHX_PRISM;
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (!instr) {
        std::ostringstream msg;
        msg << "Instrument object not found for slot " << slot;
        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
    }
    // GPIO is a "bus" register on segment 1.
    reg.setRegisterBus( instr->getRegisterBusByIndex(1)  );

    unsigned state  = PRISMDcvUtil::GPIO_DISCONNECT;
    state |= PRISMDcvUtil::KLF_PLF_CONNECT |   // GPIO3
             PRISMDcvUtil::KLF_PHF_CONNECT |   // GPIO4
             PRISMDcvUtil::KLF_GND_CONNECT ;   // GPIO5
    reg.write(LTXC::PHX_PRISM::SEG1::CPIN::GPIO, state);
    {
        stringstream buff;
        buff << "Slot" << slot;
        Core::Resource rsrc(buff.str());
        for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
            reg.setResource(*sItr);
            reg.write(CAL_REL,
                    (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                    (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
        };
    }

    hwc.usDelay().wait(reg.getTag(settleTime).get());
}

void PRISMDcvUtil::safeState(const utl_IPinML& iPins)
{
    Core::Resource  rsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        safeState(slot);
    }
}

// Establish a path from cal bus high-force to GND on the PRISM board.
void PRISMDcvUtil::shortHfToLf(int slot)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays are per-board resources.
    {
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!instr) {
            std::ostringstream msg;
            msg << "Instrument object not found for slot " << slot;
            COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
        }
        // GPIO is a "bus" register on segment 1.
        reg.setRegisterBus( instr->getRegisterBusByIndex(1)  );

        // Read and save previous GPIO relay status (without the WE bits).
        previousGpioState[slot] = reg.read(LTXC::PHX_PRISM::SEG1::CPIN::GPIO);
    };

    // THCTL output glitches when changing to FI mode.  Provide a path to
    // ground to avoid glitching the MEMS switches.
    unsigned state  = PRISMDcvUtil::GPIO_DISCONNECT;
    //                        GPIO2                          GPIO3
    state |= PRISMDcvUtil::KHF_PLF_CONNECT | PRISMDcvUtil::KLF_PLF_CONNECT |
        //                GPIO5                          GPIO1
        PRISMDcvUtil::KLF_GND_CONNECT | PRISMDcvUtil::KHF_PHF_CONNECT ;
    //PRISMDcvUtil::connectCalBusToBackplane(iPins, LTXC::PHX_PRISM::SEG1::CPIN::GPIO, state);
    reg.write(LTXC::PHX_PRISM::SEG1::CPIN::GPIO, state);
    hwc.usDelay().wait(reg.getTag(settleTime).get());
}

void PRISMDcvUtil::shortHfToLf(const utl_IPinML& iPins)
{
    Core::Resource  rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        shortHfToLf(slot);
    }
}

// Open the path from cal bus high-force to GND on the PRISM board.  Because
// it restores the previous state of GPIO, this will work properly only after
// a call to shortHfToLf().
void PRISMDcvUtil::openHfToLf(int slot)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays are per-board resources.
    {
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        if (!instr) {
            std::ostringstream msg;
            msg << "Instrument object not found for slot " << slot;
            COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
        }
        // GPIO is a "bus" register on segment 1.
        reg.setRegisterBus( instr->getRegisterBusByIndex(1)  );

        // Restore previous GPIO relay status (OR all 5 WE bits).
        unsigned data = previousGpioState[slot] | PRISMDcvUtil::GPIO_DISCONNECT;
        reg.write(LTXC::PHX_PRISM::SEG1::CPIN::GPIO, data);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    };  // for slotItr

}

void PRISMDcvUtil::openHfToLf(const utl_IPinML& iPins)
{
    Core::Resource  rsrc(iPins.GetFilteredTesterBusResource());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        openHfToLf(slot);
    }
}

// Close the per-channel PRISM cal relays (high and low).
void PRISMDcvUtil::closeCalRel(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PRISM;
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        reg.write(CAL_REL,
                (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) |
                (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI));
    };
    hwc.usDelay().wait(reg.getTag(settleTime).get());
}

// Open the per-channel PRISM cal relays (high and low).
void PRISMDcvUtil::openCalRel(const utl_IPinML& iPins)
{
    using namespace LTXC::PHX_PRISM;
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        reg.write(CAL_REL,
                (CAL_REL_CAL_LO_WE | 0) |
                (CAL_REL_CAL_HI_WE | 0));
    };
    hwc.usDelay().wait(reg.getTag(settleTime).get());
}


// ---------------------------------------------------------------------------

// This version of DLog() takes a utl_IPinML plus an array of values as input, instead of a single value.
// Cpk analysis requires that all measurements were made under the same test conditions,
// because the same same limits and the same testID will be applied to all pins.
// Converts utl_IPinML to slot, channel and calls GenericDlog::DLog().
//
// See the header file for detailed comments.
bool PRISMDcvUtil::DLog(
                        int                   testINumber,
                        const utl_IPinML      &pins,
                        UTL::FloatS1D         value,
                        double                expected,
                        double                loLimit,
                        double                hiLimit,
                        DCV::DLOG_SCALE_ENUM  displayScaling,
                        DCV::DLOG_UNIT_ENUM   baseUnit,
                        const char*           comment,
                        int                   numDigits,
                        DCV::STDF_RATIO_ENUM  stdfRatio
                        )
{
    bool retval = true;
    unsigned numValues = value.GetSize();
    int chan;

    // Iterates through the pin list and the value array in parallel.
    // Stops at end of pin list.
    // If the value array is too short, the remaining pins fail. (No error message).
    // Note from Ben:
    // utl_IRFloatS1DIter does not work when the sizes of the two lists are not equal.
    //
    utl_IPinMLIter pinItr = pins.Begin();
    for (unsigned n = 0; !pinItr.End(); ++n, ++pinItr) {
        int slot = (*pinItr).GetBoardSlot();
        LTXC::Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
        chan = PrismConfigSupport::getDspRelChannelId(rsrc.getFirstResourceItem()) + 1;

        double dlogValue;
        if ((n >= numValues) || (value == UTL::UTL_VOID) || (value[n] == UTL::UTL_VOID_VALUE)) {
            // NAN (not a number) forces a dlog failure
            dlogValue = std::numeric_limits<double>::quiet_NaN();
        } else {
            dlogValue = value[n];
        }

        retval &= DCV::GenericDlog::DLog(
                                         testINumber,
                                         slot,
                                         chan,
                                         dlogValue,
                                         expected,
                                         loLimit,
                                         hiLimit,
                                         displayScaling,
                                         baseUnit,
                                         comment,
                                         numDigits,
                                         stdfRatio );

        // Disable auto-increment for subsequent pins.
        // The increment (if any) has already occurred, on the first loop iteration.
        testINumber = TR_NO_INT;
    }  // for n

    return retval;
}

// ---------------------------------------------------------------------------

void PRISMDcvUtil::getSrcDigPins(const utl_IPinML &iPins, PinML &srcPins, PinML &digPins)
{
    int srcArr[8] = {0,4,16,20,32,36,48,52};
    int digArr[8] = {8,12,24,28,40,44,56,60};
    std::vector<int> pinsSrc;
    std::vector<int> pinsDig;
    for(int i = 0; i <= 7; i++)
    {
        pinsSrc.push_back(srcArr[i]);
        pinsDig.push_back(digArr[i]);
    }

    PinGroupFilter filtGrpSrc(iPins, pinsSrc);
    PinGroupFilter filtGrpDig(iPins, pinsDig);

    utl_IPinML srciPins(filtGrpSrc.PinMLGroup());
    utl_IPinML digiPins(filtGrpDig.PinMLGroup());

    srcPins = UTL_GetPinMLFromPgid(srciPins.GetPgid());
    digPins = UTL_GetPinMLFromPgid(digiPins.GetPgid());
}

// ---------------------------------------------------------------------------

void PRISMDcvUtil::getSrcDigPins(const utl_IPinML &iPins, connectType conn, pinType pinType, PinML &srcPins, PinML &digPins)
{
    // For SE+, choose the AP pin.  For SE-, choose the AN pin.  For diff,
    // choose AP and AN.  We do not need the BP or BN pin for diags, except
    // in DUT IO Chk.
    std::array<int,8> srcArrSePlus;
    std::array<int,8> digArrSePlus;
    std::array<int,8> srcArrSeMinus;
    std::array<int,8> digArrSeMinus;
    if (pinType == aPins)
    {
        srcArrSePlus  = {0, 4,16,20,32,36,48,52};
        digArrSePlus  = {8,12,24,28,40,44,56,60};
        srcArrSeMinus = {1, 5,17,21,33,37,49,53};
        digArrSeMinus = {9,13,25,29,41,45,57,61};
    }
    else // B Pins
    {
        srcArrSePlus  = {2,6,18,22,34,38,50,54};
        digArrSePlus  = {10,14,26,30,42,46,58,62};
        srcArrSeMinus = {3,7,19,23,35,39,51,55};
        digArrSeMinus = {11,15,27,31,43,47,59,63};
    }

    std::vector<int> pinsSrc;
    std::vector<int> pinsDig;
    for(int i = 0; i <= 7; ++i)
    {
        switch (conn) {
            case differential:
                pinsSrc.push_back(srcArrSeMinus[i]);
                pinsDig.push_back(digArrSeMinus[i]);
                // no break, fall thru
            case sePlus:
                pinsSrc.push_back(srcArrSePlus[i]);
                pinsDig.push_back(digArrSePlus[i]);
                break;
            case seMinus:
                pinsSrc.push_back(srcArrSeMinus[i]);
                pinsDig.push_back(digArrSeMinus[i]);
                break;
        }
    }

    PinGroupFilter filtGrpSrc(iPins, pinsSrc);
    PinGroupFilter filtGrpDig(iPins, pinsDig);

    utl_IPinML srciPins(filtGrpSrc.PinMLGroup());
    utl_IPinML digiPins(filtGrpDig.PinMLGroup());

    srcPins = UTL_GetPinMLFromPgid(srciPins.GetPgid());
    digPins = UTL_GetPinMLFromPgid(digiPins.GetPgid());
}

// ---------------------------------------------------------------------------

bool PRISMDcvUtil::connectCalBusToBackplane(const utl_IPinML &iPins, unsigned int regAddr, unsigned int state)
{
    // Iterate through each board represented in the pin list.
    // Translate utl_IPinML to Core::Resource
    const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
    PRISMDcvUtil::connectCalBusToBackplane(groupRsrc, regAddr, state);

    return true;
}

// ---------------------------------------------------------------------------

bool PRISMDcvUtil::connectCalBusToBackplane(LTXC::Core::Resource const &groupRsrc, unsigned int regAddr, unsigned int state)
{

    // Define HWContext and register once, before writing to registers.
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());

    // Loop through all selected boards.
    // This iterator selects one pin per board from the pin (resource) list.
    // That's appropriate, because the cal bus relays, are per-board resources.
    for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr)
    {
        int slot = slotItr.getSlotId();
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
        // This is a "bus" register on segment 0.  Set "reg" to use the segment 0 bus.
        if (regAddr == LTXC::PHX_PRISM::SEG0::CPIN::CALBUS)
            reg.setRegisterBus( instr->getRegisterBusByIndex(/*segNum*/0)  );
        else
            reg.setRegisterBus( instr->getRegisterBusByIndex(/*segNum*/1)  );

        // The passed in value is the exact value written to the register.
        reg.write(regAddr, state);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    };  // for slotItr

    return true;
}


// ---------------------------------------------------------------------------

// Given a PRISM instrument slot, return the slot number of the associated
// THCTL or VTREF board.
int PRISMDcvUtil::getThctlSlot(int slot)
{
    if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP") {
        if (slot > 31)
            return 63;
        else
            return 31;
    }
    else {
        // Since this is PRISM code, VTAP or DMDx are the only possibilities.
        // THCTL for IMA0 is in slot 30, for IMA1 it is in slot 62.
        if (slot > 30)
            return 62;
        else
            return 30;
    }
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::disconnectAll(utl_IPinML const &iPins)
{
    using namespace LTXC::PHX_PRISM;
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);
    // This sets scaling of the source voltage to 1:1.  The SRC output
    // amplifier always has 50 ohms impedance.
    DSP.SetDUTImpedance(srcPins, DBL_MAX);
    // Set DAC values to zero using diag util first, then DSP driver, to
    // ensure that ramping is used, and that idriver cache will be in sync
    // with hardware.
    Core::Resource awgPinsRsrc("AWGPRISM");
    Core::Resource digPinsRsrc("DIGPRISM");
    awgPinsRsrc &= allPinsRsrc;
    digPinsRsrc &= allPinsRsrc;
    PRISMDcvUtil::setDacVal(awgPinsRsrc, SRC_VOS_DAC_REF, 0);
    PRISMDcvUtil::setDacVal(awgPinsRsrc, SRC_VCM_DAC_REF1, 0);
    PRISMDcvUtil::setDacVal(digPinsRsrc, DIG_VCM_DAC_REF1, 0);
    DSP.SetCommonModeOffset(srcPins, 0);
    DSP.SetCommonModeOffset(digPins, 0);
    DSP.SetStaticDCOutput(srcPins, 0);
    DSP.Stop(srcPins, 0);

    Core::Resource thcRsrc[] = {Core::Resource("IMA0_THC"), Core::Resource("IMA1_THC")};
    int slot(-1);
    for (int ima = 0; ima < 2; ++ima) {
        Core::Resource rsrc(thcRsrc[ima]);
        // Open THCTL relays and turn off current source.
        if (! rsrc.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
            slot = rsrc.getFirstResourceItem().getSlotId();
            g_pmu->gate_off(slot, 1 /*thc  chan*/);
            g_pmu->open_relay_cal_bus(slot, 1);
            g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            systemThctl::SetRelay(slot, "R_BHS_BHF", false);
            systemThctl::SetRelay(slot, "R_BLS_GND", false);
        }
    }

    PRISMDcvUtil::forceZero(iPins);
    // Use LoZ term to keep DIG inputs close to 0V.
    PRISMDcvUtil::setTermination(iPins, PRISMDcvUtil::LoZ);
    hwc.usDelay().wait(reg.getTag(settleTime).get()); // Voltage settling delay to avoid hot-switching
    shortHfToLf(iPins);
    closeCalRel(iPins);
    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {

        // Open per-channel relays via debug interface.  WE bits are shown
        // explicitly, the zeroes are omitted to make it human-readable.
        reg.setResource(*sItr);
        reg.write(DBG_DUT_CONNECT_1,
                  DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE  |
                  DBG_DUT_CONNECT_1_MB_VCM_WE  |
                  DBG_DUT_CONNECT_1_VCM_DAC_WE  |
                  DBG_DUT_CONNECT_1_DUT_VCM_2_WE  |
                  DBG_DUT_CONNECT_1_DUT_VCM_1_WE  |
                  DBG_DUT_CONNECT_1_DUT_ALT_N_WE  |
                  DBG_DUT_CONNECT_1_LOOP_N_WE  |
                  DBG_DUT_CONNECT_1_MB_N_WE  |
                  DBG_DUT_CONNECT_1_DUT_BN_WE  |
                  DBG_DUT_CONNECT_1_DUT_AN_WE  |
                  DBG_DUT_CONNECT_1_DUT_ALT_P_WE  |
                  DBG_DUT_CONNECT_1_LOOP_P_WE  |
                  DBG_DUT_CONNECT_1_MB_P_WE  |
                  DBG_DUT_CONNECT_1_DUT_BP_WE  |
                  DBG_DUT_CONNECT_1_DUT_AP_WE );
        // Restore relays to user-like open condition.
        reg.write(DUT_CONNECT, DUT_CONNECT_DUT_CON_WE | (0 << DUT_CONNECT_DUT_CON_WE_OFFSET));
        reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);
        reg.write(VCM_CONNECT, VCM_CONNECT_UPD_INV);
        // Set SRC atten to -20dB
        reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | (0 << SRC_REL_RNG_SEL_OFFSET));
        reg.write(DIG_REL,
                  DIG_REL_VCM_BAL_WE |   // this closes TERM_BAL
                  DIG_REL_TERM_WE |
                  DIG_REL_GAIN_CTL_WE);
        reg.write(DIG_REL, DIG_REL_UPD_INV);
        hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
    }  // for sItr

    openCalRel(iPins);
    openHfToLf(iPins);

    // Put all channels in safe state.
    safeState(iPins);
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::checkCalRelBusy(utl_IPinML const &iPins)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        unsigned busy = 1;
        unsigned tmo_cnt = 100;
        while (busy && tmo_cnt) {
            busy = reg.read(CAL_REL) & CAL_REL_BUSY;
            Cosmos::MicroSecDelay::wait(10);
            --tmo_cnt;
        }
        if (tmo_cnt == 0) {
            cout << "Warning:  timeout while polling STAT, " << __FILE__ << ", " << __LINE__
                 << " resource = " << (*sItr) << endl;
        }
    }  // SegmentRsrcIter
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::checkAllBusy(utl_IPinML const &iPins)
{
#if 1
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::HWContext::ResourcePusher push(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        unsigned busy  = 1;
        unsigned tmo_cnt = 100;
        while ((busy) && tmo_cnt) {
            busy = reg.read(STAT) & (STAT_SRC_SPI_BUSY & STAT_DUT_CON_BUSY &
                                     STAT_DIG_CAL_DAC_BUSY & STAT_SRC_CAL_DAC_BUSY);
            Cosmos::MicroSecDelay::wait(10);
            --tmo_cnt;
        }
        if (tmo_cnt == 0) {
            cout << "Warning:  timeout while polling STAT, "
                 << __FILE__ << ", " << __LINE__
                 << " resource = " << (*sItr) << endl;
        }
    }  // SegmentRsrcIter
#else
    Cosmos::MicroSecDelay::wait(1000);
#endif
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
double PRISMDcvUtil::average(FloatM1D const & data, unsigned const numSamples)
{
    return average(data[SITE_1], numSamples);
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
int PRISMDcvUtil::average(LTXC::Cosmos::ArrayOfInt & data, unsigned const numSamples)
{
    if (numSamples > static_cast<unsigned int>(data.size())) {
        std::ostringstream msg;
        msg << "numSamples " << numSamples << " is larger than data array size "
            << data.size() << ".";
        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
    }
    int accum(0);
    for (int i = 0; i < data.size(); ++i) {
        accum += data[i];
    }
    int average = (accum / data.size());
    if (showDebug)
        std::cout << "accum = " << accum
                  << " num Samples = " << data.size() << " average = " << average << std::endl;
    return average;
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
double PRISMDcvUtil::average(FloatS1D const & data, unsigned const numSamples)
{
    if (numSamples > static_cast<unsigned int>(data.GetSize())) {
        std::ostringstream msg;
        msg << "numSamples " << numSamples << " is larger than data array size "
            << data.GetSize() << ".";
        COSMOS_THROW(Cosmos::RuntimeError, msg.str(), "");
    }

    double accum = 0.0;
    for (unsigned int i = 0; i < numSamples; ++i) {
        accum += data[i];
    }
    double average = (accum / numSamples);
    if (showDebug)
        std::cout << "accum = " << accum
                  << " num Samples = " << numSamples << " average = " << average << std::endl;

    return average;
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::connectLoopback(utl_IPinML const &iPins, bool state,
                                   connectType pnDiff, connectPath path)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource digPinsRsrc(iPins.GetFilteredTesterBusResource());
    digPinsRsrc &= Core::Resource("DIGPRISM");
    Core::Resource awgPinsRsrc(iPins.GetFilteredTesterBusResource());
    awgPinsRsrc &= Core::Resource("AWGPRISM");

    // All pins includes AWG pins and DIG pins, but not ALT or VCM pins.
    Core::Resource allPinsRsrc("Core::NullResourceGroup");
    switch (path) {
        case awgLoop:
            allPinsRsrc |= awgPinsRsrc;
            break;
        case digLoop:
            allPinsRsrc |= digPinsRsrc;
            break;
        case fullLoop:
            allPinsRsrc |= awgPinsRsrc;
            allPinsRsrc |= digPinsRsrc;
            break;
    }

    unsigned int pbit = 0;
    unsigned int nbit = 0;
    switch (pnDiff) {
        case sePlus:
            pbit = 1; break;
        case seMinus:
            nbit = 1; break;
        case differential:
            pbit = 1; nbit = 1; break;
    }

    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        // int slot = sItr.getSlotId();
        reg.setResource(*sItr);

        // The bit fields in DBG_DUT_CONNECT_1 do not specify "AWG" or "DIG" in
        // the name.  The selection of AWG or DIG is controlled by the testerbus
        // resource.  0-7 is AWG and 8-15 is DIG.
        unsigned int data_1 = 0;
        switch (state) {
            case true:
                data_1  = DBG_DUT_CONNECT_1_LOOP_N_WE | (nbit << DBG_DUT_CONNECT_1_LOOP_N_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_MB_N_WE   | (nbit << DBG_DUT_CONNECT_1_MB_N_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_LOOP_P_WE | (pbit << DBG_DUT_CONNECT_1_LOOP_P_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_MB_P_WE   | (pbit << DBG_DUT_CONNECT_1_MB_P_OFFSET);
                break;
            case false:
                data_1  = DBG_DUT_CONNECT_1_LOOP_N_WE | (0 << DBG_DUT_CONNECT_1_LOOP_N_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_MB_N_WE   | (0 << DBG_DUT_CONNECT_1_MB_N_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_LOOP_P_WE | (0 << DBG_DUT_CONNECT_1_LOOP_P_OFFSET);
                data_1 |= DBG_DUT_CONNECT_1_MB_P_WE   | (0 << DBG_DUT_CONNECT_1_MB_P_OFFSET);
                break;
        }
        if (data_1 != 0) {
            reg.write(DBG_DUT_CONNECT_1, data_1);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = 0x"
                << hex << data_1 << dec << endl;
            hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
        }
    }  // for sItr
}

void PRISMDcvUtil::connectLoopback(utl_PinSRec const &srec, bool state,
                                   connectType pnDiff, connectPath path)
{
    int pgid = srec.GetPgid();
    UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPin = UTL_GetInternalPinML(pinml);
    connectLoopback(iPin, state, pnDiff, path);
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::connectDutPath(utl_IPinML const &iPins, bool useBpins, bool state,
                                   connectType pnDiff, connectPath path)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    PinML srcPins, digPins;
    if (useBpins) {
        PRISMDcvUtil::getSrcDigPins(iPins,
            pnDiff, PRISMDcvUtil::bPins, srcPins, digPins);
    }
    else {
        PRISMDcvUtil::getSrcDigPins(iPins,
            pnDiff, PRISMDcvUtil::aPins, srcPins, digPins);
    }

    Core::Resource digPinsRsrc(UTL_GetInternalPinML(digPins).GetFilteredTesterBusResource());
    digPinsRsrc &= Core::Resource("DIGPRISM");
    Core::Resource awgPinsRsrc(UTL_GetInternalPinML(srcPins).GetFilteredTesterBusResource());
    awgPinsRsrc &= Core::Resource("AWGPRISM");

    // All pins includes AWG pins and DIG pins, but not ALT or VCM pins.
    Core::Resource allPinsRsrc("Core::NullResourceGroup");
    switch (path) {
        case awgLoop:
            allPinsRsrc |= awgPinsRsrc;
            break;
        case digLoop:
            allPinsRsrc |= digPinsRsrc;
            break;
        case fullLoop:
            allPinsRsrc |= awgPinsRsrc;
            allPinsRsrc |= digPinsRsrc;
            break;
    }

    unsigned int pbit = 0;
    unsigned int nbit = 0;
    switch (pnDiff) {
        case sePlus:
            pbit = 1; break;
        case seMinus:
            nbit = 1; break;
        case differential:
            pbit = 1; nbit = 1; break;
    }

    for (Core::SegmentRsrcIter sItr(allPinsRsrc); !sItr.atEnd(); ++sItr) {
        // int slot = sItr.getSlotId();
        reg.setResource(*sItr);

        // The bit fields in DBG_DUT_CONNECT_1 do not specify "AWG" or "DIG" in
        // the name.  The selection of AWG or DIG is controlled by the testerbus
        // resource.  0-7 is AWG and 8-15 is DIG.
        unsigned int data_1 = 0;
        switch (state) {
            case true:  // connect
                if (useBpins) {
                    data_1  = DBG_DUT_CONNECT_1_DUT_BP_WE | (pbit << DBG_DUT_CONNECT_1_DUT_BP_OFFSET);
                    data_1 |= DBG_DUT_CONNECT_1_DUT_BN_WE | (nbit << DBG_DUT_CONNECT_1_DUT_BN_OFFSET);
                }
                else {
                    data_1  = DBG_DUT_CONNECT_1_DUT_AP_WE | (pbit << DBG_DUT_CONNECT_1_DUT_AP_OFFSET);
                    data_1 |= DBG_DUT_CONNECT_1_DUT_AN_WE | (nbit << DBG_DUT_CONNECT_1_DUT_AN_OFFSET);
                }
                break;
            case false:  // disconnect
                if (useBpins) {
                    data_1  = DBG_DUT_CONNECT_1_DUT_BP_WE | (0 << DBG_DUT_CONNECT_1_DUT_BP_OFFSET);
                    data_1 |= DBG_DUT_CONNECT_1_DUT_BN_WE | (0 << DBG_DUT_CONNECT_1_DUT_BN_OFFSET);
                }
                else {
                    data_1  = DBG_DUT_CONNECT_1_DUT_AP_WE | (0 << DBG_DUT_CONNECT_1_DUT_AP_OFFSET);
                    data_1 |= DBG_DUT_CONNECT_1_DUT_AN_WE | (0 << DBG_DUT_CONNECT_1_DUT_AN_OFFSET);
                }
                break;
        }
        if (data_1 != 0) {
            reg.write(DBG_DUT_CONNECT_1, data_1);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*sItr) << " write DBG_DUT_CONNECT_1 = 0x"
                << hex << data_1 << dec << endl;
            hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
        }
    }  // for sItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setTermination(utl_IPinML const &iPins, terminationType term)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (DigChannelGroupIter dItr(iPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
        // int slot = dItr.getSlotId();
        reg.setResource(*dItr);

        unsigned int data_2 = 0;  // data for DBG_DIG_CONNECT register
        switch (term) {
            case HiZ:
                data_2  = DBG_DIG_CONNECT_DIG_TERM_N_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_N_OFFSET);
                data_2 |= DBG_DIG_CONNECT_DIG_TERM_P_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_P_OFFSET);
                break;
            case LoZ:
                data_2  = DBG_DIG_CONNECT_DIG_TERM_N_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_N_OFFSET);
                data_2 |= DBG_DIG_CONNECT_DIG_TERM_P_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_P_OFFSET);
                break;
            case termPlus:
                data_2  = DBG_DIG_CONNECT_DIG_TERM_N_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_N_OFFSET);
                data_2 |= DBG_DIG_CONNECT_DIG_TERM_P_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_P_OFFSET);
                break;
            case termMinus:
                data_2  = DBG_DIG_CONNECT_DIG_TERM_N_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_N_OFFSET);
                data_2 |= DBG_DIG_CONNECT_DIG_TERM_P_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_P_OFFSET);
                break;
        }
        if (data_2 != 0) {
            reg.write(DBG_DIG_CONNECT, data_2);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*dItr) << " write DBG_DIG_CONNECT = " << data_2 << endl;
        }
        hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
    }  // for dItr
}

void PRISMDcvUtil::setTermination(utl_PinSRec const &srec, terminationType term)
{
    int pgid = srec.GetPgid();
    UTL::PinML pinml = UTL_GetPinMLFromPgid(pgid);
    utl_IPinML iPin = UTL_GetInternalPinML(pinml);
    setTermination(iPin, term);
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::connectAwgVcm(utl_IPinML const &iPins, awgVcmType const connect)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (AwgChannelGroupIter aItr(iPins.GetFilteredTesterBusResource()); !aItr.atEnd(); ++aItr) {
        reg.setResource(*aItr);

        // Select DAC_REF1 (user VCM level).
        unsigned int dat = (VCM_CONNECT_VCM_CON_WE | (1 << VCM_CONNECT_VCM_CON_OFFSET));
        reg.write(VCM_CONNECT, dat);
        if (showDebug)
            cout << __func__ << " rsrc = " << (*aItr) << " write VCM_CONNECT = " << dat << endl;

        // Set per-channel relays via debug interface.
        // Write to DBG_DUT_CONNECT_1 and _2 last, because writes to the
        // user-oriented relay registers (e.g. VCM_CONNECT) may cause the FPGA to
        // put the hardware in a valid user state that conflicts with what DCV
        // needs.
        unsigned int data_1 = 0;  // data for DBG_DUT_CONNECT_1 register
        switch (connect) {
            case awgVcmDisconnect:
                data_1 = (DBG_DUT_CONNECT_1_VCM_DAC_WE  | (0 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET) |
                          DBG_DUT_CONNECT_1_MB_VCM_WE   | (0 << DBG_DUT_CONNECT_1_MB_VCM_WE_OFFSET));
                break;
            case awgVcmDacOnly:
                data_1 = DBG_DUT_CONNECT_1_VCM_DAC_WE  | (1 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET);
                break;
            case awgVcmMBOnly:
                data_1 = DBG_DUT_CONNECT_1_MB_VCM_WE   | (1 << DBG_DUT_CONNECT_1_MB_VCM_WE_OFFSET);
                break;
            case awgVcmConnectBoth:
                data_1 = (DBG_DUT_CONNECT_1_VCM_DAC_WE  | (1 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET) |
                          DBG_DUT_CONNECT_1_MB_VCM_WE   | (1 << DBG_DUT_CONNECT_1_MB_VCM_WE_OFFSET));
                break;
        }

        if (data_1 != 0) {
            reg.write(DBG_DUT_CONNECT_1, data_1);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*aItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
        }
    }  // for aItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::connectDigVcm(utl_IPinML const &iPins, digVcmType const connect)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    for (DigChannelGroupIter dItr(iPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
        // int slot = dItr.getSlotId();
        reg.setResource(*dItr);

        // Select DAC_REF1 (user VCM level).
        unsigned int dat = (VCM_CONNECT_VCM_CON_WE | (1 << VCM_CONNECT_VCM_CON_OFFSET));
        if (connect != digVcmDisconnect)
            reg.write(VCM_CONNECT, dat);
        if (showDebug)
            cout << __func__ << " rsrc = " << (*dItr) << " write VCM_CONNECT = " << dat << endl;

        // Set per-channel relays via debug interface.
        // Write to DBG_DUT_CONNECT_1 and _2 last, because writes to the
        // user-oriented relay registers (e.g. VCM_CONNECT) may cause the FPGA to
        // put the hardware in a valid user state that conflicts with what DCV
        // needs.
        unsigned int data_1 = 0;  // data for DBG_DUT_CONNECT_1 register
        unsigned int data_2 = 0;  // data for DBG_DIG_CONNECT register
        switch (connect) {
            case digVcmDisconnect:
                data_1 = DBG_DUT_CONNECT_1_VCM_DAC_WE    | (0 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET);
                data_2 = DBG_DIG_CONNECT_DIG_TERM_BAL_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET);
                break;
            case digVcmConnect:
                data_1 = DBG_DUT_CONNECT_1_VCM_DAC_WE    | (1 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET);
                data_2 = DBG_DIG_CONNECT_DIG_TERM_BAL_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET);
                break;
            case digVcmTermBalOnly:
                data_1 = DBG_DUT_CONNECT_1_VCM_DAC_WE    | (0 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET);
                data_2 = DBG_DIG_CONNECT_DIG_TERM_BAL_WE | (1 << DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET);
                break;
            case digVcmDacOnly:
                data_1 = DBG_DUT_CONNECT_1_VCM_DAC_WE    | (1 << DBG_DUT_CONNECT_1_VCM_DAC_OFFSET);
                data_2 = DBG_DIG_CONNECT_DIG_TERM_BAL_WE | (0 << DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET);
                break;
        }
        if (data_1 != 0) {
            reg.write(DBG_DUT_CONNECT_1, data_1);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*dItr) << " write DBG_DUT_CONNECT_1 = " << data_1 << endl;
            hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
        }
        if (data_2 != 0) {
            reg.write(DBG_DIG_CONNECT, data_2);
            if (showDebug)
                cout << __func__ << " rsrc = " << (*dItr) << " write DBG_DIG_CONNECT = " << data_2 << endl;
            hwc.usDelay().wait(reg.getTag(settleTime).get());   // 1 msec delay
        }

    }  // for dItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setDdsRange(utl_IPinML const &iPins, ddsRangeType range)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (AwgChannelGroupIter aItr(iPins.GetFilteredTesterBusResource()); !aItr.atEnd(); ++aItr) {
        reg.setResource(*aItr);

        unsigned int rng = range & SRC_REL_RNG_SEL;
        unsigned int data = SRC_REL_RNG_SEL_WE  | (rng << SRC_REL_RNG_SEL_OFFSET);
        reg.write(SRC_REL, data);
        if (showDebug)
            cout << __func__ << " rsrc = " << (*aItr) << " write SRC_REL = " << data << endl;
    }  // for aItr
    hwc.usDelay().wait(reg.getTag(settleTime).get());
}

// ---------------------------------------------------------------------------

static unsigned int convertTwosComplement(double coeff, double lsb, unsigned int usedBits)
{
    unsigned int value(0);
    if (coeff < 0.0) {
        double temp(-coeff);
        value = (static_cast<unsigned int>(static_cast<int>(round(temp / lsb))));
        // prevent a wrap-around, >>1 is to mask sign bit
        unsigned int const negMax((usedBits >> 1) + 1);
        if (value > negMax)
            value = negMax;
        value = ~value + 1;
    }
    else {
        value = (static_cast<unsigned int>(static_cast<int>(round(coeff / lsb))));
        // prevent a wrap-around
        unsigned int const posMax(usedBits >> 1);
        if (value > posMax)
            value = posMax;
    }
    value &= usedBits;
    return value;
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setVoffset(utl_IPinML const &iPins, double Voffset)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource awgPinsRsrc(iPins.GetFilteredTesterBusResource());
    awgPinsRsrc &= Core::Resource("AWGPRISM");
    for (Core::SegmentRsrcIter sItr(awgPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);

        unsigned dacVal = convertTwosComplement(Voffset, SRC_VOS_DAC_REF_VAL_LSB, SRC_VOS_DAC_REF_VAL);
        if (showDebug)
            cout << "For Voffset = " << Voffset << " write dacVal 0x" << hex << dacVal << dec << " to SRC_VOS_DAC_REF rsrc = " << (*sItr) << endl;
        reg.write(SRC_VOS_DAC_REF, dacVal);
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    }  // for sItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setDigGain(utl_IPinML const &iPins, digRangeType range)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    for (DigChannelGroupIter dItr(iPins.GetFilteredTesterBusResource()); !dItr.atEnd(); ++dItr) {
        reg.setResource(*dItr);

        unsigned int rng = range & DIG_REL_GAIN_CTL;
        unsigned int data = DIG_REL_GAIN_CTL_WE  | (rng << DIG_REL_GAIN_CTL_OFFSET);
        reg.write(DIG_REL, data);
        if (showDebug)
            cout << __func__ << " rsrc = " << (*dItr) << " write DIG_REL = " << data << endl;
        hwc.usDelay().wait(reg.getTag(settleTime).get());
    }  // for dItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setDdsTone(Core::Resource const &rsrc,
                              double freq, double amplitude, double phase)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource awgPinsRsrc(rsrc);
    awgPinsRsrc &= Core::Resource("AWGPRISM");
    for (Core::SegmentRsrcIter sItr(awgPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);

        // Write SRC_TONE_SEQ_P=0 (set pointer to first (and only) tone in the
        // sequence.
        reg.write(SRC_TONE_SEQ_P, 0);

        // See sec 3.3 equations 1,2,3 in PRISM func spec.
        unsigned const f_sysclk = 0x20000000;  // 2**30 power
        unsigned const ftw = rint((freq * 0x80000000) / f_sysclk);
        unsigned const pow = (phase / (M_PI*2)) * 65536;
        unsigned const asf = (amplitude) * 16384;

        // Write SRC_TONE_SEQ memory with sequence profiles: Address 0 with
        // FTW1[31:0],  Address 1 with {ASF1[13:0], POW1[15:0]}.  SRC_TONE_SEQ_P
        // will auto increment by 1 after each 32b word is read or written.
        reg.write(SRC_TONE_SEQ, ftw);
        reg.write(SRC_TONE_SEQ, ((asf & 0x3FFF) << 16) | ((pow & 0xFFFF) << 0));

        // Write SRC_TONE_SEQ_CTRL_STRT_ADDR to specify the address of the first
        // tone Profile (0-511).  Currently, this utility function allows only one
        // profile.
        // Write SRC_TONE_SEQ_CTRL_NUM_STEPS to specify the number of Tones to
        // play in the sequence (currently always 1).
        reg.write(SRC_TONE_SEQ_CTRL,
                  SRC_TONE_SEQ_CTRL_STRT_ADDR_WE | (0 << SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET) |
                  SRC_TONE_SEQ_CTRL_NUM_STEPS_WE | (1 << SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET) );
        // SRC_DDS_CFR2 has been removed from the procedure as of Func Spec rev 0.57.
        // This register now has all the proper default settings.

        // Write SRC_CSR_TONE_EN=1. This will instruct the SRC Sequencer to write
        // (Serial I/O) the AD9910 DDS with the SRC_CFRx registers and the first
        // profile specified by SRC_TONE_SEQ_CTRL_STRT_ADDR.
        // Write SRC_CSR_ARM=1 (note this may be done at the same time as the
        // TONE_EN). SRC_CSR_RUN_ST will now read back 0x1.
        reg.write(SRC_CSR,
                  (SRC_CSR_TONE_EN_WE | SRC_CSR_TONE_EN) |
                  (SRC_CSR_ARM_WE     | SRC_CSR_ARM)
                  );
        if (showDebug) {
            // RUN_ST is a 4-bit field. This step is most likely not correct.
            if ((reg.read(SRC_CSR) & SRC_CSR_RUN_ST) != SRC_CSR_RUN_ST)
                cout << "Warning:  SRC_CSR_RUN_ST = 0, expected 1," << __FILE__ << ", " << __LINE__ << endl;
        }
    }  // for sItr

    for (AwgChannelGroupIter aItr(rsrc); !aItr.atEnd(); ++aItr) {
        reg.setResource(*aItr);
        // Wait until the SRC_CSR.DPBUSY == 0 (or minimum of 5.8uS) for all
        // selected channels.  Status bit SRC_CSR_DBG_TRG_WHEN_BUSY will be set if
        // trigger arrives while DBUSY asserted.
        unsigned dpbusy = 1;
        unsigned tmo_cnt = 100;
        while (dpbusy && tmo_cnt) {
            dpbusy = reg.read(SRC_CSR) & SRC_CSR_DPBUSY;
            Cosmos::MicroSecDelay::wait(5);
            --tmo_cnt;
        }
        if (tmo_cnt == 0) {
            cout << "Warning:  timeout while polling SRC_CSR_DPBUSY, " << __FILE__ << ", " << __LINE__ << endl;
        }
    }  // for aItr

    for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);
        // Start via CPU trigger.  Note that for a multi-tone sequence,
        // SRC_CSR_SW_NXT_TRIG would be used to move to the 2nd and subsequent
        // tones.
        reg.write(SRC_CSR, SRC_CSR_SW_STRT_TRIG);
    }  // for sItr

}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::stopDdsTone(Core::Resource const &rsrc)
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());

    Core::Resource awgPinsRsrc(rsrc);
    awgPinsRsrc &= Core::Resource("AWGPRISM");
    for (Core::SegmentRsrcIter sItr(awgPinsRsrc); !sItr.atEnd(); ++sItr) {
        reg.setResource(*sItr);

        // After the final tone has been executed, SW may / should terminate the
        // Tone sequence by writing SRC_CSR_TONE_EN=0.  FW will write a termination
        // profile to the DDS as defined in SRC_TONE_TERM_PROF0_L/H registers, and
        // after the transfer is complete, generate an I/O_Update to the DDS to
        // transfer the profile to the DDS active register.
        // See sec 3.3 equations 1,2,3 in PRISM func spec.
        unsigned const ftw = 0;
        unsigned const pow = 0;
        unsigned const asf = 0;
        reg.write(SRC_TONE_TERM_PROF0_L, ftw);
        reg.write(SRC_TONE_TERM_PROF0_H,
                  ((asf << SRC_TONE_TERM_PROF0_H_ASF_OFFSET) & (SRC_TONE_TERM_PROF0_H_ASF)) |
                  ((pow << SRC_TONE_TERM_PROF0_H_POW_OFFSET) & (SRC_TONE_TERM_PROF0_H_POW)) );
    }  // for sItr
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
bool  PRISMDcvUtil::checkFingerBoard(utl_IPinML const & iPins, fbName fb)
{
    //std::string const fbName("LTXC_FB_PRISM");
    //std::string const altFbName("LTXC_FB_PRISM_PROTO");
    std::string fingerBoardName;
    std::string partNum;

    switch(fb) {
        case dutIoFb:
            fingerBoardName = "LTXC_FB_PRISM";
            partNum = "974-1782";
            break;
        case loopbackFb:
            fingerBoardName = "LTXC_FB_PRISM_PROTO";
            partNum = "974-1783";
            break;
        case acCalFb:
            fingerBoardName = "LTXC_FB_PRISM_ACCAL";
            partNum = "974-1792";
            break;
        default: break;
    }

    if (Core::TesterBusIf::isSimMode()) {
        return true;
    }

    // Get Slot of the board being tested
    std::vector<int> vSlot;
    std::map<int, std::string> fbsInstalled;
    DiagSupportLib::GetTargetLocation(vSlot);
    if (vSlot.size() < 1) {
        DCV::GenericDlog::DLogFailMessage(TR_NO_INT,0,0,"No slot found","");
        return false;
    }

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    // Loop on all slots of the board being tested
    for (unsigned int i=0; i <vSlot.size(); ++i) {
        int iSlot = vSlot[i];
        int module;
        translator.systemSlot2physicalCageSlot(iSlot, module);

        if (DCVAPI::DiagSupportAPI::rightFingerBoard(Phx_digitalUtils::
                                                     getMainStreet(module), iSlot, fingerBoardName) == false)
        {
            std::ostringstream buff;
            buff << " " << fingerBoardName.c_str() << " PN " << partNum;
            DCV::GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
                                              "match what the test expects", buff.str().c_str());
            return false;
        }
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    hwc.usDelay().wait(reg.getTag(100000).get()); //100mS delay

    return true;
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::forceZero(utl_IPinML const & iPins)
{
    PinML srcPins;
    PinML digPins;
    PRISMDcvUtil::getSrcDigPins(iPins, srcPins, digPins);

    // Force SRC VCM DAC, SRC offset DAC, DIG VCM DAC to 0V.
    DSP.SetCommonModeOffset(srcPins+digPins, 0.0);
    DSP.SetStaticDCOutput(srcPins, 0.0);

    // Force DDS to 0V (ASF = 0)
    DSP.Stop(srcPins);
    // Stop digitizer
    DSP.Stop(digPins);

    // Force THCTL to 0V
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    Core::Resource allPinsRsrc(iPins.GetFilteredTesterBusResource());

    Core::Resource thcRsrc[] = {Core::Resource("IMA0_THC"), Core::Resource("IMA1_THC")};
    int slot(-1);
    for (int ima = 0; ima < 2; ++ima) {
        Core::Resource rsrc(thcRsrc[ima]);
        // Open THCTL relays and turn off current source.
        if (! rsrc.isEquivalent(Core::Resource("Core::NullResourceGroup"))) {
            slot = rsrc.getFirstResourceItem().getSlotId();
            // Gate off once to force zero current, if THCTL happens to be in FI mode.
            // Gate off the second time to force 0V in FV mode (which is a better zero).
            g_pmu->gate_off(slot, 1 /*thc  chan*/);
            g_pmu->force(slot, 1, 0.0 /*vforce*/, 5.0, 0.000, 10.0e-3, DcvPmu::ForceVoltage);
            g_pmu->gate_off(slot, 1 /*thc  chan*/);
        }
    }
    hwc.usDelay().wait(reg.getTag(100).get());
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::WriteSVArray(UTL::FloatS2D xyArray, UTL::StringS1D headers,
        std::string outFileName, UTL::StringS delimiter)
{
    int const  precision=6;
    IntS1D     ColSizes(headers.GetSize());
    int        debug=0;
    ofstream   o_file;
    ostream*   fp = &cout;

    // Arrays are normally set up for minor axis = points, major axis = tests, etc.
    // However, for file writing we iterate over rows first then cols.

    if (headers.GetSize() == xyArray.GetSize(2))
    {
        if (debug)
            cout << "transposed Array" << endl;
    }
    else
    {
        cout << "Error Writing File" << endl;
        cout << "# headers       = " << headers.GetSize() << endl;
        cout << "Major Dimension = " << xyArray.GetSize(2) << endl;
        cout << "Minor Dimension = " << xyArray.GetSize(1) << endl;
    }

    if (debug)
        cout << "Writing File: " << outFileName << endl ;

    {
        o_file.open(outFileName);
        fp = &o_file;
        for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
        {
            StringS Header = headers[Index_2];
            ColSizes[Index_2] = MATH.Max(precision+8,1 + Header.Length());
            *fp << setw(ColSizes[Index_2]) << Header;
            if (Index_2<xyArray.GetSize(2)-1)
                *fp << delimiter;
        }
        *fp << endl;

        *fp << scientific << setprecision(precision) << setfill(' ') << right;
        // Index_1 is the data series Index.  Index_2 is the data (points)
        // index.
        for (int Index_1 = 0; Index_1 < xyArray.GetSize(1); ++Index_1)
        {
            for (int Index_2 = 0; Index_2 < xyArray.GetSize(2); ++Index_2)
            {
                *fp << setw(ColSizes[Index_2]) << xyArray[Index_2][Index_1];
                if (Index_2<xyArray.GetSize(2)-1)
                    *fp << delimiter;
            }
            *fp << endl;
        }
    }

    o_file.close();
    if (debug)
        cout << "File Written: " << outFileName << endl << endl;
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
std::string PRISMDcvUtil::composePlotCmd(UTL::FloatS2D xyArray,
    std::string outFileName, int style,
    double xMin, double xMax,
    double yMin, double yMax )
{
    // int numX = 1;   // X-axis data must always be present
    int numY = xyArray.GetSize(2) - 1;
    const char *lineStyles[] = { "lines", "points", "linespoints", "wrong_style" };

    ostringstream cmd;
    cmd << "plot " ;
    // specify explicit axes values [xrange][yrange]
    cmd << " [" << xMin << ":" << xMax << "][" << yMin << ":" << yMax << "] ";
    for (int y=0; y<numY; ++y) {
        cmd << " \"" << outFileName << "\"" ;
        cmd << " using 1:" << y+2 << " title \"Chan " << y+1 << "\"";
        cmd << " with " << lineStyles[style];
        if (y < (numY-1))
            cmd << ", ";
    }
    cmd << endl;
    // std::string will put a copy of the string on the stack.  Okay for cmd
    // to be a temporary object.
    return cmd.str();
}

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::xyPlot(const char * cmd,
            const char * fileName,
            const char * xLabel, const char * yLabel,
            const char * title, bool logX, bool logY)
{
    FILE *pipe = popen("/usr/bin/gnuplot", "w" );
    if (pipe < reinterpret_cast<void*>(0)) {
        COSMOS_THROW(Cosmos::RuntimeError,
            "Error:  Failed to open gnuplot pipe", "");
    }
    else {
        fprintf(pipe, "set terminal X11 persist\n");
        fprintf(pipe, "set xlabel \"%s\" \n", xLabel);
        fprintf(pipe, "set ylabel \"%s\" \n", yLabel);
        if (logX)
            fprintf(pipe, "set logscale x \n");
        if (logY)
            fprintf(pipe, "set logscale y \n");
        fprintf(pipe, "set grid \n");
        fprintf(pipe, "set title '%s' \n", title);
#if 0
        printf("plot cmd: %s$$$\n", cmd);
#endif
        fprintf(pipe, "%s", cmd);
        fflush(pipe);
        pclose(pipe);
    }
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
std::string PRISMDcvUtil::getTestNamePrefix( DCV::checkerMode mode )
{
    static std::string names[] = {
        "chk",
        "cal",
        "vrf",
    };
    if ((mode < 1) || (mode > 3)) {
        stringstream msg;
        msg << mode;
        COSMOS_THROW(Cosmos::RuntimeError,
            "Error:  Unexpected value for checkerMode in getTestNamePrefix", msg.str().c_str());
    }
    else {
        return names[mode-1];
    }
    return "ERROR";
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::setDacVal( LTXC::Core::Resource rsrc,
    unsigned const regAddr, short targetDacVal )
{
    using namespace LTXC::PHX_PRISM::SEG1::PRISM;
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register  &reg(hwc.getRegister());
    double LSB = 0.0;
    int const MAX_NEGATIVE_DAC_VAL = -32768;

    switch (regAddr) {
    case SRC_VOS_DAC_REF:
        LSB = SRC_VOS_DAC_REF_VAL_LSB;  break;
    case SRC_VCM_DAC_REF1:
        LSB = SRC_VCM_DAC_REF1_VAL_LSB; break;
    case SRC_VCM_DAC_REF2:
        LSB = SRC_VCM_DAC_REF2_VAL_LSB; break;
    case DIG_VCM_DAC_REF1:
        LSB = DIG_VCM_DAC_REF1_VAL_LSB; break;
    case DIG_VCM_DAC_REF2:
        LSB = DIG_VCM_DAC_REF2_VAL_LSB; break;
    default:
        stringstream msg;
        msg << "regAddr = " << regAddr << ", dacVal = " <<  targetDacVal;
        COSMOS_THROW(Cosmos::RuntimeError,
            "Error:  Unexpected value for regAddr in PRISMDcvUtil::setDacVal", msg.str().c_str());
    }

    if (showDebug) {
        cout << "target DAC val = 0x" << hex << targetDacVal << dec
             << ", float " << targetDacVal * LSB << endl;
    }
    // Per direction from hardware engineering, do not allow the DAC value to
    // go below -3.3V, even if the DAC range allows it.
    if ((targetDacVal * LSB) < -3.3) {
        targetDacVal = (-3.3 / LSB);
        if (showDebug) {
            cout << "clipping DAC val to 0x" << hex << targetDacVal << dec
                 << ", float " << targetDacVal * LSB << endl;
        }
    }

    // Since the DAC must be read first, we must iterate to the individual
    // resource item (a single DAC).
    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
        reg.setResource(*rItr);
        // Read DAC register to get previous value, and convert to volts.  All
        // DACs use 2s-complement numbers.
        short prevDacVal = reg.read(regAddr);

        // Ramp in 100mV steps toward target value, with a 5 microsec delay at
        // each step.
        double const stepSize = 0.050;   // 50 mV
        short const incr = rint(stepSize / LSB);
        unsigned const dly = 10;  // usec
        int val = prevDacVal;
        if (targetDacVal >= val) {
            // positive voltage ramp
            for ( ; val <= targetDacVal; ) {
                reg.write(regAddr, val);
                hwc.usDelay() |= reg.getTag(dly).get();
                hwc.usDelay().wait();  // Wait for all queued tag delays.
                if (showDebug) {
                    cout << "write DAC addr 0x" << hex << regAddr << " value = 0x"
                         << val << dec << ", float " << val * LSB << endl;
                }
                val += incr;
                if (static_cast<int>(val) > 0x7FFF) {
                    // signed int rollover occurred, so we're done ramping.
                    if (showDebug)
                        cout << "positive loop rollover" << endl;
                    break;
                }
            }
        }
        else {
            // negative voltage ramp
            for ( ; (val >= targetDacVal) && (val > MAX_NEGATIVE_DAC_VAL); ) {
                reg.write(regAddr, val);
                hwc.usDelay() |= reg.getTag(dly).get();
                hwc.usDelay().wait();  // Wait for all queued tag delays.
                if (showDebug) {
                    cout << "write DAC addr 0x" << hex << regAddr << " value = 0x"
                         << val << dec << ", float " << val * LSB << endl;
                }
                val -= incr;
            }
        }

        // If target value is not an integer multiple of "incr", take the final
        // partial step.
        if (val != targetDacVal) {
            reg.write(regAddr, targetDacVal);
            if (showDebug) {
                cout << "final write DAC addr 0x" << hex << regAddr << " value = 0x"
                     << targetDacVal << dec << ", float " << targetDacVal * LSB << endl;
            }
        }
    }  // for rItr

}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
UnsignedS1D PRISMDcvUtil::Calculate_Harmonic_Locations(FloatS Capture_Fs, FloatS Ftone, UnsignedS Capture_N, UnsignedS NumMeasHarms)
{
    UnsignedS      Capture_M;
    UnsignedS      num_bins = (Capture_N/2)+1;
    FloatS         folds;
    IntS           i;
    UnsignedS1D    harmonic_locs(NumMeasHarms);

    // Round to nearest integer.  Without rint(), C++ will round 4.99
    // down to 4.
    Capture_M = (unsigned) rint((Ftone * (double)Capture_N)/Capture_Fs);

    for (i=1;i<=NumMeasHarms;++i)
    {
        harmonic_locs[i-1] = Capture_M*i;
        folds = (float)harmonic_locs[i-1]/((float)num_bins-1);
        if (folds > 1)
        {
            if ((folds % 2) == 0)   // reflect off of near edge
            {
                harmonic_locs[i-1] = harmonic_locs[i-1] % (num_bins-1);
            }
            else {                // reflect off of far edge
                harmonic_locs[i-1] = (num_bins-1) - (harmonic_locs[i-1] % (num_bins-1));
            }
        }
    }
    return(harmonic_locs);
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::CalcDynamicParams(FloatM1D Capture_data, IntS M, UnsignedS1D harmonic_locs, UnsignedS utp_averages, FloatS FRes, FloatM &SNR_Val, FloatM &THD_Val, FloatM &SINAD_Val,
                       FloatM &SFDR_Val, FloatM &ENOB_Val, FloatM &FundAmp_Val, FloatM &THD_VPeak)
{
    Sites   SavedSites = ActiveSites;
    SITE    currentSite;
    SiteIter    site_iter = SavedSites.Begin();
    IntS        x;

    UnsignedS   i, index, fft_length, f_bins_nyq, num_harmonics;
    UnsignedS   SampleSz = Capture_data.GetSize(0)/utp_averages; // /utp_averages;
    UnsignedS   FreqBins = SampleSz/2 ;
    //UnsignedS   BWFreqBins = int(ADC_BandWidth / FRes) - 1;
    UnsignedS   BWFreqBins = FreqBins;
    UnsignedS   NumHarms = harmonic_locs.GetSize(1);

    FloatM      fund_mag;
    FloatS1D    spur_frequency;
    FloatM1D    min_max(4);

    FloatM1D    float_data      (SampleSz);
    FloatM1D    fft_data_complex(SampleSz);
    FloatM1D    float_data_null (SampleSz);
    FloatM1D    fft_data        (FreqBins+1);
    FloatM1D    harmonic_pwr    (NumHarms);

    FloatM      thd_sum, snr_sum, sfdr_max, sinad_sum;
    FloatM      hd2,     hd3,     hd4,      hd5;
    BoolS       do_inverse_fft  = true;
    BoolS       debug_this      = true, PrintResults = false;

    float_data   = 0;
    harmonic_pwr = 0.0;

    for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
        currentSite = site_iter.GetValue();

        for (i = 1 ; i <= utp_averages ; ++i){
            float_data[currentSite] = float_data[currentSite] + Capture_data[currentSite].Slice((i-1)*SampleSz,i*SampleSz-1);
        }
        float_data[currentSite] = float_data[currentSite] / (double) (utp_averages);
        min_max[currentSite]    = MATH.Xtrm(float_data[currentSite]);

        //manip spectrum by zeroing out fundamental and doing inverse fft to see time domain
        if (do_inverse_fft) { //zero out the fundamental to see settling of sinewave
            fft_data_complex[currentSite]                       = MATH.FFT(float_data[currentSite]);
            fft_data_complex[currentSite][harmonic_locs[0]*2]   = 0;          // null cos
            fft_data_complex[currentSite][harmonic_locs[0]*2+1] = 0;          // null sin
            float_data_null[currentSite]                        = MATH.InverseFFT(fft_data_complex[currentSite]); // create time domain

            FloatM StdDev     = MATH.Sigma(float_data_null);
            // FloatM Noise_dBFS = 20*MATH.Log(StdDev/(MATH.Sqrt(192KHz/20KHz))); //FS = 1Vrms
            //*******************************************************************
            TIME.Wait(0.0); // BREAK HERE FOR TIME DOMAIN (plot float_data_null)
            //*******************************************************************
        }

        //fft_data = MATH.PowerFFT(float_data);
        fft_data[currentSite] = MATH.PowerFFT(float_data[currentSite]);


        fft_data[currentSite][0] = 0;
        if (debug_this)
            fft_data[currentSite][0] = fft_data[currentSite][1];  // Just to make the plot look pretty

        FloatM1D fft_dbVPk  = 10*MATH.Log((fft_data+1e-15));         //dBVPk
        FloatM1D fft_dbVRMS = fft_dbVPk - 20*MATH.Log(MATH.Sqrt(2)); //dBVRms (Sqrt(2) = 1vrms)
        FloatM1D fft_dbC    = 10*MATH.Log((fft_data+1e-15)/(fft_data[harmonic_locs[0]]+1e-15));//dBC

        //****************************************************************
        TIME.Wait(0.0); // BREAK HERE FOR SPECTRUM (fft_dbVPk)
        //****************************************************************

        i = 0;
        for (i=0; i<= NumHarms-1; ++i) {
            harmonic_pwr[currentSite][i] = fft_data[currentSite][harmonic_locs[i]];
            fft_data[currentSite][harmonic_locs[i]] = 0;
        }
        fund_mag[currentSite] = harmonic_pwr[currentSite][0];
        if (fund_mag[currentSite] ==0)
            fund_mag[currentSite] = 1; // prevent log(0) runtime error;

        FundAmp_Val = MATH.Sqrt(fund_mag);

        thd_sum   = MATH.Sum(harmonic_pwr.Slice(1,(NumHarms-1)));
        snr_sum   = MATH.Sum(fft_data.Slice(1,BWFreqBins));   //check with RL on what lowest freq we should include
        sfdr_max  = MATH.Max(fft_data.Slice(1,BWFreqBins));
        sinad_sum = thd_sum + snr_sum;

        THD_Val  [currentSite] = 10 * MATH.Log(thd_sum [currentSite]/fund_mag   [currentSite]+1e-15);
        THD_VPeak[currentSite] = sqrt((thd_sum [currentSite]/fund_mag   [currentSite])+1e-15);
        SFDR_Val [currentSite] = 10 * MATH.Log(fund_mag[currentSite]/sfdr_max   [currentSite]+1e-15);
        SNR_Val  [currentSite] = 10 * MATH.Log(fund_mag[currentSite]/(snr_sum   [currentSite]+1e-15));
        SINAD_Val[currentSite] = 10 * MATH.Log(fund_mag[currentSite]/(sinad_sum [currentSite]+1e-15));
        ENOB_Val [currentSite] = (SNR_Val[currentSite] - 1.76) / 6.02;
        hd2[currentSite]       = 10 * MATH.Log((harmonic_pwr[currentSite][1]+1e-15) / fund_mag[currentSite]);

        if (PrintResults){
            std::cout << "FundAmp_Val   = " << FundAmp_Val  [currentSite] << std::endl;
            std::cout << "THD_Val       = " << THD_Val      [currentSite] << std::endl;
            std::cout << "SFDR_Val      = " << SFDR_Val     [currentSite] << std::endl;
            std::cout << "SNR_Val       = " << SNR_Val      [currentSite] << std::endl;
            std::cout << "SINAD_Val     = " << SINAD_Val    [currentSite] << std::endl;
            std::cout << "enob          = " << ENOB_Val     [currentSite] << std::endl;
        }
    }
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::thctlVforceMode(int thcslot, bool localSense)
{
    if (localSense) {
        systemThctl::SetRelay(thcslot, "O_VLS_VLF_N", true);   // K12
        systemThctl::SetRelay(thcslot, "R_VLF_GND", true);     // K15
        systemThctl::SetRelay(thcslot, "O_VLS_BLS_N", false);  // K48
        systemThctl::SetRelay(thcslot, "R_VLF_BLF", false);    // K14
        systemThctl::SetRelay(thcslot, "VHS_BHS_N", false);    // K9
        systemThctl::SetRelay(thcslot, "VHS_VHF_N", true);     // K10
        systemThctl::SetRelay(thcslot, "VHF_BHF", true);       // K11
    }
    else {  // remote
        systemThctl::SetRelay(thcslot, "O_VLS_VLF_N", false);   // K12
        systemThctl::SetRelay(thcslot, "R_VLF_GND", false);     // K15
        systemThctl::SetRelay(thcslot, "O_VLS_BLS_N", true);    // K48
        systemThctl::SetRelay(thcslot, "R_VLF_BLF", true);      // K14
        systemThctl::SetRelay(thcslot, "VHS_BHS_N", true);      // K9
        systemThctl::SetRelay(thcslot, "VHS_VHF_N", false);     // K10
        systemThctl::SetRelay(thcslot, "VHF_BHF", true);        // K11
    }
}

// ---------------------------------------------------------------------------

// See comments in PRISM_DiagUtil.h
void PRISMDcvUtil::thctlConnectVmeter(int thcslot, bool viaHfLf, bool connect)
{
    if (connect) {
        if (viaHfLf) {
            systemThctl::SetRelay(thcslot, "O_MHF_BHF_N", true);   // K5
            systemThctl::SetRelay(thcslot, "O_MLF_BLF_N", true);   // K47
        }
        else {  // connect via resistor mux
            //systemThctl::SetRelay(thcslot, "R_BLF_GND", false);     // K27
            systemThctl::SetRelay(thcslot, "O_RHS_BHS_N", true);    // K18
            systemThctl::SetRelay(thcslot, "O_RLS_BLS_N", true);    // K51
            systemThctl::SetRelay(thcslot, "O_MHF_BHF_N", false);   // K5
            systemThctl::SetRelay(thcslot, "O_MLF_BLF_N", false);   // K47
            systemThctl::SetRelay(thcslot, "S_RES_VMTR_N", true);
            systemThctl::SetRelay(thcslot, "VHS_BHS_N", false);     // K9
            systemThctl::SetRelay(thcslot, "O_VLS_BLS_N", false);   // K48
            UTL_SYSTEMDIAG::SetReferenceResistorMux(thcslot, REF_RESISTOR_HIZ);
        }
    }
    else {  // disconnect
        // Disconnect both measure paths, regardless of what was connected
        // previously.
        // Disconnect HF / LF measure path.
        systemThctl::SetRelay(thcslot, "O_MHF_BHF_N", false);   // K5
        systemThctl::SetRelay(thcslot, "O_MLF_BLF_N", false);   // K47
        // Disconnect HS / LS measure path.
        systemThctl::SetRelay(thcslot, "O_RHS_BHS_N", false);    // K18
        systemThctl::SetRelay(thcslot, "O_RLS_BLS_N", false);    // K51
        systemThctl::SetRelay(thcslot, "S_RES_VMTR_N", false);
        UTL_SYSTEMDIAG::SetReferenceResistorMux(thcslot, REF_RESISTOR_HIZ);
    }
}

// ---------------------------------------------------------------------------

