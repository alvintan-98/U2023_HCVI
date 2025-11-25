/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "hvAuthorized.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

using namespace LTXC;

HvAuthorized &HvAuthorized::reference() {
    static HvAuthorized instance;
    return instance;
}

HvAuthorized::HvAuthorized() {
    // Intentionally left blank
}

HvAuthorized::~HvAuthorized(){
    // Intentionally left blank
}

void HvAuthorized::enable(LTXC::Core::HWContext &hwc) {
    setOverride(hwc, HvAuthzdOvrState::OvrDrive1);
}

void HvAuthorized::reset(LTXC::Core::HWContext &hwc) {
    setOverride(hwc, HvAuthzdOvrState::Bypass);
}

void HvAuthorized::setOverride(LTXC::Core::HWContext &hwc, HvAuthzdOvrState state)
{
    using namespace LTXC::CPIN_ONLY::SEG0::CPIN;
    int selHvAuthzd = 0;
    switch (state)
    {
    case Bypass:
        selHvAuthzd = SEG0_CTL_HVAUTHZD_OVR_WE;
        break;
    case OvrDrive0:
        selHvAuthzd = SEG0_CTL_HVAUTHZD_OVR_WE | (0x2 << SEG0_CTL_HVAUTHZD_OVR_OFFSET);
        break;
    case OvrDrive1:
        selHvAuthzd = SEG0_CTL_HVAUTHZD_OVR_WE | SEG0_CTL_HVAUTHZD_OVR;
        break;
    default:
        break;
    }

    // Loop through all selected boards.
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
    {
        Core::RegisterBus &regBus(slotItr.getInstrument().getRegisterBusByIndex(0));
        reg.setRegisterBus(regBus);
        reg.write(SEG0_CTL, selHvAuthzd);
    } // for slotItr
    if (!rsrc.empty() && state == OvrDrive1)
        hwc.usDelay().wait(reg.getTag(static_cast<unsigned>(100e3)).get()); // per HWENGR wait 100.0 msec after turning on HVAUTHZD
}