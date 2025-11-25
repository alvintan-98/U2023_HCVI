/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentCap.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/server/RouteTree.h"
#include <iomanip>

#include "ResourceCap.h"

using namespace LTXC;
using Core::TesterBus::Cap::InstrConfigCap;
using Core::TesterBus::Cap::InstrTypeCap;
using Core::TesterBus::Cap::InstrInfoCap;
using Core::TesterBus::Cap::InstrIdCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _instrCapPath  ("TesterBus.Instrument");
	const Cosmos::Token _iConfigCapPath("TesterBus.Instrument.Config");
	const Cosmos::Token _iTypeCapPath  ("TesterBus.Instrument.Type");
	const Cosmos::Token _iInfoCapPath  ("TesterBus.Instrument.Info");
	const Cosmos::Token _iIdCapPath    ("TesterBus.Instrument.Id");

	Cosmos::CapImpl::DriverDesc _iConfigDescription("\
TesterBus::InstrumentConfig:  Provides readonly access to InstrumentConfig data.");
	Cosmos::CapImpl::DriverDesc _iTypeDescription("\
TesterBus::InstrumentType:  Provides readonly access to InstrumentType data.");
	Cosmos::CapImpl::DriverDesc _iInfoDescription("\
TesterBus::InstrumentInfo:  Provides readonly access to InstrumentInfo data.");
	Cosmos::CapImpl::DriverDesc _iIdDescription("\
TesterBus::InstrumentId:  Provides readonly access to InstrumentId data.");

	Cosmos::CapImpl::CallbackToken tInstId  ("InstrId",   "Get InstrumentId object");
	Cosmos::CapImpl::CallbackToken tIInfo   ("InstrInfo", "Get InstrumentInfo object");
	Cosmos::CapImpl::CallbackToken tTInfo   ("InstrType", "Get InstrumentType object");
	Cosmos::CapImpl::CallbackToken tRsrc    ("Resource",  "Get associated Resource object");
	Cosmos::CapImpl::CallbackToken tInstr   ("Instrument","Get associated Instrument object");
	Cosmos::CapImpl::CallbackToken tNameId  ("Name");
	Cosmos::CapImpl::CallbackToken tVRev    ("VRev",     "Full variation/revision of instrument");
	Cosmos::CapImpl::CallbackToken tVarId   ("VariationId", "Variation value for ID");
	Cosmos::CapImpl::CallbackToken tRevId   ("RevisionId",  "Revision value for ID");
	Cosmos::CapImpl::CallbackToken tDFlag   ("DispFlag", "Set display flags for next display.");
	Cosmos::CapImpl::CallbackToken tDisplay ("Display",  "Display available info");
	Cosmos::CapImpl::CallbackToken tUniqId  ("UniqueId");
	Cosmos::CapImpl::CallbackToken tClasName("ClassName");
	Cosmos::CapImpl::CallbackToken tTypeName("TypeName");
	Cosmos::CapImpl::CallbackToken tIndxName("IndexName");
    Cosmos::CapImpl::CallbackToken tFullName("FullName", "Full name of instrument");
	Cosmos::CapImpl::CallbackToken tVenName ("VendorName");
	Cosmos::CapImpl::CallbackToken tPartName("PartName");
	Cosmos::CapImpl::CallbackToken tPartNum ("PartNum");
	Cosmos::CapImpl::CallbackToken tSerNum  ("SerialNum");
	Cosmos::CapImpl::CallbackToken tFacName ("FactoryName");
	Cosmos::CapImpl::CallbackToken tInstDir ("InstallDir");
	Cosmos::CapImpl::CallbackToken tSwDvrNm ("SwDriver");
	Cosmos::CapImpl::CallbackToken tComment ("Comment");
	Cosmos::CapImpl::CallbackToken tSlotId  ("SlotId");
	Cosmos::CapImpl::CallbackToken tItemId  ("ItemId");
	Cosmos::CapImpl::CallbackToken tTypeId  ("TypeId");
	Cosmos::CapImpl::CallbackToken tSlotLbls("SlotLabels");
	Cosmos::CapImpl::CallbackToken tAttrib  ("Attribute", "Get attribute[Select=token] value, array returns list as: 'token=value'.");
	Cosmos::CapImpl::CallbackToken tBaseRsrc("BaseRsrcNum", "First RsrcNumber assigned");

	// Instanciate (register) our factories.
	InstrConfigCap::Factory _iConfigFactory;
	InstrTypeCap::Factory   _iTypeFactory;
	InstrInfoCap::Factory   _iInfoFactory;
	InstrIdCap::Factory     _iIdFactory;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrConfigCap::Factory::Factory(): CapFactory(_iConfigCapPath.str())
{
	if (this != &_iConfigFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(InstrConfig) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverAreaCallback<InstrConfigCap,InstrConfigCap::Factory>(tInstId,this, 0, &InstrConfigCap::getInstId));
	add(new Cosmos::CapDriverAreaCallback<InstrConfigCap,InstrConfigCap::Factory>(tIInfo, this, 0, &InstrConfigCap::getIInfo));
	add(new Cosmos::CapDriverAreaCallback<InstrConfigCap,InstrConfigCap::Factory>(tTInfo, this, 0, &InstrConfigCap::getTInfo));
	add(new Cosmos::CapDriverAreaCallback<InstrConfigCap,InstrConfigCap::Factory>(tRsrc,  this, 0, &InstrConfigCap::getRsrc));

	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tNameId,  this, 0, &InstrConfigCap::getName));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tVRev,    this, 0, &InstrConfigCap::getVRev));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tUniqId,  this, 0, &InstrConfigCap::getUniqId));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tIndxName,this, 0, &InstrConfigCap::getIndxName));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tFullName,this, 0, &InstrConfigCap::getInstName));

	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tDisplay, this, &InstrConfigCap::doDisplay,
																	  &InstrConfigCap::getDisplay));

	add(new Cosmos::CapDriverICallback<InstrConfigCap,InstrConfigCap::Factory>(tSlotId,  this, 0, &InstrConfigCap::getSlotId));
	add(new Cosmos::CapDriverICallback<InstrConfigCap,InstrConfigCap::Factory>(tItemId,  this, 0, &InstrConfigCap::getItemId));
	add(new Cosmos::CapDriverICallback<InstrConfigCap,InstrConfigCap::Factory>(tTypeId,  this, 0, &InstrConfigCap::getTypeId));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tSlotLbls,this, 0, &InstrConfigCap::getSlotLbls));
	add(new Cosmos::CapDriverICallback<InstrConfigCap,InstrConfigCap::Factory>(tBaseRsrc,this, 0, &InstrConfigCap::getBaseRsrc));
	add(new Cosmos::CapDriverSCallback<InstrConfigCap,InstrConfigCap::Factory>(tAttrib,  this, 0, &InstrConfigCap::getAtt,0,&InstrConfigCap::listAtts));

	alias(_instrCapPath, _iConfigCapPath); // Alias the config cap to the instrument.
}

