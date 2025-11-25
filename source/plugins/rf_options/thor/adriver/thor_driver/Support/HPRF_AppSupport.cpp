#include "HPRF_AppSupport.h"

#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/resource/Resource.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/instrument/InstrumentId.h"

#include "Unison.h"

using namespace LTXC;
using namespace HPRF_APPSUPPORT;

namespace {

    const int ENCLOSURE_SELECT_PSEUDO_REG_ADDR(16);
    bool _verbose(false);

    // Where GetBroadcastBus() will obtain register bus named "EncBCastBus" from the
    //     installed "THOR_RF" tester-bus resource (i.e., TIB1, TIB2 or DI)

    // Static method to return installed THOR_RF instruments BROADCAST_BUS
    Core::RegisterBus& __GetBroadcastBus()
    {
        if (_verbose) std::cout << "Enter __GetBroadcastBus()" << std::endl;
        Core::Resource ThorRsrc("THOR_RF");
        if (ThorRsrc.empty()) return Core::RegisterBus::getNullBus();

        Core::Instrument& ThorInst(ThorRsrc.getFirstResourceItem().getInstrInfo().getInstr());
        if (_verbose) std::cout << "Exit  __GetBroadcastBus()" << std::endl;
        return (ThorInst.getRegisterBusByName("EncBCastBus"));
    }

    Core::RegisterBus& GetBroadcastBus()
    {
        static Core::RegisterBus& BroadCastBus(__GetBroadcastBus());
        return BroadCastBus;
    }
    
    std::string HPRFInstrumentName()
    {
        bool isResourceValid(false);
        Core::Resource ThorRsrc("THOR_RF", &isResourceValid);
        if (isResourceValid) {
            const Core::InstrumentId& ThorInstrId(ThorRsrc.getFirstResourceItem().getInstrInfo().getId());
            return ThorInstrId.getName();
        }
        return "";
    }

} // namespace

// ---------------------------------------------------------------------------
// Definition for class HPRF_HWAccessDUTBusContext
// ---------------------------------------------------------------------------

HPRF_AppSupport::HPRF_HWAccessDUTBusContext::
HPRF_HWAccessDUTBusContext()
{
    if (_verbose) std::cout << "Enter HPRF_HWAccessDUTBusContext::HPRF_HWAccessDUTBusContext()" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(GetBroadcastBus());
    unsigned int encSelect(reg.read(16)); //Read last setup enclosureSelect.
    reg.write(17, encSelect); // Use last update enclosureSelect.
    TIME.Wait(10e-6);  // TODP, This should be moved down to driver
    if (_verbose) std::cout << "Exit  HPRF_HWAccessDUTBusContext::HPRF_HWAccessDUTBusContext()" << std::endl;
}

// ---------------------------------------------------------------------------

HPRF_AppSupport::HPRF_HWAccessDUTBusContext::
~HPRF_HWAccessDUTBusContext()
{
    if (_verbose) std::cout << "Enter HPRF_HWAccessDUTBusContext::~HPRF_HWAccessDUTBusContext()" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(GetBroadcastBus());
    reg.write(17, 0); // Repoint back to loadboard DutBus, de-select all enclosures.
    if (_verbose) std::cout << "Exit  HPRF_HWAccessDUTBusContext::~HPRF_HWAccessDUTBusContext()" << std::endl;
}

// ---------------------------------------------------------------------------
// Definition for class HPRF_HWAccessI2CBusContext
// ---------------------------------------------------------------------------

HPRF_AppSupport::HPRF_HWAccessI2CBusContext::
HPRF_HWAccessI2CBusContext(int enclosure_id)
{
    if (_verbose) std::cout << "Enter HPRF_HWAccessI2CBusContext::HPRF_HWAccessI2CBusContext(enclosure_id=" << enclosure_id << ")" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(GetBroadcastBus());
    reg.write(18, 0x20 | enclosure_id); // Point loadboard.i2cBus to enclosure id#.
    if (_verbose) std::cout << "Exit  HPRF_HWAccessI2CBusContext::HPRF_HWAccessI2CBusContext(...)" << std::endl;
}

// ---------------------------------------------------------------------------

HPRF_AppSupport::HPRF_HWAccessI2CBusContext::
~HPRF_HWAccessI2CBusContext()
{
    if (_verbose) std::cout << "Enter HPRF_HWAccessI2CBusContext::~HPRF_HWAccessI2CBusContext()" << std::endl;
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(GetBroadcastBus());
    reg.write(18, 0); // Repoint loadboard.i2cBus to loadboard.
    if (_verbose) std::cout << "Exit  HPRF_HWAccessI2CBusContext::~HPRF_HWAccessI2CBusContext()" << std::endl;
}

// ---------------------------------------------------------------------------
// Definition for HPRF_AppSupport
// ---------------------------------------------------------------------------

void HPRF_AppSupport::
EnclosureSelect(unsigned int enclosureMask)
{
    if (_verbose) std::cout << "Enter HPRF_AppSupport::EnclosureSelect(enclosureMask=" << enclosureMask << ")" << std::endl;
    // Get access to the installed bus, write to psuedo enclosure select register
    Core::Register& reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.setRegisterBus(GetBroadcastBus());    // get instrument variation register bus

    // NOTE: On ThorRF TIB1/2, this will write site selection to CBIT 1..4
    //       On ThorRF DI, this writes to MainCpld.Reg1 (0x1, ThorRF Box Selection, 0-7)

    // ENCLOSURE_SELECT_PSEUDO_REG_ADDR(16) with enclosure bit-field for braodcasting
    // with Bit#n = 0 to deselect the #n+1 enclosure and
    //      Bit#n = 1 to select   the #n+1 enclosure
    reg.write(ENCLOSURE_SELECT_PSEUDO_REG_ADDR, enclosureMask);  // Psuedo register write
    if (_verbose) std::cout << "Exit  HPRF_AppSupport::EnclosureSelect(...)" << std::endl;
}

// ---------------------------------------------------------------------------

std::string HPRF_AppSupport::
GetHPRFInstrumentPartNumber()
{
    Core::Resource ThorRsrc("THOR_RF");
    if (ThorRsrc.empty()) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "No Thor RF resources detected!", UTL_VOID, NO_SITES, UTL_VOID);
        return "";
    }
    const Core::InstrumentId& ThorInstrId(ThorRsrc.getFirstResourceItem().getInstrInfo().getId());
    return (ThorInstrId.partNum()); // "979-1819" for HPRF DI, "974-1798" for TIB1, "999-2222" for TIB2
}

// ---------------------------------------------------------------------------

std::string HPRF_AppSupport::
GetHPRFInstrumentSerialNumber()
{
    Core::Resource ThorRsrc("THOR_RF");
    if (ThorRsrc.empty()) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "No Thor RF resources detected!", UTL_VOID, NO_SITES, UTL_VOID);
        return "";
    }
    const Core::InstrumentId& ThorInstrId(ThorRsrc.getFirstResourceItem().getInstrInfo().getId());
    return (ThorInstrId.serialNum()); // "########" for ThorRFDI
}

// ---------------------------------------------------------------------------

std::string HPRF_AppSupport::
GetHPRFInstrumentName()
{   
    static std::string instrumentName = HPRFInstrumentName();
    return instrumentName;
}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
