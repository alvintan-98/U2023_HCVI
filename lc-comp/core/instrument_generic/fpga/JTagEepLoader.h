/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * JTag Eeprom loader for FPGA image files.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "JTagLoader.h"

namespace LTXC
{
	namespace Core {

		class JTagEepLoader : public JTagLoader {
		public:
			JTagEepLoader();
			virtual ~JTagEepLoader();

			bool loadFpga(HWContext&, FpgaList &fpgaList, FpgaList &withErrors);

		private: // Disallow copies of any kind.
			JTagEepLoader(const JTagEepLoader&);
			JTagEepLoader &operator=(const JTagEepLoader&);
		};
	}
}

