#include "DPIN96RegRW.h"
#include <cassert>

#include "DPIN96_BI.h"
#include "testerbus/hwaccess/HWContext.h"       // HWContext
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace csc;
using namespace LTXC;

bool readDPIN96Reg(Core::RegisterBus & dmdBus, UINT32 pageSel, UINT32 addr, UINT32 &data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, pageSel);
    data = reg.read(addr);
    return true;
}

bool writeDPIN96Reg(Core::RegisterBus & dmdBus, UINT32 pageSel, UINT32 addr, UINT32 data)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );
    reg.write(BI_PAGE, pageSel);
    reg.write(addr, data);
    return true;
}
