#pragma once
/*************************************************************************\
* (c) Copyright 2010-2025, Cohu Inc, unpublished work.                    *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *
 *  ITA generic driver definition for Instrument Power control capabilities:
 *
*/
#include "testerbus/itacap/ItaFactory.h"

namespace LTXC
{
	namespace Phoenix {
		namespace ItaConnect {
			//-----------------------------------------------------------------------
			// InstrPower Ita driver
			class InstrPowerIta : public Core::ItaDriver {
			public:
				virtual void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool) =0;
				virtual void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&) =0;

				void getSensorType(const Cosmos::Token&, int &val, Core::ItaContext&);
				void getSensorTypes(const Cosmos::Token&, Cosmos::ArrayOfInt&, int, int, Core::ItaContext&);
				void setSensorType(const Cosmos::Token&, int val, Core::ItaContext&, bool);
				//void setSensorType(const Cosmos::Token&, const std::string &val, Core::ItaContext&, bool);
				void getSensorTypeNames(const Cosmos::Token&, Cosmos::ArrayOfString &types, int, int, Core::ItaContext&);

				void getSensorValueAvg(const Cosmos::Token&, double&, Core::ItaContext&);
				void getSensorValues(const Cosmos::Token&, Cosmos::ArrayOfDouble&, int, int, Core::ItaContext&);
				void getSensorSwIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int, int, Core::ItaContext&);
				void getSensorNames(const Cosmos::Token&, Cosmos::ArrayOfString&, int, int, Core::ItaContext&);

				class Factory : public Core::ItaFactory {
				protected:
					virtual ~Factory();
					Factory(Core::InstrumentTypeInfo&);

				public:
					virtual const Cosmos::CapImpl::DriverDesc &getDescription() const;
					virtual InstrPowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*) =0;
					virtual void doInit(Core::ItaContext&);
					virtual void doReset(Core::ItaContext&);

					void initSwitcherFreq(Core::HWContext&); // Helper class to allow direct usage from instrument.

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			protected:
				virtual ~InstrPowerIta(); // Only deletable by baseClass destroy method.
				InstrPowerIta(Factory&);

			private:
				int type;

				// Disallow copies of any kind.
				InstrPowerIta(const InstrPowerIta&);
				InstrPowerIta &operator=(const InstrPowerIta&);
			};

		}
	}
}
