#include "HPRF_HWSupport.h"

#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::HPRF_HWSUPPORT;

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

// Intput: rackNum = 1..2, enclosureNum = 1..4
// Return: true if enclosure for given rackNum, enclosureNum isAlive, false otherwise
bool HPRF_HWSupport::
IsEnclosureAlive(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */)
{
    Core::Resource myRsrc("THOR_RF");
    if ((myRsrc.any()) &&
        ((rackNum >= 1) && (rackNum <= HPRF_HWSupport::MAX_RACKS)) &&
        ((enclosureNum >= 1) && (enclosureNum <= HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK))) {
        Core::Instrument &myInstr(myRsrc.getFirstResourceItem().getInstrInfo().getInstr());
        int enclosureIndex1Based = enclosureNum + (rackNum - 1) * HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
        std::stringstream moduleNameStream;
        moduleNameStream << "HPRFEnc" << enclosureIndex1Based;
        InstrumentModule *myModulePtr = myInstr.findModule(moduleNameStream.str());
        if (myModulePtr != NULL) {
            Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            return (myModulePtr->isAlive(hwc));
        }
    }
    return false;
}

// ---------------------------------------------------------------------------

// Debug APIs for driver, dcv for adding trace merker in register sim trace
void HPRF_HWSupport::
TraceMarker(std::string const &traceMarker)
{
    if (Core::TesterBus::TesterItf::isLoggingOn()) {
        Cosmos::AutoLog log;
        log << "TraceMark: " << traceMarker << std::endl;
    }
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
