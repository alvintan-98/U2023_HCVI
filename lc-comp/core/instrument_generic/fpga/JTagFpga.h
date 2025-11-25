/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Fpga interface for Fpga's loaded via the JTag interface.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#pragma once

#include "Fpga.h"

namespace LTXC
{
	namespace Core {

		class JTagFpga : public Fpga {
		public:
			JTagFpga(const InstrumentInfo &iInfo, const std::string &name, 
					 const std::string &altName = "", const std::string &features = "DEFAULT");
			~JTagFpga() {} //!< Destructor

			JTagDevBase *getJTagProgDevice() const;
			FpgaLoader *getFpgaLoader() const;
			bool isLoadCompatible(const Fpga *rhs) const;
			void refreshImageCache() const;

		private: // Disallow copies of any kind.
			JTagFpga(const JTagFpga&);
			JTagFpga &operator=(const JTagFpga&);
		};
	}
}

