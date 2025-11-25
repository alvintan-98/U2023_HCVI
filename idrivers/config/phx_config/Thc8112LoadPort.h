#ifndef _PHOENIX_THCTL8112_LOADPORT_H_
#define _PHOENIX_THCTL8112_LOADPORT_H_
/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  The THCtl-CPI fpga loadPort using the 8112 GPio lines and SPI port.
 * 
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiFpga.h"
#include "instrument_generic/pci/Plx8112.h"

namespace LTXC
{
	namespace Phoenix {

		class Thc8112LoadPort : public CpiFpga::LoadPort {
		public:
			Thc8112LoadPort(Core::Plx8112&);
			~Thc8112LoadPort();

			Core::SPI_Bus &getSpiBus() { return _spi; }
			void triggerLoad(Core::HWContext&);
			void reserveLoad();

			//---------------------------------------------
			// Public so 8112 spi port can be instanciated.
			class SpiBus : public Core::Plx8112::Spi {
				Core::Plx8112 &_par;
				bool _accCpi;
			public:
				SpiBus(Core::Plx8112&, bool accessCpi);
				~SpiBus();
				void init (Core::HWContext&, int, SpiMode);
				void disable(Core::HWContext&);
			private: // Disallow copies of any kind.
				SpiBus(const SpiBus&);
				SpiBus &operator=(const SpiBus&);
			};
			//---------------------------------------------
		private:
			Core::Plx8112 &_par;
			SpiBus _spi;

			// Disallow copies of any kind.
			Thc8112LoadPort(const Thc8112LoadPort&);
			Thc8112LoadPort &operator=(const Thc8112LoadPort&);
		};
	}
}
#endif //_PHOENIX_THCTL8112_LOADPORT_H_
