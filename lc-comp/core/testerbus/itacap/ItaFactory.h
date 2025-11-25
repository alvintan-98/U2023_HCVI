#ifndef _CORE_ITAFACTORY_H_
#define _CORE_ITAFACTORY_H_
/*************************************************************************\    
* (c) Copyright 2011-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Core::ItaFactory
*/
/*
Acknowledgments: Derived from the XTOS ITA::HwFactory implementation.
*/
#include "cap/worker/driver/DriverDesc.h"
#include "ItaCallBack.h"

namespace LTXC
{
	namespace Core {
		class InstrumentTypeInfo;

		class ItaFactory {
			mutable Cosmos::AtomicCounter _refCount;

		protected:				// Only creatable by subClass implementers.
			ItaFactory(const std::string &areaName, InstrumentTypeInfo&, bool dbgLog=true);
			virtual ~ItaFactory(); // Only deletable by destroy method.

			const InstrumentTypeInfo &_tInfo; // InstrumentType we represent
			const std::string _name; // areaName[InstrFactory]
			const std::string _aName;
			const Cosmos::Token _nToken;

			//---------------------------------------------------------------------
			TesterBus::ItaCallBack *_getCB(const Cosmos::Token &area) const;
			// Token registration methods implemented in baseClass used for access
			//  to the CallTree.  Usable by any subClass object.
			typedef Cosmos::TokenTree<TesterBus::ItaCallBack> CallTree;
			const CallTree *_getCTree(const Cosmos::Token &area) const;
			void _addCB(const Cosmos::Token &area, const Cosmos::Token &token, TesterBus::ItaCallBack *cb);

			//---------------------------------------------------------------------
			// Ita Token registration methods, to be called by sub-class factories 
			//  during instanciation.  Order of registration defines documentation
			//  order of the callbacks.
			void add  (TesterBus::ItaCallBack *cb);
			void add  (const Cosmos::Token &area, TesterBus::ItaCallBack *cb);
			void docNote(const std::string&); // Documentation note.

			void alias(const Cosmos::Token &newToken, const Cosmos::CapImpl::CallbackToken &token);
			void alias(const Cosmos::Token &newArea, const Cosmos::Token &area);
			void alias(const Cosmos::Token &newArea, const Cosmos::Token &area, const Cosmos::CapImpl::CallbackToken &token);
			void alias(const Cosmos::Token &newArea, const Cosmos::Token &newToken,
					   const Cosmos::Token &area,    const Cosmos::CapImpl::CallbackToken &token);

			const Cosmos::CapRoute::Node *getRouteNode(const Cosmos::Token &area, ItaContext&);

			//---------------------------------------------------------------------
		public:
			int  getRefCount() const { return _refCount.get(); }
			void incRefCount() const { _refCount.inc(); }
			void destroy()           { if (_refCount.dec()) delete this; }

			//---------------------------------------------------------------------
			// Documentation support:
			//  Set of Callbacks support for this driver, used by Area help
			//   system to see what callbacks do not need to be displayed by it.
			typedef std::set<TesterBus::ItaCallBack*> DriverCBs;
			virtual void getFactoryCBs(DriverCBs &dCbs) const;
			virtual void describe(std::ostream&, ItaContext&, DriverCBs *dCbs=0) const;
			virtual const Cosmos::CapImpl::DriverDesc &getDescription() const = 0;

			//---------------------------------------------------------------------
			virtual TesterBus::ItaCallBack *findCB(const Cosmos::Token &token);

			const std::string        &getName() const { return _name; }
			const std::string    &getAreaName() const { return _aName; }
			const Cosmos::Token &getNameToken() const { return _nToken; }
			const InstrumentTypeInfo &getInstrTypeInfo() const { return _tInfo; }

