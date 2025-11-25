/*************************************************************************\
* (c) Copyright 2020-2020 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
// This file contains a Cap Introspection interface into the Unison-IDriver area.
// There are 3 primary CapDrivers
//    CAP.IDriver      = Access to the UTL_DRIVER_MANAGER and UTL_DRIVER objects.
//    CAP.IDriver.PM   = Access to the UTL_PROPERTY_MANAGER object
//    CAP.IDriver.Prop = Access to the UTL_PROPERTY         object
//    
//  These all self document themselves using the CAP.help("") interface
//   which describes the available tokens and data-types supported.
//
//   The goal for the interface is to allow utlrt interogation to see the the available drivers 
//   and associated properties.   This is usefull when adding a new instrument to see all the 
//   driver-properties that many need to be supported.
//   ** REM to interogate the system in both normal and Diag mode, since DiagMode loads 
//      the Diag drivers and most drivers convert to diag mode: UTL_DRIVER - DriverType.
//    
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"

#include "dev/UTLDriver.h"
#include "dev/UTLPropertyManager.h"

#include <sstream>

using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {
	//------------------------------------------------------------------------------------------------------
	class UTLDriverCmds : public Cosmos::CapDriver {

		UTL_DRIVER *_driver;
		int _select;

		UTLDriverCmds(UTL_DRIVER*);
		~UTLDriverCmds() {}; // Only deletable by base-class destroy method.

		void selectDriver(const Cosmos::Token&, const std::string &, Cosmos::CapContext&, bool);
		void selectDriver(const Cosmos::Token&, int, Cosmos::CapContext&, bool);

		void getName       (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getId         (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);
		void getGenericName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getVersion    (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void isSelfSuffcent(const Cosmos::Token&, bool&, Cosmos::CapContext&);

		const Cosmos::CapRoute::Node *getHwatFlt(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getHwatIns(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getPropMgr(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&);
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void getDriverType (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getDriverType (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getDriverMode (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getDriverMode (const Cosmos::Token&, int&, Cosmos::CapContext&);

		void numProperties (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void numResources  (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void select(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		const Cosmos::CapRoute::Node *getProp(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		void getProperties (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getProperties (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getRDsc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		
	public:
		class Factory : public Cosmos::CapFactory {
			void numDrivers (const Cosmos::Token&, int&, Cosmos::CapContext&);
			void getDrivers (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			void numHwTypes (const Cosmos::Token&, int&, Cosmos::CapContext&);
			void getHwTypes (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			void numPropMgrs(const Cosmos::Token&, int&, Cosmos::CapContext&);

			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const;

		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			Factory      *factoryTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) { return this; }
			UTLDriverCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, UTL_DRIVER*);
		};
		UTLDriverCmds(const UTLDriverCmds&) = delete; // No copies
		UTLDriverCmds &operator=(const UTLDriverCmds&) = delete; // No assignment.
	};

	//------------------------------------------------------------------------------------------------------
	class UTLHWAttrCmds : public Cosmos::CapDriver {

		utl_HWAttr _hwAttr;

		UTLHWAttrCmds(const utl_HWAttr&);
		~UTLHWAttrCmds() {}

		void _doDisp(std::ostream&); // Display info for this Property
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			const Cosmos::CapImpl::DriverDesc &getDescription() const;
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			UTLHWAttrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const utl_HWAttr&);
		};
		UTLHWAttrCmds(const UTLHWAttrCmds&) = delete;  // No copies
		UTLHWAttrCmds &operator=(const UTLHWAttrCmds&) = delete;  // No assignment
	};

	//------------------------------------------------------------------------------------------------------
	class UTLRMngrCmds : public Cosmos::CapDriver {
        UTL_RESOURCE_MANAGER *_rMgr;
        std::string _sIndx; //Index items used for lookup, clear after lookup
        int         _iIndx;  
        int         _iIndx2;  
        enum { IdxAny, RsrcName, RsrcType, HwType} _idxType;

		UTLRMngrCmds();
		~UTLRMngrCmds() {}

        const char *indexName(int);
        void validateIndexType(Cosmos::CapContext&, const Cosmos::Token&, int, int t2=IdxAny);

		void select2(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void getSelect(const Cosmos::Token&, int&,         Cosmos::CapContext&); // Return current select idx.
		void getSelect(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // Returns selection idxType name.

		void setHwType  (const Cosmos::Token&, int, Cosmos::CapContext&, bool);                // Set index to HwType
		void setHwType  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void numHwTypes (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetHardwareTypeNum();
		void getHwType  (const Cosmos::Token&,        bool&, Cosmos::CapContext&); // IsValidHardwareType(hwType#)
		void getHwType  (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetHardwareType(name/rsrc#);
		void getHwType  (const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetHardwareTypeName(hwType#);
		void hwTypeFNam (const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetHardwareTypeFamilyName(hwType#);
		void getHwTypes (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&); // All HwType Names

		void setRsrcType(const Cosmos::Token&, int, Cosmos::CapContext&, bool);                // Set index to RsrcType
		void setRsrcType(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
        void getNumRTyps(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetDescriptorNum();
		void getRsrcType(const Cosmos::Token&,        bool&, Cosmos::CapContext&); // IsValideResourceType(rsrcType#);
		void getRsrcType(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetResourceType(name/rsrc#);
		void getRsrcType(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetResourceTypeName(rsrc#);
		void getRsrcTyps(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&); // GetAllResourceTypeNames
		void isPinless  (const Cosmos::Token&,        bool&, Cosmos::CapContext&); // HasPinlessHwType(rsrcType#,HwType)
		const Cosmos::CapRoute::Node *getRDsc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void setRsrcNum (const Cosmos::Token&, int, Cosmos::CapContext&, bool);                // Set index to RsrcNum
		void setRsrcName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getFrstRsrc(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetFirstResource(rsrcType);
		void getNumRsrcs(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetResourceNum(rsrcType);
		void getRsrcId  (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetResource(name);
		void getInstc   (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetInstance(rsrc#);
		void getAdpInstc(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetInstance(rsrc#);
		void getRsrcName(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetResourceName(rsrc#);
		void getLegRType(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetLegacyRsrcType(rsrc#);
        void supPinType (const Cosmos::Token&,        bool&, Cosmos::CapContext&); // SupportedPinType(rsrc#, pint(s2));
        void getMstrRsrc(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetMasterResource(rsrc#, mstType(s2));
        void getSlavRsrc(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetSlaveResource (rsrc#, slvType(s2));

		void getRsrcNams(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&); // GetAllResourceNames(rtype)
		void getMaxSite (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetMaxSite(rsrcNum#);
		void getSlotChn (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetSlotChannenl(rsrc#)
		void getSlotAChn(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetSlotAndAdapterChannel(rsrc#)
        void getRsrcFIns(const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetResource(rtype, ins);
        void getRsrcFIns(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetResourceName(rtype, ins);

		void getMaxRsrc (const Cosmos::Token&,         int&, Cosmos::CapContext&); // GetMaxResource();

		void _doDisp (std::ostream&); // Display info rsrcManager.
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			const Cosmos::CapImpl::DriverDesc &getDescription() const;
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			UTLRMngrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
		};
		UTLRMngrCmds(const UTLRMngrCmds&) = delete;  // No copies
		UTLRMngrCmds &operator=(const UTLRMngrCmds&) = delete;  // No assignment
	};

	//------------------------------------------------------------------------------------------------------
	class UTLRDescrCmds : public Cosmos::CapDriver {
		const UTL_RESOURCE_DESCRIPTOR *_rDesc;
        std::string _sIdx; //Index items used for lookup, clear after lookup
        int         _iIdx;  
        int         _iIdx2; 

		UTLRDescrCmds(const UTL_RESOURCE_DESCRIPTOR*);
		~UTLRDescrCmds() {}

		void select2(const Cosmos::Token&, int,               Cosmos::CapContext&, bool); // Clears whenever s1 is set.
		void select(const Cosmos::Token&, int,                Cosmos::CapContext&, bool);
		void select(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

		void supPinType(const Cosmos::Token&, bool&, Cosmos::CapContext&); // SupportPinType(rsrc#[s1],ptype[s2]);
		void getRsrcTyp(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetResourceTypeName();
		void getRsrcTyp(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetResourceType();
		void getNumRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetResourceNum();
		void getNPerChn(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetNumResourcesPerChannel();
		void getNChnBrd(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetNumChannelsPerBoard();
		void getFstRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetFirstResource();
		void getChanOfs(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetChannelOffset();
		void getMaxSite(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetMaxSite();
		void getBaselin(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetBaseline();
		void hasPinlHwt(const Cosmos::Token&, bool&, Cosmos::CapContext&); // HasPinlessHardwareType();
		void getIndrTrg(const Cosmos::Token&, bool&, Cosmos::CapContext&); // GetIndirectTriggerFlag();
        void isCompatbl(const Cosmos::Token&, bool&, Cosmos::CapContext&); // IsCompatible(utlrsrcDesc(mgr->getdescr(rsrc#)));
		void notSCName (const Cosmos::Token&, bool&, Cosmos::CapContext&); // NotSlotChannelName();

		void setRsrc   (const Cosmos::Token&, int, Cosmos::CapContext&, bool); // SetResource(rsrc#) converts to instance select.
		void getRsrc   (const Cosmos::Token&, int&, Cosmos::CapContext&); // GetResource(inst# or name [s1]) setRsrc converts to instance select.;
		void setInst   (const Cosmos::Token&, int, Cosmos::CapContext&, bool); // SetInstance(inst#) converts to resource select.
		void getInst   (const Cosmos::Token&, int&, Cosmos::CapContext&); // GetInstance(rsrc#);
		void getRsrcNam(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetResourceName(rsrc#);
		void getInstNam(const Cosmos::Token&, std::string&, Cosmos::CapContext&); // GetInstanceName(rsrc#);
		void getAdpInst(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetAdapterInstance(rsrc#);
		void getLegRTyp(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetLegacyResourceType(rsrc#);
		void getHwType (const Cosmos::Token&, int&, Cosmos::CapContext&); // GetHardwareType(rsrc#);
		void getRsrcSlt(const Cosmos::Token&, int&, Cosmos::CapContext&);  // GetSlotAndChannel(rsrc#), return slot
		void getRsrcChn(const Cosmos::Token&, int&, Cosmos::CapContext&);  // GetSlotAndChannel(rsrc#), return channel
        void getRsrcSC (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetSlotAndChannel(rsrc#) returns [slot,chan]
        void getRsrcSAC(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetSlotAndAdapterChannel(rsrc#) returns [slot,chan]
		void getMstRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetMasterResource(rsrc#);
		void getSlvRsrc(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetSlaveResource(rsrc#,gangOfs#[s2]);
		void getNSlots(const Cosmos::Token&, int&, Cosmos::CapContext&); // GetNumSlots
        void getMstRsrc(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetAllMasterResources
		void getSlvRsrc(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetAllSlaveResources for offs(s2)
		void getSlots(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&); // GetInstalledSlots

		void hasPrfix(const Cosmos::Token&, bool&, Cosmos::CapContext&); // HasPrefix(selectS)
		void getPrfix(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&); // GetPrefixes
		void getSufix(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&); // GetSuffixes

		void _doDisp(std::ostream&); // Display info for this Property
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			const Cosmos::CapImpl::DriverDesc &getDescription() const;
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			UTLRDescrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const UTL_RESOURCE_DESCRIPTOR*);
		};
		UTLRDescrCmds(const UTLRDescrCmds&) = delete;  // No copies
		UTLRDescrCmds &operator=(const UTLRDescrCmds&) = delete;  // No assignment
	};

	//------------------------------------------------------------------------------------------------------
	class UTLPropertyCmds : public Cosmos::CapDriver {

		UTL_PROPERTY *_prop;

		UTLPropertyCmds(UTL_PROPERTY*);
		~UTLPropertyCmds() {}; // Only deletable by base-class destroy method.

		void getName  (const Cosmos::Token&, std::string &, Cosmos::CapContext&);
		void getId    (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getId    (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);

		void _doDisp(std::ostream&); // Display info for this Property
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			const Cosmos::CapImpl::DriverDesc &getDescription() const;
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			UTLPropertyCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, UTL_PROPERTY*);
		};
		UTLPropertyCmds(const UTLPropertyCmds&) = delete;  // No copies
		UTLPropertyCmds &operator=(const UTLPropertyCmds&) = delete;  // No assignment
	};

	//------------------------------------------------------------------------------------------------------
	class UTLPropMngrCmds : public Cosmos::CapDriver {

		UTL_PROPERTY_MANAGER *_pMgr;
		int _isel;

		UTLPropMngrCmds(UTL_PROPERTY_MANAGER*);
		~UTLPropMngrCmds() {}; // Only deletable by base-class destroy method.

		void getName  (const Cosmos::Token&, std::string &, Cosmos::CapContext&);
		void getId    (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getId    (const Cosmos::Token&, Cosmos::long64&, Cosmos::CapContext&);

		void select   (const Cosmos::Token&, int, Cosmos::CapContext&, bool);

		const Cosmos::CapRoute::Node *getProp(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		void getPropName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getPropUnits(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getPropType (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getPCstType (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getPValType (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getPValType (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		// Get number of instrument drivers registered to this PropManager
        void numDrivers(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getDrivers (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getDrvr(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&); // Display info for this PropManager
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			const Cosmos::CapImpl::DriverDesc &getDescription() const;
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			UTLPropMngrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, UTL_PROPERTY_MANAGER*);
		};
		UTLPropMngrCmds(const UTLPropMngrCmds&) = delete;  // No copies
		UTLPropMngrCmds &operator=(const UTLPropMngrCmds&) = delete; // No assignment
	};

	//-------------------------------------------------------------------------------------------------
	// Loadtime Instantiation area:  All items here must be able to instantiate with dependency order.
	const Cosmos::Token _idrvCapPath("IDriver");
	const Cosmos::Token _hwAttrCapPath("IDriver.HWAttr");
	const Cosmos::Token _rDescrCapPath("IDriver.RsrcDescriptor");
	const Cosmos::Token _rMngrCapPath("IDriver.RsrcManager");
	const Cosmos::Token _pMgrCapPath("IDriver.PropManager");
	const Cosmos::Token _propCapPath("IDriver.Property");
	
	Cosmos::CapImpl::DriverDesc _idrvCapDescription("\
IDriver: Provides access to UTL_DRIVER and UTL_DRIVER_MANAGER area.");
	Cosmos::CapImpl::DriverDesc _hwAttrCapDescription("\
IDriver.HWAttr: Provides access to utl_HWAttr area");
	Cosmos::CapImpl::DriverDesc _rMngrCapDescription("\
IDriver.RsrcManager: Provides access to UTL_RESOURCE_MANAGER area");
	Cosmos::CapImpl::DriverDesc _rDescrCapDescription("\
IDriver.RsrcDescriptor: Provides access to UTL_RESOURCE_DESCRIPTOR area");
	Cosmos::CapImpl::DriverDesc _pMgrCapDescription("\
IDriver.PropManager: Provides access to UTL_PROPERTY MANAGER");
	Cosmos::CapImpl::DriverDesc _propCapDescription("\
IDriver.Property: Provides access to UTL_PROPERTY area");

	Cosmos::CapImpl::CallbackToken tIDriver("Driver",     "Selection driver (name/Id)");
	Cosmos::CapImpl::CallbackToken tName   ("Name",       "Item name");
	Cosmos::CapImpl::CallbackToken tId     ("Id",         "Item id");
	Cosmos::CapImpl::CallbackToken tGenName("Generic",    "Generic driver name");
	Cosmos::CapImpl::CallbackToken tVersion("Version",    "Driver version");
	Cosmos::CapImpl::CallbackToken tDrvType("DriverType", "Driver type");
	Cosmos::CapImpl::CallbackToken tDrvMode("DriverMode", "Driver mode");
	Cosmos::CapImpl::CallbackToken tSelfSuf("SelfSufficient", "Driver self sufficient");
	Cosmos::CapImpl::CallbackToken tHwTypeF("HwTypeFilt", "utl_HWAttr Filter");
	Cosmos::CapImpl::CallbackToken tHwTypeI("HwTypeInst", "utl_HWAttr Installed");
	Cosmos::CapImpl::CallbackToken tPropMgr("PropMgr",    "Get driver PropertyManager");
	Cosmos::CapImpl::CallbackToken tProprty("Property",   "Driver Property: GetNum, Set#, GetArea");
	Cosmos::CapImpl::CallbackToken tPUnits ("PropUnits",  "Property Units type");
	Cosmos::CapImpl::CallbackToken tPType  ("PropType",   "Property Type");
	Cosmos::CapImpl::CallbackToken tPCType ("PropCsType", "Property ConstraintType");
	Cosmos::CapImpl::CallbackToken tPVType ("PropValType","Property ValueType");

	Cosmos::CapImpl::CallbackToken tRsrcDsc("RsrcDescr",  "ResourceDescriptor. GetNum, Set#, GetArea");

	Cosmos::CapImpl::CallbackToken tIDrvrs ("IDrivers",    "Num / List of IDrivers");
	Cosmos::CapImpl::CallbackToken tHwTyps ("HwTypes",     "Num / List of HwTypes");
	Cosmos::CapImpl::CallbackToken tRsTyps ("RsrcTypes",   "Num / List of ResourceTypes");
	Cosmos::CapImpl::CallbackToken tPropMgs("PropMgrs",    "Num / List of PropertyManagers");

	Cosmos::CapImpl::CallbackToken tSelect ("Select",      "Selection index.");
	Cosmos::CapImpl::CallbackToken tSelect2("Select2",     "Selection index2.");
	Cosmos::CapImpl::CallbackToken tHwType ("HwType",      "HwType query");
	Cosmos::CapImpl::CallbackToken tPinless("Pinless",     "Pinless query, from rsrcType/hwType");
	Cosmos::CapImpl::CallbackToken tFamName("FamilyName",  "HwType FamilyName query");
	Cosmos::CapImpl::CallbackToken tRsrcTyp("RsrcType",    "RsrcType query");
	Cosmos::CapImpl::CallbackToken tMaxSite("MaxSite",     "MaxSite query, from rsrc#");
	Cosmos::CapImpl::CallbackToken tMaxRsrc("MaxResource", "MaxResource query");
	Cosmos::CapImpl::CallbackToken tLegRTyp("LegRsrcType", "LegacyRsrcType query, from rsrc#");
	Cosmos::CapImpl::CallbackToken tNumRsrc("NumResource", "NumResources query");
	Cosmos::CapImpl::CallbackToken tRscPChn("RsrcPerChan", "NumResourcesPerChannel query");
	Cosmos::CapImpl::CallbackToken tChnPBrd("ChanPerBrd",  "NumChannelsPerBoard query");
	Cosmos::CapImpl::CallbackToken tFstRsrc("FirstResource","FirstResource query");
	Cosmos::CapImpl::CallbackToken tChanOfs("ChannelOffset", "ChannelOffset query");
	Cosmos::CapImpl::CallbackToken tRsrFIns("RsrcFromInstance", "ResourceFromInstance(type#,ins(s2) query");
	Cosmos::CapImpl::CallbackToken tBaselin("Baseline",    "Baseline query");
	Cosmos::CapImpl::CallbackToken tNotSCNm("NotSlotChanName","NotSlotChannelName query");
	Cosmos::CapImpl::CallbackToken tIndTrig("IndirectTrigger","IndirectTrigger query");
	Cosmos::CapImpl::CallbackToken tIsCmpat("IsCompatible","IsCompatible(resourceType#) query");
	Cosmos::CapImpl::CallbackToken tSupPTyp("SupportPinType","SupportPinType(type#(s),ptype#(s2)) query");
	Cosmos::CapImpl::CallbackToken tResourc("Resource",    "Resource(s) query");
	Cosmos::CapImpl::CallbackToken tInstnc ("Instance",    "Instance(s) query, from rsrc#");
	Cosmos::CapImpl::CallbackToken tAdInstc("AdapterInstance", "AdapterInstance(s) query, from rsrc#");
	Cosmos::CapImpl::CallbackToken tSlot   ("Slot",        "GetSlotChannel(rsrc#) query(return slot)");
	Cosmos::CapImpl::CallbackToken tSlots  ("Slots",       "GetInstalledSlots query");
	Cosmos::CapImpl::CallbackToken tChannel("Channel",     "GetSlotChannel(rsrc#) query(return channel)");
	Cosmos::CapImpl::CallbackToken tRsrcSC ("SlotChannel", "GetSlotChannel(rsrc#) query");
	Cosmos::CapImpl::CallbackToken tRsrcSAC("SlotAdapterChannel", "GetSlotAdapterChannel(rsrc#) query");
	Cosmos::CapImpl::CallbackToken tAdptIns("AdapterInstance", "GetAdapterInstance(rsrc#) query");
	Cosmos::CapImpl::CallbackToken tMstRsrc("MasterResource",  "GetMasterResource(rsrc#,s2) query");
	Cosmos::CapImpl::CallbackToken tSlvRsrc("SlaveResource",   "GetSlaveResource(rsrc#,offs(s2)) query");
	Cosmos::CapImpl::CallbackToken tHasPrfx("HasPrefix",   "HasPrefix(s) query");
	Cosmos::CapImpl::CallbackToken tPrefix ("Prefix",      "GetPrefixs query");
	Cosmos::CapImpl::CallbackToken tSuffix ("Suffix",      "GetSuffixs query");
	Cosmos::CapImpl::CallbackToken tDisplay("Display",  "Display known information");

	// After all tokens / paths are defined, trigger the Factories.
	UTLDriverCmds::Factory _idrvCapFac; // Instantiate when library loads.
	UTLHWAttrCmds::Factory _hwAttrCapFac;
	UTLRDescrCmds::Factory _rDescrCapFac;
	UTLRMngrCmds::Factory  _rMngrCapFac;
	UTLPropertyCmds::Factory _propCapFac;
	UTLPropMngrCmds::Factory _pMgrCapFac;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLDriverCmds::Factory::Factory():
	CapFactory(_idrvCapPath.str())
{
	if (this != &_idrvCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.
	Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tIDriver,this));
	selCb->addI(&UTLDriverCmds::selectDriver,0);
	selCb->addS(&UTLDriverCmds::selectDriver,0);

 	add(new Cosmos::CapDriverSCallback<UTLDriverCmds,UTLDriverCmds::Factory>   (tName,    this, 0, &UTLDriverCmds::getName));
 	add(new Cosmos::CapDriverLLCallback<UTLDriverCmds,UTLDriverCmds::Factory>  (tId,      this, 0, &UTLDriverCmds::getId));
 	add(new Cosmos::CapDriverSCallback<UTLDriverCmds,UTLDriverCmds::Factory>   (tGenName, this, 0, &UTLDriverCmds::getGenericName));
 	add(new Cosmos::CapDriverSCallback<UTLDriverCmds,UTLDriverCmds::Factory>   (tVersion, this, 0, &UTLDriverCmds::getVersion));
 	add(new Cosmos::CapDriverBCallback<UTLDriverCmds,UTLDriverCmds::Factory>   (tSelfSuf, this, 0, &UTLDriverCmds::isSelfSuffcent));
 	add(new Cosmos::CapDriverAreaCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tHwTypeF, this, 0, &UTLDriverCmds::getHwatFlt));
 	add(new Cosmos::CapDriverAreaCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tHwTypeI, this, 0, &UTLDriverCmds::getHwatIns));
 	add(new Cosmos::CapDriverAreaCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tPropMgr, this, 0, &UTLDriverCmds::getPropMgr));
 	add(new Cosmos::CapDriverSCallback<UTLDriverCmds,UTLDriverCmds::Factory>   (tDisplay, this, &UTLDriverCmds::doDisp, &UTLDriverCmds::getDisp));

	Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory> *dtyCb;
	add(dtyCb = new Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tDrvType,this));
	dtyCb->addI(0, &UTLDriverCmds::getDriverType);
	dtyCb->addS(0, &UTLDriverCmds::getDriverType);

	Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory> *dmdCb;
	add(dmdCb = new Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tDrvMode,this));
	dmdCb->addI(0, &UTLDriverCmds::getDriverMode);
	dmdCb->addS(0, &UTLDriverCmds::getDriverMode);

	Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory> *prpCb;
	add(prpCb = new Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tProprty,this));
	prpCb->addI(&UTLDriverCmds::select,&UTLDriverCmds::numProperties,0,&UTLDriverCmds::getProperties);
	prpCb->addS(0,0,0,&UTLDriverCmds::getProperties);
	prpCb->addArea(0,&UTLDriverCmds::getProp);

	Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory> *rdscCb;
	add(rdscCb = new Cosmos::CapDriverAnyCallback<UTLDriverCmds,UTLDriverCmds::Factory>(tRsrcDsc,this));
	rdscCb->addI(&UTLDriverCmds::select,&UTLDriverCmds::numResources);
	rdscCb->addArea(0,&UTLDriverCmds::getRDsc);

	// Factory calls for global registered info.
	Cosmos::CapFactoryAnyCallback<UTLDriverCmds::Factory> *drvsCb;
	add(drvsCb = new Cosmos::CapFactoryAnyCallback<UTLDriverCmds::Factory>(tIDrvrs,this));
	drvsCb->addI(0,&UTLDriverCmds::Factory::numDrivers);
	drvsCb->addS(0,0,0,&UTLDriverCmds::Factory::getDrivers);

	Cosmos::CapFactoryAnyCallback<UTLDriverCmds::Factory> *hwtsCb;
	add(hwtsCb = new Cosmos::CapFactoryAnyCallback<UTLDriverCmds::Factory>(tHwTyps,this));
	hwtsCb->addI(0,&UTLDriverCmds::Factory::numHwTypes);
	hwtsCb->addS(0,0,0,&UTLDriverCmds::Factory::getHwTypes);

 	add(new Cosmos::CapFactoryICallback<UTLDriverCmds::Factory>(tPropMgs, this, 0, &UTLDriverCmds::Factory::numPropMgrs));
}

const Cosmos::CapImpl::DriverDesc &UTLDriverCmds::Factory::getDescription() const
{
	return _idrvCapDescription;
}

UTLDriverCmds *UTLDriverCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLDriverCmds *dvr(static_cast<UTLDriverCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new UTLDriverCmds(0));
	return dvr;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::Factory::stuff(Cosmos::CapContext &cxt, UTL_DRIVER *d)
{
	cxt.setDriver(&_idrvCapFac, new UTLDriverCmds(d));
	return _idrvCapFac.getRouteNode(_idrvCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
void UTLDriverCmds::Factory::numDrivers (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriversNum();
}

void UTLDriverCmds::Factory::numHwTypes (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareTypeNum();
}

void UTLDriverCmds::Factory::numPropMgrs(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManagerNum();
}

void UTLDriverCmds::Factory::getDrivers (const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	UTL_DRIVER_MANAGER *dm(UTL_DRIVER_MANAGER::GetDriverManager());
	int numItems(dm->GetDriversNum());
	arr.resize(numItems);
	for(int i(0); i < numItems; ++i) {
		UTL_DRIVER *drv(dm->GetDriver(i));
		if (drv != 0) arr[i] = drv->GetDriverName();
	}
}

void UTLDriverCmds::Factory::getHwTypes(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const UTL_DRIVER_MANAGER *dm(UTL_DRIVER_MANAGER::GetDriverManager());
	int numItems(dm->GetHardwareTypeNum());
	arr.resize(numItems);
	for(int i(0); i < numItems; ++i) {
		UTL_DRIVER_MANAGER::UTL_HARDWARE_TYPE *hwt(dm->GetHardwareType(i));
		if (hwt != 0) arr[i] = hwt->hardware_type;
	}
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLDriverCmds::UTLDriverCmds(UTL_DRIVER *d):
	CapDriver(_idrvCapFac), _driver(d), _select(-1)
{
}

void UTLDriverCmds::selectDriver(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(val.c_str());
}

void UTLDriverCmds::selectDriver(const Cosmos::Token&, int idx, Cosmos::CapContext&, bool)
{
	_driver = UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(idx);
}

void UTLDriverCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetDriverName();
	else val = "";
}

void UTLDriverCmds::getId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = (Cosmos::long64)_driver;
}

void UTLDriverCmds::getGenericName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetGenericName();
	else val = "";
}

void UTLDriverCmds::getVersion(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetDriverVersion();
	else val = "";
}

void UTLDriverCmds::isSelfSuffcent(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->DriverSelfSufficient() == UTL_DRIVER::UTL_DRIVER_SELF_SUFFICIENT;
	else val = false;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::getHwatFlt(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_driver)
		return UTLHWAttrCmds::Factory::stuff(cxt, _driver->GetHWTypeFilter());

	return 0;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::getHwatIns(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_driver)
		return UTLHWAttrCmds::Factory::stuff(cxt, _driver->GetInstalledHWType());

	return 0;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::getPropMgr(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_driver)
		return UTLPropMngrCmds::Factory::stuff(cxt, _driver->GetPropertyManager());

	return 0;
}

void UTLDriverCmds::_doDisp(std::ostream &ostr) 
{
}

void UTLDriverCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisp(std::cout);
}

void UTLDriverCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_doDisp(sstr);
	val = sstr.str();
}

void UTLDriverCmds::getDriverType(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetDriverType();
	else val = -1;
}

void UTLDriverCmds::getDriverType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_driver) {
		switch(_driver->GetDriverType()) {
		case UTL_DRIVER_TYPE_GENERIC_APPS:    val= "GenericApps";    break;
		case UTL_DRIVER_TYPE_GENERIC_DIAG:    val= "GenericDiag";    break;
		case UTL_DRIVER_TYPE_PHYSICAL:        val= "Physical";       break;
		case UTL_DRIVER_TYPE_GLOBAL_PHYSICAL: val= "GlobalPhysical"; break;
		case UTL_DRIVER_TYPE_VIRTUAL_TEST:    val= "VirtualTest";    break;
		case UTL_DRIVER_TYPE_OEM:             val= "OEM";            break;
		default: 
			std::stringstream ostr;
			ostr<<"Type(0x"<<std::hex<<_driver->GetDriverType()<<std::dec<<")";
			val = ostr.str();
		}
	}
	else val = "";
}

void UTLDriverCmds::getDriverMode(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetDriverMode();
	else val = -1;
}

void UTLDriverCmds::getDriverMode(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_driver) {
		switch(_driver->GetDriverMode()) {
		case UTL_DRIVER_MODE_RUNTIME:    val= "Runtime";    break;
		case UTL_DRIVER_MODE_VALIDATION: val= "Validation"; break;
		default:
			std::stringstream ostr;
			ostr<<"Mode(0x"<<std::hex<<_driver->GetDriverMode()<<std::dec<<")";
			val = ostr.str();
		}
	}
	else val = "";
}

void UTLDriverCmds::numProperties(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetPropertiesNum();
	else val = -1;
}

void UTLDriverCmds::getProperties(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	if (_driver) {
		int numProps(_driver->GetPropertiesNum());
		arr.resize(numProps);
		for(int i(0); i < numProps; ++i) {
			UTL_PROPERTY *prop(_driver->GetProperty(i));
			arr[i] = prop != 0 ? prop->GetID() : -1;
		}
	}
	else arr.clear();
}

void UTLDriverCmds::getProperties(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	if (_driver) {
		int numProps(_driver->GetPropertiesNum());
		arr.resize(numProps);
		for(int i(0); i < numProps; ++i) {
			UTL_PROPERTY *prop(_driver->GetProperty(i));
			arr[i] = prop != 0 ? prop->GetName() : "";
		}
	}
	else arr.clear();
}

void UTLDriverCmds::numResources(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_driver) val = _driver->GetResourceDescriptorsNum();
	else val = -1;
}

void UTLDriverCmds::select(const Cosmos::Token&, int idx, Cosmos::CapContext&, bool)
{
	_select = idx;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::getProp(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_driver)
		return UTLPropertyCmds::Factory::stuff(cxt, _driver->GetProperty(_select));

	return 0;
}

const Cosmos::CapRoute::Node *UTLDriverCmds::getRDsc(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_driver && (_select >= 0) && (_select < _driver->GetResourceDescriptorsNum()))
		return UTLRDescrCmds::Factory::stuff(cxt, _driver->GetResourceDescriptor(_select));

	return 0;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLHWAttrCmds::Factory::Factory():
	CapFactory(_hwAttrCapPath.str())
{
	if (this != &_hwAttrCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver.HWAttr::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.
 	add(new Cosmos::CapDriverSCallback<UTLHWAttrCmds,UTLHWAttrCmds::Factory>(tDisplay, this, &UTLHWAttrCmds::doDisp, &UTLHWAttrCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &UTLHWAttrCmds::Factory::getDescription() const
{
	return _hwAttrCapDescription;
}

UTLHWAttrCmds *UTLHWAttrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLHWAttrCmds *dvr(static_cast<UTLHWAttrCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" utl_HWAttr not available"), 
					  "Area must be obtained through an IDriver / IPinML object");
}

const Cosmos::CapRoute::Node *UTLHWAttrCmds::Factory::stuff(Cosmos::CapContext &cxt, const utl_HWAttr &h)
{
	cxt.setDriver(&_hwAttrCapFac, new UTLHWAttrCmds(h));
	return _hwAttrCapFac.getRouteNode(_hwAttrCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
UTLHWAttrCmds::UTLHWAttrCmds(const utl_HWAttr &h):
	CapDriver(_hwAttrCapFac), _hwAttr(h)
{
}

void UTLHWAttrCmds::_doDisp(std::ostream &ostr)
{
}

void UTLHWAttrCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisp(std::cout);
}

void UTLHWAttrCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream ostr;
	_doDisp(ostr);
	val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLRDescrCmds::Factory::Factory():
	CapFactory(_rDescrCapPath.str())
{
	if (this != &_rDescrCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver.RsrcDescriptor::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.

	Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSelect,  this));
	selCb->addI(&UTLRDescrCmds::select,0);
	selCb->addS(&UTLRDescrCmds::select,0);

    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSelect2, this, &UTLRDescrCmds::select2,0));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tNumRsrc, this, 0,&UTLRDescrCmds::getNumRsrc));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tRscPChn, this, 0,&UTLRDescrCmds::getNPerChn));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tChnPBrd, this, 0,&UTLRDescrCmds::getNChnBrd));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tFstRsrc, this, 0,&UTLRDescrCmds::getFstRsrc));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tChanOfs, this, 0,&UTLRDescrCmds::getChanOfs));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tMaxSite, this, 0,&UTLRDescrCmds::getMaxSite));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tBaselin, this, 0,&UTLRDescrCmds::getBaselin));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tPinless, this, 0,&UTLRDescrCmds::hasPinlHwt));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tIndTrig, this, 0,&UTLRDescrCmds::getIndrTrg));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tIsCmpat, this, 0,&UTLRDescrCmds::isCompatbl));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tNotSCNm, this, 0,&UTLRDescrCmds::notSCName));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSupPTyp, this, 0,&UTLRDescrCmds::supPinType));

	Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory> *rscCb;
	add(rscCb = new Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tResourc,this));
	rscCb->addI(&UTLRDescrCmds::setRsrc,&UTLRDescrCmds::getRsrc);
	rscCb->addS(0,&UTLRDescrCmds::getRsrcNam);
	Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory> *insCb;
	add(insCb = new Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tInstnc,this));
	insCb->addI(&UTLRDescrCmds::setInst,&UTLRDescrCmds::getInst);
	insCb->addS(0,&UTLRDescrCmds::getInstNam);
	Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory> *rtyCb;
	add(rtyCb = new Cosmos::CapDriverAnyCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tRsrcTyp,this));
	rtyCb->addI(0,&UTLRDescrCmds::getRsrcTyp);
	rtyCb->addS(0,&UTLRDescrCmds::getRsrcTyp);

    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tAdptIns, this, 0,&UTLRDescrCmds::getAdpInst));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tLegRTyp, this, 0,&UTLRDescrCmds::getLegRTyp));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tHwType,  this, 0,&UTLRDescrCmds::getHwType));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSlot,    this, 0,&UTLRDescrCmds::getRsrcSlt));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tChannel, this, 0,&UTLRDescrCmds::getRsrcChn));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tRsrcSC,  this, 0,0,0,&UTLRDescrCmds::getRsrcSC));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tRsrcSAC, this, 0,0,0,&UTLRDescrCmds::getRsrcSAC));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tMstRsrc, this, 0,&UTLRDescrCmds::getMstRsrc,0,&UTLRDescrCmds::getMstRsrc));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSlvRsrc, this, 0,&UTLRDescrCmds::getSlvRsrc,0,&UTLRDescrCmds::getSlvRsrc));
    add(new Cosmos::CapDriverICallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSlots,   this, 0,&UTLRDescrCmds::getNSlots,0,&UTLRDescrCmds::getSlots));
    add(new Cosmos::CapDriverBCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tHasPrfx, this, 0,&UTLRDescrCmds::hasPrfix));
    add(new Cosmos::CapDriverSCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tPrefix,  this, 0,0,0,&UTLRDescrCmds::getPrfix));
    add(new Cosmos::CapDriverSCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tSuffix,  this, 0,0,0,&UTLRDescrCmds::getSufix));
 	add(new Cosmos::CapDriverSCallback<UTLRDescrCmds,UTLRDescrCmds::Factory>(tDisplay, this, &UTLRDescrCmds::doDisp, &UTLRDescrCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &UTLRDescrCmds::Factory::getDescription() const
{
	return _rDescrCapDescription;
}

UTLRDescrCmds *UTLRDescrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLRDescrCmds *dvr(static_cast<UTLRDescrCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" UTL_RESOURCE_DESCRIPTOR not available"), 
					  "Area must be obtained through an UTL_DRIVER object");
}

const Cosmos::CapRoute::Node *UTLRDescrCmds::Factory::stuff(Cosmos::CapContext &cxt, const UTL_RESOURCE_DESCRIPTOR *r)
{
	cxt.setDriver(&_rDescrCapFac, new UTLRDescrCmds(r));
	return _rDescrCapFac.getRouteNode(_rDescrCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
UTLRDescrCmds::UTLRDescrCmds(const UTL_RESOURCE_DESCRIPTOR *r):
	CapDriver(_rDescrCapFac), _rDesc(r), _iIdx(-1), _iIdx2(-1)
{

}

void UTLRDescrCmds::select(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _sIdx = val;
    _iIdx2 = _iIdx = -1;
}
void UTLRDescrCmds::select2(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _iIdx2 = val;
}
void UTLRDescrCmds::select(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _sIdx = "";
    _iIdx2 = -1;
    _iIdx  = val;
}
void UTLRDescrCmds::setRsrc   (const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _sIdx = "";
    _iIdx2 = -1;
    _iIdx  = (_rDesc ? _rDesc->GetInstance(val) : -1);
}
    
void UTLRDescrCmds::setInst   (const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _sIdx = "";
    _iIdx2 = -1;
    _iIdx  = (_rDesc ? _rDesc->GetResource(val) : -1);
}

void UTLRDescrCmds::supPinType(const Cosmos::Token&, bool& val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->SupportPinType(_iIdx, (UTL::PINTYPE_TYPE) _iIdx2) : false);
}

void UTLRDescrCmds::getRsrcTyp(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (_rDesc) val = _rDesc->GetResourceTypeName();
    else val.clear();
}

void UTLRDescrCmds::getRsrcTyp(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetResourceType() : -1);
}

void UTLRDescrCmds::getNumRsrc(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetResourceNum() : 0);
}

void UTLRDescrCmds::getNPerChn(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetNumResourcesPerChannel() : -1);
}

void UTLRDescrCmds::getNChnBrd(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetNumChannelsPerBoard() : 0);
}

void UTLRDescrCmds::getFstRsrc(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetFirstResource() : -1);
}

void UTLRDescrCmds::getChanOfs(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetChannelOffset() : 0);
}

void UTLRDescrCmds::getMaxSite(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetMaxSite() : -1);
}

void UTLRDescrCmds::getBaselin(const Cosmos::Token&, int  &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetBaseline() : -1);
}

void UTLRDescrCmds::hasPinlHwt(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->HasPinlessHardwareType() : false);
}

void UTLRDescrCmds::getIndrTrg(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetIndirectTriggerFlag() : false);
}

void UTLRDescrCmds::isCompatbl(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    UTL_RESOURCE_MANAGER *rm(UTL_RESOURCE_MANAGER::instance());
    int oid(_sIdx.empty() ? _iIdx : rm->GetResourceType(_sIdx.c_str()));
    UTL_RESOURCE_DESCRIPTOR *other(rm->GetDescriptorByResourceType(oid));
    val = ((_rDesc && other) ? _rDesc->IsCompatible(other) : false);
}

void UTLRDescrCmds::notSCName (const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->NotSlotChannelName() : false);
}

void UTLRDescrCmds::getRsrc   (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (!_rDesc ? -1 : _sIdx.empty() ? _rDesc->GetResource(_iIdx) : _rDesc->GetResource(_sIdx.c_str()));
}

void UTLRDescrCmds::getInst   (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (!_rDesc ? -1 : _rDesc->GetInstance(_iIdx));
}

void UTLRDescrCmds::getRsrcNam(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (!_rDesc) val.clear();
    else val = _rDesc->GetResourceName(_iIdx);
}

void UTLRDescrCmds::getInstNam(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (!_rDesc) val.clear();
    else val = _rDesc->GetInstanceName(_iIdx);
}

void UTLRDescrCmds::getAdpInst(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetAdapterInstance(_iIdx) : -1);
}

void UTLRDescrCmds::getLegRTyp(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetLegacyResourceType(_iIdx) : -1);
}

void UTLRDescrCmds::getHwType (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetHardwareType(_iIdx) : -1);
}

void UTLRDescrCmds::getRsrcSlt(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    if (!_rDesc) val = -1;
    else {
        UTL_RESOURCE_DESCRIPTOR *self(UTL_RESOURCE_MANAGER::instance()->GetDescriptorByResourceType(_rDesc->GetResourceType()));
        int slt, chn;
        if (self) self->GetSlotAndChannel(_iIdx, slt, chn);
        else slt = -1;
        val = slt;
    }
}

void UTLRDescrCmds::getRsrcChn(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    if (!_rDesc) val = -1;
    else {
        UTL_RESOURCE_DESCRIPTOR *self(UTL_RESOURCE_MANAGER::instance()->GetDescriptorByResourceType(_rDesc->GetResourceType()));
        int slt, chn;
        if (self) self->GetSlotAndChannel(_iIdx, slt, chn);
        else chn = -1;
        val = chn;
    }
}

void UTLRDescrCmds::getRsrcSC (const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        UTL_RESOURCE_DESCRIPTOR *self(UTL_RESOURCE_MANAGER::instance()->GetDescriptorByResourceType(_rDesc->GetResourceType()));
        if (!self) arr.clear();
        else {
            arr.resize(2);
            int slt, chn;
            self->GetSlotAndChannel(_iIdx, slt, chn);
            arr[0] = slt;
            arr[1] = chn;
        }
    }
}

void UTLRDescrCmds::getRsrcSAC(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        UTL_RESOURCE_DESCRIPTOR *self(UTL_RESOURCE_MANAGER::instance()->GetDescriptorByResourceType(_rDesc->GetResourceType()));
        if (!self) arr.clear();
        else {
            arr.resize(2);
            int slt, chn;
            self->GetSlotAndAdapterChannel(_iIdx, slt, chn);
            arr[0] = slt;
            arr[1] = chn;
        }
    }
}

//FIXME    int GetAssociatedHardwareTypeNum() const { return my_HWTypeNum; }
/// Returns the ID / BoardInfo of an associated HW type for the given index (zero-based). 
//int GetHardwareID( int the_index ) const;
//const UTL_RESOURCE_BOARD_INFO &GetHardwareBoardInfo(int the_index) const;

void UTLRDescrCmds::getMstRsrc(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetMasterResource(_iIdx) : -1);
}

void UTLRDescrCmds::getSlvRsrc(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    int offs((_iIdx2 < 0) ? 0 : _iIdx2);
    val = (_rDesc ? _rDesc->GetSlaveResource(_iIdx, offs) : -1);
}

void UTLRDescrCmds::getMstRsrc(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        int num(_rDesc->GetResourceNum());
        arr.resize(num);
        for(int i(0); i < num; ++i)
            arr[i] = _rDesc->GetMasterResource(_rDesc->GetResource(i));
    }
}

void UTLRDescrCmds::getSlvRsrc(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        int offs((_iIdx2 < 0) ? 0 : _iIdx2);
        int num(_rDesc->GetResourceNum());
        arr.resize(num);
        for(int i(0); i < num; ++i)
            arr[i] = _rDesc->GetSlaveResource(_rDesc->GetResource(i),offs);
    }
}

void UTLRDescrCmds::getNSlots(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (_rDesc ? _rDesc->GetInstalledSlots().numBits() : 0);
}

void UTLRDescrCmds::getSlots(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        int i(0);
        arr.resize(_rDesc->GetInstalledSlots().numBits());
        for(auto sItr(_rDesc->GetInstalledSlots().begin()); !sItr.atEnd(); ++sItr, ++i)
            arr[i] = *sItr;
    }
}

void UTLRDescrCmds::hasPrfix(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    if (!_rDesc || _sIdx.empty()) val = false;
    else val = _rDesc->HasPrefix(_sIdx);
}

void UTLRDescrCmds::getPrfix(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        int num(_rDesc->GetPrefixes().size());
        arr.resize(num);
        for(int i(0); i<num; ++i)
            arr[i] = _rDesc->GetPrefixes()[i];
    }
}

void UTLRDescrCmds::getSufix(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (!_rDesc) arr.clear();
    else {
        int num(_rDesc->GetSuffixes().size());
        arr.resize(num);
        for(int i(0); i<num; ++i)
            arr[i] = _rDesc->GetSuffixes()[i];
    }
}

void UTLRDescrCmds::_doDisp(std::ostream &ostr)
{
    std::string psmsg;
    const char *sep = "Prefix=";
    for(auto const &pre : _rDesc->GetPrefixes())
        { psmsg += sep; psmsg+=pre; sep = ","; }
    if (sep[1] == 0) sep = ", Suffix=";
    else             sep = "Suffix=";
    for(auto const &pre : _rDesc->GetSuffixes())
        { psmsg += sep; psmsg+=pre; sep = ","; }

    ostr<<"UTLResourceDescriptor: "
        <<" ResourceType="<<_rDesc->GetResourceTypeName()
        <<" ["<<_rDesc->GetResourceType()<<"]"
        <<", FirstResource="<<_rDesc->GetFirstResource()
        <<", NumResources="<<_rDesc->GetResourceNum()
        <<", ResourcesPerChan="<<_rDesc->GetNumResourcesPerChannel();
    if (!psmsg.empty() && (psmsg.size() < 40))
        { ostr<<", "<<psmsg; psmsg.clear(); }
    ostr<<",\n   NumHardwareTypes="<<_rDesc->GetAssociatedHardwareTypeNum()
        <<", NumInstalledSlots="<<_rDesc->GetInstalledSlots().numBits()
        <<", ChannelsPerBoard="<<_rDesc->GetNumChannelsPerBoard()
        <<", ChannelOffset="<<_rDesc->GetChannelOffset()
        <<", MaxSite="<<_rDesc->GetMaxSite()
        <<", Baseline="<<_rDesc->GetBaseline()
        <<", HasPinlessHwType="<<_rDesc->HasPinlessHardwareType()
        <<", IndirectTrigger="<<_rDesc->GetIndirectTriggerFlag();
    if (!psmsg.empty())
        ostr<<",\n   "<<psmsg;
    ostr<<std::endl;
    
    std::string sval;
    if (!_sIdx.empty() && (_sIdx.size() <= 4))
        for(unsigned i(0); i<_sIdx.size(); sval += std::tolower(_sIdx[i++]));
    if (!sval.empty() && (sval == "dump" || sval == "all" || sval == "deep" || sval == "*"))
        for(int iIdx(0), rIdx(_rDesc->GetFirstResource()); iIdx<_rDesc->GetResourceNum(); ++iIdx, ++rIdx) {
            int slt(0), chan(0), aslt(0), achan(0);
            _rDesc->GetSlotAndChannel(rIdx, slt, chan);
            _rDesc->GetSlotAndAdapterChannel(rIdx, aslt, achan);
            
            ostr<<" Instance["<<iIdx<<"/"<<rIdx<<"]:"<<_rDesc->GetResourceNameFromInstance(iIdx)
                <<", HwType="<<_rDesc->GetHardwareType(rIdx)
                <<", LegType="<<_rDesc->GetLegacyResourceType(rIdx)
                <<", AdpInst="<<_rDesc->GetAdapterInstance(rIdx)
                <<", Slot="<<slt<<", Chan="<<chan;
            if(aslt != slt) ostr<<", ASlot="<<aslt<<", AChan="<<achan;
            else if (achan != chan) ostr<<", AChan="<<achan;
            if (_rDesc->GetMasterResource(rIdx) != rIdx)
                ostr<<", MstRsrc="<<_rDesc->GetMasterResource(rIdx);
            if (_rDesc->GetSlaveResource(rIdx,0) != rIdx)
                ostr<<", SlvRsrc="<<_rDesc->GetSlaveResource(rIdx,0);
            ostr<<std::endl;
        }
}

void UTLRDescrCmds::doDisp(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    if (!_rDesc) return;
    std::string svIdx(_sIdx);
    if (!val.empty()) _sIdx = val;
	_doDisp(std::cout);
    _sIdx = svIdx;
}

void UTLRDescrCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream ostr;
    if (_rDesc != 0) _doDisp(ostr);
	val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLRMngrCmds::Factory::Factory():
	CapFactory(_rMngrCapPath.str())
{
	if (this != &_rMngrCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver.RsrcManager::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.
	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tSelect,this));
	selCb->addI(0,&UTLRMngrCmds::getSelect);
	selCb->addS(0,&UTLRMngrCmds::getSelect);
    add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tSelect2, this, &UTLRMngrCmds::select2, 0));

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *hwtCb;
	add(hwtCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tHwType,this));
	hwtCb->addB(0, &UTLRMngrCmds::getHwType);
    hwtCb->addI(&UTLRMngrCmds::setHwType, &UTLRMngrCmds::getHwType);
	hwtCb->addS(&UTLRMngrCmds::setHwType, &UTLRMngrCmds::getHwType, 0, &UTLRMngrCmds::getHwTypes);
 	add(new Cosmos::CapDriverSCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tFamName, this, 0, &UTLRMngrCmds::hwTypeFNam));

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *hwtsCb;
	add(hwtsCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tHwTyps,this));
	hwtsCb->addI(0, &UTLRMngrCmds::numHwTypes);
    hwtsCb->addS(0,0,0, &UTLRMngrCmds::getHwTypes);

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *rstCb;
	add(rstCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tRsrcTyp,this));
	rstCb->addB(0, &UTLRMngrCmds::getRsrcType);
	rstCb->addI(&UTLRMngrCmds::setRsrcType,&UTLRMngrCmds::getRsrcType);
	rstCb->addS(&UTLRMngrCmds::setRsrcType,&UTLRMngrCmds::getRsrcType,0,&UTLRMngrCmds::getRsrcTyps);
	rstCb->addArea(0,&UTLRMngrCmds::getRDsc);

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *rstsCb;
	add(rstsCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tRsTyps,this));
	rstsCb->addI(0, &UTLRMngrCmds::getNumRTyps);
    rstsCb->addS(0,0,0, &UTLRMngrCmds::getRsrcTyps);

 	add(new Cosmos::CapDriverBCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tPinless, this, 0, &UTLRMngrCmds::isPinless));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tFstRsrc, this, 0, &UTLRMngrCmds::getFrstRsrc));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tNumRsrc, this, 0, &UTLRMngrCmds::getNumRsrcs));

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *rsiCb;
	add(rsiCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tRsrFIns,this));
	rsiCb->addI(0,&UTLRMngrCmds::getRsrcFIns);
	rsiCb->addS(0,&UTLRMngrCmds::getRsrcFIns);

	Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory> *rsrCb;
	add(rsrCb = new Cosmos::CapDriverAnyCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tResourc,this));
	rsrCb->addI(&UTLRMngrCmds::setRsrcNum, &UTLRMngrCmds::getRsrcId);
	rsrCb->addS(&UTLRMngrCmds::setRsrcName,&UTLRMngrCmds::getRsrcName, 0,&UTLRMngrCmds::getRsrcNams);

 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tMaxSite, this, 0, &UTLRMngrCmds::getMaxSite));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tLegRTyp, this, 0, &UTLRMngrCmds::getLegRType));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tInstnc,  this, 0, &UTLRMngrCmds::getInstc));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tAdInstc, this, 0, &UTLRMngrCmds::getAdpInstc));
 	add(new Cosmos::CapDriverBCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tSupPTyp, this, 0, &UTLRMngrCmds::supPinType));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tMstRsrc, this, 0, &UTLRMngrCmds::getMstrRsrc));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tSlvRsrc, this, 0, &UTLRMngrCmds::getSlavRsrc));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tRsrcSC,  this, 0,0,0, &UTLRMngrCmds::getSlotChn));
 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tRsrcSAC, this, 0,0,0, &UTLRMngrCmds::getSlotAChn));

 	add(new Cosmos::CapDriverICallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tMaxRsrc, this, 0, &UTLRMngrCmds::getMaxRsrc));

 	add(new Cosmos::CapDriverSCallback<UTLRMngrCmds,UTLRMngrCmds::Factory>(tDisplay, this, &UTLRMngrCmds::doDisp, &UTLRMngrCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &UTLRMngrCmds::Factory::getDescription() const
{
	return _rMngrCapDescription;
}

UTLRMngrCmds *UTLRMngrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLRMngrCmds *dvr(static_cast<UTLRMngrCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new UTLRMngrCmds());
	return dvr;
}

//-------------------------------------------------------------------------------------------
UTLRMngrCmds::UTLRMngrCmds():
	CapDriver(_rMngrCapFac), _rMgr(UTL_RESOURCE_MANAGER::instance()), _iIndx(-1), _iIndx2(0), _idxType(IdxAny)
{
}

const char *UTLRMngrCmds::indexName(int itype)
{
    if (itype == RsrcType) return "RsrcType";
    if (itype == RsrcName) return "RsrcName";
    if (itype == HwType)   return "HwType";
    return "IdxAny";
}

void UTLRMngrCmds::validateIndexType(Cosmos::CapContext& cxt, const Cosmos::Token &tok, int typ1, int typ2)
{
    if (typ1 == _idxType) return;
    if ((typ2 != IdxAny) && (typ2 == _idxType)) return;
    std::stringstream detail;
    detail<<"Index is "<<indexName(_idxType)<<", expected "<<indexName(typ1);
    if (typ2 != IdxAny) detail<<" or "<<indexName(typ2);
	COSMOS_USER_THROW(Cosmos::ValueSyntax, 
					  (cxt.getAreaName()+"."+tok.str()+" Invalid index type"), detail.str());
}

void UTLRMngrCmds::select2(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _iIndx2 = val;
}

void UTLRMngrCmds::getSelect(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _iIndx;
}

void UTLRMngrCmds::getSelect(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = indexName(_idxType);
}

void UTLRMngrCmds::setHwType(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _iIndx = val;  // Set Int index and clear string index.
    const char *cptr = _rMgr->GetHardwareTypeName(val);
    if (!cptr) _sIndx.clear(); // Protect for null pointer.
    else _sIndx = cptr;
    _idxType = HwType;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::setHwType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _iIndx = _rMgr->GetHardwareType(val.c_str());
    _sIndx = val;
    _idxType = HwType;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::setRsrcNum(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _iIndx = val;  // Set Int index and clear string index.
    const char *cptr = _rMgr->GetResourceName(val);
    if (!cptr) _sIndx.clear(); // Protect for null pointer.
    else _sIndx = cptr;
    _idxType = RsrcName;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::setRsrcName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _iIndx = _rMgr->GetResource(val.c_str());
    _sIndx = val;
    _idxType = RsrcName;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::setRsrcType(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _iIndx = val;  // Set Int index and clear string index.
    const char *cptr = _rMgr->GetResourceTypeName(val);
    if (!cptr) _sIndx.clear(); // Protect for null pointer.
    else _sIndx = cptr;
    _idxType = RsrcType;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::setRsrcType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _iIndx = _rMgr->GetResourceType(val.c_str());
    _sIndx = val;
    _idxType = RsrcType;
    _iIndx2 = 0; 
}

void UTLRMngrCmds::numHwTypes(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _rMgr->GetHardwareTypeNum();
}

void UTLRMngrCmds::getHwType(const Cosmos::Token &tok, bool &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, HwType);
    val = _rMgr->IsValidHardwareType(_iIndx); // idx = hwType#
}

void UTLRMngrCmds::getHwType(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, HwType, RsrcName);
    if (_idxType == HwType) val = _iIndx; // Conversion to int took place in setHwType interface.
    else val = _rMgr->GetHardwareType(_iIndx); // idx = rsrc#
}

void UTLRMngrCmds::getHwType(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, HwType);
    val = _sIndx; // Conversion hwType# to name took place in setHwType interface.
}

void UTLRMngrCmds::hwTypeFNam(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, HwType);
    const char *cptr = _rMgr->GetHardwareTypeFamilyName(_iIndx); // idx = hwType#
    if (!cptr) val.clear();
    else       val = cptr;
}

void UTLRMngrCmds::getHwTypes(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    unsigned num(_rMgr->GetHardwareTypeNum());
    arr.resize(num);
    for(unsigned i(0); i<num; ++i)
        arr[i] = _rMgr->GetHardwareTypeName(i);
}

void UTLRMngrCmds::isPinless(const Cosmos::Token &tok, bool &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, HwType, RsrcType);
    if (_idxType == HwType) val = _rMgr->IsPinless(_iIndx); // idx = hwType#
    else                    val = _rMgr->ResourceHasPinlessHardwareType(_iIndx); // idx = rscrType#
}

void UTLRMngrCmds::getRsrcType(const Cosmos::Token &tok, bool &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType);
    val = _rMgr->IsValidResourceType(_iIndx); // idx = rscrType#
}

void UTLRMngrCmds::getRsrcType(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType, RsrcName);
    if (_idxType == RsrcType) val = _iIndx; // Conversion to int took place in setRsrcType interface.
    else val = _rMgr->GetResourceType(_iIndx); // idx = rsrc# / name(converted to rsrc#)
}

void UTLRMngrCmds::getRsrcType(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType);
    val = _sIndx; // Conversion to int took place in setRsrcType interface.
}

void UTLRMngrCmds::getRsrcTyps(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    auto rnames = _rMgr->GetAllResourceTypeNames();
    arr.resize(rnames.size());
    for(unsigned i(0); i<rnames.size(); ++i)
        arr[i] = rnames[i];
}

void UTLRMngrCmds::getRsrcId(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _iIndx; // Conversion to int took place in setRsrcName interface.
}

void UTLRMngrCmds::getRsrcName(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _sIndx; // Conversion to int took place in setRsrcNum interface.
}

void UTLRMngrCmds::getRsrcNams(const Cosmos::Token &tok, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType, RsrcName);
    int idx = (_idxType == RsrcName) ? _rMgr->GetResourceType(_iIndx) : _iIndx;
    auto rnames = _rMgr->GetAllResourceNames(idx); // idx = rsrcType
    arr.resize(rnames.size());
    for(unsigned i(0); i<rnames.size(); ++i)
        arr[i] = rnames[i];
}

void UTLRMngrCmds::getLegRType(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _rMgr->GetLegacyResourceType(_iIndx); // idx = rsrc#
}

void UTLRMngrCmds::getMaxSite (const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _rMgr->GetMaxSite(_iIndx); // idx = rsrc#
}

void UTLRMngrCmds::getSlotChn(const Cosmos::Token &tok, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    int slot, chan;
    _rMgr->GetSlotAndChannel(_iIndx, slot, chan); // idx = rsrc#
    arr.resize(2);
    arr[0] = slot;
    arr[1] = chan;
}

void UTLRMngrCmds::getSlotAChn(const Cosmos::Token &tok, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    int slot, chan;
    _rMgr->GetSlotAndAdapterChannel(_iIndx, slot, chan); // idx = rsrc#
    arr.resize(2);
    arr[0] = slot;
    arr[1] = chan;
}

void UTLRMngrCmds::getRsrcFIns(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType);
    val = _rMgr->GetResource(_iIndx, _iIndx2);
}

void UTLRMngrCmds::getRsrcFIns(const Cosmos::Token &tok, std::string &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType);
    const char *cptr = _rMgr->GetResourceName(_iIndx, _iIndx2);
    if (!cptr) val.clear();
    else       val = cptr;
}

void UTLRMngrCmds::supPinType(const Cosmos::Token &tok, bool &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _rMgr->SupportPinType(_iIndx, (UTL::PINTYPE_TYPE) _iIndx2);
}

void UTLRMngrCmds::getMstrRsrc(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    int offs((_iIndx2 < 0) ? 0 : _iIndx2);
    val = _rMgr->GetMasterResource(_iIndx, offs);
}

void UTLRMngrCmds::getSlavRsrc(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    int offs((_iIndx2 < 0) ? 0 : _iIndx2);
    val = _rMgr->GetSlaveResource(_iIndx, offs);
}

void UTLRMngrCmds::getMaxRsrc (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _rMgr->GetMaxResource();
}

void UTLRMngrCmds::getNumRTyps(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _rMgr->GetDescriptorNum();
}

void UTLRMngrCmds::getNumRsrcs(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType, RsrcName);
    int idx = (_idxType == RsrcName) ? _rMgr->GetResourceType(_iIndx) : _iIndx;
    val = _rMgr->GetResourceNum(idx); // idx = rsrcType
}

void UTLRMngrCmds::getFrstRsrc(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType, RsrcName);
    int idx = (_idxType == RsrcName) ? _rMgr->GetResourceType(_iIndx) : _iIndx;
    val = _rMgr->GetFirstResource(idx); // idx = rsrcType
}

void UTLRMngrCmds::getInstc(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _rMgr->GetInstance(_iIndx); // idx = rsrc#
}

void UTLRMngrCmds::getAdpInstc(const Cosmos::Token &tok, int &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcName);
    val = _rMgr->GetAdapterInstance(_iIndx); // idx = rsrc#
}

const Cosmos::CapRoute::Node *UTLRMngrCmds::getRDsc(const Cosmos::Token &tok, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    validateIndexType(cxt, tok, RsrcType, RsrcName);
    int idx = (_idxType == RsrcName) ? _rMgr->GetResourceType(_iIndx) : _iIndx;
    auto rsDsc = _rMgr->GetDescriptorByResourceType(idx); // idx = rsrcType
	if (!rsDsc) return 0;
    return UTLRDescrCmds::Factory::stuff(val, rsDsc);
}

void UTLRMngrCmds::_doDisp(std::ostream &ostr)
{
    ostr<<"UTLResourceManager: MaxResource="<<_rMgr->GetMaxResource()
        <<", NumDescriptors="<<_rMgr->GetDescriptorNum()
        <<", NumHardwareTypes="<<_rMgr->GetHardwareTypeNum()
        <<std::endl;
}

void UTLRMngrCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisp(std::cout);
}

void UTLRMngrCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream ostr;
	_doDisp(ostr);
	val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLPropertyCmds::Factory::Factory():
	CapFactory(_propCapPath.str())
{
	if (this != &_propCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver.Property::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.
 	add(new Cosmos::CapDriverSCallback<UTLPropertyCmds,UTLPropertyCmds::Factory>(tDisplay, this, &UTLPropertyCmds::doDisp, &UTLPropertyCmds::getDisp));
 	add(new Cosmos::CapDriverSCallback<UTLPropertyCmds,UTLPropertyCmds::Factory> (tName,    this, 0, &UTLPropertyCmds::getName));

	Cosmos::CapDriverAnyCallback<UTLPropertyCmds,UTLPropertyCmds::Factory> *idCb;
	add(idCb = new Cosmos::CapDriverAnyCallback<UTLPropertyCmds,UTLPropertyCmds::Factory>(tId,this));
	idCb->addI (0, &UTLPropertyCmds::getId);
	idCb->addLL(0, &UTLPropertyCmds::getId);
}

const Cosmos::CapImpl::DriverDesc &UTLPropertyCmds::Factory::getDescription() const
{
	return _propCapDescription;
}

UTLPropertyCmds *UTLPropertyCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLPropertyCmds *dvr(static_cast<UTLPropertyCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" UTL_PROPERTY not available"), 
					  "Area must be obtained through an UTL_DRIVER object");
}

const Cosmos::CapRoute::Node *UTLPropertyCmds::Factory::stuff(Cosmos::CapContext &cxt, UTL_PROPERTY *p)
{
	cxt.setDriver(&_propCapFac, new UTLPropertyCmds(p));
	return _propCapFac.getRouteNode(_propCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
UTLPropertyCmds::UTLPropertyCmds(UTL_PROPERTY *p):
	CapDriver(_propCapFac), _prop(p)
{
}

void UTLPropertyCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_prop) val = _prop->GetName();
	else val = "";
}

void UTLPropertyCmds::getId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_prop) val = _prop->GetID();
	else val = 0;
}

void UTLPropertyCmds::getId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = (Cosmos::long64)_prop;
}

void UTLPropertyCmds::_doDisp(std::ostream &ostr)
{
}

void UTLPropertyCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisp(std::cout);
}

void UTLPropertyCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream ostr;
	_doDisp(ostr);
	val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
UTLPropMngrCmds::Factory::Factory():
	CapFactory(_pMgrCapPath.str())
{
	if (this != &_pMgrCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IDriver.PropManager::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	// Driver calls for selected driver.
 	add(new Cosmos::CapDriverSCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tDisplay, this, &UTLPropMngrCmds::doDisp, &UTLPropMngrCmds::getDisp));
 	add(new Cosmos::CapDriverSCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tName,    this, 0, &UTLPropMngrCmds::getName));

	Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory> *idCb;
	add(idCb = new Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tId,this));
	idCb->addI (0, &UTLPropMngrCmds::getId);
	idCb->addLL(0, &UTLPropMngrCmds::getId);

	Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory> *drvCb;
	add(drvCb = new Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tIDrvrs,this));
	drvCb->addI(&UTLPropMngrCmds::select, &UTLPropMngrCmds::numDrivers);
	drvCb->addS(0,0,0,&UTLPropMngrCmds::getDrivers);
	drvCb->addArea(0,&UTLPropMngrCmds::getDrvr);

	Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory> *prpCb;
	add(prpCb = new Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tProprty,this));
	prpCb->addI(&UTLPropMngrCmds::select, 0);
	prpCb->addS(0, &UTLPropMngrCmds::getPropName);
	prpCb->addArea(0, &UTLPropMngrCmds::getProp);
 	add(new Cosmos::CapDriverSCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tPUnits, this, 0, &UTLPropMngrCmds::getPropUnits));
 	add(new Cosmos::CapDriverICallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tPType,  this, 0, &UTLPropMngrCmds::getPropType));
 	add(new Cosmos::CapDriverICallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tPCType, this, 0, &UTLPropMngrCmds::getPCstType));
	Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory> *pvlCb;
	add(pvlCb = new Cosmos::CapDriverAnyCallback<UTLPropMngrCmds,UTLPropMngrCmds::Factory>(tPVType,this));
	pvlCb->addI(0,&UTLPropMngrCmds::getPValType);
	pvlCb->addS(0,&UTLPropMngrCmds::getPValType);
}

const Cosmos::CapImpl::DriverDesc &UTLPropMngrCmds::Factory::getDescription() const
{
	return _pMgrCapDescription;
}

UTLPropMngrCmds *UTLPropMngrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	UTLPropMngrCmds *dvr(static_cast<UTLPropMngrCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" UTL_PROPERTY_MANAGER not available"), 
					  "Area must be obtained through IDriver or UTL_DRIVER object");
}

const Cosmos::CapRoute::Node *UTLPropMngrCmds::Factory::stuff(Cosmos::CapContext &cxt, UTL_PROPERTY_MANAGER *p)
{
	cxt.setDriver(&_pMgrCapFac, new UTLPropMngrCmds(p));
	return _pMgrCapFac.getRouteNode(_pMgrCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
UTLPropMngrCmds::UTLPropMngrCmds(UTL_PROPERTY_MANAGER *p):
	CapDriver(_pMgrCapFac), _pMgr(p), _isel(-1)
{
}

void UTLPropMngrCmds::getName (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_pMgr) val = _pMgr->GetGenericDriverName();
	else val = "";
}

void UTLPropMngrCmds::getId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_pMgr) val = _pMgr->GetID();
	else val = 0;
}

void UTLPropMngrCmds::getId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = (Cosmos::long64)_pMgr;
}

void UTLPropMngrCmds::select(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_isel = val;
}

const Cosmos::CapRoute::Node *UTLPropMngrCmds::getProp(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		return UTLPropertyCmds::Factory::stuff(cxt, _pMgr->GetPropertyInstance(_isel));
	return 0;
}

void UTLPropMngrCmds::getPropName (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		val = _pMgr->GetPropertyName(_isel);
	else val = "";
}

void UTLPropMngrCmds::getPropUnits(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		val = _pMgr->GetPropertyUnits(_isel);
	else val = "";
}

void UTLPropMngrCmds::getPropType (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		val = _pMgr->GetPropertyType(_isel);
	else val = -1;
}

void UTLPropMngrCmds::getPCstType (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		val = _pMgr->GetPropertyConstraintType(_isel);
	else val = -1;
}

void UTLPropMngrCmds::getPValType (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0))
		val = _pMgr->GetPropertyValueType(_isel);
	else val = -1;
}

void UTLPropMngrCmds::getPValType (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_pMgr && (_isel >= 0)) 
		val = _pMgr->GetValueTypeText(_pMgr->GetPropertyValueType(_isel));
	else val = "";
}

void UTLPropMngrCmds::numDrivers(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (_pMgr) val = _pMgr->GetRegisteredDrivers().size();
	else val = 0;
}

void UTLPropMngrCmds::getDrivers(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	if (_pMgr) {
		const UTL_PROPERTY_MANAGER::DriverList &dlist(_pMgr->GetRegisteredDrivers());
		arr.resize(dlist.size());
		for(unsigned int i(0); i < dlist.size(); ++i)
			arr[i] = dlist[i] != 0 ? dlist[i]->GetDriverName() : "";
	}
	else arr.clear();
}

const Cosmos::CapRoute::Node *UTLPropMngrCmds::getDrvr(const Cosmos::Token&, Cosmos::CapContext &cxt, Cosmos::CapContext&)
{
	if (_pMgr) {
		const UTL_PROPERTY_MANAGER::DriverList &dlist(_pMgr->GetRegisteredDrivers());
		int i(_isel);
		_isel = -1;
		if ((i >= 0) && (i < dlist.size()) && (dlist[i] != 0))
			return UTLDriverCmds::Factory::stuff(cxt, dlist[i]);

	}
	return 0;
}

void UTLPropMngrCmds::_doDisp(std::ostream &ostr)
{
}

void UTLPropMngrCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisp(std::cout);
}

void UTLPropMngrCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream ostr;
	_doDisp(ostr);
	val = ostr.str();
}

//-------------------------------------------------------------------------------------------
