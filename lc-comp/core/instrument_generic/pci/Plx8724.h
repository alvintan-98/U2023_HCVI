/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  PCI device for Plx 8724 PCIe switch.
 * 
*/

#pragma once

#include "Plx8734.h"

namespace LTXC
{
	namespace Core {

		class Plx8724 : public Plx8734 {
		public:
			Plx8724(PciDevice *pci=0);
			const std::string &typeName() const;
			static const JTagDevice::DevControl &getJTagDevControl();

		protected:
			virtual void _determineConfig();

		private: // Disallow copying of any type.
			Plx8724(const Plx8724&);
			Plx8724 &operator=(const Plx8724&);
		};
	}
}
