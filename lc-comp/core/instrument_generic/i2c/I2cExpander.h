/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * I2C Bus expander / multiplexer (PCA9548A).
 *  Devices selected via I2C code 0xEx, where X bit 0: 0= write, 1= Read
 *    bits 1-3: chip select fo upto 8 expanders.
 *
*/

#pragma once

#include "I2cBus.h"

namespace LTXC
{
	namespace Core {

		class I2C_Expander {
			I2C_Bus   &_i2c; // Parent (Master) I2c bus.
			const int  _devId; // Our device ID.
			I2C_Bus::Speed _speed; // Max speed of device.

			class MuxBus : public I2C_Bus {
				I2C_Expander &_parent;
				const unsigned char _portMask;

				I2C_Bus &_parBus() { return _parent._i2c; }
			public:
				MuxBus(I2C_Expander&, const std::string&, int);
				~MuxBus();
				
				void init (HWContext&, I2C_Bus::Speed);
				void disable(HWContext&);

				// All other methods pass thru to parent bus implementation
				Cosmos::Mutex &getMutex();
				bool hasError(HWContext&, std::string*);
				bool hasCollision(HWContext&);
				bool write(HWContext&, const unsigned char[], int,bool,bool);
				bool read (HWContext&,       unsigned char[], int,bool,bool);
				bool blockWrite(HWContext&,
								const unsigned char wcmd[], int wSize,
								const unsigned char data[], int dSize);
				bool blockRead(HWContext&,
							   const unsigned char wcmd[], int wSize,
							   const unsigned char rcmd[], int rSize,
							   unsigned char data[], int dSize);
			private: // Disallow copies of any kind.
				MuxBus(const MuxBus&);
				MuxBus &operator=(const MuxBus&);
			};
			std::vector<MuxBus*> _busTbl;
			std::set<I2C_Expander*> _ganged;

			virtual void _selectPort(HWContext&, unsigned char mask);

		public:
			I2C_Expander(I2C_Bus&, int devId=0, I2C_Bus::Speed speed=I2C_Bus::S400k,
						 const std::string &nameList="");
			virtual ~I2C_Expander();

			I2C_Bus &getBus(int);
			
			// Gang others together (to assure exclusive enable across all).
			void gang(I2C_Expander&); // Must share same parent I2cBus.

		private: // Disallow copies of any kind.
			I2C_Expander(const I2C_Expander&);
			I2C_Expander &operator=(const I2C_Expander&);
		};
	}
}
