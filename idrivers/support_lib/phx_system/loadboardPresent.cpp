/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "loadboardPresent.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/hwaccess/Register.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/SDU.h"

#include <vector>      // for std::vector

using namespace LTXC;
using namespace SDU::SEG1::SDU;

LoadboardPresent &LoadboardPresent::reference() {
    static LoadboardPresent instance;
    return instance;
}

LoadboardPresent::LoadboardPresent() 
    : translator(LTXC::Core::TesterBusIf().getUserSystemTranslator())
{
    int maxCages = translator.getMaxPhysicalSlotsPerCage();
    sduSlotPerCage.resize(maxCages, -1);
    
    Core::Resource sduRsrc("PHX_SDU");
    for (Core::SlotRsrcIter slotItr(sduRsrc); !slotItr.atEnd(); ++slotItr)
    {
        int slot = slotItr.getSlotId();
        int cage(-1);
        translator.systemSlot2physicalCageSlot(slot, cage);
        // Only assign if this cage hasn't been assigned a slot yet
        if (sduSlotPerCage[cage] == -1)
            sduSlotPerCage[cage] = slot;
    } // for slotItr
}

LoadboardPresent::~LoadboardPresent() {
    // Intentionally left blank
}

void LoadboardPresent::enable(LTXC::Core::HWContext &hwc) {
    setOverride(hwc, LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_BP_LB_PRESENT_OVR | LB_CSR_DIAG_MODE_WE | LB_CSR_DIAG_MODE);
}

void LoadboardPresent::reset(LTXC::Core::HWContext &hwc) {
    setOverride(hwc, LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE);
}

void LoadboardPresent::setOverride(LTXC::Core::HWContext &hwc, int lbCsrRegVal)
{
    Cosmos::BitMask processedCages;
    Core::Register &reg(hwc.getRegister());    
    for (Core::SlotRsrcIter slotItr(hwc.getResource()); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        int cage(-1);
        translator.systemSlot2physicalCageSlot(slot, cage);
        if (processedCages[cage]) // cage already processed
            continue;
        int sduSlot = sduSlotPerCage[cage];
        if ( sduSlot == -1){
            std::cout << "Error: No SDU instrument found in cage " << cage << std::endl;
            continue;
        }
        // SDU found in cage that has not already been processed, so write to LB_CSR
        reg.setResource(*slotItr);
        reg.write(LB_CSR, lbCsrRegVal);
        processedCages += cage;
    }
}
