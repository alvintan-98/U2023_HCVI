#ifndef _PHOENIX_SAMPLE_INSTR_SIMPLECPI_H_
#define _PHOENIX_SAMPLE_INSTR_SIMPLECPI_H_
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  This is NOT an example Sample instrument implementation
 *   The example lives in /vobs/idriver/example/config 
 *    and is documented in the InstrConfig module documentation 
 *      available from the Unison web page or 3pdi/html/index.html
 *
 *   This file is a generic CPI module used to support a 
 *    basic HW interface using a native CPI interface device.
 * 
 *    In simulation mode the CPI type is determined by the serialNumber
 *
 *     CPIn 0x8000 (dflt) =   PHX_SAMPLECPI  VID-PNUM-00-00-xxxxxx
 *     CPIn 0x8000        =   PHX_SAMPLECPI  VID-PNUM-00-00-0x8000
 *     CPIq 0x8003        =   PHX_SAMPLECPI  VID-PNUM-00-00-0x8003
 *     CPIn 0x800Z        =   PHX_SAMPLECPI  VID-PNUM-00-00-0x800Z
 *
 *     NOTE: Z codes 0x8001 (CPId) and 0x8002 (CPIx) will not match 
 *           the native CPI type and will trigger a config error.
 *
 *    With this any instrument should have register access at a raw level.
 *
 */
#include "instrument_generic/generic/Instrument.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "SampleBoard.h"
#include "SampleModule.h"

namespace LTXC
{
	namespace Phoenix {
		namespace SampleInstr {

			class SampleCPI : public Core::Instrument {
			public:
				enum { CHANNELS_PER_BOARD = 16,
					   MAX_BOARD_RSRCS = CHANNELS_PER_BOARD +3 };

				SampleCPI(const Core::InstrumentId&, InstrumentPciFabric&);
				~SampleCPI();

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
				// Instrument one-time configuration per-slot:
				//  hwProbe,     find modules and create resources
				//  createSpecialGroups, create special ResourceGroups for the instrument
				//  configFinal, post FPGA loading cleanup
				void hwProbe(Core::HWContext&);
				void createSpecialGroups();
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
				void selfReset(Core::HWContext&);

			private:
				CPInativeModule &_myBus;  // DataBus-SystemMonitor HW module.
				BoardHW      _myHwGuts;   // HW Module for our main functionality
				PlugOnModule _plugOnMod1; // Some    sort of PlugOn module.
				PlugOnModule _plugOnMod2; // Another sort of PlugOn module.

				// Disallow copies of any kind.
				SampleCPI(const SampleCPI&);
				SampleCPI &operator=(const SampleCPI&);
			};
		}
	}
}
#endif //_PHOENIX_SAMPLE_INSTR_SIMPLECPI_H_
