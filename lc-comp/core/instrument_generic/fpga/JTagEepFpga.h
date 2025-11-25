/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * JTAG Eeprom for FPGA loading, vendor specific on how to handle.
 * This type of eeprom is opaque and is only accessable by the JTag chain.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "JTagFpga.h"

namespace LTXC
{
	namespace Core {

		class JTagEepFpga : public JTagFpga {
			JTagDevBase *_eepDev;
			LoadAssist  *_loadPort;

		public:
			JTagEepFpga(const InstrumentInfo &iInfo, const std::string &name);
			virtual ~JTagEepFpga();

			JTagDevBase *getJTagProgDevice() const;
			LoadAssist  *getLoadAssist() const;
			FpgaLoader  *getFpgaLoader() const;

			bool isLoadCompatible(const Fpga*) const;
			bool isProgrammed(HWContext&) const;

			void setJTagEeprom(JTagDevBase &eepDev); // Exception if reprogrammed once set.
			void setLoadPort(LoadAssist &loadPort);

		private: // Disallow copies of any kind.
			JTagEepFpga(const JTagEepFpga&);
			JTagEepFpga &operator=(const JTagEepFpga&);
		};
	}
}

