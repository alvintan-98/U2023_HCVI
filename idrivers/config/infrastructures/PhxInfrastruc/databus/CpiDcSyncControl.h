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
 *  Native-CPI DcSync ITA control interface, 
 *   Controls the frequency of the DCSync output pin from the CPI device.  
 *   This pin is intended to drive all on-board DC-DC converts.
 *   All board powerup with default frequency value.
 *   Using this interface, user can program a common frequency to all 
 *   selected boards, which will not affect the DUT measure results.
 *
*/
#include "config/infrastructures/PhxInfrastruc/itaconnect/InstrPowerIta.h"
#include "testerbus/itacap/ItaDriver.h"

namespace LTXC
{
	namespace Phoenix {

		class CpiDcSync_Control : public ItaConnect::InstrPowerIta::Factory {

			double _minLim;
			double _maxLim;
			double _dfltVal;

			class PowerIta : public ItaConnect::InstrPowerIta {

				void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool);
				void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&);

				~PowerIta(); // Only deletable by baseClass destroy method.
			public:
				PowerIta(CpiDcSync_Control&);

			private: // Disallow copies of any kind.
				PowerIta(const PowerIta&);
				PowerIta &operator=(const PowerIta&);
			};

			~CpiDcSync_Control();  // Only deletable by baseClass destroy method.
			PowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
		public:
			CpiDcSync_Control(Core::InstrumentTypeInfo&, double min=0, double max=0, double dflt=0);

		private: // Disallow any copies.
			CpiDcSync_Control(const CpiDcSync_Control&);
			CpiDcSync_Control &operator=(const CpiDcSync_Control&);
		};

		class CpiDcSync_Control2 : public ItaConnect::InstrPowerIta::Factory {

		public:
			enum syncPhase {
			    phase0 = 0,
			    phase90 = 1,
			    phase180 = 2,
			    phase270 = 3
			};
		private:
			double _minLim;
			double _maxLim;
			double _dfltVal;
			enum syncPhase _phase;
			double _nminLim;
			double _nmaxLim;
			double _ndfltVal;
			enum syncPhase _nphase;

			class PowerIta : public ItaConnect::InstrPowerIta {

				void setSwitchFreq(const Cosmos::Token&, double, Core::ItaContext&, bool);
				void getSwitchFreq(const Cosmos::Token&, double&, Core::ItaContext&);

				~PowerIta(); // Only deletable by baseClass destroy method.
			public:
				PowerIta(CpiDcSync_Control2&);

			private: // Disallow copies of any kind.
				PowerIta(const PowerIta&);
				PowerIta &operator=(const PowerIta&);
			};

			~CpiDcSync_Control2();  // Only deletable by baseClass destroy method.
			PowerIta *driverTokenHandler(Core::ItaContext&, Core::TesterBus::ItaCallBack*);
		public:
			CpiDcSync_Control2(Core::InstrumentTypeInfo&, enum syncPhase, double min=0, double max=0, double dflt=0,
					  enum syncPhase nphase = phase180, double nmin=0, double nmax=0, double ndflt=0);

		private: // Disallow any copies.
			CpiDcSync_Control2(const CpiDcSync_Control2&);
			CpiDcSync_Control2 &operator=(const CpiDcSync_Control2&);
		};
	}
}
