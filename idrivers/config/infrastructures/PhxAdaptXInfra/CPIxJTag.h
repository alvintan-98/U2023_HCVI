/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#pragma once
/*! @file
 *
 *  CPIx specialization to support MISC mux control extension.
 *   From a SW perspective the mux can be independently added to both primary A/B ports.
 *
*/
#include "config/infrastructures/PhxInfrastruc/databus/CpiJTagPort.h"

namespace LTXC
{
	namespace Phoenix {

		class CPIxJTag : public CpiJTagPort {
			int _xmiscCtl;
		public:
			enum { // Valid port ID's.  Bit3=XMISC_JTAGEN, Bits7-4=XMISC_JTAGSEL
				Port0=0,        Port0_1 = 0x10, Port0_2 = 0x20, Port0_3 = 0x30, 
				Port0_4 = 0x40, Port0_5 = 0x50, Port0_6 = 0x60, Port0_7 = 0x70, 
				Port0_E0= 0x08, Port0_E1= 0x18, Port0_E2= 0x28, Port0_E3= 0x38, 
				Port0_E4= 0x48, Port0_E5= 0x58, Port0_E6= 0x68, Port0_E7= 0x78, 

				Port1=1,        Port1_1 = 0x11, Port1_2 = 0x21, Port1_3 = 0x31, 
				Port1_4 = 0x41, Port1_5 = 0x51, Port1_6 = 0x61, Port1_7 = 0x71, 
				Port1_E0= 0x09, Port1_E1= 0x19, Port1_E2= 0x29, Port1_E3= 0x39, 
				Port1_E4= 0x49, Port1_E5= 0x59, Port1_E6= 0x69, Port1_E7= 0x79
			};

			CPIxJTag(Core::JTagMaster&, int pId, const std::string&, Core::RegisterBus&);
			CPIxJTag(Core::JTagPort &parent, int pId, const std::string&); // For down-stream port, referencing parent port.
			virtual ~CPIxJTag();

			bool isCompatible(Core::JTagPort*) const;
			int init(Core::HWContext&); // Returns MHz speed capability.
			bool init(Core::HWContext&, Core::JTagDeviceList&);
			void disable(Core::HWContext&);

		private: // Disallow copies of any kind
			CPIxJTag(const CPIxJTag&);
			CPIxJTag &operator=(const CPIxJTag&);
		};
	}
}
