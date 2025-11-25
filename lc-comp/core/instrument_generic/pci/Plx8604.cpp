/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Plx8604.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using Core::Plx8604;

namespace {
	// JTag interface control, 10MHz max, 29 bit instruction, no userCode.
	const std::string _typeName("Plx8604");
	const Core::JTagDevice::DevControl _jtag8604(_typeName, 10, 29, 0x1ffffffe, 0x1ffffffe, 0x3, 0x1);

	const unsigned int GPIO_00_15_CTL     = 0x62C;
	const unsigned int GPIO_16_30_CTL     = 0x630;
	const unsigned int GPIO_00_30_DBNC    = 0x638;
	const unsigned int GPIO_00_15_INP     = 0x63C;
	const unsigned int GPIO_16_30_INP     = 0x640;
	const unsigned int GPIO_00_15_OUT     = 0x644;
	const unsigned int GPIO_16_30_OUT     = 0x648;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8604::Plx8604(Core::PciDevice *pci):
	PlxSwitch(pci)
{
}

Plx8604::~Plx8604()
{
}

const std::string &Plx8604::typeName() const
{
	return _typeName;
}

const Core::JTagDevice::DevControl &Plx8604::getJTagDevControl()
{
	return _jtag8604;
}

//-----------------------------------------------------------------------------
namespace {
	void _updGCtrl(Core::Register &reg, int addr, unsigned int msk, bool outMode) {
		if (!msk) return;
		unsigned int curVal(reg.read(addr));
		unsigned int newVal(curVal);
		for(unsigned int bit=1, chg=3; (msk != 0); bit<<=1, chg<<=2) 
			if (msk & bit) { // Need to control this bit.
				msk    &= ~bit;	// Knock out of control list.
				newVal &= ~chg;	// Knock out register control bits.
				if (outMode) newVal |= chg & 0xaaaaaaaa; // Actual direction control bits
			}
		reg.write(addr, newVal);
	}
}

void Plx8604::setGPIOCtl(Core::HWContext &hwc, unsigned int mask, bool outMode)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	_updGCtrl(reg, GPIO_00_15_CTL, mask & 0xffff, outMode); // Bits 0-15
	mask >>= 16;
	_updGCtrl(reg, GPIO_16_30_CTL, mask & 0x6001, outMode); // Bits 16,29,30
}
      
void Plx8604::writeGPIO(Core::HWContext &hwc, unsigned int mask, unsigned int data) 
{
	data &= mask;
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	if (mask & 0x0000ffff) {
		unsigned int bits(data & 0xffff);
		reg.write(GPIO_00_15_OUT, bits);
	}
	data >>= 16;
	mask >>= 16;
	if (mask & 0x6001) {
		unsigned int bits(data & 0x6001);		
		reg.write(GPIO_16_30_OUT, bits);
	}
}

unsigned int Plx8604::readGPIO(Core::HWContext &hwc, unsigned int mask) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());

	unsigned int whole(0);
	if (mask & 0x60010000) {
		whole  = (reg.read(GPIO_16_30_INP) & 0x6001);
		whole <<= 16;
	}
	if (mask & 0x0000ffff)
		whole |= (reg.read(GPIO_00_15_INP) & 0x00ffffff);
	return whole & mask;
}

//-----------------------------------------------------------------------------
