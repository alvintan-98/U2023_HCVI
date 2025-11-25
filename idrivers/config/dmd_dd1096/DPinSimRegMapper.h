#ifndef _DIAMOND_DPIN96_SIM_REGMAPPER_H_
#define _DIAMOND_DPIN96_SIM_REGMAPPER_H_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  DPin Sim Register Mapper, linking to the legacy dmd/device layer simulator.
 *
*/
#include "config/infrastructures/DmdInfrastruc/databus/DmdSimRegMapper.h"

namespace LTXC {
	namespace Diamond {

		class DPinSimRegMapper : public DmdSimRegMapper {
			const Core::InstrumentInfo &_iInfo;
			int _lastPage;
		public:
			DPinSimRegMapper(const Core::InstrumentInfo&);
			~DPinSimRegMapper();

			int getMemSize() const;
			unsigned int mapToMem(unsigned int, Core::Register&) const;
			int getCopyRng(unsigned int baseAddr, int reqSize) const;

			void doInit();
			void write(void*, unsigned int, unsigned int value);
			unsigned int read(void*, unsigned int);
			void dmaWr(void*, unsigned int, const Cosmos::ConstArrayOfInt&);
			void dmaRd(void*, unsigned int, Cosmos::ArrayOfInt&);
			void blkWr(void*, unsigned int, const Cosmos::ConstArrayOfInt&);
			void blkRd(void*, unsigned int, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			DPinSimRegMapper(const DPinSimRegMapper&);
			DPinSimRegMapper &operator=(const DPinSimRegMapper&);
		};
	}
}
#endif // _DIAMOND_DPIN96_SIM_REGMAPPER_H_
