#ifndef _CORE_ITACONTEXT_H_
#define _CORE_ITACONTEXT_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core::ItaContext 
 *  Ita support container, with the HWContext and parent CapContext.
 *    Provides ItaDriver storage/lookup, used by the CapItaWorker.
*/
#include "testerbus/hwaccess/HWContext.h"
#include "cap/worker/server/CapContext.h"
#include "ItaDriver.h"

namespace LTXC 
{
	namespace Core {

		class ItaContext {

			Cosmos::CapContext &_capParent;
			HWContext           _hwContext;

			// local ItaDriver storage.
			typedef Cosmos::ManagedObjectMap<ItaFactory*, ItaDriver> DriverMap;
			DriverMap _driverMap;

		public:
			ItaContext(Cosmos::CapContext&);
			~ItaContext();

			Cosmos::CapContext &getCapContext() const { return _capParent; }
			HWContext          &getHWContext()        { return _hwContext; }

			std::string getAreaName() const; // Returns area[InstrType] name string.

			//--------------------------------------------------------------
			// Fast access interfaces.
			bool            isEmptyUserDef()       { return _hwContext.getLocalResource().empty(); }
			int                getReadMode() const { return _capParent.getReadMode(); }
			const Resource    &getResource() const { return _hwContext.getResource(); }
			Register          &getRegister() const { return _hwContext.getRegister(); }
			Cosmos::MicroSecDelay &usDelay()       { return _hwContext.usDelay(); }

			//-----------------------------------------------------------------------------
			// ItaDriver object for handling the ItaCallBacks.
			void setDriver(ItaFactory *idx, ItaDriver *drv) { 
				_driverMap.insert(idx,drv); }
			ItaDriver *getDriver(ItaFactory *idx) const {
				return _driverMap.find(idx); }
			void removeDriver(ItaFactory *idx) {
				_driverMap.insert(idx,0); } // De-reference prior driver.

			//-----------------------------------------------------------------------------
		private: // Disallow copies of any type.
			ItaContext(ItaContext const &);
			ItaContext &operator=(ItaContext const &);
		};
	}
}

#endif //_COSMOS_CAPCONTEXT_H_
