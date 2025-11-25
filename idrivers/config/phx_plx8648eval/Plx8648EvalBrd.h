#ifndef _PHOENIX_PLX8648_EVALBRD_H_
#define _PHOENIX_PLX8648_EVALBRD_H_
/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Implementation of the Plx8648 evaluation board
 * This is used only for development and testing of the instrument configuration process
 * This allows us to recognize and instantiate an instrument based on the Plx8648 evaluation board in lieu of an actual
 * Phoenix instrument since the hardware was not ready as of the time of the software development
 * It is lightweight so no harm leaving it in and also serves as a real world example
 *
*/
#include "Plx8648Module.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentPciFabric.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC
{
	namespace Phoenix {

		class Plx8648EvalBrd : public Core::Instrument {
			Plx8648Module _myBus;

		public:
			Plx8648EvalBrd(const Core::InstrumentId &brdId, InstrumentPciFabric &pci);
			static void identifyUnisonIDrivers();

		private:
			~Plx8648EvalBrd() {}

			const std::string &getInstallDir() const;
			const std::string &getFactoryName() const;

			int getResourceSpaceSize() const { return 32; }
			void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
			bool checkAndClearStatus(Core::TesterBus::ErrorStatus&);
  
			void initialize(Core::HWContext&) {}
			void fullReset (Core::HWContext&) {};
			void fastReset (Core::HWContext&) {};
  
			void instantiateDrivers() {};
			
			void hwProbe (Core::HWContext &cxt) {
				_state = Instanciated;
			}
  
			// Disallow copies of any kind.
			Plx8648EvalBrd(const Plx8648EvalBrd&);
			Plx8648EvalBrd &operator=(const Plx8648EvalBrd&);
		};
	}
}

#endif // _PHOENIX_PLX8648_EVALBRD_H_
