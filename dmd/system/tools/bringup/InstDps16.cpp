// InstDps16.cpp: implementation of the CSCInstDps16 class.
//
//////////////////////////////////////////////////////////////////////

#include "InstDps16.h"

#include "CErrorException.h"
#include "testerbus/manager/ThreadInfo.h"

using namespace LTXC;

//===============================================================================
//              CSCInstDps16 
//===============================================================================
IMPLEMENT_DYNAMIC_CLASS(CSCInstDps16, CSCInstrument)

int CSCInstDps16::m_iInstDps16s = 0;

CSCInstDps16::CSCInstDps16()
{
}


#if defined(DEVICE_DRIVER)

CSCInstDps16::CSCInstDps16(unsigned int uiBoaedIndex,
                           const CSCTHConfigMap::SlotConfigMap & slotConfigMap):
CSCInstrument(uiBoaedIndex, slotConfigMap)
{
	++m_iInstDps16s;
}
#endif //DEVICE_DRIVER

CSCInstDps16::~CSCInstDps16()
{
	--m_iInstDps16s;
}

bool
CSCInstDps16::InstSendMessage(CSCInstMessage * pInstMsg)
{
    unsigned int *operand = NULL;
    unsigned int numData = 0;

    pInstMsg->getOperands(operand, numData);
#if defined(DEVICE_DRIVER)
    DMD_TRY 

		Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
		Core::Register &reg(hwc.getRegister());

		csc::UINT addr = 0x2000; // DPS message interface address.
		csc::UINT16 msgLength = 2 + numData;
		csc::UINT32 msgCommand((msgLength << 16) | (pInstMsg->getOpcode() & 0xff));
		unsigned char ucModifiers = pInstMsg->getModifiers();
		msgCommand |= (((ucModifiers & 1) << 9) | ((ucModifiers & 2) << 7));
		csc::UINT32 signalID  = (pInstMsg->getInstType() << 24) | pInstMsg->getGroupNum();

		reg.setRegisterBus( m_dmdBus );
		reg.write(addr, msgCommand);
		reg.write(addr, signalID);
		for(csc::UINT32 cnt = 0; cnt < numData; cnt++) {
			csc::UINT32 writeData = operand[cnt];
			reg.write(addr, writeData);
		}

    DMD_CATCH
#endif // DEVICE_DRIVER
    return true;
}