			//---------------------------------------------------------------------
			//  Method needed by ItaFactoryCapability, where 
			//   callbacks operate on the ItaFactory singleton.
			//virtual ItaFactory *factoryTokenHandler(ItaContext&, TesterBus::ItaCallBack*) = 0;
			//---------------------------------------------------------------------
			//  Method needed by ItaDriverCapability, where 
			//   callbacks operate on the ItaDriver which is created for each usage context (ItaContext)
			//virtual ItaDriver  *driverTokenHandler(ItaContext&, TesterBus::ItaCallBack*) = 0;
			//---------------------------------------------------------------------
			//--------------------------------------------------------------------------
			// Factory required methods, 
			//  updateDependencies, call once after all factories are instanciated.
			//    Any factory having a dependency on an other factory is intended to use this
			//    method to update it's dependencies. If the needed factories are not available
			//    when called, the factory can make other arrangements or issue an exception.
			virtual void updateDependencies() {};
			//--------------------------------------------------------------------------
			//  DoInit  is called once per process startup for all registered factories.
			//   The factory should do any one-time sw initialization needed.
			//   Reset should be defered to doReset, as this is always called following doInit.
			virtual void doInit(ItaContext&) =0;
			//--------------------------------------------------------------------------
			//  DoReset (fast=False) is called after doInit, at TestProgram unload, and 
			//   any time the testProgram is reset (such as opTool abort button pressed).
			virtual void doReset(ItaContext&) =0;
			//--------------------------------------------------------------------------
			// Initialization / debug support:
			//  Using the registered factories, do the DependencyUpdate, Init, and Reset,
			//   at a common position in the system software.
			typedef std::set<ItaFactory*> Factories;
			static const Factories &getRegisteredFactories();

