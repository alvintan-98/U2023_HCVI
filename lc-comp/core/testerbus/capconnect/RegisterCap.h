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
 *  CAP drivers for:
 *    TesterBus.Register
 *    TesterBus.Register.DmaScatter
 *    TesterBus.Register.DmaAccess
 *
*/
#include "testerbus/hwaccess/Register.h"
#include "testerbus/xdb/RegTypes.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace TesterBus { namespace Cap {

			//-----------------------------------------------------------------------
			// HwStatusItem driver
			class HwStatItemCap : public Cosmos::CapDriver {
				Core::HwStatus::ItemPtr _item;
				~HwStatItemCap(); // Only deleted by base-class definition.

				HwStatItemCap(Core::HwStatus::ItemPtr);
				//----------------------------------------------------

				void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getType (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getState(const Cosmos::Token&, bool&, Cosmos::CapContext&);

			public:	
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					HwStatItemCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static HwStatItemCap *find(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Core::HwStatus::ItemPtr);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

				Core::HwStatus::ItemPtr getItem() { return _item; }

			private: // Disallow copies of any kind.
				HwStatItemCap(const HwStatItemCap&);
				HwStatItemCap &operator=(const HwStatItemCap&);
			};

			//-----------------------------------------------------------------------
			// Register driver, used to directly access the HW.
			class RegBase : public Cosmos::CapDriver {
				HwStatus::Condition _waitCond; // Default is IsSet.
				double _waitTimeout; // Default is 100ms.
				std::vector<HwStatus::Event> _iStatTbl;

			protected:
				unsigned int _currFunc;
				virtual Core::Register &getReg() =0;

				RegBase(Cosmos::CapFactory&);
				virtual ~RegBase();

				void setBus(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setRsrc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setFunc(const Cosmos::Token&, int,  Cosmos::CapContext&, bool);
				void setFunc(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

				void getBusName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				// Lookup of functions.
				void getFuncs(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);
				void getFuncs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				// Reverse function access.
				void getFunc(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getFunc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				// RegXdbInfo access based on function select
				const Cosmos::CapRoute::Node *getXdb(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				void wrRegI (const Cosmos::Token&, int,            Cosmos::CapContext&, bool);
				void wrRegLL(const Cosmos::Token&, Cosmos::long64, Cosmos::CapContext&, bool);
				void wrArrI (const Cosmos::Token&, const Cosmos::ConstArrayOfInt&,  int,int, Cosmos::CapContext&, bool);
				void wrArrLL(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int,int, Cosmos::CapContext&, bool);

				void dmaScat(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int,int, Cosmos::CapContext&, bool);
				void dmaScat(const Cosmos::Token&, Cosmos::CapContext &scatBuf, Cosmos::CapContext&);

				//  Get a tag Dly and add it to the context Delay object.
				//   Along any HwStatus we are referencing. HwState is cleared upon selection.
				void tagDelay(const Cosmos::Token&, double, Cosmos::CapContext&, bool);

				// Hwdelay mechanism: 
				//  Add a HwStatusItem to be wait on in next TagDly.
				void setCond (const Cosmos::Token&, bool,  Cosmos::CapContext&, bool);
				void setTout (const Cosmos::Token&, double,  Cosmos::CapContext&, bool);
				void addHwState(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void addHwState(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

			private: // Disallow copies of any kind.
				RegBase(const RegBase&);
				RegBase &operator=(const RegBase&);
			};

			//-----------------------------------------------------------------------
			// Register Cap driver, accesses the Hw 
			class RegisterCap : public RegBase {

				Core::HwAccess _regIf;
				
				Core::Register &getReg() { return _regIf; }

				~RegisterCap(); // Only deleted by base-class definition.

				RegisterCap();
				//----------------------------------------------------

				void rdRegI (const Cosmos::Token&, int&,            Cosmos::CapContext&);
				void rdRegLL(const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
				void rdArrI (const Cosmos::Token&, Cosmos::ArrayOfInt&,      int,int, Cosmos::CapContext&);
				void rdArrLL(const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int,int, Cosmos::CapContext&);

				void wrBlkI (const Cosmos::Token&, const Cosmos::ConstArrayOfInt&,  int,int, Cosmos::CapContext&, bool);
				void rdBlkI (const Cosmos::Token&, Cosmos::ArrayOfInt&,  int,int, Cosmos::CapContext&);

				const Cosmos::CapRoute::Node *getScat(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory();
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RegisterCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RegisterCap(const RegisterCap&);
				RegisterCap &operator=(const RegisterCap&);
			};

			//-----------------------------------------------------------------------
			// ScatterBuffer driver, used to accumulate register writes into a DMA'able buffer.
			class ScatterBufCap : public RegBase {

				Core::DmaScatterBuffer _scatBuf;

				Core::Register &getReg() { return _scatBuf; }

				~ScatterBufCap(); // Only deleted by base-class definition.

				ScatterBufCap(Core::Register&);
				//----------------------------------------------------

				void rawTbl(const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int,int, Cosmos::CapContext&);

				const Core::DmaScatterBuffer &refBuf() const { return _scatBuf; }

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory();
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					ScatterBufCap *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Core::DmaScatterBuffer *find(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Core::Register&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};
			
			private: // Disallow copies of any kind.
				ScatterBufCap(const ScatterBufCap&);
				ScatterBufCap &operator=(const ScatterBufCap&);
			};

			//-----------------------------------------------------------------------
			// RegisterBus driver
			class RegBusCap : public Cosmos::CapDriver {
				Core::RegisterBus &_busRef;
				std::string _statItemName;
				~RegBusCap(); // Only deleted by base-class definition.

				RegBusCap(Core::RegisterBus &bus);
				//----------------------------------------------------

				Core::RegisterBus &getBus() const { return _busRef; }

				void getBusId  (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getBusName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				// GetArea access to the various objects.
				void getStatusItems(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void selectStatItem(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				const Cosmos::CapRoute::Node *getStatus(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				// Assigned Rsrc Id references.
				void getBaseRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getBaseRItem(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void getRsrcId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getRsrcId(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RegBusCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static Core::RegisterBus *find(Cosmos::CapContext&);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, Core::RegisterBus&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RegBusCap(const RegBusCap&);
				RegBusCap &operator=(const RegBusCap&);
			};

			//-----------------------------------------------------------------------
			// RegisterInfo XDB database info driver
			class RegXdbInfoCap : public Cosmos::CapDriver {
				unsigned int _cntrl; // For RWBitControl access.
				const XDB::RegisterInfo  *_info; // Currently select item.
				~RegXdbInfoCap(); // Only deleted by base-class definition.

				RegXdbInfoCap(const XDB::RegisterInfo &i=XDB::RegisterInfo::nullReg());

				//----------------------------------------------------
				// Navigation items: gets look at full RegisterBus for context selected FirstResourceItem.
				void setFunc (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void setFunc (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void getFuncs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getFuncs(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);

				//----------------------------------------------------
				void getPath (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getFunc (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getFunc (const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getMask (const Cosmos::Token&, int&, Cosmos::CapContext&);

				// Resource based: returns resources (offset for current register Bus).
				void hasRsrcs(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getRsrcs(const Cosmos::Token&, Cosmos::ArrayOfInt&,    int,int, Cosmos::CapContext&);
				void getRsrcs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

				// RWBitControl: Name, Type, ControlBits, ControlledMask
				void hasRWCtl(const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getACtrl(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getAMask(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void setCntrl(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void getEffct(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getCType(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getCMask(const Cosmos::Token&, int&, Cosmos::CapContext&);

				// HydControl: Pointer Func#/Name, AddrMask, XdbInfo.
				void isHydr  (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void getHFunc(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getHFunc(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void getHMask(const Cosmos::Token&, int&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getHXdb(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

				Core::RegisterBus &getBus(Cosmos::CapContext &cxt) const;

			public:	
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					RegXdbInfoCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const XDB::RegisterInfo&);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				RegXdbInfoCap(const RegXdbInfoCap&);
				RegXdbInfoCap &operator=(const RegXdbInfoCap&);
			};
			//-----------------------------------------------------------------------
		}}
	}
}
