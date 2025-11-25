/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::CapContext 
 *  A runtime object used to contain built-up information for the current context.
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwContext implementation.
*/

#pragma once

#include "CapContextMemory.h"
#include "RouteLocation.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cap/worker/driver/CapDriver.h"

namespace LTXC 
{
	namespace Cosmos {
		class CapWorker;

		class CapContext {
			class SharedContext { // Shared information across related CapArea's
				mutable Cosmos::AtomicCounter _refCount;
				const unsigned int _uid;

				typedef std::map<CapFactory*, CapContextMemory*> FactoryMemoryMap;
				typedef std::map<std::string, CapContextMemory*> NamedMemoryMap;
				FactoryMemoryMap _factoryMemoryMap;
				NamedMemoryMap  _namedMemoryMap;

				~SharedContext(); // Managed object, only deletable by destroy method.
			public:
				SharedContext();

				//-----------------------------------------------------------------------------
				void setMemory(const std::string & name, CapContextMemory *object) {
					_namedMemoryMap[name] = object; 
				}
				CapContextMemory *getMemory(const std::string & name) {
					NamedMemoryMap::const_iterator itr(_namedMemoryMap.find(name));
					return (itr == _namedMemoryMap.end()) ? 0 : itr->second; 
				}
				void removeMemory(std::string const &name) { 
					_namedMemoryMap.erase(name); 
				}
				//-----------------------------------------------------------------------------
				void setMemory(CapFactory *fac, CapContextMemory *contextMemory) {
					_factoryMemoryMap[fac] = contextMemory;
				}
				CapContextMemory *getMemory(CapFactory *fac) {
					FactoryMemoryMap::const_iterator itr(_factoryMemoryMap.find(fac));
					return (itr == _factoryMemoryMap.end()) ? 0 : itr->second;
				}
				void removeMemory(CapFactory *fac) { 
					_factoryMemoryMap.erase(fac); 
				}
				//-----------------------------------------------------------------------------
				// Reference counter used by related HWContexts (plural).  Rather 
				//  than use a generic reference smartPointer, this is handled 
				//  exclusively between the context and sharedContext objects.
				// WARNING: this code must be threadsafe
				void incRefCount() const { _refCount.inc(); }
				signed int getRefCount() const { return _refCount.get(); }
				void destroy()           { if (_refCount.dec()) delete this; }

				unsigned int getUid() const { return _uid; }

			private:
				SharedContext(const SharedContext &);
				SharedContext &operator=(const SharedContext &);
			};

			const unsigned int _uid;
			// SharedContext data common to all CapAreas created from one-another.
			//  Areas created from:: myArea = CapFactory::getArea("XX"); 
			//   Establish the top-level context groups, with no relationship to one another.
			//   Areas created from this area as::   newArea = myArea.getArea("XX");
			//    are all related and share the SharedContext data.
			ManagedObjectPointer<SharedContext> _sharedContext;	// One instance shared by all HWAreas. 

			pthread_t _creationThread; // Thread info this context was created with.
			pthread_t _ownerThread;    // Thread info this context is owned by.
			pthread_t _activeThread;   // Thread this context is active with.
			Cosmos::AtomicCounter    _activeCount;
			unsigned int _transactionId;        // Incremented for each transaction to the area.

			// local CapDriver storage.
			typedef ManagedObjectMap<CapFactory*, CapDriver> DriverMap;
			DriverMap _driverMap;
			std::vector<CapDriver*> _dlyDrvs; // List of drivers that support updGblDly.
			
			//-----------------------------------------------------------------------------
			CapWorker *_parentWorker; // Set from CapWorker instanciation.
			std::string _srvId;
			//-----------------------------------------------------------------------------
			// Open/Close of active context session, for usage by HwArea.
			void openActiveSession();
			void closeActiveSession();
			friend class CapWorker;     // Our parent Worker is a friend to set the parent pointers and active thread.
			//-----------------------------------------------------------------------------

			CapRoute::Location _routeLocation; // Parent route path for current token.
			int _mode;

		public:
			CapContext(CapContext* =0);
			~CapContext();

			static unsigned int allocUid();
			//-----------------------------------------------------------------------------
			// Provides access allowing subAreas to call back through the parent CapArea.
			CapWorker &getParentWorker() const { return *_parentWorker; }
			std::string getAreaName() const;
			// CapRoute::Node *getBaseRoute() const { return _router; }

