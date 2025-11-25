#ifndef _PHOENIX_BI_FPGA_H_
#define _PHOENIX_BI_FPGA_H_
/*************************************************************************\    
* (c) Copyright 2009-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Diamond BI Fpga - JTAG Eeprom loaded:
 *
 *  The BI fpga is a normal JTag accessable FPGA, but is loaded by flash
 *  at power-on time to provide databus access to the instrument capabilities.
 *  In order to reprogram the BI the flash must be loaded and the power cycled via the D-Adapter
 *
*/
/*
Acknowledgments: Derived from XTOS JTagEepFpga object.
*/
#include "instrument_generic/fpga/JTagEepFpga.h"

namespace LTXC
{
	namespace Phoenix {

		class BIFpga : public Core::JTagEepFpga {
		public: 
			//-----------------------------------------------------------------------------------
			BIFpga(const Core::InstrumentInfo &iInfo, const std::string &name, Core::Fpga::revType cmdType = Core::Fpga::loadType):
				JTagEepFpga(iInfo, name), _revType(cmdType) {}
			virtual ~BIFpga() {};

			virtual Core::Fpga::revType getRevType() const { return _revType; }

			Core::JTagDevBase *getJTagProgDevice() const { 
				if (!JTagEepFpga::getJTagProgDevice()) 
					return jTagDevice();  // Incase eeprom JTag device not established.
				return JTagEepFpga::getJTagProgDevice();
			}

		private:
			Core::Fpga::revType _revType;

			// Disallow copies of any kind.
			BIFpga(const BIFpga&);
			BIFpga &operator=(const BIFpga&);
		};
	}
}

#endif //_PHOENIX_BI_FPGA_H_
