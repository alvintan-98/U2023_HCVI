#ifndef _ICPISUPPORT_NIGHTHAWK_INSTRUMENT_H_
#define _ICPISUPPORT_NIGHTHAWK_INSTRUMENT_H_
/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Independent CPI - NightHawk Instrument.
 *   An PCIe interface RF instrument, using the Independent-Cpi interface.
 *   Usable in any system environment.
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "NightHawkModule.h"

#include "NightHawkCPLDModule.h"
#include "NightHawkNonCPLDModule.h"

namespace LTXC
{
	namespace ICpiSupport {

		class NightHawkInstrument : public Core::Instrument {

            class NightHawkCPIn : public Phoenix::CPInModule {
            public:
                NightHawkCPIn(const Core::InstrumentInfo&, Phoenix::InstrumentPciFabric&);
                ~NightHawkCPIn() {}

                // NightHawk FPGA revisions are ECO controlled.
                virtual Core::Fpga::MatchType getFpgaMatchType(const Core::Fpga *f=0) const { return Core::Fpga::MatchDflt; }

                NightHawkCPIn(const NightHawkCPIn&) = delete;  // Disallow copies of any kind;
                NightHawkCPIn &operator=(const NightHawkCPIn&) = delete;
            };

			NightHawkPciFE _pciFrontEnd; // Isolates CPU SSC clk, provides daisy chain.
            NightHawkCPIn  _myBus;
			NightHawkModule         _board;
			NightHawkCPLDModule		_srcMod;
			NightHawkCPLDModule		_rcvMod;
			NightHawkCPLDModule		_digMod;
			NightHawkCPLDModule		_synMod;
			NightHawkNonCPLDModule 	_awgMod;
			NightHawkNonCPLDModule 	_clkMod;
			NightHawkNonCPLDModule 	_ledMod;
			NightHawkNonCPLDModule 	_basMod;

		public:
			NightHawkInstrument(const Core::InstrumentId&, Phoenix::ClaimablePciDevice&,
								const Phoenix::ClaimablePciDevice::PciMap&);
			~NightHawkInstrument();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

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

			// Handle powerOn reset with special needs.
			void powerOnReset(Core::HWContext&);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		private: // Disallow copies of any kind.
			NightHawkInstrument(const NightHawkInstrument&);
			NightHawkInstrument &operator=(const NightHawkInstrument&);
		};

		//--------------------------------------------------
	}
}
#endif // _ICPISUPPORT_NIGHTHAWK_INSTRUMENT_H_
