#pragma once
/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 * TailorSpi for the Tailor instrument.
 * This controls the spi buses of a tailor based instrument.
 * It's the same IP as CpiSpi, just need different speeds.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiSpi.h"

namespace LTXC {
  namespace Tailor {
    class TailorSpi : public Phoenix::CpiSpi {
    public:
      TailorSpi(Cosmos::Mutex &mutex, int portId, std::string const &name, Core::RegisterBus &regBus, unsigned int funcCsr);

    protected:
			// The Tailor SPI speeds are:
			// register value : speed
			// 	            0 :  3.125 MHz
			// 	            1 :  6.25  MHz
			// 	            2 : 12.50  MHz
			// 	            3 : 25.00  MHz
      virtual unsigned int _calcSpeed(int speed);

    private: // Disallow copies of any kind.
      TailorSpi(TailorSpi const &)=delete;
      TailorSpi &operator=(TailorSpi const &)=delete;
    };
  }
}
