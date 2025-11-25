/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * General JTagFpga loader interface.
 * In addition to comment fields from parsed from file by baseClass,
 *  adds tokens:
 *    //   <WholeChain=[T|F|On|Off]/>  
 *    //   <runtest=microsec,/Microsec />
 *
 *  Wholechain indicates svf file is setup to for a multi-device chain.
 *    Programming 1 or more devices in the chain.
 *  Runtest: MicroSec == RunTest value is a microsec delay, generate enough TCLKs to generate delay.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "FpgaLoader.h"

namespace LTXC
{
	namespace Core {

		class JTagLoader : public FpgaLoader {
		public:
			JTagLoader(const std::string &imagePath);
			virtual ~JTagLoader();

			static void refreshImages(bool clearAll=true);

			bool validateFile();
			bool loadFpga(HWContext&, FpgaList &fpgaList, FpgaList &withErrors);
			bool loadFpga(HWContext&, Fpga *fpga, Fpga::revType cmdType = Fpga::loadType);

		private: // Disallow copies of any kind.
			JTagLoader(const JTagLoader&);
			JTagLoader &operator=(const JTagLoader&);
		};
	}
}

