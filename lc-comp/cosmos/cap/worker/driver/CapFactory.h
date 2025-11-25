/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Cosmos::CapFactory
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwFactory implementation.
*/

#pragma once

#include "cosmlib/token/TokenTree.h"
#include "CallBack.h"
#include "DriverDesc.h"

namespace LTXC
{
	namespace Cosmos {

		class CapFactory {
			mutable AtomicCounter _refCount;

		protected:				// Only creatable by subClass implementers.
			CapFactory(const std::string &name, bool dbgLog=true);
			virtual ~CapFactory(); // Only deletable by destroy method.

			const std::string _name;
			const Token _nToken;

			//---------------------------------------------------------------------
			typedef TokenTree<CapImpl::CallBack> CallTree;
			// Token registration methods which must be implemented by sub-class objects.
			//  These are used by the baseClass for calltree management and 
			//   should not be called by subclasses.
			virtual void _add(const Token &area, const Token &token, CapImpl::CallBack *cb);
			virtual void _remove(const Token &token);
			virtual void _cleanUp();

			//---------------------------------------------------------------------
			// Token registration methods implemented in baseClass used for access
			//  to the CallTree.  Usable by any subClass object.
			CapImpl::CallBack *_getCB(const Token &area) const;
			const CallTree *_getCTree(const Token &area) const;
			void _addCB(const Token &area, const Token &token, CapImpl::CallBack *cb);

			//---------------------------------------------------------------------
			// Ita Token registration methods, to be called by sub-class factories 
			//  during instanciation.  Order of registration defines documentation
			//  order of the callbacks.
			void add  (CapImpl::CallBack *cb);
			void add  (const Token &area, CapImpl::CallBack *cb);
			void docNote(const std::string&); // Documentation note.

			void alias(const Token &newToken, const CapImpl::CallbackToken &token);
			void alias(const Token &newArea, const Token &area);
			void alias(const Token &newArea, const Token &area, const CapImpl::CallbackToken &token);
			void alias(const Token &newArea, const Token &newToken,
					   const Token &area,    const CapImpl::CallbackToken &token);

			const CapRoute::Node *getRouteNode(const Token &area, CapContext&);

			//---------------------------------------------------------------------
		public:
			int  getRefCount() const { return _refCount.get(); }
			void incRefCount() const { _refCount.inc(); }
			void destroy()           { if (_refCount.dec()) delete this; }

			//---------------------------------------------------------------------
			// Documentation support:
			//  Set of Callbacks support for this driver, used by Area help
			//   system to see what callbacks do not need to be displayed by it.
			typedef std::set<CapImpl::CallBack*> DriverCBs;
			virtual void getFactoryCBs(DriverCBs &dCbs) const;
			virtual void describe(std::ostream&, CapContext&, DriverCBs *dCbs=0) const;
			virtual const CapImpl::DriverDesc &getDescription() const = 0;

			//---------------------------------------------------------------------
			virtual CapImpl::CallBack *findCB(const Token &token);

			const std::string &getName() const { return _name; }
			const Token  &getNameToken() const { return _nToken; }

			//---------------------------------------------------------------------
			//  Method needed by CapFactoryCapability, where 
			//   callbacks operate on the CapFactory singleton.
			//virtual CapFactory *factoryTokenHandler(CapContext&, CapImpl::CallBack*) = 0;
			//---------------------------------------------------------------------
			//  Method needed by CapDriverCapability, where 
			//   callbacks operate on the CapDriver which is created for each usage context (CapContext)
			//virtual CapDriver  *driverTokenHandler(CapContext&, CapImpl::CallBack*) = 0;
			//---------------------------------------------------------------------
			//--------------------------------------------------------------------------
			virtual bool updateDependencies() { return false; }  // Obsolete, only for ITA area.
			//--------------------------------------------------------------------------
			// Factory required methods, 
			//  DoInit  is called once per process startup for all registered factories.
			//   The factory should do any one-time sw initialization needed.
			//   Reset should be defered to doReset, as this is always called following doInit.
			virtual void doInit(CapContext&) =0;
			//--------------------------------------------------------------------------
			//  DoReset is called at TestProgram unload and any time the testProgram is reset
			//   (such as opTool reset button pressed).
			virtual void doReset(CapContext&) =0;
			//--------------------------------------------------------------------------
			// Initialization / debug support:
			//  Using the registered factories, do the DependencyUpdate, Init, and Reset,
			//   at a common position in the system software.
			typedef std::set<CapFactory*> Factories;
			static const Factories &getRegisteredFactories();

