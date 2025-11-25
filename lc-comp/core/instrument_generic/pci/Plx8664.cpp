/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "Plx8664.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using Core::Plx8664;

namespace {
	// JTag interface control, 10MHz max, 30 bit instruction, no userCode.
	const std::string _typeName("Plx8664");
	const Core::JTagDevice::DevControl _jtag8664(_typeName, 10, 30, 0x3ffffffe, 0x3ffffffe, 0x3, 0x1);

	const unsigned int GPIO_00_09_CTL     = 0x600;
	const unsigned int GPIO_10_19_CTL     = 0x604;
	const unsigned int GPIO_20_23_CTL     = 0x608;
	const unsigned int GPIO_24_33_CTL     = 0x60C;
	const unsigned int GPIO_34_42_CTL     = 0x610;
	const unsigned int GPIO_00_23_INP     = 0x61C;
	const unsigned int GPIO_24_42_INP     = 0x620;
	const unsigned int GPIO_00_23_OUT     = 0x624;
	const unsigned int GPIO_24_42_OUT     = 0x628;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8664::Plx8664(Core::PciDevice *pci):
	PlxSwitch(pci)
{
}

Plx8664::~Plx8664()
{
}

const std::string &Plx8664::typeName() const
{
	return _typeName;
}

const Core::JTagDevice::DevControl &Plx8664::getJTagDevControl()
{
	return _jtag8664;
}

//-----------------------------------------------------------------------------
namespace {
	void _updGCtrl(Core::Register &reg, int addr, unsigned int msk, bool outMode) {
		if (!msk) return;
		unsigned int curVal(reg.read(addr));
		unsigned int newVal(curVal);
		for(unsigned int bit=1, chg=7; (msk != 0); bit<<=1, chg<<=3) 
			if (msk & bit) { // Need to control this bit.
				msk    &= ~bit;	// Knock out of control list.
				newVal &= ~chg;	// Knock out register control bits.
				if (outMode) newVal |= chg & 0x24924924; // Actual direction control bits
			}
		reg.write(addr, newVal);
	}
}

void Plx8664::setGPIOCtl(Core::HWContext &hwc, Cosmos::ulong64 mask, bool outMode)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	_updGCtrl(reg, GPIO_00_09_CTL, mask & 0x3ff, outMode); // Bits 0-9
	mask >>= 10;
	_updGCtrl(reg, GPIO_10_19_CTL, mask & 0x3ff, outMode); // Bits 10-19
	mask >>= 10;
	_updGCtrl(reg, GPIO_20_23_CTL, mask & 0x00f, outMode); // Bits 20-23
	mask >>= 4;
	_updGCtrl(reg, GPIO_24_33_CTL, mask & 0x3ff, outMode); // Bits 24-33
	mask >>= 10;
	_updGCtrl(reg, GPIO_34_42_CTL, mask & 0x1ff, outMode); // Bits 34-42
}
      
void Plx8664::writeGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask, Cosmos::ulong64 data) 
{
	data &= mask;
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	if (mask & 0xffffff) {
		unsigned int bits(data & 0xffffff);
		reg.write(GPIO_00_23_OUT, bits);
	}
	data >>= 24;
	mask >>= 24;
	if (mask & 0x7ffff) {
		unsigned int bits(data & 0x7ffff);		
		reg.write(GPIO_24_42_OUT, bits);
	}
}

Cosmos::ulong64 Plx8664::readGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());

	Cosmos::ulong64 whole(0);
	if (mask & 0x000007ffff000000LL) {
		whole  = (reg.read(GPIO_24_42_INP) & 0x0007ffff);
		whole <<= 24;
	}
	if (mask & 0x0000000000ffffffLL)
		whole |= (reg.read(GPIO_00_23_INP) & 0x00ffffff);
	return whole & mask;
}

//-----------------------------------------------------------------------------
