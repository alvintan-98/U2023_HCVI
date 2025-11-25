/*************************************************************************\
* (c) Copyright 2020-2020 Cohu Inc, unpublished work.                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  All use, disclosure, and/or           *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.  All Rights Reserved.                                        *
\*************************************************************************/
// This file contains a Cap interface to the RFSystem Core area.
//    
//  These all self document themselves using the CAP.help("") interface
//   which describes the available tokens and data-types supported.
//
//      the Diag drivers and most drivers convert to diag mode: UTL_DRIVER - DriverType.
//    
#include "support_lib/rf/rf_generator.h" // For RFS::Commands.
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/capconnect/ResourceCap.h"
#include "instrument_generic/capconnect/InstrGenericCap.h"
#include "RFCommonBrick.h"
#include <sstream>

using namespace LTXC;
//-------------------------------------------------------------------------------------------
namespace {
    const double DefaultDVal(-1e20); // Default double is out of range negative, not close to 0.
	//------------------------------------------------------------------------------------------------------
	class RfAreaCmds : public Cosmos::CapDriver {

        RFSystem::AreaHardware *_areaHw;

		RfAreaCmds(RFSystem::AreaHardware*);
		~RfAreaCmds();

		void setId(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		const Cosmos::CapRoute::Node *getSysLo(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void _doDisp(std::ostream&,Cosmos::CapContext&);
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

            RfAreaCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
            static RFSystem::AreaHardware &getSelectedArea(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
		};
		RfAreaCmds(const RfAreaCmds&) = delete;  // No copies
		RfAreaCmds &operator=(const RfAreaCmds&) = delete;  // No assignment
	};
	//------------------------------------------------------------------------------------------------------
	class RfGenCmds : public Cosmos::CapDriver {

        RFSystem::AreaHardware &_area;
        RFSystem::Generator *_gen;
        int _lastCmdId;
        int _lastCmdStat;
        int _monId;

		RfGenCmds(RFSystem::AreaHardware&, RFSystem::Generator*);
		~RfGenCmds(); // Only deletable by base-class destroy method.

		void setId (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setId (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void getId (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCInst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void isSysLo (const Cosmos::Token&, bool&, Cosmos::CapContext&);

		void setLevel(const Cosmos::Token&, double, Cosmos::CapContext&, bool);
		void getLevel(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void setFreq (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
		void getFreq (const Cosmos::Token&, double&, Cosmos::CapContext&);

		void setCmdId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void sendVal (const Cosmos::Token&, double, Cosmos::CapContext&, bool);
		void readVal (const Cosmos::Token&, double&, Cosmos::CapContext&);
		void sendVals(const Cosmos::Token&, const Cosmos::ConstArrayOfDouble&, int,int, Cosmos::CapContext&, bool);
		void readVals(const Cosmos::Token&, Cosmos::ArrayOfDouble&, int,int, Cosmos::CapContext&);
		void sendCmd (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getRslt (const Cosmos::Token&, std::string&, Cosmos::CapContext&);        
		void getStat (const Cosmos::Token&, int&, Cosmos::CapContext&);        

		void setMonId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setMonId(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getMonId(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getMonId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getMonVal(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void _doDisp(std::ostream&,Cosmos::CapContext&);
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

			RfGenCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, RFSystem::AreaHardware&, RFSystem::Generator*);
		};
        class ValTSpec : public Cosmos::CapImpl::TokenSpec {
            const bool _isLevel;
            RFSystem::Generator *_getGen(Cosmos::CapContext&) const;
            bool isParent() const { return true; }
            double getDMin(Cosmos::CapContext&) const;
            double getDMax(Cosmos::CapContext&) const;
            double getDLsb(Cosmos::CapContext&) const;
            void describe(std::ostream&, const std::string&, Cosmos::CapContext&) const;
        public:
            ValTSpec(bool lvl):TokenSpec(DMinMax), _isLevel(lvl) {}
            ~ValTSpec() {}
        };
		RfGenCmds(const RfGenCmds&) = delete; // No copies
		RfGenCmds &operator=(const RfGenCmds&) = delete; // No assignment
	};
	//------------------------------------------------------------------------------------------------------
	class RfModCmds : public Cosmos::CapDriver {

        RFSystem::RfBrick &_brick;
        RFSystem::RfModule *_mod;
        int _monId;

		RfModCmds(RFSystem::RfBrick&, RFSystem::RfModule*);
		~RfModCmds(); // Only deletable by base-class destroy method.

		void setId (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setId (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void getId (const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCIMod(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCInst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void readRev (const Cosmos::Token&, int&, Cosmos::CapContext&);

		void setMonId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setMonId(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getMonId(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getMonId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getMonVal(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void _doDisp(std::ostream&,Cosmos::CapContext&);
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

			RfModCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
			static void brickChanged(Cosmos::CapContext&, RFSystem::RfBrick*);
		};
		RfModCmds(const RfModCmds&) = delete; // No copies
		RfModCmds &operator=(const RfModCmds&) = delete; // No assignment
	};
	//------------------------------------------------------------------------------------------------------
	class RfBrkCmds : public Cosmos::CapDriver {

        RFSystem::AreaHardware &_area;
        RFSystem::RfBrick  *_brick;
        int _monId;

		RfBrkCmds(RFSystem::AreaHardware&, RFSystem::RfBrick*);
		~RfBrkCmds(); // Only deletable by base-class destroy method.

		void setId (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setId (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void getId(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getName (const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCIMod(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
		const Cosmos::CapRoute::Node *getCInst(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

		void readRev (const Cosmos::Token&, int&, Cosmos::CapContext&);

		void setMonId(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
		void setMonId(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
		void getMonId(const Cosmos::Token&, int&, Cosmos::CapContext&);
		void getMonId(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
		void getMonVal(const Cosmos::Token&, double&, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
		void getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

		void _doDisp(std::ostream&,Cosmos::CapContext&);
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

			RfBrkCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
            static RFSystem::RfBrick &getSelectedBrick(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
		};
		RfBrkCmds(const RfBrkCmds&) = delete; // No copies
		RfBrkCmds &operator=(const RfBrkCmds&) = delete; // No assignment.
	};
	//------------------------------------------------------------------------------------------------------
	//------------------------------------------------------------------------------------------------------
    void fillMonId(int id, const Cosmos::TokenCodeSet &tset, std::string &val) {
        const Cosmos::TokenCode *tcod(tset.find(id));
        if (tcod) val = tcod->name();
        else {
            val="UnknownId<";
            val+= std::to_string(id);
            val+=">";
        }
    }
    void fillMonIds(const Cosmos::TokenCodeSet::SortedMap &sMap, Cosmos::ArrayOfInt &arr) {
        arr.resize(sMap.size());
        int i(0);
        for(auto itr(sMap.begin()); itr != sMap.end(); ++itr, ++i)
            arr[i] = itr->second->code();
    }
    void fillMonIds(const Cosmos::TokenCodeSet::SortedMap &sMap, Cosmos::ArrayOfString &arr) {
        arr.resize(sMap.size());
        int i(0);
        for(auto itr(sMap.begin()); itr != sMap.end(); ++itr, ++i)
            arr[i] = itr->second->name();
    }
	//------------------------------------------------------------------------------------------------------
	//------------------------------------------------------------------------------------------------------
	// Loadtime Instantiation area:  All items here must be able to instantiate with dependency order.

	const Cosmos::Token _rfAreaCapPath("RFSystem.Area");
	const Cosmos::Token _rfGenCapPath("RFSystem.Generator");
	const Cosmos::Token _rfModCapPath("RFSystem.Module");
	const Cosmos::Token _rfBrkCapPath("RFSystem.Brick");
    
	Cosmos::CapImpl::DriverDesc _rfAreaCapDescription("\
RFSystem.Area: Provides access to RF AreaHardware.");
	Cosmos::CapImpl::DriverDesc _rfGenCapDescription("\
RFSystem.Generator: Provides access to RF Generator");
	Cosmos::CapImpl::DriverDesc _rfModCapDescription("\
RFSystem.Module: Provides access to Rf Module");
	Cosmos::CapImpl::DriverDesc _rfBrkCapDescription("\
RFSystem.Brick: Provides access to RF Brick");

	Cosmos::CapImpl::CallbackToken tDisplay("Display",      "Display known information");
	Cosmos::CapImpl::CallbackToken tSelect ("Select",       "Select index/attribute");
	Cosmos::CapImpl::CallbackToken tId     ("Id",           "Item Id");
	Cosmos::CapImpl::CallbackToken tRev    ("Revision",     "Module revision");
	Cosmos::CapImpl::CallbackToken tSysLo  ("SysLo",        "System Lo for area");
	Cosmos::CapImpl::CallbackToken tCInst  ("Instrument",   "Get Core::Instrument object");
	Cosmos::CapImpl::CallbackToken tCIMod  ("Module",       "Get Core::InstrumentModule object");
	Cosmos::CapImpl::CallbackToken tEmpty  ("Empty",        "Item is empty/null");
	Cosmos::CapImpl::CallbackToken tMonitor("Monitor",      "Board monitor");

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

    // Generator specific Tokens
    RfGenCmds::ValTSpec _lvlTSpec(true);
    RfGenCmds::ValTSpec _frqTSpec(false);
	Cosmos::CapImpl::CallbackToken tLevel("Level",     "Output level",      _lvlTSpec);
	Cosmos::CapImpl::CallbackToken tFreq ("Frequency", "Carrier frequency", _frqTSpec);
	Cosmos::CapImpl::CallbackToken tCmnd ("Command",   "Snd/Rcv Command, SetI=CmdId:SetD=Sendvalue[s],SetS=SendString,GetS=RcvResult,GetI=Status");

	// After all tokens / paths are defined, trigger the Factories.
    RfAreaCmds::Factory _rfAreaCapFac; // Instantiate when library loads.
    RfGenCmds::Factory  _rfGenCapFac;
    RfModCmds::Factory  _rfModCapFac;
    RfBrkCmds::Factory  _rfBrkCapFac;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfAreaCmds::Factory::Factory():
	CapFactory(_rfAreaCapPath.str())
{
	if (this != &_rfAreaCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFSystem::Area::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

 	add(new Cosmos::CapDriverSCallback<RfAreaCmds,RfAreaCmds::Factory>   (tId,     this,&RfAreaCmds::setId,&RfAreaCmds::getId,0,&RfAreaCmds::getIds));
 	add(new Cosmos::CapDriverAreaCallback<RfAreaCmds,RfAreaCmds::Factory>(tSysLo,  this,0,&RfAreaCmds::getSysLo));
 	add(new Cosmos::CapDriverSCallback<RfAreaCmds,RfAreaCmds::Factory>   (tDisplay,this,&RfAreaCmds::doDisp,&RfAreaCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfAreaCmds::Factory::getDescription() const
{
	return _rfAreaCapDescription;
}

RfAreaCmds *RfAreaCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfAreaCmds *dvr(static_cast<RfAreaCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RfAreaCmds(0));
	return dvr;
}

RFSystem::AreaHardware &RfAreaCmds::Factory::getSelectedArea(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfAreaCmds *dvr(static_cast<RfAreaCmds*>(cxt.getDriver(&_rfAreaCapFac)));
    if (dvr && dvr->_areaHw) 
        return *dvr->_areaHw; // Return selected area.

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Rf Area not selected"),
                      "Use setS('RFSystem.Area.Id','areaName') to select Rf Area for access");
}

//-------------------------------------------------------------------------------------------
RfAreaCmds::RfAreaCmds(RFSystem::AreaHardware *par):
    CapDriver(_rfAreaCapFac), _areaHw(par)
{
}

RfAreaCmds::~RfAreaCmds()
{
}

void RfAreaCmds::setId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _areaHw = 0;
    const RFSystem::AreaHwTable &atbl(RFSystem::AreaHardware::getRfAreas());
    for(int i(0); i < (int)atbl.size(); ++i)
        if (atbl[i]->getName() == val) {
            _areaHw = atbl[i];
            return;
        }
    std::stringstream detail;
    detail<<"Available Ids: ";
    if (atbl.empty()) detail<<"None";
    else {
        const char *sep="";
        for(auto itr(atbl.begin()); itr != atbl.end(); ++itr, sep=",")
            detail<<sep<<(*itr)->getName();
    }
    detail<<", Selected="<<val;
	COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Area not available"), detail.str());
}

void RfAreaCmds::getId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (_areaHw) val = _areaHw->getName();
    else val.clear();
}

void RfAreaCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    const RFSystem::AreaHwTable &atbl(RFSystem::AreaHardware::getRfAreas());
    arr.resize(atbl.size());
    for(int i(0); i < (int)atbl.size(); ++i)
        arr[i] = atbl[i]->getName();
}

void RfAreaCmds::_doDisp(std::ostream &ostr, Cosmos::CapContext &cxt)
{
    ostr<<"Available Areas: ";
    const RFSystem::AreaHwTable &atbl(RFSystem::AreaHardware::getRfAreas());
    if (atbl.empty()) ostr<<"None";
    else {
        const char *sep="";
        for(auto itr(atbl.begin()); itr != atbl.end(); ++itr, sep=",")
            ostr<<sep<<(*itr)->getName();
    }
    ostr<<std::endl;
    
    if (_areaHw)
        _areaHw->dump(Core::TesterBusCap::getHWC(cxt), ostr, " ");
}

void RfAreaCmds::doDisp(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt),cxt);
}

void RfAreaCmds::getDisp (const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
    std::stringstream ostr;
    _doDisp(ostr,cxt);
    val = ostr.str();
}

const Cosmos::CapRoute::Node *RfAreaCmds::getSysLo(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_areaHw && _areaHw->getSystemLO())
        return RfGenCmds::Factory::stuff(val, *_areaHw, _areaHw->getSystemLO());

    if (!_areaHw) {
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Area selected"), "");
    }
    else {
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" SysLO not available"), 
                          ("Area= "+_areaHw->getName()));
    }
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfGenCmds::Factory::Factory():
	CapFactory(_rfGenCapPath.str())
{
	if (this != &_rfGenCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFSystem::Generator::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory> *idCb;
	add(idCb = new Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory>(tId,this));
	idCb->addI(&RfGenCmds::setId,&RfGenCmds::getId,  0,&RfGenCmds::getIds);
	idCb->addS(&RfGenCmds::setId,&RfGenCmds::getName,0,&RfGenCmds::getIds);
 	add(new Cosmos::CapDriverAreaCallback<RfGenCmds,RfGenCmds::Factory>(tCInst,this,0,&RfGenCmds::getCInst));
 	add(new Cosmos::CapDriverBCallback<RfGenCmds,RfGenCmds::Factory>(tSysLo,this,0,&RfGenCmds::isSysLo));

 	add(new Cosmos::CapDriverDCallback<RfGenCmds,RfGenCmds::Factory>(tLevel,this,&RfGenCmds::setLevel,&RfGenCmds::getLevel));
 	add(new Cosmos::CapDriverDCallback<RfGenCmds,RfGenCmds::Factory>(tFreq ,this,&RfGenCmds::setFreq, &RfGenCmds::getFreq));

	Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory> *cmdCb;
	add(cmdCb = new Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory>(tCmnd,this));
	cmdCb->addI(&RfGenCmds::setCmdId,&RfGenCmds::getStat);
	cmdCb->addD(&RfGenCmds::sendVal,&RfGenCmds::readVal,&RfGenCmds::sendVals,&RfGenCmds::readVals);
	cmdCb->addS(&RfGenCmds::sendCmd,&RfGenCmds::getRslt);

	Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory> *monCb;
	add(monCb = new Cosmos::CapDriverAnyCallback<RfGenCmds,RfGenCmds::Factory>(tMonitor,this));
	monCb->addI(&RfGenCmds::setMonId,&RfGenCmds::getMonId,0,&RfGenCmds::getMonIds);
	monCb->addS(&RfGenCmds::setMonId,&RfGenCmds::getMonId,0,&RfGenCmds::getMonIds);
	monCb->addD(0,&RfGenCmds::getMonVal);

 	add(new Cosmos::CapDriverSCallback<RfGenCmds,RfGenCmds::Factory>(tDisplay,this,&RfGenCmds::doDisp,&RfGenCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfGenCmds::Factory::getDescription() const
{
	return _rfGenCapDescription;
}

RfGenCmds *RfGenCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *cbk)
{
	RfGenCmds *dvr(static_cast<RfGenCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RfGenCmds(RfAreaCmds::Factory::getSelectedArea(cxt,cbk),0));
	return dvr;
}

const Cosmos::CapRoute::Node *RfGenCmds::Factory::stuff(Cosmos::CapContext &cxt, RFSystem::AreaHardware &ar, RFSystem::Generator *gen)
{
	cxt.setDriver(&_rfGenCapFac, new RfGenCmds(ar, gen));
	return _rfGenCapFac.getRouteNode(_rfGenCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
RfGenCmds::RfGenCmds(RFSystem::AreaHardware &par, RFSystem::Generator *gen):
    CapDriver(_rfGenCapFac), _area(par), _gen(gen), _lastCmdId(-1), _lastCmdStat(0), _monId(-1)
{
}

RfGenCmds::~RfGenCmds()
{
}

void RfGenCmds::setId(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
    _gen = _area.getGenerator(val);
    if (!_gen) {
        std::stringstream detail;
        detail<<"Available Gens: ";
        if (_area.getGenMap().empty()) detail<<"None";
        else {
            const char *sep="";
            for(auto itr(_area.getGenMap().begin()); itr != _area.getGenMap().end(); ++itr, sep=",")
                detail<<sep<<itr->first;
        }
        detail<<", Selected="<<val;
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Generator not available"), detail.str());
    }
}

void RfGenCmds::setId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _gen = 0;
    for(auto itr(_area.getGenMap().begin()); itr != _area.getGenMap().end(); ++itr)
        if (itr->second->getName() == val) {
            _gen = itr->second;
            return;
        }
    std::stringstream detail;
    detail<<"Available Gens: ";
    if (_area.getGenMap().empty()) detail<<"None";
    else {
        const char *sep="";
        for(auto itr(_area.getGenMap().begin()); itr != _area.getGenMap().end(); ++itr, sep=",")
            detail<<sep<<itr->second->getName();
    }
    detail<<", Selected="<<val;
    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Generator not available"), detail.str());
}

void RfGenCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    arr.resize(_area.getGenMap().size());
    int i(0);
    for(auto itr(_area.getGenMap().begin()); itr != _area.getGenMap().end(); ++itr, ++i)
        arr[i] = itr->first;
}

void RfGenCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    arr.resize(_area.getGenMap().size());
    int i(0);
    for(auto itr(_area.getGenMap().begin()); itr != _area.getGenMap().end(); ++itr, ++i)
        arr[i] = itr->second->getName();
}

void RfGenCmds::getId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = !_gen ? -1 : _gen->getGenId();
}

void RfGenCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (_gen) val = _gen->getName();
    else val.clear();
}

void RfGenCmds::isSysLo(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = !_gen ? false : _gen == _area.getSystemLO();
}

const Cosmos::CapRoute::Node *RfGenCmds::getCInst(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_gen)
        return Core::InstrGeneric::Cap::InstrGenericCap::Factory::stuff(val, _gen->getInstrInfo().getInstr());

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Generator not selected"), "");
}

void RfGenCmds::setMonId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _monId = val;
}

void RfGenCmds::setMonId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    const Cosmos::TokenCode *tcod(0);
    if (_gen) tcod = _gen->getMonitorIds().find(val.c_str());
    _monId = !tcod ? -1 : tcod->code();
}

void RfGenCmds::getMonId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _monId;
}

void RfGenCmds::getMonId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    fillMonId(_monId, !_gen ? Cosmos::TokenCodeSet::emptySet() : _gen->getMonitorIds(), val);
}

void RfGenCmds::getMonVal(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    val = DefaultDVal;
    if (_gen)
        val = _gen->readMonitor(Core::TesterBusCap::getHWC(cxt), _monId);
}

void RfGenCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_gen) arr.clear();
    else fillMonIds(_gen->getMonitorIds().getTokenMap(), arr);
}

void RfGenCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (!_gen) arr.clear();
    else fillMonIds(_gen->getMonitorIds().getTokenMap(), arr);
}

void RfGenCmds::_doDisp(std::ostream &ostr, Cosmos::CapContext &cxt)
{
    if (_gen) 
        _gen->dump(Core::TesterBusCap::getHWC(cxt), ostr);
}

void RfGenCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt), cxt);
}

void RfGenCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
    std::stringstream ostr;
    _doDisp(ostr,cxt);
    val = ostr.str();
}

void RfGenCmds::setLevel(const Cosmos::Token&, double val, Cosmos::CapContext &cxt, bool)
{
    if (_gen)
        _gen->sendCommand(Core::TesterBusCap::getHWC(cxt), RFS::COMMAND::LEVEL, val);
}

void RfGenCmds::getLevel(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    std::vector<double> dvals(1, DefaultDVal);
    if (_gen)
        _gen->readData(Core::TesterBusCap::getHWC(cxt), RFS::COMMAND::LEVEL, dvals);

    val = dvals[0];
}

void RfGenCmds::setFreq (const Cosmos::Token&, double val, Cosmos::CapContext &cxt, bool)
{
    if (_gen)
        _gen->sendCommand(Core::TesterBusCap::getHWC(cxt), RFS::COMMAND::FREQUENCY, val);
}

void RfGenCmds::getFreq (const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    std::vector<double> dvals(1,DefaultDVal);
    if (_gen)
        _gen->readData(Core::TesterBusCap::getHWC(cxt), RFS::COMMAND::FREQUENCY, dvals);

    val = dvals[1];
}

void RfGenCmds::setCmdId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _lastCmdId = val;
}

void RfGenCmds::getStat(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _lastCmdStat;
}

void RfGenCmds::sendVal(const Cosmos::Token&, double val, Cosmos::CapContext &cxt, bool)
{
    _lastCmdStat = -1;
    if (!_gen) return;

    // Cap picks up any exception cleanly so we do not need to handle,
    _gen->sendCommand(Core::TesterBusCap::getHWC(cxt), _lastCmdId, val);
    _lastCmdStat = 0;
}

void RfGenCmds::sendVals(const Cosmos::Token&, const Cosmos::ConstArrayOfDouble &arr, int,int, Cosmos::CapContext &cxt, bool)
{
    _lastCmdStat = -1;
    if (!_gen) return;
    double dval1(DefaultDVal), dval2(DefaultDVal);
    if (arr.size() > 0) dval1 = arr[0];
    if (arr.size() > 1) dval2 = arr[1];

    // Cap picks up any exception cleanly so we do not need to handle,
    _gen->sendCommand(Core::TesterBusCap::getHWC(cxt), _lastCmdId, dval1, dval2);
    _lastCmdStat = 0;
}

void RfGenCmds::readVal(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    _lastCmdStat = -1;
    if (!_gen) return;

    // Cap picks up any exception cleanly so we do not need to handle,
    std::vector<double> dvals(2,DefaultDVal);
    _gen->readData(Core::TesterBusCap::getHWC(cxt), _lastCmdId, dvals);
    _lastCmdStat = 0;
    val = dvals[0];
}

void RfGenCmds::readVals(const Cosmos::Token&, Cosmos::ArrayOfDouble &arr, int,int, Cosmos::CapContext &cxt)
{
    _lastCmdStat = -1;
    if (!_gen) return;

    // Cap picks up any exception cleanly so we do not need to handle,
    std::vector<double> dvals(2,DefaultDVal);
    _gen->readData(Core::TesterBusCap::getHWC(cxt), _lastCmdId, dvals);
    _lastCmdStat = 0;
    arr.resize(2);
    arr[0] = dvals[0];
    arr[1] = dvals[1];
}

void RfGenCmds::sendCmd(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _lastCmdStat = -1;
    if (!_gen) return;
    // Cap picks up any exception cleanly so we do not need to handle,
    _gen->sendCommand(Core::TesterBusCap::getHWC(cxt), val);
    _lastCmdStat = 0;
}

void RfGenCmds::getRslt(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
    _lastCmdStat = -1;
    if (!_gen) {
        val.clear();
        return;
    }
    // Cap picks up any exception cleanly so we do not need to handle,
    val = _gen->readResponse(Core::TesterBusCap::getHWC(cxt));
    _lastCmdStat = 0;
}

//-------------------------------------------------------------------------------
RFSystem::Generator *RfGenCmds::ValTSpec::_getGen(Cosmos::CapContext &cxt) const
{
	RfGenCmds *dvr(static_cast<RfGenCmds*>(cxt.getDriver(&_rfGenCapFac)));
    return !dvr ? 0 : dvr->_gen;
}

double RfGenCmds::ValTSpec::getDMin(Cosmos::CapContext &cxt) const 
{
    RFSystem::Generator *gen(_getGen(cxt));
    if (!gen) return DefaultDVal;
    return _isLevel ? gen->getMinLevel() : gen->getMinFrequency();
}

double RfGenCmds::ValTSpec::getDMax(Cosmos::CapContext &cxt) const 
{
    RFSystem::Generator *gen(_getGen(cxt));
    if (!gen) return DefaultDVal;
    return _isLevel ? gen->getMaxLevel() : gen->getMaxFrequency();
}

double RfGenCmds::ValTSpec::getDLsb(Cosmos::CapContext &cxt) const 
{
    return _isLevel ? 0.001 : 0.1;
}

void RfGenCmds::ValTSpec::describe(std::ostream&, const std::string&, Cosmos::CapContext &cxt) const
{
    //RFSystem::Generator *gen(_getGen(cxt));    
    // FIXME
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfModCmds::Factory::Factory():
	CapFactory(_rfModCapPath.str())
{
	if (this != &_rfModCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFSystem::Module::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<RfModCmds,RfModCmds::Factory> *idCb;
	add(idCb = new Cosmos::CapDriverAnyCallback<RfModCmds,RfModCmds::Factory>(tId,this));
	idCb->addI(&RfModCmds::setId,&RfModCmds::getId,  0,&RfModCmds::getIds);
	idCb->addS(&RfModCmds::setId,&RfModCmds::getName,0,&RfModCmds::getIds);
 	add(new Cosmos::CapDriverICallback<RfModCmds,RfModCmds::Factory>(tRev,this,0,&RfModCmds::readRev));
 	add(new Cosmos::CapDriverAreaCallback<RfModCmds,RfModCmds::Factory>(tCIMod,this,0,&RfModCmds::getCIMod));
 	add(new Cosmos::CapDriverAreaCallback<RfModCmds,RfModCmds::Factory>(tCInst,this,0,&RfModCmds::getCInst));

	Cosmos::CapDriverAnyCallback<RfModCmds,RfModCmds::Factory> *monCb;
	add(monCb = new Cosmos::CapDriverAnyCallback<RfModCmds,RfModCmds::Factory>(tMonitor,this));
	monCb->addI(&RfModCmds::setMonId,&RfModCmds::getMonId,0,&RfModCmds::getMonIds);
	monCb->addS(&RfModCmds::setMonId,&RfModCmds::getMonId,0,&RfModCmds::getMonIds);
	monCb->addD(0,&RfModCmds::getMonVal);

 	add(new Cosmos::CapDriverSCallback<RfModCmds,RfModCmds::Factory>(tDisplay,this,&RfModCmds::doDisp,&RfModCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfModCmds::Factory::getDescription() const
{
	return _rfModCapDescription;
}

RfModCmds *RfModCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *cbk)
{
	RfModCmds *dvr(static_cast<RfModCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RfModCmds(RfBrkCmds::Factory::getSelectedBrick(cxt,cbk),0));
	return dvr;
}

void RfModCmds::Factory::brickChanged(Cosmos::CapContext &cxt, RFSystem::RfBrick *brk)
{
	RfModCmds *dvr(static_cast<RfModCmds*>(cxt.getDriver(&_rfModCapFac)));
    if (dvr && (&dvr->_brick != brk))
        cxt.setDriver(&_rfModCapFac, 0); // Remove driver for this context as the selected brick changed.
}

//-------------------------------------------------------------------------------------------
RfModCmds::RfModCmds(RFSystem::RfBrick &par, RFSystem::RfModule *mod):
    CapDriver(_rfModCapFac), _brick(par), _mod(mod), _monId(-1)
{
}

RfModCmds::~RfModCmds()
{
}

void RfModCmds::setId(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
    _mod = _brick.getModule(val);
    if (!_mod) {
        std::stringstream detail;
        detail<<"Available Mods: ";
        if (_brick.getModuleMap().empty()) detail<<"None";
        else {
            const char *sep="";
            for(auto itr(_brick.getModuleMap().begin()); itr != _brick.getModuleMap().end(); ++itr, sep=",")
                detail<<sep<<itr->first;
        }
        detail<<", Selected="<<val;
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Module not available"), detail.str());
    }
}

void RfModCmds::setId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _mod = 0;
    for(auto itr(_brick.getModuleMap().begin()); itr != _brick.getModuleMap().end(); ++itr)
        if (itr->second->getName() == val) {
            _mod = itr->second;
            return;
        }
    std::stringstream detail;
    detail<<"Available Mods: ";
    if (_brick.getModuleMap().empty()) detail<<"None";
    else {
        const char *sep="";
        for(auto itr(_brick.getModuleMap().begin()); itr != _brick.getModuleMap().end(); ++itr, sep=",")
            detail<<sep<<itr->second->getName();
    }
    detail<<", Selected="<<val;
    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Module not available"), detail.str());
}

void RfModCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    RFSystem::ModuleMap mMap;
    for(auto const &elem : _brick.getModuleMap())
        if (elem.second->getConfigMod().doesExist())
            mMap.insert(elem);

    arr.resize(mMap.size());
    int i(0);
    for(auto itr(mMap.begin()); itr != mMap.end(); ++itr, ++i)
        arr[i] = itr->first;
}

void RfModCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    RFSystem::ModuleMap mMap;
    for(auto const &elem : _brick.getModuleMap())
        if (elem.second->getConfigMod().doesExist())
            mMap.insert(elem);

    arr.resize(mMap.size());
    int i(0);
    for(auto itr(mMap.begin()); itr != mMap.end(); ++itr, ++i)
        arr[i] = itr->second->getName();
}

void RfModCmds::getId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = !_mod ? -1 : _mod->getModuleId();
}

void RfModCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (_mod) val = _mod->getName();
    else val.clear();
}

void RfModCmds::readRev(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
    val = !_mod ? -1 : _mod->readRevision(Core::TesterBusCap::getHWC(cxt));
}

const Cosmos::CapRoute::Node *RfModCmds::getCIMod(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_mod)
        return Core::InstrGeneric::Cap::InstrModuleCap::Factory::stuff(val, _mod->getConfigMod());

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Module not selected"), "");
}

const Cosmos::CapRoute::Node *RfModCmds::getCInst(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_mod)
        return Core::InstrGeneric::Cap::InstrGenericCap::Factory::stuff(val, _mod->getInstrInfo().getInstr());

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Module not selected"), "");
}

void RfModCmds::setMonId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _monId = val;
}

void RfModCmds::setMonId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    const Cosmos::TokenCode *tcod(0);
    if (_mod) tcod = _mod->getMonitorIds().find(val.c_str());
    _monId = !tcod ? -1 : tcod->code();
}

void RfModCmds::getMonId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _monId;
}

void RfModCmds::getMonId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    fillMonId(_monId, !_mod ? Cosmos::TokenCodeSet::emptySet() : _mod->getMonitorIds(), val);
}

void RfModCmds::getMonVal(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    val = DefaultDVal;
    if (_mod)
        val = _mod->readMonitor(Core::TesterBusCap::getHWC(cxt), _monId);
}

void RfModCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_mod) arr.clear();
    else fillMonIds(_mod->getMonitorIds().getTokenMap(), arr);
}

void RfModCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (!_mod) arr.clear();
    else fillMonIds(_mod->getMonitorIds().getTokenMap(), arr);
}

void RfModCmds::_doDisp(std::ostream &ostr, Cosmos::CapContext &cxt)
{
    if (_mod) 
        _mod->dump(Core::TesterBusCap::getHWC(cxt), ostr);
}

void RfModCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt), cxt);
}

void RfModCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
    std::stringstream ostr;
    _doDisp(ostr,cxt);
    val = ostr.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
RfBrkCmds::Factory::Factory():
	CapFactory(_rfBrkCapPath.str())
{
	if (this != &_rfBrkCapFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "RFSystem::Module::CapFactory() only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<RfBrkCmds,RfBrkCmds::Factory> *idCb;
	add(idCb = new Cosmos::CapDriverAnyCallback<RfBrkCmds,RfBrkCmds::Factory>(tId,this));
	idCb->addI(&RfBrkCmds::setId,&RfBrkCmds::getId,  0,&RfBrkCmds::getIds);
	idCb->addS(&RfBrkCmds::setId,&RfBrkCmds::getName,0,&RfBrkCmds::getIds);
 	add(new Cosmos::CapDriverICallback<RfBrkCmds,RfBrkCmds::Factory>(tRev,this,0,&RfBrkCmds::readRev));
 	add(new Cosmos::CapDriverAreaCallback<RfBrkCmds,RfBrkCmds::Factory>(tCIMod,this,0,&RfBrkCmds::getCIMod));
 	add(new Cosmos::CapDriverAreaCallback<RfBrkCmds,RfBrkCmds::Factory>(tCInst,this,0,&RfBrkCmds::getCInst));

	Cosmos::CapDriverAnyCallback<RfBrkCmds,RfBrkCmds::Factory> *monCb;
	add(monCb = new Cosmos::CapDriverAnyCallback<RfBrkCmds,RfBrkCmds::Factory>(tMonitor,this));
	monCb->addI(&RfBrkCmds::setMonId,&RfBrkCmds::getMonId,0,&RfBrkCmds::getMonIds);
	monCb->addS(&RfBrkCmds::setMonId,&RfBrkCmds::getMonId,0,&RfBrkCmds::getMonIds);
	monCb->addD(0,&RfBrkCmds::getMonVal);

 	add(new Cosmos::CapDriverSCallback<RfBrkCmds,RfBrkCmds::Factory>(tDisplay,this,&RfBrkCmds::doDisp,&RfBrkCmds::getDisp));
}

const Cosmos::CapImpl::DriverDesc &RfBrkCmds::Factory::getDescription() const
{
	return _rfBrkCapDescription;
}

RfBrkCmds *RfBrkCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack *cbk)
{
	RfBrkCmds *dvr(static_cast<RfBrkCmds*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RfBrkCmds(RfAreaCmds::Factory::getSelectedArea(cxt,cbk),0));
	return dvr;
}

