#pragma once
/*************************************************************************\
* (c) Copyright 2002-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  CPI I2C bus interface 
 * 
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
#include "instrument_generic/i2c/I2cBus.h"
#include "testerbus/hwaccess/HWContext.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiI2c : public Core::I2C_Bus {
			Core::RegisterBus &_regBus;
			Cosmos::Mutex &_mutex;
			const int _portId;
			const int _funcOffset;

			enum flowState { NeedsBusyWait, NeedsStatRead, ValidStatus } _state;
			unsigned int _lastStatus;
			unsigned int _accumErrs;

			// The CPI I2C module is re-used on multiple FPGAs with various offsets.
			// The _calcFunc method allows for this common class to be used with all.
			// NOTE: If you only need to change the function offset, provide the funcOffset
			// parameter in the constructor rather than creating a derived class. 
			// The unique funcOffset applies to I2C_CSR, I2C_WR, and I2C_RD.
			// Only override _calcFunc() if you need custom address calculation logic
			// beyond simple offset addition.
			virtual unsigned int _calcFunc(unsigned int func) { return func + _funcOffset; }

			bool _checkStatus(Core::Register&);
			void _rawWr(Core::Register&, const unsigned char data[], int size, 
						bool issueStartBefore, bool issueStopAfter);

		public:
			CpiI2c(Cosmos::Mutex &, int portId, const std::string &name, Core::RegisterBus &, int funcOffset = 0, Cosmos::BitMask const &ids = Cosmos::BitMask("0-2"));
			~CpiI2c();

			Cosmos::Mutex &getMutex() { return _mutex; }

			void init (Core::HWContext&, Speed);
			void disable(Core::HWContext &);
			bool hasCollision(Core::HWContext&);
			bool hasError(Core::HWContext&, std::string *str=0);
			bool write(Core::HWContext&, const unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);
			bool read (Core::HWContext&, unsigned char data[], int size, 
					   bool issueStartBefore, bool issueStopAfter);

			bool blockWrite(Core::HWContext &cxt,
							const unsigned char wcmd[], int wSize,
							const unsigned char data[], int dSize);
			bool blockRead(Core::HWContext &cxt,
						   const unsigned char wcmd[], int wSize,
						   const unsigned char rcmd[], int rSize,
						   unsigned char data[], int dSize);

      // Helper delegation class to perform extra tasks prior to init and disable
      class ExtraSetup {
      public:
        ExtraSetup() {}
        virtual ~ExtraSetup() {}
        virtual void preInit(Core::Register &) {} // CpiI2c::init() set RegisterBus prior to calling preInit()
        virtual void disable(Core::Register &) {} // CpiI2c::disable() set RegisterBus prior to calling disable()
      };
      void setExtraSetup(ExtraSetup *); // Returns prior writer or 0 if same.

		private:
      ExtraSetup *extraSetup;

      // Disallow copies of any kind.
			CpiI2c(const CpiI2c&);
			CpiI2c &operator=(const CpiI2c&);
		};
	}
}

