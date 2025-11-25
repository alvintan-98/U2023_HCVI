#ifndef _PHOENIX_IMA_EVENT_FABRIC_H_
#define _PHOENIX_IMA_EVENT_FABRIC_H_
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix fabric providing a single interface to the system 
 *    for Event setup/control and databus PciFabric access.
 *
 *    The eventFabric is contained in the EvsModule on the THCTL.
 *     For SIMA mode the eventFabrics of the THCTL's are linked together
 *     and controlled via the top-level fabric (THCTL with the CPU link).
 *
 *     This top-level fabric is accessed by the PhxConfigurator for 
 *      the TesterBus management of events.
 *
 *     The eventFabric contains a Core::TesterBus::EventManager 
 *     and also controls the system masterClock frequency programming
 *     so that it can maintain event corrolation across frequencies.
 *
*/
#include "testerbus/eventbus/EventHandler.h"

namespace LTXC
{
	namespace Phoenix {
		class PciFabric;

		class ImaEventFabric {
		protected:
			const Core::InstrumentInfo &_iInfo;
			PciFabric *_pciFabric; // Our matching PCI counterpart.
			std::string _imaName;

			ImaEventFabric(const Core::InstrumentInfo&);
			virtual ~ImaEventFabric();

		public:
			const Core::InstrumentInfo &getInstrInfo() const;

			PciFabric &getPciFabric() const; // Our match PCI counterpart.
			bool isMaster() const; // If not master, we are a slave.

			// One time setup method.
			virtual void setPciFabric(PciFabric&); // Establish our matching PCI counterpart.

			// Master Ima control interfaces.
			virtual Core::TesterBus::EventHandler &getHandler() =0; // Create / return the system eventHandler (singleton).
			virtual double validateClkRefFreq(double reqFreq) =0; // Validate / normalize the requested frequency.
			virtual void setClkRefFreq(double freq, int64_t ticks, bool forceAlign=false) =0; // Program the established frequency.
			virtual double getClkRefFreq() =0;   // Get the current system clkRef frequency.
			virtual int64_t getClkRefTicks() =0;   // Get the current system clkRef frequency in terms of # steps away from 20ns

			// Called at various points to check alignment.
			virtual bool checkAlignment(Core::HWContext&, Core::ConfigDisplay::Flags f=Core::ConfigDisplay::DispNone) =0;

		private: // Disallow copies of any kind.
			ImaEventFabric(const ImaEventFabric&);
			ImaEventFabric &operator=(const ImaEventFabric&);
		};
	}
}

/*****************************************************************************/
#endif // _PHOENIX_IMA_EVENT_FABRIC_H_
