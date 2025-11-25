/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Fpga interface for Cpld type Fpga's.  
 *    These have a limited programming capability.
 *    They will typically have a JTagDevice attached but will
 *     not be a Jtag type FPGA which would imply auto-loading.
 *
*/

#pragma once

#include "Fpga.h"

namespace LTXC
{
	namespace Core {

		class CpldFpga : public Fpga {
		public:
			CpldFpga(const InstrumentInfo &iInfo, const std::string &name, 
					 const std::string &altName = "", const std::string &features = "DEFAULT"):
			    Fpga(iInfo, name, altName, features) { }
			~CpldFpga() {} //!< Destructor

			// CPLD's always use the MatchGE mode to limit reprogramming.  They should never down-rev.
			virtual bool isLoaded(HWContext &hwc, unsigned int expUCode, unsigned int expDRev,
								  Fpga::MatchType mch=Fpga::MatchDflt) const {
				return Fpga::isLoaded(hwc, expUCode, expDRev, Fpga::MatchGE); }

		private: // Disallow copies of any kind.
			CpldFpga(const CpldFpga&);
			CpldFpga &operator=(const CpldFpga&);
		};
	}
}

