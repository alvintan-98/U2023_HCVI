/*******************************************************************\
* (c) Copyright 2011-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#pragma once
/*! @file
 *
 *  Sample instrument implementation:
 *   Sample CPI based instrument with a 48 channel - Dual Segment topology.
 *     Where the DualSegments split the supported channels.
 *     IE. Channels 0-23 on Segment1, Channels 24-47 on Segment2.
 *
 *     Coded to fully hande a CPIn as a DiamondX system instrument.
 *     Includes a stubbed out SampleBoardSection and SampleModule
 *      to provide a sample template to make full instrument.
 *
 *    The BoardHWSection::InstrumentModule is intended to represent the 
 *     Board HW with associated FPGA's.  For this example the board
 *     has two identical sections with 24 channels each.
 *     Being on the main board of the instrument this module does 
 *     NOT contain an ID as this comes from the instrument itself.
 *
 *    The RelayModule::InstrumentModule is intended to represent a
 *     (possibly optional) plug-on module with an ID and no FPGA.
 *     Each of these modules are using one of the available 
 *      I2c links for ID and device programming.
 *
 *
 *   The top-level instrument object (this class) is what pulls all
 *    the pieces together and orchestrates how they are:
 *
 *     instanciation -> Construct objects to describe the configuration
 *         of the instrument in terms of Modules(Id / FPGA / JTagDevice).
 *         construct JTag chain which matches physical structure of HW.
 *         define generic Eeprom devices used internal data (calibration?)
 *         data storage, and registration of objects to allow debug tool access.
 *
 *     identfied  (hwProbed -> read subModule ID's, verify existence),
 *
 *     configured (hwConfig -> configInitialize / Load Fpgas / configFinalize),
 *
 *     setup Resource name definitition (createSpecialGroups) 
 *                -> names match Unison AdatperBoard for resource/HW linkup.
 *
 *     load drivers (instantiateDrivers) -> load unison property drivers.
 *      <identifyUnisonDrivers> -> extended validation on other system types.
 *
 *     initialized (initialize) -> Set HW to init state 
 *                 (clear deep memories / destroy testProgram persistent data).
 *
 *     HW reset (fullReset) -> unlock HW from any state without destroying
 *                             persistent testprogram data.
 *
 *     FastReset (fastReset) -> perform quick reset at StartOfTest.
 *
 *     check / report Databus/Power/... status errors (checkAndClearStatus) 
 *                -> Errors checked at EndOfDUT Test
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "SampleBoardSection.h"
#include "SampleModule.h"

namespace VENDORX 
{
	namespace DMDX_INSTR_ABC {

		class SampleDualSeg : public LTXC::Core::Instrument {
		public:
			enum { Num_Lo_Channels = 24,
				   Num_Hi_Channels = 24,
				   MaxChannelsPerInstrument = Num_Lo_Channels + Num_Hi_Channels,
				   NumResourcesPerInstrument = MaxChannelsPerInstrument
			};
			SampleDualSeg(const LTXC::Core::InstrumentId&, LTXC::Phoenix::InstrumentPciFabric&);
			~SampleDualSeg();

			static void identifyUnisonIDrivers();
			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const;
			void getThreadableRsrcTable(LTXC::Core::InstrumentBase::ThreadableRsrcTable&);

			bool checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus&);

			// Instrument runtime init/reset.
			//  Must iterate for Resource(in HWContext) across all selected slots.
			void initialize(LTXC::Core::HWContext&);
			void fullReset (LTXC::Core::HWContext&);

		protected:
			// Instrument one-time configuration per-type:
			void instantiateDrivers();

			// Instrument one-time configuration per-slot: 
			//       (as referenced by Resource(in HWContext).
			//  powerOnReset, reset handling to recover from clk resyncing, prior to config.
			//  hwProbe,     find modules and create resources
			//  createSpecialGroups, create special ResourceGroups for the instrument
			//  configFinal, post FPGA loading cleanup
			// void powerOnReset(LTXC::Core::HWContext &hwc) { base-class provides: getBus.powerOnReset(hwc); }
			void hwProbe(LTXC::Core::HWContext&);
			void createSpecialGroups();
			void configFinalize(LTXC::Core::HWContext&, LTXC::Core::InstrumentConfig::ConfigMode);

			// Initialize / reset any top-level instrument SW items.
			//  Associated modules should take care of the hardware.
			void selfInit(LTXC::Core::HWContext &);
			void selfReset(LTXC::Core::HWContext &);

		private:
			LTXC::Phoenix::CPInModule _myBus;   // DataBus-SystemMonitor HW module.
			BrdHwSection _loChannels;  // HW Channels  0-23
			BrdHwSection _hiChannels;  // HW Channels 24-47
			RelayModule  _loRelays;    //  Replacable relay module, lo chan
			RelayModule  _hiRelays;    //  Replacable relay module, hi chan

			// Disallow copies of any kind.
			SampleDualSeg(const SampleDualSeg&);
			SampleDualSeg &operator=(const SampleDualSeg&);
		};
	}
}
