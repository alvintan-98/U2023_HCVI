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
 *  ExternalRack Generator instrument for the PCIe based SigmaDelta 40G generator.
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

		class RFeGenSGMA_40G_Atn_Mod : public Core::Instrument {
			BusSM  _rfBus;

            class GenId : public Core::InstrumentModule {
                Core::InstrumentId _id;
                GenId *_extModule;
            public:
                GenId(const Core::InstrumentInfo &iInfo, GenId*);
                ~GenId() {}

                Core::InstrumentId &accessId() { return _id; }
                
                const Core::InstrumentId &getId() const { return _id; }
                void configFinalize(Core::HWContext&, Core::InstrumentModule::ConfigMode);
                
                GenId(const GenId&) = delete; // No copies;
                GenId &operator=(const GenId&) = delete; // No assignment.
            };
            GenId _extension; // Extension module, must be first in parent instrument.
            GenId _gen;       // Base generator module
			
			~RFeGenSGMA_40G_Atn_Mod(); // Only deletable from baseclass methods.
		public:
			RFeGenSGMA_40G_Atn_Mod(Core::InstrumentId const &, ExtItf::BusInfo const &busInfo, const ExtItf::ExternalInstrument &);

			int    getResourceSpaceSize() const;
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs);

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			void hwProbe (Core::HWContext&);
			void instantiateDrivers();

			void initialize(Core::HWContext&);
			void fullReset (Core::HWContext&);
			void fastReset (Core::HWContext&);
			void createSpecialGroups();

			RFeGenSGMA_40G_Atn_Mod(const RFeGenSGMA_40G_Atn_Mod&) = delete; // Disallow copies of any kind.
			RFeGenSGMA_40G_Atn_Mod &operator=(const RFeGenSGMA_40G_Atn_Mod&) = delete;
		};
	}
}
