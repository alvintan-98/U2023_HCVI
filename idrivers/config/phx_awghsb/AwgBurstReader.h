#ifndef _PHOENIX_AWGHSB_BURST_READER_H_
#define _PHOENIX_AWGHSB_BURST_READER_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * AWGHSB specialize burst reader on CPIx adapter.
 *
*/
#include "config/infrastructures/PhxAdaptXInfra/CPIxRegisterMapper.h"

namespace LTXC
{
    namespace Phoenix {

		class AwgHsbRegisterBus : public CPIxRegisterMapper::BigRemapper {
		public:
			AwgHsbRegisterBus();
			virtual ~AwgHsbRegisterBus();
			
			void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			AwgHsbRegisterBus(const AwgHsbRegisterBus&);
			AwgHsbRegisterBus &operator=(const AwgHsbRegisterBus&);
		};
    }
}
#endif // _PHOENIX_AWGHSB_BURST_READER_H_