RFSystem::RfBrick &RfBrkCmds::Factory::getSelectedBrick(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	RfBrkCmds *dvr(static_cast<RfBrkCmds*>(cxt.getDriver(&_rfBrkCapFac)));
    if (dvr && dvr->_brick) 
        return *dvr->_brick; // Return selected brick.

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Rf Brick not selected"),
                      "Use setX('RFSystem.Brick.Id','brickId') to select Rf Brick for access");
}

//-------------------------------------------------------------------------------------------
RfBrkCmds::RfBrkCmds(RFSystem::AreaHardware &par, RFSystem::RfBrick *brk):
    CapDriver(_rfBrkCapFac), _area(par), _brick(brk), _monId(-1)
{
    if (!brk && _area.getBrickMap().size() == 1) // Only 1 brick type in our area, default to it.
        brk = _area.getBrickMap().begin()->second;
}

RfBrkCmds::~RfBrkCmds()
{
}

void RfBrkCmds::setId(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
    _brick = _area.getBrick(val);
    if (!_brick) {
        std::stringstream detail;
        detail<<"Available Bricks: ";
        if (_area.getBrickMap().empty()) detail<<"None";
        else {
            const char *sep="";
            for(auto itr(_area.getBrickMap().begin()); itr != _area.getBrickMap().end(); ++itr, sep=",")
                detail<<sep<<itr->first;
        }
        detail<<", Selected="<<val;
        COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Module not available"), detail.str());
    }
    RfModCmds::Factory::brickChanged(cxt, _brick);
}

