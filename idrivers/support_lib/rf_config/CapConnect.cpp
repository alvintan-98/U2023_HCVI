/*************************************************************************\
* (c) Copyright 2020-2020 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
// This file contains a Cap interface to the RFSystem::RFConfigManager area.
//
// There are 3 primary CapDrivers
//    CAP.RFConfig     = Access to the RFSystem::RFConfigManager
//    
//  These all self document themselves using the CAP.help("") interface
//   which describes the available tokens and data-types supported.
//
//      the Diag drivers and most drivers convert to diag mode: UTL_DRIVER - DriverType.
//    
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/capconnect/ResourceCap.h"
#include "RFConfigManager.h"
#include <sstream>

using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {
	//------------------------------------------------------------------------------------------------------
	class RfConnCmds : public Cosmos::CapDriver {

        const RFSystem::RfConnection &_conn;
        std::string _select;
        bool _isDup;

		RfConnCmds(const RFSystem::RfConnection&);
		~RfConnCmds(); // Only deletable by base-class destroy method.

		const Cosmos::CapRoute::Node *getSrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getDst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getNest(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&);
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);

		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

		void isNull(const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void isCal (const Cosmos::Token&, bool&, Cosmos::CapContext&);

 		void isDup (const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void testDup(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void select(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getAttribs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
		void getConnSeq(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const;

		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			RfConnCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const RFSystem::RfConnection&);
		};
		RfConnCmds(const RfConnCmds&) = delete; // No copies
		RfConnCmds &operator=(const RfConnCmds&) = delete; // No assignment
	};

	class RfCLstCmds : public Cosmos::CapDriver {

        const RFSystem::RfConnectionList &_clist;
        int _select;

		RfCLstCmds(const RFSystem::RfConnectionList&);
		~RfCLstCmds(); // Only deletable by base-class destroy method.

		void select(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void isEmpty(const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void numItems(const Cosmos::Token&, int&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getConn(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&);
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const;

		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			RfCLstCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const RFSystem::RfConnectionList&);
		};
		RfCLstCmds(const RfCLstCmds&) = delete; // No copies
		RfCLstCmds &operator=(const RfCLstCmds&) = delete; // No assignment.
	};

	class RfCMapCmds : public Cosmos::CapDriver {

        const RFSystem::RfConnectionMap &_cmap;
        int _select;

		RfCMapCmds(const RFSystem::RfConnectionMap&);
		~RfCMapCmds(); // Only deletable by base-class destroy method.

		void isEmpty(const Cosmos::Token&, bool&, Cosmos::CapContext&);
		void numItems(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void select(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		const Cosmos::CapRoute::Node *getRsrc(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getList(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&);
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);

	public:
		class Factory : public Cosmos::CapFactory {
			void doInit(Cosmos::CapContext&) {}
			void doReset(Cosmos::CapContext&) {}
			const Cosmos::CapImpl::DriverDesc &getDescription() const;

		public:
			Factory();
			~Factory() { }
			Factory(const Factory&) = delete;            // No copies
			Factory &operator=(const Factory&) = delete; // No assignment

			RfCMapCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const RFSystem::RfConnectionMap&);
		};
		RfCMapCmds(const RfCMapCmds&) = delete; // No copies
		RfCMapCmds &operator=(const RfCMapCmds&) = delete; // No assignment.
	};

	//------------------------------------------------------------------------------------------------------
	class RfCMgrCmds : public Cosmos::CapDriver {

        const RFSystem::HwConfigTable &_cfg;
        bool _dispDetail;

		RfCMgrCmds();
		~RfCMgrCmds();

		void _doDisp(std::ostream&, bool); // Display info for this Property
		void doDisp  (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getDisp (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void setDtail(const Cosmos::Token&, bool, Cosmos::CapContext&, bool);

		const Cosmos::CapRoute::Node *getCMap(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCLst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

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

            RfCMgrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
		};
		RfCMgrCmds(const RfCMgrCmds&) = delete;  // No copies
		RfCMgrCmds &operator=(const RfCMgrCmds&) = delete;  // No assignment
	};
	//------------------------------------------------------------------------------------------------------
	//-------------------------------------------------------------------------------------------------
	// Loadtime Instantiation area:  All items here must be able to instantiate with dependency order.
	const Cosmos::Token _rfCfgCapPath("RFSystem.Config");
	const Cosmos::Token _rfConnPath("RFSystem.Config.RFConn");
	const Cosmos::Token _rfCLstPath("RFSystem.Config.RFCList");
	const Cosmos::Token _rfCMapPath("RFSystem.Config.RFCMap");
	
	Cosmos::CapImpl::DriverDesc _rfCfgCapDescription("\
RFConfig: Provides access to RFConfigManager area.");
	Cosmos::CapImpl::DriverDesc _rfConnCapDescription("\
RFConfig.RFConn: Provides access to a RFConnection");
	Cosmos::CapImpl::DriverDesc _rfCLstCapDescription("\
RFConfig.RFCList: Provides access to a RFConnectionList");
	Cosmos::CapImpl::DriverDesc _rfCMapCapDescription("\
RFConfig.RFCMap: Provides access to a RFConnectionMap");

	Cosmos::CapImpl::CallbackToken tDigBMap("DigBrickMap",  "DigToBrick RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tBDigMap("BrickDigMap",  "BrickToDig RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tBGenMap("BrickGenMap",  "BrickToGen RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tGenBMap("GenBrickMap",  "GenToBrick RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tGAwgMap("GenAwgMap",    "GenToAwg RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tAGenMap("AwgGenMap",    "AwgToGen RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tBLoMap ("BrickLoMap",   "BrickToLo RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tLoBMap ("LoBrickMap",   "LoToBrick RFConnectionMap");
	Cosmos::CapImpl::CallbackToken tIposMap("InterposerMap", "Interposer PortMap");
	Cosmos::CapImpl::CallbackToken tACalMap("AwgCalMap",     "Awg Cal Map");
	Cosmos::CapImpl::CallbackToken tDCalMap("DigCalMap",     "Dig Cal Map");

	Cosmos::CapImpl::CallbackToken tDigBLst("DigBrickList", "Brick list for curr Dig-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tBDigLst("BrickDigList", "Dig list for curr Brick-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tBGenLst("BrickGenList", "Gen list for curr Brick-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tGenBLst("GenBrickList", "Brick list for curr Gen-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tGAwgLst("GenAwgList",   "Awg list for curr Gen-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tAGenLst("AwgGenList",   "Gen list for curr Awg-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tBLoLst ("BrickLoList",  "Lo list for curr Brick-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tLoBLst ("LoBrickList",  "Brick list for curr Lo-Resource, SlotList/TypeNames/RfConnectionList");
	Cosmos::CapImpl::CallbackToken tIposLst("InterposerList","Interposer RFConnectionList for current Port-Resource");
	Cosmos::CapImpl::CallbackToken tACalLst("AwgCalList",    "Awg Cal List for current Awg-Resource");
	Cosmos::CapImpl::CallbackToken tDCalLst("DigCalList",    "Dig Cal List for current Dig-Resource");

	Cosmos::CapImpl::CallbackToken tDisplay("Display",      "Display known information");
	Cosmos::CapImpl::CallbackToken tSelect ("Select",       "Select index/attribute");
	Cosmos::CapImpl::CallbackToken tEmpty  ("Empty",        "Item is empty/null");
	Cosmos::CapImpl::CallbackToken tNItems ("NumItems",     "Number of items available");
	Cosmos::CapImpl::CallbackToken tSrcRsrc("Src",          "Get Source Resource");
	Cosmos::CapImpl::CallbackToken tDstRsrc("Dest",         "Get Destination Resource");
	Cosmos::CapImpl::CallbackToken tNest   ("Nest",         "Get ConnectionNest");
	Cosmos::CapImpl::CallbackToken tAttribs("Attributes",   "Get Attributes (if Select is empty, returns full tok=value list");
	Cosmos::CapImpl::CallbackToken tConnSeq("ConnSeq",      "Get ConnectionSequence");
	Cosmos::CapImpl::CallbackToken tConn   ("Connection",   "Get Connection for selected index");
	Cosmos::CapImpl::CallbackToken tCList  ("ConnList",     "Get Connection list for selected item");
	Cosmos::CapImpl::CallbackToken tCRsrc  ("ConnRsrc",     "Get Connection resource for selected item");
	Cosmos::CapImpl::CallbackToken tCalCon ("CalConnect",   "Is CalConnetion");
	Cosmos::CapImpl::CallbackToken tDuplic ("IsDuplicate",  "Is Duplicate Connection (must setArea first)");


	// After all tokens / paths are defined, trigger the Factories.
    RfCMgrCmds::Factory  _rfCfgCapFac;   // Instantiate when library loads.
    RfConnCmds::Factory  _rfConnCapFac;
    RfCLstCmds::Factory  _rfCLstCapFac;
    RfCMapCmds::Factory  _rfCMapCapFac;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfCMgrCmds::Factory::Factory():
	CapFactory(_rfCfgCapPath.str())
{
	if (this != &_rfCfgCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFConfig::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tDigBMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBDigMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBGenMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tGenBMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tGAwgMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tAGenMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBLoMap , this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tLoBMap , this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tIposMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tACalMap, this, 0, &RfCMgrCmds::getCMap));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tDCalMap, this, 0, &RfCMgrCmds::getCMap));

 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tDigBLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBDigLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBGenLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tGenBLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tGAwgLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tAGenLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tBLoLst , this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tLoBLst , this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tIposLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tACalLst, this, 0, &RfCMgrCmds::getCLst));
 	add(new Cosmos::CapDriverAreaCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tDCalLst, this, 0, &RfCMgrCmds::getCLst));

	Cosmos::CapDriverAnyCallback<RfCMgrCmds,RfCMgrCmds::Factory> *dispCb;
	add(dispCb = new Cosmos::CapDriverAnyCallback<RfCMgrCmds,RfCMgrCmds::Factory>(tDisplay,this));
	dispCb->addB(&RfCMgrCmds::setDtail,0);
	dispCb->addS(&RfCMgrCmds::doDisp, &RfCMgrCmds::getDisp);
}

const Cosmos::CapImpl::DriverDesc &RfCMgrCmds::Factory::getDescription() const
{
	return _rfCfgCapDescription;
}

RfCMgrCmds *RfCMgrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfCMgrCmds *dvr(static_cast<RfCMgrCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RfCMgrCmds());
	return dvr;
}

//-------------------------------------------------------------------------------------------
RfCMgrCmds::RfCMgrCmds():
    CapDriver(_rfCfgCapFac), _cfg(RFSystem::HwConfigTable::get()), _dispDetail(false)
{
}

RfCMgrCmds::~RfCMgrCmds()
{
}

void RfCMgrCmds::_doDisp(std::ostream &ostr, bool detail)
{
    _cfg.displayConfig(ostr, detail);
}

void RfCMgrCmds::doDisp(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt), !val.empty() || _dispDetail);
}

void RfCMgrCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    std::stringstream ostr;
    _doDisp(ostr, _dispDetail);
    val = ostr.str();
}

void RfCMgrCmds::setDtail(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
    _dispDetail = val;
}

const Cosmos::CapRoute::Node *RfCMgrCmds::getCMap(const Cosmos::Token &t, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	if      (t == tDigBMap) return RfCMapCmds::Factory::stuff(val, _cfg.getDigBrickMap());
	else if (t == tBDigMap) return RfCMapCmds::Factory::stuff(val, _cfg.getBrickDigMap());
	else if (t == tBGenMap) return RfCMapCmds::Factory::stuff(val, _cfg.getBrickGenMap());
	else if (t == tGenBMap) return RfCMapCmds::Factory::stuff(val, _cfg.getGenBrickMap());
	else if (t == tGAwgMap) return RfCMapCmds::Factory::stuff(val, _cfg.getGenAwgMap());
	else if (t == tAGenMap) return RfCMapCmds::Factory::stuff(val, _cfg.getAwgGenMap());
	else if (t == tBLoMap)  return RfCMapCmds::Factory::stuff(val, _cfg.getBrickLoMap());
	else if (t == tLoBMap)  return RfCMapCmds::Factory::stuff(val, _cfg.getLoBrickMap());
	else if (t == tIposMap) return RfCMapCmds::Factory::stuff(val, _cfg.getInterposerMap());
	else if (t == tACalMap) return RfCMapCmds::Factory::stuff(val, _cfg.getAwgCalMap());
	else if (t == tDCalMap) return RfCMapCmds::Factory::stuff(val, _cfg.getDigCalMap());
    return 0;
}

const Cosmos::CapRoute::Node *RfCMgrCmds::getCLst(const Cosmos::Token &t, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    const Core::ResourceItem &rItem(Core::TesterBusCap::getHWC(cxt).getResource().getFirstResourceItem());
	if      (t == tDigBLst) return RfCLstCmds::Factory::stuff(val, _cfg.getDigBrickList(rItem));
	else if (t == tBDigLst) return RfCLstCmds::Factory::stuff(val, _cfg.getBrickDigList(rItem));
	else if (t == tBGenLst) return RfCLstCmds::Factory::stuff(val, _cfg.getBrickGenList(rItem));
	else if (t == tGenBLst) return RfCLstCmds::Factory::stuff(val, _cfg.getGenBrickList(rItem));
	else if (t == tGAwgLst) return RfCLstCmds::Factory::stuff(val, _cfg.getGenAwgList(rItem));
	else if (t == tAGenLst) return RfCLstCmds::Factory::stuff(val, _cfg.getAwgGenList(rItem));
	else if (t == tBLoLst)  return RfCLstCmds::Factory::stuff(val, _cfg.getBrickLoList(rItem));
	else if (t == tLoBLst)  return RfCLstCmds::Factory::stuff(val, _cfg.getLoBrickList(rItem));
	else if (t == tIposLst) return RfCLstCmds::Factory::stuff(val, _cfg.getInterposerList(rItem));
	else if (t == tACalLst) return RfCLstCmds::Factory::stuff(val, _cfg.getAwgCalList(rItem));
	else if (t == tDCalLst) return RfCLstCmds::Factory::stuff(val, _cfg.getDigCalList(rItem));
    return 0;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfConnCmds::Factory::Factory():
	CapFactory(_rfConnPath.str())
{
	if (this != &_rfConnCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFConfig::RFConnection::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");
    
 	add(new Cosmos::CapDriverBCallback<RfConnCmds,RfConnCmds::Factory>   (tEmpty,   this, 0, &RfConnCmds::isNull));
 	add(new Cosmos::CapDriverBCallback<RfConnCmds,RfConnCmds::Factory>   (tCalCon,  this, 0, &RfConnCmds::isCal));

	Cosmos::CapDriverAnyCallback<RfConnCmds,RfConnCmds::Factory> *nestCb;
	add(nestCb = new Cosmos::CapDriverAnyCallback<RfConnCmds,RfConnCmds::Factory>(tNest,this));
	nestCb->addB(0,&RfConnCmds::isNull);
	nestCb->addArea(0,&RfConnCmds::getNest);

	Cosmos::CapDriverAnyCallback<RfConnCmds,RfConnCmds::Factory> *dupCb;
	add(dupCb = new Cosmos::CapDriverAnyCallback<RfConnCmds,RfConnCmds::Factory>(tDuplic,this));
	dupCb->addB(0,&RfConnCmds::isDup);
	dupCb->addArea(&RfConnCmds::testDup,0);

 	add(new Cosmos::CapDriverAreaCallback<RfConnCmds,RfConnCmds::Factory>(tSrcRsrc, this, 0, &RfConnCmds::getSrc));
 	add(new Cosmos::CapDriverAreaCallback<RfConnCmds,RfConnCmds::Factory>(tDstRsrc, this, 0, &RfConnCmds::getDst));
 	add(new Cosmos::CapDriverSCallback<RfConnCmds,RfConnCmds::Factory>   (tDisplay, this, &RfConnCmds::doDisp, &RfConnCmds::getDisp));

 	add(new Cosmos::CapDriverSCallback<RfConnCmds,RfConnCmds::Factory>   (tSelect,  this, &RfConnCmds::select, 0));
 	add(new Cosmos::CapDriverSCallback<RfConnCmds,RfConnCmds::Factory>   (tAttribs, this, 0,0,0, &RfConnCmds::getAttribs));
 	add(new Cosmos::CapDriverSCallback<RfConnCmds,RfConnCmds::Factory>   (tConnSeq, this, 0,0,0, &RfConnCmds::getConnSeq));
}

const Cosmos::CapImpl::DriverDesc &RfConnCmds::Factory::getDescription() const
{
	return _rfConnCapDescription;
}

RfConnCmds *RfConnCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfConnCmds *dvr(static_cast<RfConnCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" RFConnection not available"), 
					  "Area only available from a RFConnectionList parent area");
}

const Cosmos::CapRoute::Node *RfConnCmds::Factory::stuff(Cosmos::CapContext &cxt, const RFSystem::RfConnection &con)
{
	cxt.setDriver(&_rfConnCapFac, new RfConnCmds(con));
	return _rfConnCapFac.getRouteNode(_rfConnPath, cxt);
}

//-------------------------------------------------------------------------------------------
RfConnCmds::RfConnCmds(const RFSystem::RfConnection &c):
	CapDriver(_rfConnCapFac), _conn(c), _isDup(false)
{
}

RfConnCmds::~RfConnCmds()
{
}

const Cosmos::CapRoute::Node *RfConnCmds::getSrc(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return Core::TesterBus::Cap::ResourceCap::Factory::stuff(val, _conn.getSrc());
}

const Cosmos::CapRoute::Node *RfConnCmds::getDst(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return Core::TesterBus::Cap::ResourceCap::Factory::stuff(val, _conn.getDest());
}

const Cosmos::CapRoute::Node *RfConnCmds::getNest(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return RfCLstCmds::Factory::stuff(val, _conn.getNest());
}

void RfConnCmds::_doDisp(std::ostream &ostr)
{
    ostr<<_conn<<std::endl;
}

void RfConnCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt));
}

void RfConnCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    std::stringstream ostr;
    _doDisp(ostr);
    val = ostr.str();
}

void RfConnCmds::isNull(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _conn.isNull();
}

void RfConnCmds::isCal(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _conn.isCal();
}

void RfConnCmds::isDup(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _isDup; 
    _isDup = false; // Clear on access.
}

void RfConnCmds::testDup(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	RfConnCmds *rhs(static_cast<RfConnCmds*>(val.getDriver(&_rfConnCapFac)));
    _isDup = !rhs ? false : _conn.isDuplicate(rhs->_conn);
}

void RfConnCmds::select(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _select = val;
}

void RfConnCmds::getAttribs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (_select.empty()) {
        const RFSystem::AttributeMap &amap(_conn.getAttributes());
        arr.resize(amap.size());
        int i(0);
        std::string tval;
        for(auto mitr(amap.begin()); mitr != amap.end(); ++mitr, ++i) {
            tval = mitr->first;
            tval += "=";
            const char *sep="";
            for(auto litr(mitr->second.begin()); litr != mitr->second.end(); ++litr, sep=",") {
                tval += sep;
                tval += (*litr);
            }
            arr[i] = tval;
        }
    }
    else {
        Cosmos::PooledString atok(_select.c_str());
        const RFSystem::AttributeValues &avals(_conn.getAttribute(atok));
        arr.resize(avals.size());
        int i(0);
        for(auto itr(avals.begin()); itr != avals.end(); ++itr, ++i)
            arr[i] = *itr;
    }
}

void RfConnCmds::getConnSeq(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    const RFSystem::PooledStringList &plist(_conn.getConnectionSequence());
    arr.resize(plist.size());
    for(unsigned int i(0); i < plist.size(); ++i)
        arr[i] = plist[i];
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfCLstCmds::Factory::Factory():
	CapFactory(_rfCLstPath.str())
{
	if (this != &_rfCLstCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFConfig::RFConnectionList::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");
    
 	add(new Cosmos::CapDriverBCallback<RfCLstCmds,RfCLstCmds::Factory>   (tEmpty,   this, 0, &RfCLstCmds::isEmpty));
 	add(new Cosmos::CapDriverICallback<RfCLstCmds,RfCLstCmds::Factory>   (tNItems,  this, 0, &RfCLstCmds::numItems));
 	add(new Cosmos::CapDriverICallback<RfCLstCmds,RfCLstCmds::Factory>   (tSelect,  this, &RfCLstCmds::select, 0));
 	add(new Cosmos::CapDriverAreaCallback<RfCLstCmds,RfCLstCmds::Factory>(tConn,    this, 0, &RfCLstCmds::getConn));
 	add(new Cosmos::CapDriverSCallback<RfCLstCmds,RfCLstCmds::Factory>   (tDisplay, this, &RfCLstCmds::doDisp, &RfCLstCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfCLstCmds::Factory::getDescription() const
{
	return _rfCLstCapDescription;
}

RfCLstCmds *RfCLstCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfCLstCmds *dvr(static_cast<RfCLstCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" RFConnectionList not available"), 
					  "Area only available from RFConfig parent area");
}

const Cosmos::CapRoute::Node *RfCLstCmds::Factory::stuff(Cosmos::CapContext &cxt, const RFSystem::RfConnectionList &clst)
{
	cxt.setDriver(&_rfCLstCapFac, new RfCLstCmds(clst));
	return _rfCLstCapFac.getRouteNode(_rfCLstPath, cxt);
}

//-------------------------------------------------------------------------------------------
RfCLstCmds::RfCLstCmds(const RFSystem::RfConnectionList &c):
	CapDriver(_rfCLstCapFac), _clist(c), _select(0)
{
}

RfCLstCmds::~RfCLstCmds()
{
}

void RfCLstCmds::select(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
    if ((val < 0) && (val >= (int)_clist.size())) {
        std::stringstream detail;
        detail<<"Available items: ";
        if (_clist.empty()) detail<<"None";
        else                detail<<_clist.size();
        detail<<", Selected="<<val;
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Selection out-of-range"), detail.str());
    }
    _select = val;
}

void RfCLstCmds::isEmpty(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _clist.empty();
}

void RfCLstCmds::numItems(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _clist.size();
}

const Cosmos::CapRoute::Node *RfCLstCmds::getConn(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if ((_select >= 0) && (_select < (int)_clist.size()))
        return RfConnCmds::Factory::stuff(val, *_clist[_select]);

    std::stringstream detail;
    detail<<"Available items: ";
    if (_clist.empty()) detail<<"None";
    else                detail<<_clist.size();
    detail<<", Selected="<<_select;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" RFConnection not available"), detail.str());
}

void RfCLstCmds::_doDisp(std::ostream &ostr)
{
    int i(0);
    for(auto itr(_clist.begin()); itr != _clist.end(); ++itr, ++i)
        ostr<<" List["<<i<<"]="<<*(*itr)<<std::endl;
}

void RfCLstCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt));
}

void RfCLstCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    std::stringstream ostr;
    _doDisp(ostr);
    val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfCMapCmds::Factory::Factory():
	CapFactory(_rfCMapPath.str())
{
	if (this != &_rfCMapCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFConfig::RFConnectionMap::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");
    
 	add(new Cosmos::CapDriverBCallback<RfCMapCmds,RfCMapCmds::Factory>   (tEmpty,   this, 0, &RfCMapCmds::isEmpty));
 	add(new Cosmos::CapDriverICallback<RfCMapCmds,RfCMapCmds::Factory>   (tNItems,  this, 0, &RfCMapCmds::numItems));
 	add(new Cosmos::CapDriverICallback<RfCMapCmds,RfCMapCmds::Factory>   (tSelect,  this, &RfCMapCmds::select, 0));
 	add(new Cosmos::CapDriverAreaCallback<RfCMapCmds,RfCMapCmds::Factory>(tCList,   this, 0, &RfCMapCmds::getList));
 	add(new Cosmos::CapDriverAreaCallback<RfCMapCmds,RfCMapCmds::Factory>(tCRsrc,   this, 0, &RfCMapCmds::getRsrc));
 	add(new Cosmos::CapDriverSCallback<RfCMapCmds,RfCMapCmds::Factory>   (tDisplay, this, &RfCMapCmds::doDisp, &RfCMapCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfCMapCmds::Factory::getDescription() const
{
	return _rfCMapCapDescription;
}

RfCMapCmds *RfCMapCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfCMapCmds *dvr(static_cast<RfCMapCmds*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" RFConnectionMap not available"), 
					  "Area only available from RFConfig parent area.");
}

const Cosmos::CapRoute::Node *RfCMapCmds::Factory::stuff(Cosmos::CapContext &cxt, const RFSystem::RfConnectionMap &cmap)
{
	cxt.setDriver(&_rfCMapCapFac, new RfCMapCmds(cmap));
	return _rfCMapCapFac.getRouteNode(_rfCMapPath, cxt);
}

//-------------------------------------------------------------------------------------------
RfCMapCmds::RfCMapCmds(const RFSystem::RfConnectionMap &c):
	CapDriver(_rfCMapCapFac), _cmap(c), _select(-1)
{
}

RfCMapCmds::~RfCMapCmds()
{
}

void RfCMapCmds::select(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
    if (val >= (int)_cmap.size()) {
        std::stringstream detail;
        detail<<"Available items: ";
        if (_cmap.empty()) detail<<"None";
        else               detail<<_cmap.size();
        detail<<", Selected="<<val;
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Selection out-of-range"), detail.str());
    }
    _select = val; // Negative, switches to Resource Indexing.
}

void RfCMapCmds::isEmpty(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = _cmap.empty();
}

void RfCMapCmds::numItems(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _cmap.size();
}

const Cosmos::CapRoute::Node *RfCMapCmds::getRsrc(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    const Core::ResourceItem &rItem(Core::TesterBusCap::getHWC(cxt).getResource().getFirstResourceItem());
    if (_select >= 0) {
        int i(0);
        for(auto itr(_cmap.begin()); itr != _cmap.end(); ++itr, ++i)
            if (i == _select) 
                return Core::TesterBus::Cap::ResourceCap::Factory::stuff(val, *itr->first);
    }
    else {
        auto itr(_cmap.find(&rItem));
        if (itr != _cmap.end())
            return Core::TesterBus::Cap::ResourceCap::Factory::stuff(val, *itr->first);
    }

    std::stringstream detail;
    detail<<"Available items: ";
    if (_cmap.empty()) detail<<"None";
    else               detail<<_cmap.size();
    if (_select >= 0) detail<<", Selected="<<_select;
    else detail<<", Selected="<<rItem;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Resource not found"), detail.str());
}

const Cosmos::CapRoute::Node *RfCMapCmds::getList(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    const Core::ResourceItem &rItem(Core::TesterBusCap::getHWC(cxt).getResource().getFirstResourceItem());
    if (_select >= 0) {
        int i(0);
        for(auto itr(_cmap.begin()); itr != _cmap.end(); ++itr, ++i)
            if (i == _select) 
                return RfCLstCmds::Factory::stuff(val, itr->second);
    }
    else {
        auto itr(_cmap.find(&rItem));
        if (itr != _cmap.end())
            return RfCLstCmds::Factory::stuff(val, itr->second);
    }

    std::stringstream detail;
    detail<<"Available items: ";
    if (_cmap.empty()) detail<<"None";
    else               detail<<_cmap.size();
    if (_select >= 0) detail<<", Selected="<<_select;
    else detail<<", Selected="<<rItem;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" RFConnectionList not found"), detail.str());
}

void RfCMapCmds::_doDisp(std::ostream &ostr)
{
    int i(0);
    for(auto mitr(_cmap.begin()); mitr != _cmap.end(); ++mitr, ++i) {
        ostr<<" Map["<<i<<"] index:"<<*mitr->first<<std::endl;
        int j(0);
        for(auto litr(mitr->second.begin()); litr != mitr->second.end(); ++litr, ++j)
            ostr<<"   List["<<j<<"]="<<*(*litr)<<std::endl;
    }
}

void RfCMapCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt));
}

void RfCMapCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    std::stringstream ostr;
    _doDisp(ostr);
    val = ostr.str();
}

//-------------------------------------------------------------------------------------------
