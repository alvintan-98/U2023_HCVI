/*************************************************************************\
* (c) Copyright 2013-2014, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : GX1ConfigSupport.cpp
// Purpose: GX1 Config Support methods.
// History: 04/22/2015 Niraj  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "GX1ConfigSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstanceTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "support_lib/gx_config_support/train_support/GX1SpearTraining.h"   // For GX1SpearTraining
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using LTXC::PHX_GX1::GX1ConfigSupport;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
GX1ConfigSupport::GX1ConfigSupport(Core::InstrumentTypeInfo &tInfo):
    Factory(tInfo)
{ 
    // Intentionally left blank
}

GX1ConfigSupport::~GX1ConfigSupport()
{
    // Intentionally left blank
}

GX1ConfigSupport::GxPllSyncItaDvr *GX1ConfigSupport::driverTokenHandler(Core::ItaContext &cxt, Core::TesterBus::ItaCallBack*)
{
    GX1ConfigSupport::GxPllSyncItaDvr *dvr(static_cast<GX1ConfigSupport::GxPllSyncItaDvr*>(cxt.getDriver(this)));
    if (!dvr)
        cxt.setDriver(this, dvr = new GX1ConfigSupport::GxPllSyncItaDvr(*this));
    return dvr;
}

void GX1ConfigSupport::ResetExtPllUnlock(LTXC::Core::HWContext &hwc)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1ConfigSupport::ResetExtPllUnlock begin"));    
    hwc.usDelay().wait(); // Wait for all the posted delays to expire, e.g., Re-lock the 400MHz PLL.
    Core::Resource rsrc(hwc.getResource()); // Assumes caller limited resource to only GX board types.
    Core::Register &reg(hwc.getRegister());

    for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) { // this will loop on all slots
        int slot = slotItr.getSlotId();

        Core::Instrument &instr(slotItr.getInstrument());
        Core::RegisterBus &regBus(instr.getRegisterBusByIndex(/*segment*/1));
        using namespace LTXC::PHX_GX1::SEG1::STG;
        reg.setRegisterBus(regBus);

        // Clear the leftover status and re-enable the PLL
        unsigned int lock_mask = (EXTPLL_CSR_LOCK | EXTPLL_CSR_UNLOCK);
        reg.write(EXTPLL_CSR, EXTPLL_CSR_ENA_WE); // Write the enable to 0, since the subsequent rising edge will auto-cal the VCO
        reg.read(EXTPLL_CSR); // Just to make sure it gets out
        reg.write(EXTPLL_CSR, EXTPLL_CSR_ENA_WE | EXTPLL_CSR_ENA); // Enable it, the rising edge also auto-cal's the VCO
        Cosmos::MicroSecDelay::wait(reg.getTag(500).get());
        // Clear the lock/unlock bits
        reg.write(EXTPLL_CSR, lock_mask);
        Cosmos::MicroSecDelay::wait(reg.getTag(10).get());
        // Tell the PLL to re-sync
        reg.write(EXTPLL_CSR, EXTPLL_CSR_SYNC);
        Cosmos::MicroSecDelay::wait(reg.getTag(50).get());
        // Clear the lock/unlock bits
        reg.write(EXTPLL_CSR, lock_mask);
        Cosmos::MicroSecDelay::wait(reg.getTag(10).get());
        // Loop till its lock again (could take 1 to 3 loops)
        int lockLoop(0);
        if (!hwc.isSimMode()) { // Todo - Make a status item for this bit if we use it in more than a couple places
            for (lockLoop = 0; lockLoop < 100 && (reg.read(EXTPLL_CSR) & lock_mask) != EXTPLL_CSR_LOCK;lockLoop++) {
                reg.write(EXTPLL_CSR, lock_mask);
                Cosmos::MicroSecDelay::wait(100);
            }
        }
        if (lockLoop >= 100) {
            std::stringstream detail;
            detail<<"not locked: slot "<<slot;
            //std::cout<<detail.str()<<std::endl;
            COSMOS_THROW(Cosmos::RuntimeError, "EXTPLL lock", detail.str());
        }

        // Call Spear Training after the Seg1 Reset
        Core::Resource slotRsrc (*slotItr);
        slotRsrc &= instr.getInstrInfo().getManagedResources(); // knock out slot resources, to obtain "normal" pins
        for (LTXC::Core::SegmentRsrcIter segItr(slotRsrc); !segItr.atEnd(); ++segItr ) {
            Core::HWContext::ResourcePusher pushit(hwc, *segItr);
            LTXC::PHX_GX1::GX1SpearTraining trainer(segItr.getRsrcId());
            try {
                trainer.Train (hwc);
            }
            catch (Cosmos::BaseException &err) {
                std::cout << "Exception raised during GX1 Pattern Generator and PE training." << std::endl;
                std::cout << err.what() << std::endl;
            }
        }
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1ConfigSupport::ResetExtPllUnlock end"));    
}


// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
GX1ConfigSupport::GxPllSyncItaDvr::GxPllSyncItaDvr(GX1ConfigSupport &p):
    PllSyncSupport(p)
{
}

GX1ConfigSupport::GxPllSyncItaDvr::~GxPllSyncItaDvr()
{
}

void GX1ConfigSupport::GxPllSyncItaDvr::invokePllReset(const Cosmos::Token&, Core::ItaContext &cxt)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GxPllSyncItaDvr::invokePllReset begin"));
    GX1ConfigSupport::ResetExtPllUnlock(cxt.getHWContext());
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GxPllSyncItaDvr::invokePllReset end"));
}

void GX1ConfigSupport::GxPllSyncItaDvr::getPllCheck(const Cosmos::Token&, bool &check, Core::ItaContext &cxt)
{
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1ConfigSupport::getPllCheck begin"));    
    check = true;
    static int display_check_and_clear_status = -1;
    if (display_check_and_clear_status < 0) {
        const char *display_check_and_clear_status_str = getenv("GX1_DISPLAY_CHECK_AND_CLEAR_STATUS");
        display_check_and_clear_status = (display_check_and_clear_status_str != NULL) ? 1 : 0;
    }

    Core::Resource rsrc(cxt.getHWContext().getResource());
    LTXC::Core::TesterBus::ErrorStatus estat;
    LTXC::Core::HWContext& hwc(cxt.getHWContext());
    for (LTXC::Core::InstrItemRsrcIter itemIter(rsrc); !itemIter.atEnd(); ++itemIter) { // Iterate across all instruments
        LTXC::Core::Instrument &instr(itemIter.getInstrument()); // Get the instrument object
        LTXC::Core::HWContext::ResourcePusher push(hwc, *itemIter); // Push the resource on the context
        instr.fastReset(hwc); // Invoke its fastReset
        instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
    }
    // Temp. code, till checkAndClearStatus() is called from system driver
    // Build the error message for reporting ErrorStatus
    if (display_check_and_clear_status) {
        bool hasError = false;
        std::ostringstream ostr;
        ostr << "GX1 driver detected following error during END_OF_TEST event:" << std::endl;
        for (LTXC::Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
            for (LTXC::Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
                hasError = true;
                if (sitr->first < 0) ostr <<" System: 0x";
                else ostr <<" Slot[" << sitr->first << "]: 0x";
                ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
            }
        }
        if (hasError) {
            // UTL_ReportExtValidationError(ostr.str().c_str());
            std::cout << ostr.str().c_str() << std::endl;
        }
    }
    // StopSequencer
    LTXC::Core::Register &reg(hwc.getRegister());
    for (LTXC::Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(LTXC::PHX_GX1::SEG1::STG::VGEN_CSR, LTXC::PHX_GX1::SEG1::STG::VGEN_CSR_CPU_HALT); // initiate sequencer stop
    }
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1ConfigSupport::getPllCheck end"));    
}



// ---------------------------------------------------------------------------
