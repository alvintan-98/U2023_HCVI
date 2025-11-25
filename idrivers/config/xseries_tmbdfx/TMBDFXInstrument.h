#ifndef _XSERIES_TMBDFX_INSTRUMENT_H_
#define _XSERIES_TMBDFX_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of X-Series TMBDFXInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "TMBDFXBoard.h"

namespace LTXC
{
	namespace Xseries {

		class TMBDFXInstrument : public Core::Instrument {
		public:
			TMBDFXInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			virtual ~TMBDFXInstrument();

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

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private:
			BusSM      _myBus;
			TMBDFXBoard _board;

			// Disallow copies of any kind.
			TMBDFXInstrument(const TMBDFXInstrument&);
			TMBDFXInstrument &operator=(const TMBDFXInstrument&);
		};

		class TH_TMBDFXInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFXInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFXInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFXInstrument(const TH_TMBDFXInstrument&);
			TH_TMBDFXInstrument &operator=(const TH_TMBDFXInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class TH_TMBDFX_DIRInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_DIRInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_DIRInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_DIRInstrument(const TH_TMBDFX_DIRInstrument&);
			TH_TMBDFX_DIRInstrument &operator=(const TH_TMBDFX_DIRInstrument&);
		};

		class TH_TMBDFX_DIR_REFCLKInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_DIR_REFCLKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_DIR_REFCLKInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_DIR_REFCLKInstrument(const TH_TMBDFX_DIR_REFCLKInstrument&);
			TH_TMBDFX_DIR_REFCLKInstrument &operator=(const TH_TMBDFX_DIR_REFCLKInstrument&);
		};

		//--------------------------------------------------------------------------
		// Separate class type to assure proper TesterBus Instrument Type handling.
		class TH_TMBDFX_DIR_TMPInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_DIR_TMPInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_DIR_TMPInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_DIR_TMPInstrument(const TH_TMBDFX_DIR_TMPInstrument&);
			TH_TMBDFX_DIR_TMPInstrument &operator=(const TH_TMBDFX_DIR_TMPInstrument&);
		};

		class TH_TMBDFX_REFCLKInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_REFCLKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_REFCLKInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_REFCLKInstrument(const TH_TMBDFX_REFCLKInstrument&);
			TH_TMBDFX_REFCLKInstrument &operator=(const TH_TMBDFX_REFCLKInstrument&);
		};

		class TH_TMBDFX_DIR_TMP_REFCLKInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_DIR_TMP_REFCLKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_DIR_TMP_REFCLKInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_DIR_TMP_REFCLKInstrument(const TH_TMBDFX_DIR_TMP_REFCLKInstrument&);
			TH_TMBDFX_DIR_TMP_REFCLKInstrument &operator=(const TH_TMBDFX_DIR_TMP_REFCLKInstrument&);
		};

		class TH_TMBDFX_TMUInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_TMUInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_TMUInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_TMUInstrument(const TH_TMBDFX_TMUInstrument&);
			TH_TMBDFX_TMUInstrument &operator=(const TH_TMBDFX_TMUInstrument&);
		};

		class TH_TMBDFX_TMU_REFCLKInstrument : public TMBDFXInstrument {
		public:
			TH_TMBDFX_TMU_REFCLKInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~TH_TMBDFX_TMU_REFCLKInstrument();
			const std::string &getFactoryName() const;
		private:			// Disallow copies of any kind.
			TH_TMBDFX_TMU_REFCLKInstrument(const TH_TMBDFX_TMU_REFCLKInstrument&);
			TH_TMBDFX_TMU_REFCLKInstrument &operator=(const TH_TMBDFX_TMU_REFCLKInstrument&);
		};
	}
}
#endif
