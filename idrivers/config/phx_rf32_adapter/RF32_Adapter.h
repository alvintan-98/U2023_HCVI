#pragma once
/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *   RF32 Phoenix Adapter interface instrument.
 *   *** 20 variant adds Tailor::TopHat morphing capability. See below.

 *     The Main function of the Phx_RF32_Adapter to provide the Xseries BigBus 
 *     interface to the odd/even RF bricks (which are true TesterBus instruments)
 *     and to implement the Factory support to create the Instrument objects.
 *     
 *     Unlike the other Phoenix adapted instruments which are registered to 
 *     the TesterBus instrument table shadowing the XSeries / Diamond instrument.
 *     The actual XSeries instrument object for the RF Bricks are directly
 *     registered to the Instrument Bus, with the Phx_RF32_Adapter providing
 *     the configurator / factory support.
 *
 *     The RFAdapter only has resources to facilitate diagnostic identification/ index access.
 *
 *     The RFBricks are assigned slots 20-23 in the IMA module (32slots total).
 *     Each installed (instantiated / registered) RFBrick instrument is responsible 
 *     to allocate its associated resources.
 *
 *     The RFAdapter provides the JTag-chain to each RF Brick it creates.  The standard 
 *     FPGA access interface on the RFBrick is then used to load the associated FPGA's.
 *     The standard FPGA load structure via the JTag-device / chain, triggers a serialization
 *      of the odd/even brick tied to each RF-Adapter.  Where multiple RF-Adapters can load 
 *      there Bricks in parallel.
 *
 *   ++Variant 20 adds VIPER_CLOCKS module (from Xseries Humminbird (DIgHB board)
 *                 and VIPER_TOPHAT support for a SPIBUS base Tailor TopHat module.
 *     With Tailor::TopHat support, when a TopHat module exists. 
 *     This instrument morphs to become the TopHat instrument Type.   
 *       The RF32_Adapter is then a module of the overall instrument.
 *       The instrument Morphing capability provides TopHat customization and 
 *        Driver installation capabilty with unison_config file simulation support.
 *
 *   Physical structure: (object structure matches)
 *
 *      RF32_Adaptor: Core::Instrument (this object)
 *      - AdapterCPIx: Core::InstrumentBusSM
 *      - RF32_Interconnect: Core::InstrumentModule  (Physically mounted into system).
 *        - BigXBus1 => given to Odd  RF32_Brick: Installed in IMA slot 20/22
 *        - BigXBus2 => given to Even RF32_Brick: Installed in IMA slot 21/23
 *      =20 Variant addsL
 *      - VIPER_CLOCKS : Core::InstrumentBusSM
 *      - Tailor::TailorHwInterface for communication to TopHat modules.
 *      - Tailor::TailorInstrModule for plug-on TopHat module.
 *
 */
#include "tailor/config/infrastructure/PluginModuleId.h"
#include "tailor/config/infrastructure/TailorInstrModule.h"
#include "AssignableBigBus.h"
#include "RF32_Interconnect.h"
#include "ViperModule.h"
#include "cosmos/cosmlib/thread_support/AsyncFifo.h"
#include "cosmos/cosmlib/array/ArrayDefinitions.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "cosmos/cosmlib/exception/Exceptions.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiFpga.h"
#include "cosmos/cosmlib/string_util/PooledString.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEvent.h"

namespace LTXC
{
	namespace Phoenix {

		class RF32_Adapter : public Tailor::TailorSupportInstrument {
		public:
			RF32_Adapter(const Core::InstrumentId&, InstrumentPciFabric&);
			~RF32_Adapter();

			Tailor::TailorHwInterface &getTailorHwInterface();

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

			// RF Brick creation interface.
			void instantiateDependencies(Core::InstrumentConfig::ConfigMode mode,
										 const Core::InstrumentIDMap &simInstrIDs);

			// Instrument one-time configuration per-slot:
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			void hwProbe(Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

			void displayExtra(Core::HWContext&, std::ostream&, 
							  Core::ConfigDisplay::Flags, const std::string&) const;

		private:
			class SBC_BusSm : public NativeCPIx {
				RF32_Adapter *_par;
				// Configurators must pass thru the busConfig 
				//  calls to the instruments they created.
				void busConfig(Core::InstrumentConfig::ConfigMode);
				void busInit();
				void enableMultiSite(int);
				void setupSiteMapping(int, const Cosmos::BitMask&);
				void powerOnReset(Core::HWContext&);
				void selfReset(Core::HWContext&);
			public:
				SBC_BusSm(const Core::InstrumentInfo&, InstrumentPciFabric&);
				~SBC_BusSm();
				void setParent(RF32_Adapter *p) { _par = p; }
			private:
				SBC_BusSm(const SBC_BusSm&);
				SBC_BusSm &operator=(const SBC_BusSm&);
			};
				
			Core::InstrumentModule *_createBrick(int slot, const Core::InstrumentIDMap &simIDs,
												 const std::string &idName, AssignableBigBus &bigBus,
												 Core::JTagPort &jtag, Core::Instrument *&binst);

			SBC_BusSm          _myBus;
			RF32_Interconnect  _interConnect; // Simple pass-thru board mounted to system frame.

			AssignableBigBus   _oddBBus; // BigBus objects to handle Instrument assignment to the Bricks.
			AssignableBigBus   _evnBBus;

			CPIxJTag _oddJTag;
			CPIxJTag _evnJTag;

			// BigBus based RF Brick Plugin section.
			Core::Instrument       *_oddInst; // Odd  Brick instrument.
			Core::InstrumentModule *_oddMod; // Odd  Brick or IdAccess. If brick we do not own object.
			Core::Instrument       *_evnInst; // Even Brick instrument.
			Core::InstrumentModule *_evnMod; // Even Brick or IdAccess. If brick we do not own object.

            ViperModule       _viperMod; // ViperModule on 20 variant and later.
            Tailor::PluginId  _tophatID; // Viper-TopHat instrID access

            // Viper TopHat plugin
            Tailor::TailorInstrModule *_THMod; // TopHat TailorInstrModule = Only exists if a valid 
            Core::InstrumentModule   *_baseID; // Id module for base board when TopHat exists.
            unsigned int         _neededRsrcs; // Number of resources this instrument needs, 
            Core::IdEeprom         *_idMapper; // Created after we determine who our parent is.

			// Disallow copies of any kind.
			RF32_Adapter(const RF32_Adapter&);
			RF32_Adapter &operator=(const RF32_Adapter&);
		};
	}
}
