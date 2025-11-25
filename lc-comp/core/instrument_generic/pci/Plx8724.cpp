/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include "Plx8724.h" // 1st include to assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Core::Plx8724;

namespace {
	// JTag interface control, 15MHz max, 23 bit instruction, no userCode.
	const std::string _typeName("Plx8724");
	const Core::JTagDevice::DevControl _jtag8724(_typeName, 15, 23, 0x7fbfff, 0x7fbfff, 0x3, 0x1);

	const unsigned int PORT_LINK_CAP  = 0x0074;
    unsigned int portIdxMap[] = {0, 1, 2, 3, 8, 9, 10}; // Ports are not linear
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Plx8724::Plx8724(Core::PciDevice *pci):
        Core::Plx8734(pci)
{
}

const std::string &Plx8724::typeName() const
{
	return _typeName;
}

const Core::JTagDevice::DevControl &Plx8724::getJTagDevControl()
{
	return _jtag8724;
}

//-----------------------------------------------------------------------------
void Plx8724::_determineConfig() // A potential enhancment would be to start with the total number of lanes then subtract each ports actual width until it reaches 0
{
	_portConfig.clear();
	bool simMode(TesterBusIf().isSimMode());
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(int i(0); i<7; ++i) {
		//Stop uninitialize memory read in simulation mode (purify/valgrind).
		if (simMode) bar.wr32(((portIdxMap[i] * 0x1000) + PORT_LINK_CAP),0);
		unsigned int width((bar.rd32((portIdxMap[i] * 0x1000) + PORT_LINK_CAP) >> 4) & 0x3f);
		if (width && (width != 0x3f))
			_portConfig[portIdxMap[i]]=width;
	}
}

