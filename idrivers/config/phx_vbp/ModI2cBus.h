#pragma once
/*************************************************************************\    
* (c) Copyright 2009-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Module I2C Bus interface 
 * 
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"

namespace LTXC
{
	namespace Phoenix {

		class ModI2cBus : public CpiI2c {
			// Provide our adjusted register address to the CpiI2c base class.
			unsigned int _calcFunc(unsigned int func);
			unsigned int _regOffset;

		public:
			ModI2cBus(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&, unsigned int regOffset);
			~ModI2cBus();

		private: // Disallow copies of any kind.
			ModI2cBus(const ModI2cBus&);
			ModI2cBus &operator=(const ModI2cBus&);
		};
	}
}
