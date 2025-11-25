/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Generic SPI bus interface 
 * 
 *  This is the baseClass for the SPI bus.  
 *   It is subclass by a physical implementation. 
 *   SPI devices then use this interface to talk to the physical device.
 *
 *   Usage rules:  
 *     Mutex::Lock lock(getMutext());  Lock the mutex to assure ownership of port.
 *         - lock will release on exit / exception.
 *
 *     init(context, speed);         Initialize the port for access.
 *
 *     write / read operations perform shift operations.
 *       write return true on good transfer.  
 *         return false on device access Ack error (not present).
 *       exceptions on transaction timeouts (Communication error).
 *
 *     disable(context);             Apply any Hw cleanup.
 *
 *   Usage is for data / status access. Non-transimisson 
 *    waits (program / clear cycles) must be handled 
 *    out-side of a lock transaction context.
 *
*/
/*
Acknowledgments: Derived from I2c_Bus interface.
*/

#pragma once

#include <string>
#include "cosmlib/thread_support/Mutex.h"

namespace LTXC
{
	namespace Core {
		class HWContext;

		class SPI_Bus {
			const std::string _name;

		protected: // Only instanciable by subclass implementers.
			SPI_Bus(const std::string&);

		public:
			virtual ~SPI_Bus();

			static SPI_Bus &getNullBus();

			const std::string &name() const { return _name;  }

			virtual Cosmos::Mutex &getMutex() =0; // Implmenter must provide a Mutex.

			// The HW control interface.
			typedef enum { SPIMode0=0, SPIMode1=1, SPIMode2=2, SPIMode3=3 } SpiMode;
			virtual void init (HWContext&, int mhzSpeed, SpiMode mode=SPIMode0) =0;
			virtual void disable(HWContext&) {}
			virtual bool hasError(HWContext&, std::string *str=0) =0;

			virtual void write(HWContext&, const unsigned char data[], 
							   int size, bool maintainCs=false) =0;
			virtual void read (HWContext&, unsigned char data[],
							   int size, bool maintainCs=false) =0;

			// Fast access block Write/Read incase Hw impl supports it.
			virtual void blockWrite(HWContext &cxt,
								   const unsigned char wcmd[], int cmdSize,
								   const unsigned char data[], int size) {
				write(cxt, wcmd, cmdSize, true); // Default is to break up.
				write(cxt, data, size);
			}
			virtual void blockRead(HWContext &cxt,
								   const unsigned char wcmd[], int cmdSize,
								   unsigned char data[], int size) {
				write(cxt, wcmd, cmdSize, true); // Default is to break up.
				read (cxt, data, size); 
			}

		private: // Disallow copies of any kind.
			SPI_Bus(const SPI_Bus&);
			SPI_Bus &operator=(const SPI_Bus&); // Disallow.
		};
	}
}