			unsigned int getUid()   const { return _uid; }
			unsigned int getSharedId() const { return _sharedContext->getUid(); }
			const std::string &getSrvId() const { return _srvId; } // Servant/Local locationId

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			class RouteLocationSaver {
				CapContext &_context; // Our context to restore on pop.
				const unsigned int _depth; // Prior location depth and router saved on push.
			public:
				// Context is not optional, always pass by reference.
				RouteLocationSaver(CapContext &cxt): 
					_context(cxt), _depth(cxt.getRouteLocation().getDepth()) {
				}
				~RouteLocationSaver() { 
					_context.getRouteLocation().unwind(_depth); 
				}
			private: // Disallow copies of any kind.
				RouteLocationSaver(const RouteLocationSaver&);
				RouteLocationSaver &operator=(const RouteLocationSaver&);
			};
			// RouteLocation: The token path of current Cap call.
			CapRoute::Location &getRouteLocation() { return _routeLocation; }

			//-----------------------------------------------------------------------------
			// Transaction Id is a simple count for each access (transaction) into this area/context.
			//  Provide for any usage needing this, such as optimizing single value / multi resource 
			//  calls where caching of data is implemented across multiple single resources.
			//  New transactionsId's need to re-load the cache data.  TransactionId's start at 1.
			unsigned int getTransactionId() const { return _transactionId; }

			//-----------------------------------------------------------------------------
			unsigned int getCreateThread() { return _creationThread; }
			unsigned int getOwnerThread()  { return _ownerThread;    }
			unsigned int getActiveThread() { return _activeThread;   }

			// EnableAlternateThreadAccess, only callable from creation thread.
			//  If not from the creation thread or the context is active, an error is issued.
			//  If enableFlg == True,  the ownerThread is cleared and is set to next activeSession thread.
			//  If enableFlg == False, the ownerThread is set back to the creation thread.
			//  This allows the creation thread, such as vectorTool engine to create an area,
			//   give it to the execution thread for filling in the required data, 
			//   then after execution is complete to get access back to the area for data retrieval.
			void enableAlternateThreadAccess(bool enableFlg);

			// Have any registered driver update the global(thread) delay
			void updateGlobalDelay();

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			// ModePusher allows handling of a stack of HwContext modes by the HWArea.
			//   Mode is simply an int which the HwArea can deal with as needed.
			class ModePusher {
				CapContext &_context;
				int _saved;
			public:
				ModePusher(CapContext &cxt, int mode): _context(cxt), _saved(cxt._mode) {
					_context._mode = mode; 
				}
				~ModePusher() {
					_context._mode = _saved; 
				}
			private: // Disallow copies of any kind.
				ModePusher(ModePusher const &);
				ModePusher &operator=(ModePusher const &);
			};
			friend class ModePusher; // this inner class has access to HWContext's stuff
			int getCurrMode() const { return _mode; }

			// ReadMode type def.
			typedef enum { ReadModeANY = 0, ReadModeAND = 1, ReadModeOR = 2,
						   ReadModeBITAND = 3, ReadModeBITOR = 4, 
						   ReadModeMIN = 5, ReadModeMAX = 6, ReadModeADD = 7,
						   ReadModeMASK = 0x000f } ReadModes;

			int getReadMode() const; // Return ReadMode data within the current mode.
			static const char *readModeName(int); // Return ReadMode Name for given (current) mode.

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			// CapDriver object for handling the CapCallbacks.
			void setDriver(CapFactory*, CapDriver*);
			CapDriver *getDriver(CapFactory*) const;
			void removeDriver(CapFactory*);
			unsigned int numDrivers() { return _driverMap.size(); }

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			// The following methods deal with NamedContextMemory. 
			//  The intended use is to provide a mechanism for related Area's to communicate 
			//    through a named object which they all know about.
			// ** This memory is shared by all contexts of the same parent Context.
			void setNamedSharedMemory(const std::string & name, CapContextMemory *obj) {
				_sharedContext->setMemory(name,obj); }
			CapContextMemory *getNamedSharedMemory(const std::string & name) {
				return _sharedContext->getMemory(name); }
			void removeNamedSharedMemory(std::string const &name) { 
				_sharedContext->removeMemory(name); }
			//-----------------------------------------------------------------------------
			// Factory specific shared memory.
			// ** This memory is shared by all contexts of the same parent Context.
			void setSharedMemory(CapFactory *fac, CapContextMemory *obj) {
				_sharedContext->setMemory(fac,obj); }
			CapContextMemory *getSharedMemory(CapFactory *fac) {
				return _sharedContext->getMemory(fac); }
			void removeSharedMemory(CapFactory *fac) {
				_sharedContext->removeMemory(fac); }

			//-----------------------------------------------------------------------------
			// SystemDebug analysis methods:
			int    getShrCxtRefCount() const;
			long64 getShrCxtId() const;

			//-----------------------------------------------------------------------------
		private: // Disallow copies of any type.
			CapContext(CapContext const &);
			CapContext &operator=(CapContext const &);
		};
	}
}

