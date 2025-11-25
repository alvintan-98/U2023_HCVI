#pragma once
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Simulation address translator for Dmd boards, 
 *   Base structure supports a <Singleton> per-type existence,
 *    can be extended for usage as a per-instance mechanism.
 *   Used on both Diamond and Phoenix systems.
 *    Provides a simple / fast memTable for register data.
 *    Each instrument type is required to provide a SimMapper object.
 *     This maps the register/resource to the approprate memory location.
 *
 *   *** Could be extended to support RegTable setup as CpiRegSim does,
 *   ***  but this requires XML register data updates which is not 
 *   ***  warrented for legacy instruments, so keeping it simple for now.
 *
*/
#include "testerbus/hwaccess/Register.h"

namespace LTXC {
	namespace Diamond {

		class DmdSimRegMapper {
		public:
			DmdSimRegMapper();
			virtual ~DmdSimRegMapper();

			virtual int getMemSize() const =0;
			virtual unsigned int mapToMem(unsigned int, Core::Register&) const =0;
			virtual int getCopyRng(unsigned int baseAddr, int reqSize) const =0;

			static DmdSimRegMapper &getNullMapper();

			virtual void doInit();
			virtual void write(void*, unsigned int, unsigned int value);
			virtual unsigned int read(void*, unsigned int);
			virtual void dmaWr(void*, unsigned int, const Cosmos::ConstArrayOfInt&);
			virtual void dmaRd(void*, unsigned int, Cosmos::ArrayOfInt&);
			virtual void blkWr(void*, unsigned int, const Cosmos::ConstArrayOfInt&);
			virtual void blkRd(void*, unsigned int, Cosmos::ArrayOfInt&);

		private: // Disallow copies of any kind.
			DmdSimRegMapper(const DmdSimRegMapper&);
			DmdSimRegMapper &operator=(const DmdSimRegMapper&);
		};
	}
}