void RfBrkCmds::setId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
    _brick = 0;
    for(auto itr(_area.getBrickMap().begin()); itr != _area.getBrickMap().end(); ++itr)
        if (itr->second->getName() == val) {
            _brick = itr->second;
            RfModCmds::Factory::brickChanged(cxt, _brick);
            return;
        }
    std::stringstream detail;
    detail<<"Available Bricks: ";
    if (_area.getBrickMap().empty()) detail<<"None";
    else {
        const char *sep="";
        for(auto itr(_area.getBrickMap().begin()); itr != _area.getBrickMap().end(); ++itr, sep=",")
            detail<<sep<<itr->second->getName();
    }
    detail<<", Selected="<<val;
    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Brick not available"), detail.str());
}

void RfBrkCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    arr.resize(_area.getBrickMap().size());
    int i(0);
    for(auto itr(_area.getBrickMap().begin()); itr != _area.getBrickMap().end(); ++itr, ++i)
        arr[i] = itr->first;
}

void RfBrkCmds::getIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    arr.resize(_area.getBrickMap().size());
    int i(0);
    for(auto itr(_area.getBrickMap().begin()); itr != _area.getBrickMap().end(); ++itr, ++i)
        arr[i] = itr->second->getName();
}

void RfBrkCmds::getId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = !_brick ? -1 : _brick->getBrickId();
}

void RfBrkCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (_brick) val = _brick->getName();
    else val.clear();
}

void RfBrkCmds::readRev(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
    val = !_brick ? -1 : _brick->readRevision(Core::TesterBusCap::getHWC(cxt));
}

const Cosmos::CapRoute::Node *RfBrkCmds::getCIMod(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_brick)
        return Core::InstrGeneric::Cap::InstrModuleCap::Factory::stuff(val, _brick->getConfigMod());

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Brick not selected"), "");
}

const Cosmos::CapRoute::Node *RfBrkCmds::getCInst(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    if (_brick)
        return Core::InstrGeneric::Cap::InstrGenericCap::Factory::stuff(val, _brick->getInstrInfo().getInstr());

    COSMOS_USER_THROW(Cosmos::RuntimeError, (cxt.getAreaName()+" Brick not selected"), "");
}

void RfBrkCmds::setMonId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _monId = val;
}

void RfBrkCmds::setMonId(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    const Cosmos::TokenCode *tcod(0);
    if (_brick) tcod = _brick->getMonitorIds().find(val.c_str());
    _monId = !tcod ? -1 : tcod->code();
}

void RfBrkCmds::getMonId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _monId;
}

void RfBrkCmds::getMonId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    fillMonId(_monId, !_brick ? Cosmos::TokenCodeSet::emptySet() : _brick->getMonitorIds(), val);
}

void RfBrkCmds::getMonVal(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
    val = DefaultDVal;
    if (_brick)
        val = _brick->readMonitor(Core::TesterBusCap::getHWC(cxt), _monId);
}

void RfBrkCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    if (!_brick) arr.clear();
    else fillMonIds(_brick->getMonitorIds().getTokenMap(), arr);
}

void RfBrkCmds::getMonIds(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    if (!_brick) arr.clear();
    else fillMonIds(_brick->getMonitorIds().getTokenMap(), arr);
}

void RfBrkCmds::_doDisp(std::ostream &ostr, Cosmos::CapContext &cxt)
{
    if (_brick) 
        _brick->dump(Core::TesterBusCap::getHWC(cxt), ostr);
}

void RfBrkCmds::doDisp(const Cosmos::Token&, const std::string&, Cosmos::CapContext &cxt, bool)
{
    _doDisp(Core::TesterBusCap::getDisplayStream(cxt), cxt);
}

void RfBrkCmds::getDisp(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
    std::stringstream ostr;
    _doDisp(ostr,cxt);
    val = ostr.str();
}

//------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------
