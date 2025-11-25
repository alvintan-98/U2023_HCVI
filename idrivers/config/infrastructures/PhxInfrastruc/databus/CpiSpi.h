#ifndef _PHOENIX_CPI_SPI_H_
#define _PHOENIX_CPI_SPI_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CPI SPI bus interface 
 * 
*/
#include "instrument_generic/spi/SpiBus.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiSpi : public Core::SPI_Bus {
		protected:
			Core::RegisterBus &_regBus;
			Cosmos::Mutex &_mutex;
			const int _portId;
			int _speed;
			int _funcOffset;
			bool _isRdRegReversed;

			// The CPI SPI module is re-used on multiple FPGAs with various offsets.
			// The _calcFunc method allows for this common class to be used with all.
			// The offset is funcCsr - CPIN_CSR.
			// The SPI registers are assumed to be in the order CSR,WR,RD_DMA,RD.
			// If isRdRegReversed is true, the SPI registers order is CSR,WR,RD,RD_DMA.
			virtual unsigned int _calcFunc(unsigned int func);

			// The CPI SPI module is re-used on multiple FPGAs with various speeds.
			// The _calcSpeed method allows for this common class to be used with all.
			// The default speeds are:
			// register value : speed
			// 	            0 : 10.42MHz
			// 	            1 : 20.83MHz
			// 	            2 : 31.25MHz
			// 	            3 :  1.00MHz
			virtual unsigned int _calcSpeed(int speed);

		public:
			CpiSpi(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&);
			CpiSpi(Cosmos::Mutex&, int portId, const std::string &name, Core::RegisterBus&, unsigned int funcCsr, bool isRdRegReversed = false);
			virtual ~CpiSpi();

			int getId() const { return _portId; }

			Cosmos::Mutex &getMutex() { return _mutex; }

			void init (Core::HWContext&, int, SpiMode);
			void disable(Core::HWContext&);
			bool hasError(Core::HWContext&, std::string *s=0);
			void write(Core::HWContext&, const unsigned char data[], int, bool);
			void read (Core::HWContext&, unsigned char data[], int, bool);

			void blockWrite(Core::HWContext&, const unsigned char wcmd[], int cmdSize,
							const unsigned char data[], int size);
			void blockRead(Core::HWContext&, const unsigned char wcmd[], int cmdSize,
						   unsigned char data[], int size);

		private: // Disallow copies of any kind.
			CpiSpi(const CpiSpi&);
			CpiSpi &operator=(const CpiSpi&);
		};

		//----------------------------------------------------------------------
		// Simple shadow mechanism to allow CodeFlash instanciation providing 
		//  runtime access to the THCTL Spi interface when actually needed.
		class CpiShadowSpi : public Core::SPI_Bus {
			const Core::InstrumentInfo &_iInfo;
			Core::SPI_Bus *_shadow;

		protected:
			Core::SPI_Bus &getShadow() const;

		public:
			CpiShadowSpi(const Core::InstrumentInfo&);
			~CpiShadowSpi();

			void setShadow(Core::SPI_Bus&); // Issue exception if already set.
			bool hasShadow() const;

			// All interfaces are simple pass thru.
			Cosmos::Mutex &getMutex();
			virtual void init (Core::HWContext&, int, SpiMode);
			virtual void disable(Core::HWContext&);
			bool hasError(Core::HWContext&, std::string *s=0);
			void write(Core::HWContext&, const unsigned char[], int, bool);
			void read (Core::HWContext&,       unsigned char[], int, bool);
			void blockWrite(Core::HWContext&, 
							const unsigned char[], int, const unsigned char[], int);
			void blockRead (Core::HWContext&,
							const unsigned char[], int,       unsigned char[], int);

		private: // Disallow copies of any kind.
			CpiShadowSpi(const CpiShadowSpi&);
			CpiShadowSpi &operator=(const CpiShadowSpi&);
		};
		//----------------------------------------------------------------------
	}
}
#endif //_PHOENIX_CPI_SPI_H_
