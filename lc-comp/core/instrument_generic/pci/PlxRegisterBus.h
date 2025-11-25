/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PlxRegisterBus
 *
*/

#pragma once

#include "PciDevice.h"

namespace LTXC
{
	namespace Core {

		class PlxRegisterBus : public Core::RegisterBus {
			Core::PciDevice &_pciDev;
			const std::string _name;
			void *_memMap;
			int _addrMask;

		public:
			PlxRegisterBus(Core::PciDevice&, const std::string &n="", int id=0);
			~PlxRegisterBus();

			std::string getName(bool fullPath=true) const;

			void setResource(const Core::Resource&, Core::Register&);
			void write  (unsigned int hwaddr, unsigned int value);
			unsigned int read(unsigned int hwaddr);

			Core::HwStatus::TagPtr getTag(unsigned int usDly);
			unsigned int mapToHw(unsigned int, Core::RegisterBus::RegException&, Core::Register&, bool);

		private: // Disallow copying of any type.
			PlxRegisterBus(const PlxRegisterBus&);
			PlxRegisterBus &operator=(const PlxRegisterBus&);
		};
	}
}
