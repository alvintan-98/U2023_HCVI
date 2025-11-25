#pragma  once

/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series RD_BRICKInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "instrument_generic/generic/Instrument.h"
#include "RD_BRICKModuleSupport.h"

namespace LTXC
{
	namespace Xseries {

		class RDBASE_BRICKInstrument : public Core::Instrument {
		public:
			RDBASE_BRICKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~RDBASE_BRICKInstrument();

			static void identifyUnisonIDrivers();
			virtual std::string const &getInstallDir()  const=0;
			virtual std::string const &getFactoryName() const=0;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void powerOnReset(Core::HWContext&);
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

			RDBASE_BRICKInstrument(const RDBASE_BRICKInstrument&) = delete; // Disallow copies of any kind.
			RDBASE_BRICKInstrument &operator=(const RDBASE_BRICKInstrument&) = delete;

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
            void selfInit(Core::HWContext&);

		private:
			BusSM      _myBus;
            RD_ModuleSupport _board;
			class MSBHelper : public RF_ModuleSupportBoard::ConfigHelper {
			public:
				MSBHelper(RF_ModuleSupportBoardV2&);
				~MSBHelper();
				void checkPower(Core::HWContext&);
				unsigned int readFpgaRev(Core::HWContext&);
				void addTestRegisters(Core::TestSupport::RegisterSet&);
			};
			MSBHelper _msbHelper;
		};  //RDBASE_BRICKInstrument class

        class RD8Instrument : public RDBASE_BRICKInstrument {
        public:
          RD8Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
          ~RD8Instrument();
          std::string const &getInstallDir() const;
          const std::string &getFactoryName() const;
    
        private: // Disallow copies of any kind.
          RD8Instrument(const RD8Instrument&);
          RD8Instrument &operator=(const RD8Instrument&);
        };  //RD8Instrument class
        
        class RD6Instrument : public RDBASE_BRICKInstrument {
        public:
          RD6Instrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
          ~RD6Instrument();
          std::string const &getInstallDir() const;
          const std::string &getFactoryName() const;
        
        private: // Disallow copies of any kind.
          RD6Instrument(const RD6Instrument&);
          RD6Instrument &operator=(const RD6Instrument&);
        };  //RD6Instrument class
        
}
}