InstrConfigCap::Factory::~Factory()
{
}

void InstrConfigCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrConfigCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrConfigCap::Factory::getDescription() const 
{
	return _iConfigDescription;
}

InstrConfigCap *InstrConfigCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrConfigCap *dvr(static_cast<InstrConfigCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentConfig not available"), 
					  "Area must be obtained through a Resource indexed to an Instrument/InstrumentModule");
}

const Cosmos::CapRoute::Node *InstrConfigCap::Factory::stuff(Cosmos::CapContext &cxt, Core::InstrumentConfig &i)
{
	new InstrConfigCap(i, cxt);
	return Cosmos::CapRoute::Node::getRootNode().routeToNode(_instrCapPath, &cxt);
}

InstrConfigCap *InstrConfigCap::Factory::find(Cosmos::CapContext &cxt)
{
	return static_cast<InstrConfigCap*>(cxt.getDriver(&_iConfigFactory));
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrConfigCap::InstrConfigCap(Core::InstrumentConfig &cfg, Cosmos::CapContext &cxt, InstrConfigCap *ic):
	CapDriver(_iConfigFactory), _config(cfg), _isel(-1)
{
	cxt.setDriver(&_iConfigFactory, this); // Insert ourself into the context with respect to our factory.
}

InstrConfigCap::~InstrConfigCap()
{
}

//-----------------------------------------------------------------------------
void InstrConfigCap::setSelect(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
	_isel = val;
}
void InstrConfigCap::setSelect(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
	_ssel = val;
}

InstrConfigCap::Indexer::Indexer(InstrConfigCap &p): _par(p) { }
InstrConfigCap::Indexer::~Indexer() { _par._isel = -1; _par._ssel = ""; }
bool              InstrConfigCap::Indexer::isInt() const { return _par._isel != -1; }
int                InstrConfigCap::Indexer::iVal() const { return _par._isel; }
const std::string &InstrConfigCap::Indexer::sVal() const { return _par._ssel; }

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrConfigCap::getInstId(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrIdCap::Factory::stuff(val, getObj().getId());
}

const Cosmos::CapRoute::Node *InstrConfigCap::getIInfo(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrInfoCap::Factory::stuff(val, getObj().getInstrInfo());
}

const Cosmos::CapRoute::Node *InstrConfigCap::getTInfo(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrTypeCap::Factory::stuff(val, getObj().getInstrTypeInfo());
}

const Cosmos::CapRoute::Node *InstrConfigCap::getRsrc(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return ResourceCap::Factory::stuff(val, getObj().getRsrcId());
}

void InstrConfigCap::getSlotId   (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getObj().getSlotId();
}

void InstrConfigCap::getItemId   (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getObj().getInstrItemId();
}

void InstrConfigCap::getTypeId   (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getObj().getInstrTypeId();
}

void InstrConfigCap::getBaseRsrc (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getObj().getBaseRsrc();
}

void InstrConfigCap::getSlotLbls(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = InstrumentTable::getInstrumentTable().getLabelNames(getObj().getSlotId());
}

void InstrConfigCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getObj().getName();
}

