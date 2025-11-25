#ifndef _PHOENIX_SDU_I2C_BUS_H_
#define _PHOENIX_SDU_I2C_BUS_H_
/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SDU I2C Bus interface 
 * 
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"

namespace LTXC
{
	namespace Phoenix {

		class SDUI2cBus : public CpiI2c {
			// Provide our adjusted register address to the CpiI2c base class.
			unsigned int _calcFunc(unsigned int func);

		public:
			SDUI2cBus(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&);
			~SDUI2cBus();

		private: // Disallow copies of any kind.
			SDUI2cBus(const SDUI2cBus&);
			SDUI2cBus &operator=(const SDUI2cBus&);
		};
	}
}
#endif //_PHOENIX_SDU_I2C_BUS_H_
