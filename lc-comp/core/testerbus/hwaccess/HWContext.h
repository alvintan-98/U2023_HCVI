/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*!
 * @file
 * @brief Contains current context TesterBus access objects.
 * @ingroup TesterBus
 *
 * @class LTXC::Core::HWContext
 * @sa LTXC::Core::Resource, LTXC::Core::Register
 * @{
 * @ingroup TesterBus
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwContext implementation.
*/
#include "Register.h"
#include "cosmlib/string_util/PooledString.h"
#include "testerbus/instrument/InstrumentConfig.h"
#include "testerbus/resource/Resource.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "cosmlib/managed_object/ManagedObjectContainers.h"
#include "cosmlib/thread_support/AtomicCounter.h"
#include "cosmlib/time/MicroSecDelay.h"

namespace LTXC 
{
	namespace Core {
		class Resource;

		//! A runtime object used to contain built-up information for the current context.
		class HWContext : public TesterBus::TesterItf {
		public:
			HWContext();
			~HWContext();

			static HWContext &getCurrentThreadHWContext(); // get current Thread HWContext.

			unsigned int getUid() const { return _uid; }

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			//! Update current resource in the HWContext.
			class ResourcePusher {
				HWContext &_context; // Our context to restore on pop.
				const Resource *_saved; // Prior resource.
				bool _skipit;
			public:
				//! Context is not optional, always pass by reference.
				ResourcePusher(HWContext &hwc, const Resource &rsrc, bool skip=false): 
					_context(hwc), _saved(hwc._currRsrc), _skipit(skip) {
					if (!_skipit)
						_context._currRsrc = &rsrc;
				}
				~ResourcePusher() { 
					if (!_skipit)
						_context._currRsrc = _saved;
				}
			private: // Disallow copies of any kind.
				ResourcePusher(const ResourcePusher&);
				ResourcePusher &operator=(const ResourcePusher&);
				ResourcePusher(HWContext &, const ResourceItem &, bool skip=false);
			}; // Pusher is only thing than can modify the rsrc so it is always valid.
			const Resource &getResource() const { return *_currRsrc; }
			//!@{
			//-----------------------------------------------------------------------------
			//! Update local resource and set currRsrc.
			void forceResource(const Resource&);
			//! Update local resource and set currRsrc.
			void forceResource(const ResourceId&);
			//! Return local resource (modifiable) without changing currRsrc.
			Resource &getLocalResource();
			//! Return local resource and set to currRsrc.
			Resource &setLocalResource();
			//!@}
			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			//! Update current register object in the HWContext.
			class RegisterPusher {
				HWContext &_context; // Our context to restore on pop.
				Register *_saved; // Prior register.
				bool _skipit;
			public:
				//! Context is not optional, always pass by reference.
				RegisterPusher(HWContext &hwc, Register &reg, bool skip=false): 
					_context(hwc), _saved(hwc._currReg), _skipit(skip) {
					if (!_skipit)
						_context._currReg = &reg;
				}
				~RegisterPusher() { 
					if (!_skipit)
						_context._currReg = _saved;
				}
			private: // Disallow copies of any kind.
				RegisterPusher(const RegisterPusher&);
				RegisterPusher &operator=(const RegisterPusher&);
			}; // Pusher is only thing than can modify the reg so it is always valid.
			Register &getRegister() const { return *_currReg; }

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			//! Update current MicroSecDelay object in the HWContext.
			class MicroSecDelayPusher {
				HWContext &_context;  // Our context to restore on pop.
				Cosmos::MicroSecDelay *_saved;  // Prior MicroSecDelay
				bool _skipit;
			public:
				MicroSecDelayPusher(HWContext &hwc, Cosmos::MicroSecDelay &delay, bool skip=false): 
					_context(hwc), _saved(hwc._currDelay), _skipit(skip)  {
					if (!_skipit)
                        _context._currDelay = &delay;
				}
				~MicroSecDelayPusher() { // Restore saved delay.
					if (!_skipit)
						_context._currDelay = _saved; 
				}
			private: // Disallow copies of any kind.
				MicroSecDelayPusher(const MicroSecDelayPusher &);
				MicroSecDelayPusher &operator=(const MicroSecDelayPusher &);
			};

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			/*!@brief MicroSecDelayIsolator allows handling of a stack of MicroSecDelay in the HWContext
			 * @warning: the destructor will NOT wait for the delay being popped: this is to let 
			 *          the user of this class handle the delays as needed (e.g. copy the remaining
			 *           time value to another MicroSecDelay somewhere, ...
			 */
			class MicroSecDelayIsolator {
				HWContext &_context; // keep reference to our context
				Cosmos::MicroSecDelay *_accum; // Accumulated delay from current context.
				Cosmos::MicroSecDelay _saved;  // Saved delay from current context.
			public:
				MicroSecDelayIsolator(HWContext &hwc, Cosmos::MicroSecDelay *acc=0): 
					_context(hwc), _accum(acc), _saved(hwc._usDelay) {
					_context._usDelay.clear();
				}
				~MicroSecDelayIsolator() { // Restore saved delay.
					if (_accum) *_accum |= _context._usDelay;
					_context._usDelay = _saved; 
				}
			private: // Disallow copies of any kind.
				MicroSecDelayIsolator(const MicroSecDelayIsolator &);
				MicroSecDelayIsolator &operator=(const MicroSecDelayIsolator &);
			};
			Cosmos::MicroSecDelay &usDelay() { return *_currDelay; }
			//! Push current delay into the ThreadInfo delay.
			void updateGlobalDelay();

			//-----------------------------------------------------------------------------
			//-----------------------------------------------------------------------------
			//! Update current COut std::ostream to be used with this HWContext.
			class StdCOutPusher {
				HWContext &_context; // keep reference to our context
				std::ostream *_saved; // Prior ostream.
			public:
				StdCOutPusher(HWContext &hwc, std::ostream &str): 
					_context(hwc), _saved(hwc._currCOut) {
					_context._currCOut = &str;
				}
				~StdCOutPusher() { // Restore saved ostream.
					_context._currCOut = _saved;
				}
			private: // Disallow copies of any kind.
				StdCOutPusher(const StdCOutPusher&);
				StdCOutPusher &operator=(const StdCOutPusher&);
			};
			std::ostream &getCOut() { return *_currCOut; }

			//-----------------------------------------------------------------------------
			// @{
			/*! @brief Simple managedObject storage object for HWContext and parent context's.  
			 *
			 *   Used to store Data in the HWContext per InstrConfig object basis.
			 *   Any data a InstrConfig needs to store in the given context must be 
			 *   stored in a subclass derived from this object.  The InstrConfig 
			 *   objects are common across threads / usages.  Only the HWContext is
			 *   unique, and therefore the only place to store data across calls.
			 */
			class Memory {
				mutable Cosmos::AtomicCounter _refCount;
				std::string _name; // Non-const to allow possible renaming.
			protected: // Only creatable by subclassing objects.
				Memory(const std::string &n=""): _name(n) { }
				virtual ~Memory() { } // Only deletable by destroy method.
				void setName(std::string const &name) { _name = name; }
			public:
				//! Managed object interface.
				void incRefCount() const { _refCount.inc(); }
				signed int getRefCount() const { return _refCount.get(); }
				virtual void destroy()   { if (_refCount.dec()) delete this; }
				const std::string &getName() const { return _name; }
			private: // Disallow copies of any kind.
				Memory(const Memory&);
				Memory &operator=(const Memory&);
			};
			//-----------------------------------------------------------------------------			
			//! InstrumentConfig specific Context memory.
			void setContextMemory(const void *idx, Memory *mem) {
				_objMap.insert(idx,mem); }
			Memory *getContextMemory(const void *idx) {
				return _objMap.find(idx); }
			void removeContextMemory(const void *idx) {
				_objMap.insert(idx,0); } // De-reference prior storage.

			//-----------------------------------------------------------------------------			
			//! String Named Context memory.
			void setNamedMemory(const std::string &idx, Memory *mem) {
				_nameMap.insert(idx,mem); }
			Memory *getNamedMemory(const std::string &idx) {
				return _nameMap.find(idx); }
			void removeNamedMemory(const std::string &idx) {
				_nameMap.insert(idx,0); } // De-reference prior storage.
			// @}
			//-----------------------------------------------------------------------------
		private:
			const unsigned int    _uid;
			Cosmos::MicroSecDelay _usDelay;
			Cosmos::MicroSecDelay *_currDelay;
			Resource _localRsrc; // Used at Resource force points.
			HwAccess _hwAccess;	// Default hwAccess object.
			Register *_currReg; // Points to _hwAccess initially.
			// Curr Rsrc/Reg are initialized to the nullRsrc / nullRegister.
			//  They are always valid objects, but could reference the bit-bucket.
			const Resource *_currRsrc;

			// Assigned COut ostream output interface to be used with this HWContext.
			// Usage simplifies output handling in threaded drivers. 
			std::ostream *_currCOut; // Defaults to Cosmos::ThreadedCOut().cout;

			typedef Cosmos::ManagedObjectMap<const void*, Memory> ObjMemMap;
			ObjMemMap _objMap;
			typedef Cosmos::ManagedObjectMap<std::string, Memory> NamedMemMap;
			NamedMemMap _nameMap;

			// Disallow copies of any type.
			HWContext(const HWContext&);
			HWContext &operator=(const HWContext&);
		};
	}
}
//! @}
