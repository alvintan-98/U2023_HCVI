#ifndef _CORE_TESTERBUS_CAP_INSTRUMENT_H_
#define _CORE_TESTERBUS_CAP_INSTRUMENT_H_
/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  CAP drivers for:
 *    TesterBus.InstrumentConfig
 *    TesterBus.InstrumentType
 *    TesterBus.InstrumentInfo
 *    TesterBus.InstrumentId
 *
*/
#include "testerbus/instrument/InstrumentBase.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus { namespace Cap {

			//-----------------------------------------------------------------------
			// InstrConfig Cap driver
			class InstrConfigCap : public Cosmos::CapDriver {
				InstrumentConfig &_config;
				int         _isel; // Selects for gets, auto reset to 0 after get.
				std::string _ssel;

				//----------------------------------------------------
				//  Get object 
				const Cosmos::CapRoute::Node *getInstId(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getIInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getTInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// Returns Resource representing our ConfigSpace Item
				const Cosmos::CapRoute::Node *getRsrc  (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void getSlotId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getItemId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getTypeId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getBaseRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void getName    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getVRev    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getUniqId  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getIndxName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getInstName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSlotLbls(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void getAtt  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void listAtts(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			protected:
				virtual ~InstrConfigCap(); // Only deletable by baseClass destroy method.

				//  Selection methods, registered where needed. resets to invalid after each get.
				void setSelect(const Cosmos::Token&, int,                Cosmos::CapContext&, bool);
				void setSelect(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				class Indexer { // Auto resets the isel, ssel fields after usage.
					InstrConfigCap &_par;
				public:
					Indexer(InstrConfigCap&);
					~Indexer();
					bool              isInt() const;
					int                iVal() const;
					const std::string &sVal() const;
				private:
					Indexer(const Indexer&);
					Indexer &operator=(const Indexer&);
				};

				// For nesting, the InstrConfigCap stuffs itself into
				//  context with respect to it's parent InstrConfigFac.
				InstrConfigCap(InstrumentConfig&, Cosmos::CapContext&, InstrConfigCap *ic=0);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrConfigCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static InstrConfigCap *find(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Core::InstrumentConfig&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

				// Our subclass factories need to get the object.
				InstrumentConfig &getObj() { return _config; }

			private: // Disallow copies of any kind.
				InstrConfigCap(const InstrConfigCap&);
				InstrConfigCap &operator=(const InstrConfigCap&);
			};

			//-----------------------------------------------------------------------
			// InstrTypeInfo Cap driver.
			class InstrTypeCap : public Cosmos::CapDriver {
				const Core::InstrumentTypeInfo &_tInfo;
				~InstrTypeCap(); // Only deletable by baseClass destroy method.

				InstrTypeCap(const Core::InstrumentTypeInfo&);
				//----------------------------------------------------

				void getTypeId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getTypeName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getClassNam(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getFacName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getInstallD(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				void doDisplay (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getDisplay(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

				// Returns Resource of the Type.
				const Cosmos::CapRoute::Node *getRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrTypeCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::InstrumentTypeInfo&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrTypeCap(const InstrTypeCap&);
				InstrTypeCap &operator=(const InstrTypeCap&);
			};

			//-----------------------------------------------------------------------
			// InstrumentInfo Cap driver.
			class InstrInfoCap : public Cosmos::CapDriver {
				const Core::InstrumentInfo &_iInfo;
				~InstrInfoCap(); // Only deletable by baseClass destroy method.

				InstrInfoCap(const Core::InstrumentInfo&);
				//----------------------------------------------------

				const Cosmos::CapRoute::Node *getInstr (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getInstId(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getTInfo (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				// Returns Resource of the instrument.
				const Cosmos::CapRoute::Node *getRsrc  (const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void getTypeId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getItemId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getSlotId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getBaseRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&);

				void getName    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getVRev    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getUniqId  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getIndxName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrInfoCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::InstrumentInfo&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrInfoCap(const InstrInfoCap&);
				InstrInfoCap &operator=(const InstrInfoCap&);
			};

			//-----------------------------------------------------------------------
			// InstrumentId Cap driver.
			class InstrIdCap : public Cosmos::CapDriver {
				const Core::InstrumentId &_iId;
				~InstrIdCap(); // Only deletable by baseClass destroy method.

				InstrIdCap(const Core::InstrumentId&);
				//----------------------------------------------------

				void getName    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getFullName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getFullVRev(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getVenName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPartName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getVar     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getRev     (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getPartNum (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSerNum  (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getSwDvrNm (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getComment (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					InstrIdCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const Core::InstrumentId&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				InstrIdCap(const InstrIdCap&);
				InstrIdCap &operator=(const InstrIdCap&);
			};

			//-----------------------------------------------------------------------
		}}
	}
}
#endif //_CORE_TESTERBUS_CAP_INSTRUMENT_H_
