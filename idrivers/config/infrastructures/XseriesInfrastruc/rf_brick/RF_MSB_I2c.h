#pragma once
/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Common XSeries RF ModuleSupportBoard I2c register definition.
 * 
*/
#include "config/infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"

namespace LTXC
{
    namespace Xseries {

		class RF_MsbI2c : public SoftwareI2c {
		public:
			RF_MsbI2c(Cosmos::Mutex&, int ioReg, const std::string &name, Core::RegisterBus&);
			~RF_MsbI2c();

			RF_MsbI2c(const RF_MsbI2c&) = delete; // Disallow copies of any kind.
			RF_MsbI2c &operator=(const RF_MsbI2c&) = delete;
		};
	}
}
