/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Generic I2C bus interface 
 * 
 *  This is the baseClass for the I2C bus.  
 *   It is subclass by a physical implementation. 
 *   I2C devices then use this interface to talk to the physical device.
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
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include <string>
#include "cosmlib/thread_support/Mutex.h"

namespace LTXC
{
	namespace Core {
		class HWContext;

		class I2C_Bus {
			const std::string _name;

		protected: // Only instanciable by subclass implementers.
			I2C_Bus(const std::string&);

		public:
			virtual ~I2C_Bus();

			static I2C_Bus &getNullBus();

			const std::string &name() const { return _name; }

			virtual Cosmos::Mutex &getMutex() =0; // Implmenter must provide a Mutex.

			// The HW control interface.
			typedef enum { S100k=100, S400k=400, S1M=1000, S4M=4000 } Speed; // Industry standard device speeds.
			//  Init clears errors and set speed / access.
			//   Init must be used to clear non-NACK errors.
			virtual void init (HWContext&, Speed) =0;
			virtual void disable(HWContext&) {}
			virtual bool hasError(HWContext&, std::string *str=0) =0;
			virtual bool hasCollision(HWContext&) { return false; }

			// Transactions return true if transmission is ok.
			//  Error or Nacks will terminate transmission.
			//  NACK errors (on writes) are cleared on next write.
			virtual bool write(HWContext&, const unsigned char data[], int size, 
							   bool issueStartBefore, bool issueStopAfter) =0;
			virtual bool read (HWContext&, unsigned char data[], int size, 
							   bool issueStartBefore, bool issueStopAfter) =0;

			// Fast access block Write/Read incase Hw impl supports it.
			virtual bool blockWrite(HWContext &hwc,
									const unsigned char wcmd[], int wSize,
									const unsigned char data[], int dSize) {
				return (write(hwc, wcmd, wSize, true,  false) &&
						write(hwc, data, dSize, false, true));
			}
			virtual bool blockRead(HWContext &hwc,
								   const unsigned char wcmd[], int wSize,
								   const unsigned char rcmd[], int rSize,
								   unsigned char data[], int dSize) {
				return (write(hwc, wcmd, wSize, true,  false) &&
						write(hwc, rcmd, rSize, true,  false) &&
						read (hwc, data, dSize, false, true));
			}

		private: // Disallow copies of any kind.
			I2C_Bus(const I2C_Bus&);
			I2C_Bus &operator=(const I2C_Bus&);
		};
	}
}
