/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    InstrGeneric.USB
 *
*/

#pragma once

#include "instrument_generic/usb/USB_Port.h"
#include <map>
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			class UsbPortCap : public Cosmos::CapDriver {
                USB_Port     &_usb;

				// Used for Device interface.
				const USB_DevInfo *_selectedDev;

				~UsbPortCap(); // Only deletable by baseClass destroy method.

				UsbPortCap(USB_Port&);
				//----------------------------------------------------

				void getName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPath(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void selDevId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void getDevIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void getDevId(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getDName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void getPInfo(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getUBusN(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getUDevN(const Cosmos::Token&, int&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					UsbPortCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, USB_Port&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				UsbPortCap(const UsbPortCap&);
				UsbPortCap &operator=(const UsbPortCap&);
			};
		}}
	}
}