void InstrConfigCap::getVRev (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getObj().getVRev();
}

void InstrConfigCap::getUniqId   (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getObj().getUniqueId();
}

void InstrConfigCap::getIndxName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getObj().getIndexName();
}

void InstrConfigCap::getInstName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getObj().getInstrName();
}

void InstrConfigCap::getAtt(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	Indexer idxr(*this);
	val = getObj().getAttributeValue(idxr.sVal());
}

void InstrConfigCap::listAtts(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentConfig::Attributes &atts(getObj().getAttributes());
	arr.resize(atts.size());
	int i(0);
	for(InstrumentConfig::Attributes::const_iterator itr(atts.begin()), etr(atts.end()); itr != etr; ++itr, ++i) 
		arr[i] = itr->first + "=" + itr->second;
}

void InstrConfigCap::doDisplay(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	ConfigDisplay::Flags flags(ConfigDisplay::Normal);
	Indexer idxr(*this);
	if   (idxr.isInt()) flags = (ConfigDisplay::Flags) idxr.iVal();
	else {
		const std::string &sval(val.empty()?idxr.sVal():val);
		if (!sval.empty()) {
			int ival = ConfigDisplay::AllInfo;
			if (Cosmos::Token(sval.c_str()) == "Name") 
				ival = (ConfigDisplay::Name | ConfigDisplay::Id);
			else if (Cosmos::Token(sval.c_str()) == "Normal") 
				ival = ConfigDisplay::Normal;
			else if (Cosmos::Token(sval.c_str()) == "Raw") 
				ival |= ConfigDisplay::ExtraRaw;
			flags = (ConfigDisplay::Flags) ival;
		}
	}
	TesterBusCap &tbc(TesterBusCap::Factory::getTesterBusCap(cxt));
	getObj().displayConfig(tbc.getHWC(), tbc.getDisplayStream(), flags);
}

void InstrConfigCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	ConfigDisplay::Flags flags(ConfigDisplay::AllInfo);
	Indexer idxr(*this);
	if (idxr.isInt()) flags = (ConfigDisplay::Flags) idxr.iVal();
	else if (!idxr.sVal().empty()) {
		int ival = ConfigDisplay::AllInfo;
		const std::string &sval(idxr.sVal());
		if (Cosmos::Token(sval.c_str()) == "Name") 
			ival = (ConfigDisplay::Name | ConfigDisplay::Id);
		else if (Cosmos::Token(sval.c_str()) == "Normal") 
			ival = ConfigDisplay::Normal;
		else if (Cosmos::Token(sval.c_str()) == "Raw") 
			ival |= ConfigDisplay::ExtraRaw;
		flags = (ConfigDisplay::Flags) ival;
	}
	std::stringstream sstr;
	getObj().displayConfig(TesterBusCap::getHWC(cxt), sstr, flags);
	val = sstr.str();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrTypeCap::Factory::Factory(): CapFactory(_iTypeCapPath.str())
{
	if (this != &_iTypeFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(InstrTypeInfo) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverAreaCallback<InstrTypeCap,InstrTypeCap::Factory>(tRsrc, this, 0, &InstrTypeCap::getRsrc));
	add(new Cosmos::CapDriverSCallback<InstrTypeCap,InstrTypeCap::Factory>(tClasName,this, 0, &InstrTypeCap::getClassNam));
	add(new Cosmos::CapDriverSCallback<InstrTypeCap,InstrTypeCap::Factory>(tTypeName,this, 0, &InstrTypeCap::getTypeName));
	add(new Cosmos::CapDriverSCallback<InstrTypeCap,InstrTypeCap::Factory>(tFacName, this, 0, &InstrTypeCap::getFacName));
	add(new Cosmos::CapDriverSCallback<InstrTypeCap,InstrTypeCap::Factory>(tInstDir, this, 0, &InstrTypeCap::getInstallD));
	add(new Cosmos::CapDriverICallback<InstrTypeCap,InstrTypeCap::Factory>(tTypeId,  this, 0, &InstrTypeCap::getTypeId));
	add(new Cosmos::CapDriverSCallback<InstrTypeCap,InstrTypeCap::Factory>(tDisplay, this, &InstrTypeCap::doDisplay,
																  &InstrTypeCap::getDisplay));
}

