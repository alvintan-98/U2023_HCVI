/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiRegVerilogSim.h" // Assure can compile standalone

using namespace LTXC;
using Phoenix::VerilogInstrSim;

//------------------------------------------------------------------------------
namespace {
	class PciConfig : public Core::PciDevice::ConfigSpace {
		Cosmos::CapArea::Pointer _pciCap;
	public:
		PciConfig(Cosmos::CapArea::Pointer cap) {
			//: _pciCap(cap->getArea("PCI")) {
			//_pciCap->setI("BDF", 1); // Point to the instrument PCI space, also assures valid connection.
		}
		~PciConfig() {}

		void wr8(unsigned int offs, unsigned char value) {
			union {
				int           whole;
				unsigned char byte[4];
			} splitter;
			splitter.whole = rd32(offs & 0xfffc);
			splitter.byte[offs&3] = value;
			wr32(offs & 0xfffc, splitter.whole);
		}
		unsigned char rd8(unsigned int offs) {
			union {
				int           whole;
				unsigned char byte[4];
			} splitter;
			splitter.whole = rd32(offs & 0xfffc);
			return splitter.byte[offs&3];
		}

		void wr32(unsigned int offs, unsigned int value) {
			return;
			_pciCap->cacheI("Addr",   offs);
			_pciCap->setI  ("Access", value);
		}
		unsigned int rd32(unsigned int offs) {
			return 0;
			int value;
			_pciCap->cacheI("Addr",   offs);
			_pciCap->getI  ("Access", value);
			return value;
		}

		void *getBar(unsigned int idx) { return 0; }
		int getBarSize(unsigned int idx) { return 0; }
	        int devIoctl(int, int, void*) { return 0; }

	private: // Disallow copying of any type.
		PciConfig(const PciConfig&);
		PciConfig &operator=(const PciConfig&);
	};
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
VerilogInstrSim::VerilogInstrSim(Phoenix::InstrumentPciFabric &pci, Cosmos::CapArea::Pointer cap):
	_wrappedFabric(pci)
{
	//PciDevice(iInfo, name, new PciConfig(cap)), _simCap(cap)
	// pull slot info from cfg space if needed.
}

VerilogInstrSim::~VerilogInstrSim()
{
}


//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
VerilogInstrSim::CpiSegment::CpiSegment(VerilogInstrSim &par, int id, const XDB::RegisterTable &regs):
	CpiRegBus(par.getCpiDevice().getInstrInfo(), id, par, regs), _parent(par) 
	//_segCap(pci.capCon()->getArea("BAR")), {
	//_segCap->setI("Id",id); // Set Id, which assures valid connection.
{
}

VerilogInstrSim::CpiSegment::~CpiSegment()
{
}

//------------------------------------------------------------------------------
void VerilogInstrSim::CpiSegment::write(unsigned int hwaddr, unsigned int value)
{
	return;
	_segCap->cacheI("Addr", hwaddr);
	_segCap->setI  ("Data", value);
}

void VerilogInstrSim::CpiSegment::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	return;
	_segCap->cacheI("Addr", hwaddr);
	_segCap->setLL ("Data", value);
}

unsigned int VerilogInstrSim::CpiSegment::read(unsigned int hwaddr)
{
	return 0;
	int value;
	_segCap->cacheI("Addr", hwaddr);
	_segCap->getI  ("Data", value);
	return value;
}

Cosmos::ulong64 VerilogInstrSim::CpiSegment::read64(unsigned int hwaddr)
{
	return 0;
	Cosmos::long64 value;
	_segCap->cacheI("Addr", hwaddr);
	_segCap->getLL ("Data", value);
	return value;
}

void VerilogInstrSim::CpiSegment::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	RegisterBus::dmaWrite(hwaddr, arr); // For now let default emulation handle DMA.
}

void VerilogInstrSim::CpiSegment::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	RegisterBus::dmaRead(hwaddr, arr); // For now let default emulation handle DMA.
}

void VerilogInstrSim::CpiSegment::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	RegisterBus::dmaScatter(arr); // Use default interface to break up buffer.
}

void VerilogInstrSim::CpiSegment::dmaAccess(const Core::DmaAccessBuffer &buf, Cosmos::ArrayOfInt &rarr) 
{
	RegisterBus::dmaAccess(buf, rarr);  // Use default interface to break up buffer.
}

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