			//-----------------------------------------------------------------------------------------
			//-----------------------------------------------------------------------------------------
			// Direct access methods.  NEVER called from CAP.  These are NOT virtual and
			//  do no Context processing.  They simply lookup the token and make the specified call.  
			//-----------------------------------------------------------------------------------------
			// The callBack invoke method.
			void invoke(const Cosmos::Token&, ItaContext&);
			//-----------------------------------------------------------------------------------------
			void setArea(const Cosmos::Token&, ItaContext &value, ItaContext&);
			const Cosmos::CapRoute::Node *getArea(const Cosmos::Token&, ItaContext &value, ItaContext&);
			//-----------------------------------------------------------------------------------------
			void setI (const Cosmos::Token&,     int, ItaContext&);
			void setLL(const Cosmos::Token&, Cosmos::long64, ItaContext&);
			void setD (const Cosmos::Token&,  double, ItaContext&);
			void setB (const Cosmos::Token&,    bool, ItaContext&);
			void setO (const Cosmos::Token&, unsigned char, ItaContext&);
			void setS (const Cosmos::Token&, const std::string&, ItaContext&);
			void setBA(const Cosmos::Token&, const Cosmos::ConstBitArray&, ItaContext&);
			void setIarray (const Cosmos::Token&, const Cosmos::ConstArrayOfInt     &, int idx, int len, ItaContext&);
			void setLLarray(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int idx, int len, ItaContext&);
			void setDarray (const Cosmos::Token&, const Cosmos::ConstArrayOfDouble  &, int idx, int len, ItaContext&);
			void setBarray (const Cosmos::Token&, const Cosmos::ConstArrayOfBool    &, int idx, int len, ItaContext&);
			void setOarray (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet   &, int idx, int len, ItaContext&);
			void setSarray (const Cosmos::Token&, const Cosmos::ConstArrayOfString  &, int idx, int len, ItaContext&);
			void setBAarray(const Cosmos::Token&, const Cosmos::ConstArrayOfBitArray&, int idx, int len, ItaContext&);
			//-----------------------------------------------------------------------------------------
			// The callBack get methods.
			void getI (const Cosmos::Token&,     int&, ItaContext&);
			void getLL(const Cosmos::Token&, Cosmos::long64&, ItaContext&);
			void getD (const Cosmos::Token&,  double&, ItaContext&);
			void getB (const Cosmos::Token&,    bool&, ItaContext&);
			void getO (const Cosmos::Token&, unsigned char&, ItaContext&);
			void getS (const Cosmos::Token&,   std::string&, ItaContext&);
			void getBA(const Cosmos::Token&, Cosmos::BitArray&, ItaContext&);
			void getIarray (const Cosmos::Token&, Cosmos::ArrayOfInt     &, int idx, int len, ItaContext&);
			void getLLarray(const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int idx, int len, ItaContext&);
			void getDarray (const Cosmos::Token&, Cosmos::ArrayOfDouble  &, int idx, int len, ItaContext&);
			void getBarray (const Cosmos::Token&, Cosmos::ArrayOfBool    &, int idx, int len, ItaContext&);
			void getOarray (const Cosmos::Token&, Cosmos::ArrayOfOctet   &, int idx, int len, ItaContext&);
			void getSarray (const Cosmos::Token&, Cosmos::ArrayOfString  &, int idx, int len, ItaContext&);
			void getBAarray(const Cosmos::Token&, Cosmos::ArrayOfBitArray&, int idx, int len, ItaContext&);
			//-----------------------------------------------------------------------------------------
			// The callBack validate methods.
			void validateI (const Cosmos::Token&,     int, ItaContext&);
			void validateLL(const Cosmos::Token&, Cosmos::long64, ItaContext&);
			void validateD (const Cosmos::Token&,  double, ItaContext&);
			void validateB (const Cosmos::Token&,    bool, ItaContext&);
			void validateO (const Cosmos::Token&, unsigned char, ItaContext&);
			void validateS (const Cosmos::Token&, const std::string&, ItaContext&);
			void validateBA(const Cosmos::Token&, const Cosmos::ConstBitArray&, ItaContext&);	
			void validateIarray (const Cosmos::Token&, const Cosmos::ConstArrayOfInt     &, int idx, int len, ItaContext&);
			void validateLLarray(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int idx, int len, ItaContext&);
			void validateDarray (const Cosmos::Token&, const Cosmos::ConstArrayOfDouble  &, int idx, int len, ItaContext&);
			void validateBarray (const Cosmos::Token&, const Cosmos::ConstArrayOfBool    &, int idx, int len, ItaContext&);
			void validateOarray (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet   &, int idx, int len, ItaContext&);
			void validateSarray (const Cosmos::Token&, const Cosmos::ConstArrayOfString  &, int idx, int len, ItaContext&);
			void validateBAarray(const Cosmos::Token&, const Cosmos::ConstArrayOfBitArray&, int idx, int len, ItaContext&);
			//-----------------------------------------------------------------------------------------

		private:
			CallTree _cbTree;

			//------------------------------------------------------------------
			// DocOrder is a table used to collect HwCallbacks & notes in
			//  instantiation order, used to create the driver documentation.
			typedef std::set<std::string> CBAliases;
			class DocItem {
				TesterBus::ItaCallBack *_cb;
				std::string _str; // Either a note or the area/token registration name for Hcb.
				CBAliases _aliases;
			public:
				DocItem(const std::string &s, TesterBus::ItaCallBack *cb=0);
				DocItem(const DocItem &r);
				DocItem &operator=(const DocItem&);

				void addAlias(const std::string&);

				bool              isNote() const { return _cb == 0; };
				TesterBus::ItaCallBack    *cb() const { return _cb; };
				const std::string   &str() const { return _str; };
				const CBAliases &aliases() const { return _aliases; };
			};
			typedef std::vector<DocItem> DocOrder;
			typedef std::map<TesterBus::ItaCallBack*,int> CBDocMap;
			DocOrder _docTable;
			CBDocMap _docMap;
			std::string _relativePath(Cosmos::Token parentPath, Cosmos::Token tokenPath) const;
			//------------------------------------------------------------------

		private: // Disallow any copies.
			ItaFactory(const ItaFactory&);
			ItaFactory &operator=(const ItaFactory&);
		};
	}
}
#endif //_CORE_ITAFACTORY_H_