InstrTypeCap::Factory::~Factory()
{
}

void InstrTypeCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrTypeCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrTypeCap::Factory::getDescription() const 
{
	return _iTypeDescription;
}

InstrTypeCap *InstrTypeCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrTypeCap *dvr(static_cast<InstrTypeCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentTypeInfo not available"),
					  "Area must be obtained through a Resource");
}

const Cosmos::CapRoute::Node *InstrTypeCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::InstrumentTypeInfo &tInfo)
{
	cxt.setDriver(&_iTypeFactory, new InstrTypeCap(tInfo));
	return _iTypeFactory.getRouteNode(_iTypeCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrTypeCap::InstrTypeCap(const Core::InstrumentTypeInfo &tInfo):
	CapDriver(_iTypeFactory), _tInfo(tInfo)
{
}


InstrTypeCap::~InstrTypeCap()
{
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrTypeCap::getRsrc(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return ResourceCap::Factory::stuff(val, _tInfo.getInstrRsrcId());
}

void InstrTypeCap::getTypeId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _tInfo.getTypeId();
}

void InstrTypeCap::getTypeName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _tInfo.getTypeName();
}

void InstrTypeCap::getClassNam(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _tInfo.getClassName();
}

void InstrTypeCap::getFacName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _tInfo.getFactoryName();
}

void InstrTypeCap::getInstallD(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _tInfo.getInstallDir();
}

void InstrTypeCap::doDisplay(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	_tInfo.displayConfig(TesterBusCap::getDisplayStream(cxt));
}

void InstrTypeCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	std::stringstream sstr;
	_tInfo.displayConfig(sstr);
	val = sstr.str();
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrInfoCap::Factory::Factory(): CapFactory(_iInfoCapPath.str())
{
	if (this != &_iInfoFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(InstrInfo) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverAreaCallback<InstrInfoCap,InstrInfoCap::Factory>(tInstr, this, 0, &InstrInfoCap::getInstr));
	add(new Cosmos::CapDriverAreaCallback<InstrInfoCap,InstrInfoCap::Factory>(tInstId,this, 0, &InstrInfoCap::getInstId));
	add(new Cosmos::CapDriverAreaCallback<InstrInfoCap,InstrInfoCap::Factory>(tTInfo, this, 0, &InstrInfoCap::getTInfo));
	add(new Cosmos::CapDriverAreaCallback<InstrInfoCap,InstrInfoCap::Factory>(tRsrc,  this, 0, &InstrInfoCap::getRsrc));

	add(new Cosmos::CapDriverSCallback<InstrInfoCap,InstrInfoCap::Factory>(tNameId,  this, 0, &InstrInfoCap::getName));
	add(new Cosmos::CapDriverSCallback<InstrInfoCap,InstrInfoCap::Factory>(tVRev,    this, 0, &InstrInfoCap::getVRev));
	add(new Cosmos::CapDriverSCallback<InstrInfoCap,InstrInfoCap::Factory>(tUniqId,  this, 0, &InstrInfoCap::getUniqId));
	add(new Cosmos::CapDriverSCallback<InstrInfoCap,InstrInfoCap::Factory>(tIndxName,this, 0, &InstrInfoCap::getIndxName));

	add(new Cosmos::CapDriverICallback<InstrInfoCap,InstrInfoCap::Factory>(tTypeId,  this, 0, &InstrInfoCap::getTypeId));
	add(new Cosmos::CapDriverICallback<InstrInfoCap,InstrInfoCap::Factory>(tItemId,  this, 0, &InstrInfoCap::getItemId));
	add(new Cosmos::CapDriverICallback<InstrInfoCap,InstrInfoCap::Factory>(tSlotId,  this, 0, &InstrInfoCap::getSlotId));
	add(new Cosmos::CapDriverICallback<InstrInfoCap,InstrInfoCap::Factory>(tBaseRsrc,this, 0, &InstrInfoCap::getBaseRsrc));
}

