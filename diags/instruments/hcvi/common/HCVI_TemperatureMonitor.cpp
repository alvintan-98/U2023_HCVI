/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_TemperatureMonitor.cpp
//
// Purpose: Datalog all HCVI temperature sensors
//
//////////////////////////////////////////////////////////////////////////
#include "HCVI_TemperatureMonitor.h"
#include "../check/HCVI_CheckTestIdRegistry.h"
#include "cap/area/CapArea.h"
#include "cap/worker/capconnect/RootNavigator.h"
#include "cosmlib/thread_support/ThreadTagger.h"
#include "genericDlog.h"                 // for GenericDlog
#include "HCVI_CalVrfTestIdRegistry.h"
#include "HCVI_DiagUtil.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/i2c/I2cTempLM75.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "UDSDiagSupport.h"              // DiagSupportLib::GetTaskParameter
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"

using namespace LTXC;
using namespace DCV;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace LTXC::Core::TestSupport;
// ---------------------------------------------------------------------------
namespace {
    class SystemSrvRoot
    {
    public:
        static SystemSrvRoot &get()
        {
            static SystemSrvRoot *self(new SystemSrvRoot); // Compiler assures one time thread-safe instantiation.
            return *self;
        }

        Cosmos::CapArea::Pointer svrCap;
        SystemSrvRoot(const SystemSrvRoot &) = delete;            // no copies
        SystemSrvRoot &operator=(const SystemSrvRoot &) = delete; // no assignment

    private:
        SystemSrvRoot(Cosmos::Token const &token = "ITA.hw.Phoenix.Power")
        {
            std::ostringstream stm;
            svrCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader();
            if (!svrCap.valid())
            {
                svrCap = Cosmos::CapArea::rootArea("LocalOnly");
                stm << "SystemSrvRoot-Local";
            }
            else
                stm << "SystemSrvRoot-cmiServer";
            if (!svrCap.valid())
            {
                // throw error
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Encountered an unknown exception in SystemSrvRoot");
            }
            svrCap->setAreaName(token);
            Cosmos::ThreadTagger() << svrCap.get() << ' ' << stm.str() << std::endl;
            return;
        }
        ~SystemSrvRoot() {}
    };
}
LTXC::DCVAPI::DiagStatus HCVI_TemperatureMonitor::Execute(const utl_IPinML& iPins)
{
    int dcvMode = 0;
    bool testPassed(true);
    
    DiagSupportLib::GetTaskParameter("DcvMode", dcvMode, 1 /*default*/);

    if (dcvMode == DCV::checker)
        GenericDlog::useRegistry(HCVI_ck_Registry);
    else
        GenericDlog::useRegistry(HCVI_cal_vrf_Registry);

    DCV::GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

    Cosmos::CapArea::Pointer &pwrIta(SystemSrvRoot::get().svrCap);
    for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
        Cosmos::ArrayOfInt swIds;
        Cosmos::ArrayOfString names;
        Cosmos::ArrayOfDouble temps;
        // read the temperature available only from CapArea of the system server
        pwrIta->setS("HWContext.Resource", slotItr.getRsrcId().getName().c_str());
        pwrIta->getIarray("Sensor", swIds, 0, 0);
        pwrIta->getSarray("Sensor", names, 0, 0);
        pwrIta->getDarray("Sensor", temps, 0, 0);

        // temps and swIds, names should be the same size
        for (int idx(0), len(temps.size()); idx < len; ++idx) {
            std::string const &name(names[idx]);
            double expValue(0.0), loLim(0.0), hiLim(0.0);
            DiagSupportLib::GetTaskLimits(name.c_str(), expValue, loLim, hiLim, 0.0, 0.0, 0.0);
            std::ostringstream dLogMsg;
            dLogMsg << name << " Temperature";

            int const swIdx(swIds[idx]);
            int testId(swIdx * 100);
            testPassed &= GenericDlog::DLog(
                /* testID   */ testId,
                /* slot     */ slotItr->getSlotId(),
                /* chan     */ 0, // Read Temp sensor per slot, therefore set chan=0.
                /* value    */ (HCVI_DcvUtil::isSim()) ? expValue : temps[idx],
                /* expected */ expValue,
                /* loLim    */ loLim,
                /* hiLim    */ hiLim,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_DEGREE,
                /* comment  */ dLogMsg.str().c_str());
        }
    }
    
    return testPassed ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

//-----------------------------------------------------------------------------
