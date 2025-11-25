#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * QTMP specialize burst reader on CPIx adapter.
 *
*/
#include "config/infrastructures/PhxAdaptXInfra/CPIxRegisterMapper.h"

namespace LTXC
{
    namespace Phoenix {

		class QtmpRegisterBus : public CPIxRegisterMapper::BigRemapper {
		public:
			QtmpRegisterBus();
			~QtmpRegisterBus();

			// QTMP specialize burst read interface.
			void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);

		private: // Disallow copying of any type.
			QtmpRegisterBus(const QtmpRegisterBus&);
			QtmpRegisterBus &operator=(const QtmpRegisterBus&);
		};
    }
}
