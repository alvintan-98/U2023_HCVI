#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  AdapterX power ITA interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/itaconnect/InstrPowerIta.h"
#include "core/testerbus/itacap/ItaDriver.h"

namespace LTXC
{
	namespace Phoenix {

		class AdaptXPower : public ItaConnect::InstrPowerIta::Factory {

			double _minLim;
			double _maxLim;
			double _dfltVal;

			class PowerIta : public ItaConnect::InstrPowerIta {
				
				void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool);
				void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&);

				~PowerIta(); // Only deletable by baseClass destroy method.
			public:
				PowerIta(AdaptXPower&);

			private: // Disallow copies of any kind.
				PowerIta(const PowerIta&);
				PowerIta &operator=(const PowerIta&);
			};

			~AdaptXPower();  // Only deletable by baseClass destroy method.
			PowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
		public:
			AdaptXPower(Core::InstrumentTypeInfo&, double min=0, double max=0, double dflt=0);

		private: // Disallow any copies.
			AdaptXPower(const AdaptXPower&);
			AdaptXPower &operator=(const AdaptXPower&);
		};
	}
}
