#pragma once
/****************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
/*! @file
 *
 *  QFVI Board HW management Module.
 *   This objects primary responsibility is to provide a health status and
 *   assist the FPGA load process by defining the FPGA and associated JTagDevice.
 *   It implements:
 *     <constructor> -> instantiate / register FPGA / JTag device(s)
 *                      matching HW topology.
 *                      register status poll items for alarm / busy check support.
 *
 *     isAlive()             -> Fpga is data access is working
 *     checkAndClearStatus() -> Display any latched (and clear) data path
 *                              / alarm conditions (temp/power) warnings.
 *     configFinalize() -> runs after FPGA load and saves FPGA HW Rev info.
 *
 *     selfInit() / selfReset() ->
 *       Reset == Clear any possible lockup conditions
 *                WITHOUT persistent DataLoss.
 *                IE. DO not clear pattern memories.
 *       Init == RESET + Persistent memory initialization.
 *               Reload CalData from file / eeprom as needed.
 *
 *   There are many other methods provided by the base class:
 *     InstrumentConfig -> InstrumentModule which can be overriden
 *                         when further specializations are needed.
 *
*/

#include "config/xseries_qfvi/QFVIBoard.h"

namespace LTXC {
	namespace Phoenix {

		class QFVIModule : public Xseries::QFVIBoard {
		protected:
			Core::CpldFpga _cpld5;
			Core::CpldFpga _cpld6;
			Core::CpldFpga _cpld7;
			Core::CpldFpga _cpld8;

		public:
			QFVIModule(const Core::InstrumentInfo &, Core::RegisterBus &);
			~QFVIModule();

			void constructJtagChain(Core::JTagPort&);

		protected:
			// One time call after FPGA loading to finalize the config.
			void configFinalize(Core::HWContext &, Core::InstrumentConfig::ConfigMode);

		private: // Disallow copies of any kind.
			QFVIModule(QFVIModule const &);
			QFVIModule &operator=(QFVIModule const &);
		};
	}
}
