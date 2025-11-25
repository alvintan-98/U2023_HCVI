#pragma once
/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  RemoteEventFabric providing a single interface to the system 
 *    for Event setup/control and databus PciFabric access.
 *
 *    The eventFabric is located in a separate process handling multiple execution instances.
 *    This top-level handles the local process request and forwards them to the system server process.
 *
*/
#include "ImaEventFabric.h"
#include "cap/area/CapArea.h"

namespace LTXC
{
	namespace Phoenix {

		class RemoteServerFabric : public ImaEventFabric {
			ImaEventFabric  &_lclFabric;
		public:
			RemoteServerFabric(ImaEventFabric&);
			~RemoteServerFabric();

			void setPciFabric(PciFabric&); // Establish our matching PCI counterpart.

            // System mapped interfaces.
			Core::TesterBus::EventHandler &getHandler(); // Create / return the system eventHandler (singleton).
			void setClkRefFreq(double freq, int64_t ticks, bool forceAlign=false); // Program the established frequency.
			double getClkRefFreq();   // Get the current system clkRef frequency.
			int64_t getClkRefTicks();   // Get the current system clkRef in terms of # of steps away from 50MHz/20ns

            //Local mapped interfaces.
			double validateClkRefFreq(double reqFreq); // Validate / normalize the requested frequency.
			bool checkAlignment(Core::HWContext&, Core::ConfigDisplay::Flags f=Core::ConfigDisplay::DispNone);

			RemoteServerFabric(const RemoteServerFabric&) = delete; // No copies
			RemoteServerFabric &operator=(const RemoteServerFabric&) = delete; // No assignment
		};
	}
}
