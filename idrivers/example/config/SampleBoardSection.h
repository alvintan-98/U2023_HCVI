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
 *  SampleBoard HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *    assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *    It implements:
 *         <constructor> -> instantiate / register FPGA / JTag device(s) 
 *                             matching HW topology.
 *                          register status poll items for alarm / busy check support.
 *
 *         isAlive()             -> Fpga is data access is working
 *         checkAndClearStatus() -> Display any latched (and clear) data path 
 *                                   / alarm conditions (temp/power) warnings.
 *         configFinalize() -> runs after FPGA load and saves FPGA HW Rev info.
 * 
 *         selfInit() / selfReset() -> 
 *            Reset == Clear any possible lockup conditions 
 *                      WITHOUT persistent DataLoss.
 *                      IE. DO not clear pattern memories.
 *            Init == RESET + Persistent memory initialization.
 *                     Reload CalData from file / eeprom as needed.
 *
 *
 *     There are many other methods provided by the base class:
 *         InstrumentConfig ->  InstrumentModule 
 *       which can be overriden when further specializations are needed.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/testsupport/TestHydrant.h"
#include "instrument_generic/fpga/JTagFpga.h"

namespace VENDORX 
{
	namespace DMDX_INSTR_ABC {

		class BrdHwSection : public LTXC::Core::InstrumentModule {
			LTXC::Core::JTagFpga     _myFpga;
			LTXC::Core::RegisterBus &_myBus;

			// registered mirrored status used in checkStatus interface.
			LTXC::Core::HwStatus::ItemPtr _iMainErr;
			LTXC::Core::HwStatus::ItemPtr _iAnaSeqErr;
			LTXC::Core::HwStatus::ItemPtr _iDutAlarm;
			LTXC::Core::HwStatus::ItemPtr _iSeqBusy;

		public:
			BrdHwSection(const LTXC::Core::InstrumentInfo&, 
						 LTXC::Core::RegisterBus&, 
						 LTXC::Core::JTagPort&);
			~BrdHwSection();

			bool isAlive(LTXC::Core::HWContext &, std::ostream *str=0) const;

			bool checkAndClearStatus(LTXC::Core::TesterBus::ErrorStatus &);

			// Databus integrity check support (BusSmash items).
			void addTestRegisters(LTXC::Core::TestSupport::RegisterSet &) const;
			void addTestHydrants(LTXC::Core::TestSupport::HydrantSet &) const;

		private:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(LTXC::Core::HWContext &, LTXC::Core::InstrumentConfig::ConfigMode);
			// Initialize / reset our hw.
			void selfInit(LTXC::Core::HWContext&);
			void selfReset(LTXC::Core::HWContext&);

			// Disallow copies of any kind.
			BrdHwSection(const BrdHwSection&);
			BrdHwSection &operator=(const BrdHwSection&);
		};
	}
}
