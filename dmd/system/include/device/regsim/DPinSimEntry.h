#ifndef _DIAMOND_DPIN96_SIM_ENTRY_H_
#define _DIAMOND_DPIN96_SIM_ENTRY_H_
/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Low dependency front-end entry point to the DPin Register simulator.
 *   Used by the /vobs/idrivers/config/dmd_dd1096/DPinSimRegBus to get 
 *   the needed front-end entry points without any include dependencies.
 *
*/
#include "testerbus/instrument/InstrumentInfo.h"

namespace LTXC {
	namespace Diamond {

		class DPinSimEntry {
		public:
			static void RegisterInstrument(const Core::InstrumentInfo&);

			static void writeDPinReg(const Core::InstrumentInfo&,
									 int dpinPage, int regAddr, const int *data, int size);

			static void readDPinReg(const Core::InstrumentInfo&,
									int dpinPage, int regAddr, int *data, int size);

		private: // Static Interface only, disallow any creation.
			DPinSimEntry();
			DPinSimEntry(const DPinSimEntry&);
			DPinSimEntry &operator=(const DPinSimEntry&);
		};
	}
}
#endif // _DIAMOND_DPIN96_SIM_ENTRY_H_
