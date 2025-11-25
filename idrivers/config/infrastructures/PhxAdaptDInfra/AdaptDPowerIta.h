#pragma once
/*************************************************************************\    
* (c) Copyright 2011-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  AdapterD power ITA interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/itaconnect/InstrPowerIta.h"
#include "core/testerbus/itacap/ItaDriver.h"

namespace LTXC
{
	namespace Phoenix {

		class AdaptDPower : public ItaConnect::InstrPowerIta::Factory {

			class PowerIta : public ItaConnect::InstrPowerIta {
				void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool);
				void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&);
					
				~PowerIta(); // Only deletable by baseClass destroy method.
			public:
				PowerIta(AdaptDPower&);

			private: // Disallow copies of any kind.
				PowerIta(const PowerIta&);
				PowerIta &operator=(const PowerIta&);
			};

			~AdaptDPower();  // Only deletable by baseClass destroy method.
			PowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
		public:
			AdaptDPower(Core::InstrumentTypeInfo&);

		private: // Disallow any copies.
			AdaptDPower(const AdaptDPower&);
			AdaptDPower &operator=(const AdaptDPower&);
		};
	}
}
