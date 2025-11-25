/*************************************************************************\    
* (c) Copyright 2016-2016 Xcerra Corp, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Xcerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Xcerra.  All Rights Reserved.                                      *
\*************************************************************************/    
#include "Plx8734.h" // 1st include to assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Core::Plx8734;

namespace {
	// JTag interface control, 15MHz max, 23 bit instruction, no userCode.
	const std::string _typeName("Plx8734");
	const Core::JTagDevice::DevControl _jtag8734(_typeName, 15, 23, 0x7fbfff, 0x7fbfff, 0x3, 0x1);

	const unsigned int GPIO_00_09_CTL     = 0x600;
	const unsigned int GPIO_10_11_CTL     = 0x604;
	const unsigned int GPIO_00_11_INP     = 0x61C;
	const unsigned int GPIO_00_11_OUT     = 0x624;
	const unsigned int PORT_LINK_CAP  = 0x0074;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8734::Plx8734(Core::PciDevice *pci):
	PlxSwitch(pci)
{
}

Plx8734::~Plx8734()
{
}

const std::string &Plx8734::typeName() const
{
	return _typeName;
}

const Core::JTagDevice::DevControl &Plx8734::getJTagDevControl()
{
	return _jtag8734;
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

void Plx8734::setGPIOCtl(Core::HWContext &hwc, Cosmos::ulong64 mask, bool outMode)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	_updGCtrl(reg, GPIO_00_09_CTL, mask & 0x3ff, outMode); // Bits 0-9
	mask >>= 10;
	_updGCtrl(reg, GPIO_10_11_CTL, mask & 0x3, outMode); // Bits 10-11
}
      
void Plx8734::writeGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask, Cosmos::ulong64 data) 
{
	data &= mask;
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	if (mask & 0xfff) {
		unsigned int bits(data & 0xfff);
		reg.write(GPIO_00_11_OUT, bits);
	}
}

Cosmos::ulong64 Plx8734::readGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());

	Cosmos::ulong64 whole(0);
	if (mask & 0x0000000000000fffLL)
		whole |= (reg.read(GPIO_00_11_INP) & 0x00000fff);
	return whole & mask;
}

//-----------------------------------------------------------------------------
void Plx8734::_determineConfig() // A potential enhancment would be to start with the total number of lanes then subtract each ports actual width until it reaches 0
{
	_portConfig.clear();
	bool simMode(TesterBusIf().isSimMode());
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(int i(0); i<8; ++i) {
		//Stop uninitialize memory read in simulation mode (purify/valgrind).
		if (simMode) bar.wr32(((i * 0x1000) + PORT_LINK_CAP),0);
		unsigned int width((bar.rd32((i * 0x1000) + PORT_LINK_CAP) >> 4) & 0x3f);
		if (width && (width != 0x3f))
			_portConfig[i]=width;
	}
}

