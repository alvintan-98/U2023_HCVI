#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  External Rack Generator instrument for the PCIe based SigmaDelta 12G generator.
 *   Usable on any of the systems which supports a PCIe generator setup.
 *
 *   Object currently is only used for config/inventory purposes.  
 *
*/
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/RackInfrastruc/BusSM.h"

namespace LTXC
{
	namespace ExtRack {

		class RFeGenSGMA_12G_AtnMod : public Core::Instrument {
			BusSM  _rfBus;

            class GenId : public Core::InstrumentModule {
                Core::InstrumentId _id;
            public:
                GenId(const Core::InstrumentInfo &iInfo);
                ~GenId() {}

                const Core::InstrumentId &getId() const { return _id; }
                void configFinalize(Core::HWContext&, Core::InstrumentModule::ConfigMode);
                
                GenId(const GenId&) = delete; // No copies;
                GenId &operator=(const GenId&) = delete; // No assignment.
            };
            GenId _gen;

			~RFeGenSGMA_12G_AtnMod(); // Only deletable from baseclass methods.
		public:
			RFeGenSGMA_12G_AtnMod(Core::InstrumentId const &, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument&);

			int    getResourceSpaceSize() const;
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			void hwProbe (Core::HWContext&);
			void instantiateDrivers();
            void createSpecialGroups();

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);

			RFeGenSGMA_12G_AtnMod(const RFeGenSGMA_12G_AtnMod&) = delete; // Disallow copies of any kind.
			RFeGenSGMA_12G_AtnMod &operator=(const RFeGenSGMA_12G_AtnMod&) = delete;
		};
	}
}
