#ifndef _PHOENIX_CPI_FPGA_H_
#define _PHOENIX_CPI_FPGA_H_
/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * CPI Fpga - SPI Flashloaded:
 *
 *  The CPI fpga is a normal JTag accessable FPGA, but is loaded by SPI Eeprom 
 *  at power-on time to provide databus access to the instrument capabilities.
 *
*/
#include "instrument_generic/fpga/SpiFlashFpga.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiFpga : public Core::SpiFlashFpga {
            std::string _otpName;
		public: 
			//-----------------------------------------------------------------------------------
			// The loadPort for the CPI, containing both the loadAssist and SPI bus to the flash.
			class LoadPort : public Core::Fpga::LoadAssist {
			public:
				LoadPort() { }
				virtual ~LoadPort() { }
				virtual Core::SPI_Bus &getSpiBus() =0;
			private: // Disallow copies of any kind.
				LoadPort(const LoadPort&);
				LoadPort &operator=(const LoadPort&);
			};
			//-----------------------------------------------------------------------------------

			CpiFpga(const Core::InstrumentInfo&, const std::string&, Core::SpiFlash&, LoadPort&);
			virtual ~CpiFpga();

			const std::string &getName()  const { return _otpName.empty() ? baseName() : _otpName; }
			const std::string &baseName() const { return SpiFlashFpga::getName(); }
			const std::string &otpName()  const { return _otpName; }

			void findOTPName(Core::HWContext&); // Read OTP flash space looking for our CpiType name.
			void updateOTPName(Core::HWContext&); // Program OTP flash space with baseName.

		private: // Disallow copies of any kind.
			CpiFpga(const CpiFpga&);
			CpiFpga &operator=(const CpiFpga&);
		};
	}
}

#endif //_PHOENIX_CPI_FPGA_H_