InstrInfoCap::Factory::~Factory()
{
}

void InstrInfoCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrInfoCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrInfoCap::Factory::getDescription() const 
{
	return _iInfoDescription;
}

InstrInfoCap *InstrInfoCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrInfoCap *dvr(static_cast<InstrInfoCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" instrumentInfo not available"),
					  "Area must be obtained through a Resource");
}

const Cosmos::CapRoute::Node *InstrInfoCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::InstrumentInfo &iInfo)
{
	cxt.setDriver(&_iInfoFactory, new InstrInfoCap(iInfo));
	return _iInfoFactory.getRouteNode(_iInfoCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrInfoCap::InstrInfoCap(const Core::InstrumentInfo &iInfo):
	CapDriver(_iInfoFactory), _iInfo(iInfo)
{
}

InstrInfoCap::~InstrInfoCap()
{
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrInfoCap::getInstr(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrConfigCap::Factory::stuff(val, _iInfo.getInstrBase());
}

const Cosmos::CapRoute::Node *InstrInfoCap::getInstId(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrIdCap::Factory::stuff(val, _iInfo.getId());
}

const Cosmos::CapRoute::Node *InstrInfoCap::getTInfo(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return InstrTypeCap::Factory::stuff(val, _iInfo.getTypeInfo());
}

const Cosmos::CapRoute::Node *InstrInfoCap::getRsrc(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return ResourceCap::Factory::stuff(val, _iInfo.getRsrcId());
}

void InstrInfoCap::getTypeId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _iInfo.getInstrTypeId();
}

void InstrInfoCap::getItemId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _iInfo.getInstrItemId();
}

void InstrInfoCap::getSlotId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _iInfo.getSlotId();
}

void InstrInfoCap::getBaseRsrc(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _iInfo.getBaseRsrc();
}

void InstrInfoCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iInfo.getName();
}

void InstrInfoCap::getVRev(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iInfo.getVRev();
}

void InstrInfoCap::getUniqId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iInfo.getUniqueId();
}

void InstrInfoCap::getIndxName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iInfo.getIndexName();
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrIdCap::Factory::Factory(): CapFactory(_iIdCapPath.str())
{
	if (this != &_iIdFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(InstrId) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tNameId,  this, 0, &InstrIdCap::getName));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tFullName,this, 0, &InstrIdCap::getFullName));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tVRev,    this, 0, &InstrIdCap::getFullVRev));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tVenName, this, 0, &InstrIdCap::getVenName));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tPartName,this, 0, &InstrIdCap::getPartName));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tVarId,   this, 0, &InstrIdCap::getVar));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tRevId,   this, 0, &InstrIdCap::getRev));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tPartNum, this, 0, &InstrIdCap::getPartNum));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tSerNum,  this, 0, &InstrIdCap::getSerNum));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tSwDvrNm, this, 0, &InstrIdCap::getSwDvrNm));
	add(new Cosmos::CapDriverSCallback<InstrIdCap,InstrIdCap::Factory>(tComment, this, 0, &InstrIdCap::getComment));
}

InstrIdCap::Factory::~Factory()
{
}

void InstrIdCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrIdCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrIdCap::Factory::getDescription() const 
{
	return _iIdDescription;
}

InstrIdCap *InstrIdCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrIdCap *dvr(static_cast<InstrIdCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 (cxt.getAreaName()+" instrumentId not available"),
				 "Area must be obtained through a Resource");
}

const Cosmos::CapRoute::Node *InstrIdCap::Factory::stuff(Cosmos::CapContext &cxt, const Core::InstrumentId &iId)
{
	cxt.setDriver(&_iIdFactory, new InstrIdCap(iId));
	return _iIdFactory.getRouteNode(_iIdCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrIdCap::InstrIdCap(const Core::InstrumentId &iId):
	CapDriver(_iIdFactory), _iId(iId)
{
}

InstrIdCap::~InstrIdCap()
{
}

//-----------------------------------------------------------------------------
void InstrIdCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.getName();
}

void InstrIdCap::getFullName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.getFullName();
}

void InstrIdCap::getFullVRev(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.getFullVRev();
}

void InstrIdCap::getVenName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.parentName();
}

void InstrIdCap::getPartName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.partName();
}

void InstrIdCap::getVar(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.variationId();
}

void InstrIdCap::getRev(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.revisionId();
}

void InstrIdCap::getPartNum(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.partNum();
}

void InstrIdCap::getSerNum(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.serialNum();
}

void InstrIdCap::getSwDvrNm(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.swDriver();
}

void InstrIdCap::getComment(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _iId.comment();
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
