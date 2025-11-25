#ifndef _XSERIES_SSBA_INSTRUMENT_H_
#define _XSERIES_SSBA_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Implementation of Xseries SSBAInstrument
 *
 */
#include "config/infrastructures/XseriesInfrastruc/databus/BusSM.h"
#include "instrument_generic/generic/Instrument.h"
#include "SSBABoard.h"

namespace LTXC
{
	namespace Xseries {

		class SSBAInstrumentBase : public Core::Instrument {
		public:
			SSBAInstrumentBase(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~SSBAInstrumentBase();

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
			BusSM _myBus;
			SSBABoard _board;

			// Disallow copies of any kind.
			SSBAInstrumentBase(const SSBAInstrumentBase&);
			SSBAInstrumentBase &operator=(const SSBAInstrumentBase&);
		};

		class SSBAInstrument : public SSBAInstrumentBase {
                public:
                        SSBAInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
                        ~SSBAInstrument();

                        const std::string &getFactoryName() const;

                private:
			// Disallow copies of any kind.
                        SSBAInstrument(const SSBAInstrument&);
                        SSBAInstrument &operator=(const SSBAInstrument&);
                };
		// -------------------------------------------------
		// This is the old STEPBUSII_ADAP.
		// it has a different part number.
		class SSBAInstrumentOld : public SSBAInstrument {
		public:
			SSBAInstrumentOld(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~SSBAInstrumentOld();

			const std::string &getFactoryName() const;

		private:
			// Disallow copies of any kind.
			SSBAInstrumentOld(const SSBAInstrumentOld&);
			SSBAInstrumentOld &operator=(const SSBAInstrumentOld&);
		};

		// -------------------------------------------------
		// The STEPBUSII_ADAP_TERM has the same behavior as ADAP_NEW,
		// it simply has a terminator plugged in (and a different part number).
		class SSBATerminator : public SSBAInstrumentBase {
		public:
			SSBATerminator(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~SSBATerminator();

			const std::string &getFactoryName() const;

		private:
			// Disallow copies of any kind.
			SSBATerminator(const SSBATerminator&);
			SSBATerminator &operator=(const SSBATerminator&);
		};

		// -------------------------------------------------
		// The CX_SBC is a special type of SBA (predecessor of SSBA)
		// which is used for RF16 and RF32, in pseudo-crate 7 (slot 225 only).
		class SBCInstrument : public SSBAInstrumentBase {
		public:
			SBCInstrument(const Core::InstrumentId&, Core::RegisterBus&, Core::RegisterBus*);
			~SBCInstrument();

			const std::string &getFactoryName() const;

			virtual	void	selfInit(Core::HWContext&);
			virtual	void	powerOnReset(Core::HWContext &hwc);
			virtual	void	hwProbe(Core::HWContext&);

		private:
			// Disallow copies of any kind.
			SBCInstrument(const SBCInstrument&);
			SBCInstrument &operator=(const SBCInstrument&);
		};

	}
}
#endif // _XSERIES_SSBA_INSTRUMENT_H_
