#ifndef _PHOENIX_DMD_REGSIM_H_
#define _PHOENIX_DMD_REGSIM_H_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Implementation of LTXC::Phoenix::Diamond RegBus Simulator
 *   uses a simple / fast memTable for all register data.
 *    Each instrument type is required to provide a SimMapper object.
 *     This maps the register/resource to the approprate memory location.
 *
 *   *** Could be extended to support RegTable setup as CpiRegSim does,
 *   ***  but this requires XML register data updates which is not 
 *   ***  warrented for legacy instruments, so keeping it simple for now.
 *
*/
#include "DmdRegisterDirector.h"

namespace LTXC {
	namespace Phoenix {

		class DmdSimRegDirector : public DmdRegisterDirector {
			Diamond::DmdSimRegMapper &_simMapper;
		public:
			DmdSimRegDirector(Core::PciDevice&, Diamond::DmdSimRegMapper&);
			~DmdSimRegDirector();

			void assignRsrcId(const Core::ResourceId&); // Used for init purposes.

			// Simulation address mapping.
			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

			// Simulation fast access methods.
			void write  (unsigned int hwaddr, unsigned int value);
			unsigned int read(unsigned int hwaddr);
			void dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt&);
			void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);
			void memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt&);
			void memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt&);

			// No fast access support.  Let baseclass emulate to read/write.
			//void write64(unsigned int hwaddr, Cosmos::ulong64);
			//volatile Cosmos::ulong64 read64(unsigned int hwaddr);
			//void dmaScatter(const Core::ConstDmaScatterArray&);
			//void dmaAccess (const Core::DmaAccessBuffer&, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			DmdSimRegDirector(const DmdSimRegDirector&);
			DmdSimRegDirector &operator=(const DmdSimRegDirector&);
		};
	}
}
#endif // _PHOENIX_DMD_REGSIM_H_
