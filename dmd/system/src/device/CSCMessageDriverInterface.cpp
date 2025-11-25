#include "CSCMessageDriverInterface.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "DPIN96_BI.h"

using namespace csc;
using namespace LTXC;

namespace {
	CSCMessageDriverInterface *_pMsgDrvIf(0);
}

//**************************************************************************
// Our static access interface.
CSCMessageDriverInterface* CSCMessageDriverInterface::getInstance()
{
    if(!_pMsgDrvIf) _pMsgDrvIf = new CSCMessageDriverInterface();
    return _pMsgDrvIf;
}

CSCMessageDriverInterface::~CSCMessageDriverInterface()
{
}

CSCMessageDriverInterface::CSCMessageDriverInterface():
	_thCfg(*CSCTHConfigMap::getInstance())
{
}

//--------------------------------------------------------------------------
unsigned int CSCMessageDriverInterface::readData(int slot, int offset)
{
	const CSCTHConfigMap::SlotConfigMap &entry(getSlotConfig(slot));
	Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
	if ((!entry.doesExist())||(reg.isSimMode())) return 0; // Non-existent instr.
	reg.setRegisterBus(entry.get_m_instInfoPtr()->getInstr().getBus().getRegisterBus("DmdBus"));
	return reg.read(offset); 
}

unsigned int CSCMessageDriverInterface::readData(int slot, int offset, int page)
{
	const CSCTHConfigMap::SlotConfigMap &entry(getSlotConfig(slot));
	Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
	if ((!entry.doesExist())||(reg.isSimMode())) return 0; // Non-existent instr.
	reg.setRegisterBus(entry.get_m_instInfoPtr()->getInstr().getBus().getRegisterBus("DmdBus"));
	reg.write(BI_PAGE, page);
	return reg.read(offset); 
}

void CSCMessageDriverInterface::writeData(int slot, int offset, unsigned int data)
{
	const CSCTHConfigMap::SlotConfigMap &entry(getSlotConfig(slot));
	Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
	if ((!entry.doesExist())||(reg.isSimMode())) return; // Non-existent instr.
	reg.setRegisterBus(entry.get_m_instInfoPtr()->getInstr().getBus().getRegisterBus("DmdBus"));
	reg.write(offset, data); 
}

//--------------------------------------------------------------------------
