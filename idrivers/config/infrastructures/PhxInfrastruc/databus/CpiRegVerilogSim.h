#ifndef _PHOENIX_CPI_VERILOGCONNECT_REGBUS_H_
#define _PHOENIX_CPI_VERILOGCONNECT_REGBUS_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPI RegisterBus connector to an instrument level VerilogSimulator.
 *   The simulator is managed thru the given VerilogConnect::PCIDevice 
 *   which owns the (CAP) connection to the Instrument simulator.
 *
*/
#include "CpiRegisterBus.h"
#include "cap/area/CapArea.h"

namespace LTXC
{
	namespace Phoenix {

		//---------------------------------------------------------
		// One Verilog simulator object represents
		//  one PCI device, which is one Instrument.
		// The system can support multiple simulators.
		class VerilogInstrSim : public InstrumentPciFabric {
			InstrumentPciFabric &_wrappedFabric;
			Cosmos::CapArea::Pointer _simCap;

		public:
			VerilogInstrSim(InstrumentPciFabric&, Cosmos::CapArea::Pointer);
			~VerilogInstrSim();

			Cosmos::CapArea::Pointer capConnect() { return _simCap; }

			//---------------------------------------------------------
			class CpiSegment : public CpiRegBus {
				Cosmos::CapArea::Pointer _segCap;
				VerilogInstrSim &_parent;

			public:
				CpiSegment(VerilogInstrSim&, int id, const XDB::RegisterTable &);
				~CpiSegment();

				void write  (unsigned int hwaddr, unsigned int value);
				void write64(unsigned int hwaddr, Cosmos::ulong64 value);
				unsigned int read(unsigned int hwaddr);
				Cosmos::ulong64 read64(unsigned int hwaddr);

				void dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
				void dmaRead   (unsigned int hwaddr,            Cosmos::ArrayOfInt&);
				void dmaScatter(const Core::ConstDmaScatterArray&);
				void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

			private: // Disallow copying of any type.
				CpiSegment(const CpiSegment&);
				CpiSegment &operator=(const CpiSegment&);
			};

		private: // Disallow copying of any type.
			VerilogInstrSim(const VerilogInstrSim&);
			VerilogInstrSim &operator=(const VerilogInstrSim&);
		};
	}
}
#endif //_PHOENIX_CPI_VERILOGCONNECT_REGBUS_H_