			//-----------------------------------------------------------------------------------------
			//-----------------------------------------------------------------------------------------
			// Direct access methods.  NEVER called from CAP.  These are NOT virtual and
			//  do no Context processing.  They simply lookup the token and make the specified call.  
			//-----------------------------------------------------------------------------------------
			// The callBack invoke method.
			void invoke(const Token&, CapContext&);
			//-----------------------------------------------------------------------------------------
			void setArea(const Token&, CapContext &value, CapContext&);
			const CapRoute::Node *getArea(const Token&, CapContext &value, CapContext&);
			//-----------------------------------------------------------------------------------------
			void setI (const Token&,     int, CapContext&);
			void setLL(const Token&,  long64, CapContext&);
			void setD (const Token&,  double, CapContext&);
			void setB (const Token&,    bool, CapContext&);
			void setO (const Token&, unsigned char, CapContext&);
			void setS (const Token&, const std::string&, CapContext&);
			void setBA(const Token&, const ConstBitArray&, CapContext&);
			void setIarray (const Token&, const ConstArrayOfInt     &, int idx, int len, CapContext&);
			void setLLarray(const Token&, const ConstArrayOfLongLong&, int idx, int len, CapContext&);
			void setDarray (const Token&, const ConstArrayOfDouble  &, int idx, int len, CapContext&);
			void setBarray (const Token&, const ConstArrayOfBool    &, int idx, int len, CapContext&);
			void setOarray (const Token&, const ConstArrayOfOctet   &, int idx, int len, CapContext&);
			void setSarray (const Token&, const ConstArrayOfString  &, int idx, int len, CapContext&);
			void setBAarray(const Token&, const ConstArrayOfBitArray&, int idx, int len, CapContext&);
			//-----------------------------------------------------------------------------------------
			// The callBack get methods.
			void getI (const Token&,     int&, CapContext&);
			void getLL(const Token&,  long64&, CapContext&);
			void getD (const Token&,  double&, CapContext&);
			void getB (const Token&,    bool&, CapContext&);
			void getO (const Token&, unsigned char&, CapContext&);
			void getS (const Token&,   std::string&, CapContext&);
			void getBA(const Token&, BitArray&, CapContext&);
			void getIarray (const Token&, ArrayOfInt     &, int idx, int len, CapContext&);
			void getLLarray(const Token&, ArrayOfLongLong&, int idx, int len, CapContext&);
			void getDarray (const Token&, ArrayOfDouble  &, int idx, int len, CapContext&);
			void getBarray (const Token&, ArrayOfBool    &, int idx, int len, CapContext&);
			void getOarray (const Token&, ArrayOfOctet   &, int idx, int len, CapContext&);
			void getSarray (const Token&, ArrayOfString  &, int idx, int len, CapContext&);
			void getBAarray(const Token&, ArrayOfBitArray&, int idx, int len, CapContext&);
			//-----------------------------------------------------------------------------------------
			// The callBack validate methods.
			void validateI (const Token&,     int, CapContext&);
			void validateLL(const Token&,  long64, CapContext&);
			void validateD (const Token&,  double, CapContext&);
			void validateB (const Token&,    bool, CapContext&);
			void validateO (const Token&, unsigned char, CapContext&);
			void validateS (const Token&, const std::string&, CapContext&);
			void validateBA(const Token&, const ConstBitArray&, CapContext&);	
			void validateIarray (const Token&, const ConstArrayOfInt     &, int idx, int len, CapContext&);
			void validateLLarray(const Token&, const ConstArrayOfLongLong&, int idx, int len, CapContext&);
			void validateDarray (const Token&, const ConstArrayOfDouble  &, int idx, int len, CapContext&);
			void validateBarray (const Token&, const ConstArrayOfBool    &, int idx, int len, CapContext&);
			void validateOarray (const Token&, const ConstArrayOfOctet   &, int idx, int len, CapContext&);
			void validateSarray (const Token&, const ConstArrayOfString  &, int idx, int len, CapContext&);
			void validateBAarray(const Token&, const ConstArrayOfBitArray&, int idx, int len, CapContext&);
			//-----------------------------------------------------------------------------------------

		private:
			CallTree _cbTree;

			//------------------------------------------------------------------
			// DocOrder is a table used to collect HwCallbacks & notes in
			//  instantiation order, used to create the driver documentation.
			typedef std::set<std::string> CBAliases;
			class DocItem {
				CapImpl::CallBack *_cb;
				std::string _str; // Either a note or the area/token registration name for Hcb.
				CBAliases _aliases;
			public:
				DocItem(const std::string &s, CapImpl::CallBack *cb=0);
				DocItem(const DocItem &r);
				DocItem &operator=(const DocItem&);

				void addAlias(const std::string&);

				bool              isNote() const { return _cb == 0; };
				CapImpl::CallBack    *cb() const { return _cb; };
				const std::string   &str() const { return _str; };
				const CBAliases &aliases() const { return _aliases; };
			};
			typedef std::vector<DocItem> DocOrder;
			typedef std::map<CapImpl::CallBack*,int> CBDocMap;
			DocOrder _docTable;
			CBDocMap _docMap;
			std::string _relativePath(Token parentPath, Token tokenPath) const;
			//------------------------------------------------------------------

		private: // Disallow any copies.
			CapFactory(const CapFactory&);
			CapFactory &operator=(const CapFactory&);
		};

		//-------------------------------------------------------------
		//-------------------------------------------------------------
		// Specialized AreaFactory for Common Area drivers.
		//  These drivers live on the common route-tree,
		//  handling tokens which are available from any area.
		class CommonCapFactory : public CapFactory {
			void _add(const Token &area, const Token &token, CapImpl::CallBack *cb);
			void _remove(const Token &token);
			void doInit(CapContext&) {} // Common area cannot have a init/reset method.
			void doReset(CapContext&) {}
		protected:
			CommonCapFactory(const std::string &name); // Only creatable by subClass implementers.
			virtual ~CommonCapFactory(); // Only deletable by base-class destroy method.

		private: // Disallow any copies.
			CommonCapFactory(const CommonCapFactory&);
			CommonCapFactory &operator=(const CommonCapFactory&);
		};
	}
}
