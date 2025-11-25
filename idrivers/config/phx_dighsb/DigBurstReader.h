#ifndef _PHOENIX_DIGHSB_BURST_READER_H_
#define _PHOENIX_DIGHSB_BURST_READER_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * DIGHSB specialize burst reader on CPIx adapter.
 *
*/
#include "config/infrastructures/PhxAdaptXInfra/CPIxRegisterMapper.h"

namespace LTXC
{
    namespace Phoenix {

		class DigHsbRegisterBus : public CPIxRegisterMapper::BigRemapper {
		public:
			DigHsbRegisterBus();
			~DigHsbRegisterBus();

			// HSIO specialize burst read interface.
			void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			DigHsbRegisterBus(const DigHsbRegisterBus&);
			DigHsbRegisterBus &operator=(const DigHsbRegisterBus&);
		};
    }
}
#endif // _PHOENIX_DIGHSB_BURST_READER_H_
