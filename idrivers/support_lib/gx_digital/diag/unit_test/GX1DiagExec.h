#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *   A standalone "bootTP" sequence is used to determine system inventory.
 *
 *	    Step1: BusDetect                = System HW type determined.
 *      Step2: Instantiate instruments  = Instrument identified and created.
 *      Step3: InstrumentTable config   = Databus access established.
 * load= Step3B: PowerOnReset           =  Issues hard-reset to instrument
 *      Step4: Probe instruments        = Instruments determine available pieces.
 *      Step5: Configure ResourceManager= System resourceTable established.
 *      Step6: Configure instruments    = Determine instrument / fpga status.
 *
*/
#include "cosmlib/xml/XmlParser.h"
#include "cosmlib/string_util/PooledString.h"
#include "instrument_generic/generic/Instrument.h"

namespace LTXC {
	namespace Phoenix {
		// Top level class for the CMI service
		class GX1DiagExec {
		public:
			GX1DiagExec(int argc, char *argv[]);
			~GX1DiagExec();

			void bootTP(int argc, char *argv[]);

			bool isServerMode() const { return serverMode; }

		private:
			bool serverMode;

			bool processInput(int argc, char *argv[]);
			void printHelp();

			//-----------------------------------------------------
		private: // Disallow copies of any kind.
			GX1DiagExec(const GX1DiagExec&);
			GX1DiagExec &operator=(const GX1DiagExec&);
		};
	}
}
