#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
*
*  Implementation of X-Series TestheadInstrument
*  and its derived classes:
*      CX_TESTHEADInstrument
*      DX_TESTHEADInstrument
*      RX_TESTHEADInstrument
*      EX_TESTHEADInstrument
*      EX_TESTHEAD_FX1Instrument
*      MX_TESTHEADInstrument
*      MX20C_TESTHEADInstrument
*      POKY_TESTHEADInstrument
*      LX_TESTHEADInstrument
*/

#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "BackplaneBoard.h"
#include "config/infrastructures/XseriesInfrastruc/loadboard/XseriesLoadBoardHandler.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

namespace LTXC
{
	namespace Xseries {

		class TestheadInstrument : public Core::Instrument {
		public:
			// Constructor and Destructor
			TestheadInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*);
			virtual ~TestheadInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			Xseries::BusSM  _myBus;
			BackplaneBoard  _board;
			std::string     _systemTypeName;
			LoadBoardHandler *_lbrdHandler;

			// Disallow copies of any kind.
			TestheadInstrument(const TestheadInstrument&);
			TestheadInstrument &operator=(const TestheadInstrument&);
		};

		//--------------------------------------------------------------------------
		class CX_TESTHEADInstrument : public TestheadInstrument {
		public:
			CX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~CX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			CX_TESTHEADInstrument(const CX_TESTHEADInstrument&);
			CX_TESTHEADInstrument &operator=(const CX_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class DX_TESTHEADInstrument : public TestheadInstrument {
		public:
			DX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~DX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			DX_TESTHEADInstrument(const DX_TESTHEADInstrument&);
			DX_TESTHEADInstrument &operator=(const DX_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class RX_TESTHEADInstrument : public TestheadInstrument {
		public:
			RX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~RX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			RX_TESTHEADInstrument(const RX_TESTHEADInstrument&);
			RX_TESTHEADInstrument &operator=(const RX_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class EX_TESTHEADInstrument : public TestheadInstrument {
		public:
			EX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~EX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			EX_TESTHEADInstrument(const EX_TESTHEADInstrument&);
			EX_TESTHEADInstrument &operator=(const EX_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class EX_TESTHEAD_FX1Instrument : public TestheadInstrument {
		public:
			EX_TESTHEAD_FX1Instrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~EX_TESTHEAD_FX1Instrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			EX_TESTHEAD_FX1Instrument(const EX_TESTHEAD_FX1Instrument&);
			EX_TESTHEAD_FX1Instrument &operator=(const EX_TESTHEAD_FX1Instrument&);
		};

		//--------------------------------------------------------------------------
		class MX_TESTHEADInstrument : public TestheadInstrument {
		public:
			MX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~MX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			MX_TESTHEADInstrument(const MX_TESTHEADInstrument&);
			MX_TESTHEADInstrument &operator=(const MX_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class MX20C_TESTHEADInstrument : public TestheadInstrument {
		public:
			MX20C_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~MX20C_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			MX20C_TESTHEADInstrument(const MX20C_TESTHEADInstrument&);
			MX20C_TESTHEADInstrument &operator=(const MX20C_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class POKY_TESTHEADInstrument : public TestheadInstrument {
		public:
			POKY_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~POKY_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			POKY_TESTHEADInstrument(const POKY_TESTHEADInstrument&);
			POKY_TESTHEADInstrument &operator=(const POKY_TESTHEADInstrument&);
		};

		//--------------------------------------------------------------------------
		class LX_TESTHEADInstrument : public TestheadInstrument {
		public:
			LX_TESTHEADInstrument(const Core::InstrumentId&, Core::RegisterBus &bigBus, Core::RegisterBus*);
			~LX_TESTHEADInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			LX_TESTHEADInstrument(const LX_TESTHEADInstrument&);
			LX_TESTHEADInstrument &operator=(const LX_TESTHEADInstrument&);
		};
	}
}
