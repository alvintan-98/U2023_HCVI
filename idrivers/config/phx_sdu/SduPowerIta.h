#ifndef _PHOENIX_SDU_POWERITA_H_
#define _PHOENIX_SDU_POWERITA_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  SDU power ITA interface.
 *
*/
#include "config/infrastructures/PhxInfrastruc/itaconnect/InstrPowerIta.h"

namespace LTXC
{
	namespace Phoenix {

		class SduPower : public ItaConnect::InstrPowerIta::Factory {

			class PowerIta : public ItaConnect::InstrPowerIta {

				void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool);
				void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&);
					
				~PowerIta(); // Only deletable by baseClass destroy method.
			public:
				PowerIta(SduPower&);

			private: // Disallow copies of any kind.
				PowerIta(const PowerIta&);
				PowerIta &operator=(const PowerIta&);
			};

			~SduPower();  // Only deletable by baseClass destroy method.
			PowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
		public:
			SduPower(Core::InstrumentTypeInfo&);

		private: // Disallow any copies.
			SduPower(const SduPower&);
			SduPower &operator=(const SduPower&);
		};
	}
}
#endif //_PHOENIX_SDU_POWERITA_H_
