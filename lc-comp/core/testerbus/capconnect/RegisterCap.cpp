/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RegisterCap.h" // Assure can compile standalone.
#include "cap/worker/driver/CapDriverCapability.h"
#include "testerbus/resource/ResourceManager.h"
#include "ResourceCap.h" // For access to Resource object.
#include <iomanip>

using namespace LTXC;
using Core::TesterBus::Cap::RegBase;
using Core::TesterBus::Cap::RegisterCap;
using Core::TesterBus::Cap::ScatterBufCap;
using Core::TesterBus::Cap::RegBusCap;
using Core::TesterBus::Cap::HwStatItemCap;
using Core::TesterBus::Cap::RegXdbInfoCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _regCapPath ("TesterBus.Register");
	const Cosmos::Token _sbufCapPath("TesterBus.Register.ScatterBuffer");
	const Cosmos::Token _rbusCapPath("TesterBus.RegisterBus");
	const Cosmos::Token _hwstCapPath("TesterBus.RegisterBus.HwStatusItem");
	const Cosmos::Token _rXdbCapPath("TesterBus.RegisterBus.RegXdbInfo");

	Cosmos::CapImpl::DriverDesc _hwAccessDescription("\
TesterBus::Register driver:  Provides register Rd/Wr access to the HW. \
Support usage of TesterBus.Resource area for resource selection.");

	Cosmos::CapImpl::DriverDesc _scatBufDescription("\
TesterBus::Register.ScatterBuffer:  Provides mechanism to accumulate a \
series of register writes into a DMA'able buffer. The buffer is then DMA'd \
to the HW via TesterBus.Register.DmaScatter");

	Cosmos::CapImpl::DriverDesc _regBusDescription("\
TesterBus::RegisterBus:  A handle to the HW registerBus.  \
Obtained from an Instrument / Resource. \
Used to access predefined Hwstatus items and for passing to the Register interface.");

	Cosmos::CapImpl::DriverDesc _hwStatDescription("\
TesterBus::RegisterBus.HwStatusItem:  A handle to the predefined HwStatus items. \
Obtained from an Instrument RegisterBus.");

	Cosmos::CapImpl::DriverDesc _regXdbInfoDescription("\
TesterBus::RegisterBus.RegXdbInfo:  A handle to the RegXdbInfo object. \
Obtained from an Instrument RegisterBus by Function select, or by direct Token access. \
Indexing operations work from RegisterBus defined by context Resource.firstResourceItem.");

	Cosmos::CapImpl::CallbackToken tRBus("RegisterBus", "Non-Resource based registerBus to access");
	Cosmos::CapImpl::CallbackToken tRsrc("Resource", "Resource to access, establishes RegisterBus");
	Cosmos::CapImpl::CallbackToken tFunc("Function", "Function# to access, getarray returns list, getArea for info");
	Cosmos::CapImpl::CallbackToken tReg ("Hw",       "Access the selected Hw");
	Cosmos::CapImpl::CallbackToken tBlk ("Blk",      "Dma Blk access the selected Hw");

	Cosmos::CapImpl::CallbackToken tScat("DmaScatter", "Dma the given data as a scatter buffer.");
	Cosmos::CapImpl::CallbackToken tRawT("RawTable",   "Get a copy of the rawScatter table data.");
	Cosmos::CapImpl::CallbackToken tTDly("TagDelay", "Attach TagDelay to context delay, with accumulated WaitList. *Clears WaitList*");
	Cosmos::CapImpl::CallbackToken tWCnd("Wait.Condition", "Condition to wait for: true=1,false=0");
	Cosmos::CapImpl::CallbackToken tWItm("Wait.HwStatusItem", "Accumulate HwStatusItem, for condition/timeout, in WaitList.");
	Cosmos::CapImpl::CallbackToken tWTmo("Wait.TimeOut",   "Timeout for item/condition wait");

	Cosmos::CapImpl::CallbackToken tHydr ("Hydrant", "Is a hydrant register");
	Cosmos::CapImpl::CallbackToken tRWCtl("RWBitControl", "Has RWBitControls");
	Cosmos::CapImpl::CallbackToken tPath ("Path", "Get register namespace hierachy.");
	Cosmos::CapImpl::CallbackToken tACtl ("AllControl", "Control mask");
	Cosmos::CapImpl::CallbackToken tMask ("Mask", "Valid databits mask");
	Cosmos::CapImpl::CallbackToken tCtrl ("Control", "Control type / bits");
	Cosmos::CapImpl::CallbackToken tEfct ("Effect", "Get control data effect");

	//------------------------------------------------------------------
	Cosmos::CapImpl::CallbackToken tUid  ("Id",   "Object Id");
	Cosmos::CapImpl::CallbackToken tName ("Name", "Object/Field name");

	Cosmos::TokenCodeSet hStatTCodes;	// CodeSet for HwStatusTypes
	const Cosmos::TokenCode _hstatBsy("Busy",  Core::HwStatus::Busy,  hStatTCodes);
	const Cosmos::TokenCode _hstatErr("Error", Core::HwStatus::Error, hStatTCodes);
	const Cosmos::TokenCode _hstatInf("Info",  Core::HwStatus::Info,  hStatTCodes);

	Cosmos::CapImpl::CallbackToken tType  ("Type",      "Status type", hStatTCodes);
	Cosmos::CapImpl::CallbackToken tState ("State",     "Current state: true=1,false=0");
	Cosmos::CapImpl::CallbackToken tHwStat("HwStatusItem", "Registered HwStatus item");
	Cosmos::CapImpl::CallbackToken tBsRsrc("BaseRsrc",   "BaseResource num or RsrcItem for the bus");
	Cosmos::CapImpl::CallbackToken tRsrcId("RsrcGroup",  "Group of Resources owned by the bus");

	RegisterCap::Factory   _regFactory;  // Instanciate (register) the TesterBus::RegHwAccess  factory.
	ScatterBufCap::Factory _sbufFactory; // Instanciate (register) the TesterBus::ScatterBuuff factory.
	RegBusCap::Factory     _rbusFactory; // Instanciate (register) the TesterBus::RegisterBus  factory.
	HwStatItemCap::Factory _hwstFactory; // Instanciate (register) the TesterBus::HwStatusItem factory.
	RegXdbInfoCap::Factory _rXdbFactory; // Instanciate (register) the Xdb::RegisterInfo factory.
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RegBase::RegBase(Cosmos::CapFactory &parent):
	CapDriver(parent), _waitCond(Core::HwStatus::IsSet), _waitTimeout(0.1), _currFunc(0)
{
}

RegBase::~RegBase()
{
}

void RegBase::getBusName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getReg().getRegisterBusName();
}

//-----------------------------------------------------------------------------
void RegBase::setBus(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	Core::RegisterBus *bus(RegBusCap::Factory::find(value));
	if (!bus) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(RegisterBus) RegisterBus not available"),
						  ("AreaName= "+value.getAreaName()));

	RegBusCap::Factory::stuff(cxt, *bus); // Stuff RegisterBus into our context.
	getReg().setRegisterBus(*bus);
}

void RegBase::setRsrc(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::Resource *rsrc(ResourceCap::Factory::find(value));
	if (!rsrc) 
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(Resource) resource not available"),
						  ("AreaName= "+value.getAreaName()));

	ResourceCap::Factory::stuff(cxt, *rsrc);  // Stuff Resource and RegisterBus into our context.
	RegBusCap::Factory::stuff(cxt, rsrc->getRegisterBus());
	getReg().setResource(*rsrc);
}

void RegBase::setRsrc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	bool validRsrc;
	Core::Resource rsrc(name, &validRsrc);

	if (!validRsrc)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".set(Resource) undefined resource given"),
						  ("Resource= "+name));
	getReg().setResource(rsrc);
}

void RegBase::setFunc(const Cosmos::Token&, int val, Cosmos::CapContext&, bool vflg)
{
	_currFunc = val;
}

void RegBase::setFunc(const Cosmos::Token&, const std::string &name, Cosmos::CapContext &cxt, bool vflg)
{
	_currFunc = getReg().getRegisterTable().getReg(name.c_str()).getFunc();
}

void RegBase::getFuncs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
	XDB::RegisterTable::FuncSet sset;
	getReg().getRegisterTable().listRegFuncs(sset,true);
	int i(0);
	arr.resize(sset.size());
	for(XDB::RegisterTable::FuncSet::const_iterator itr(sset.begin()), eitr(sset.end());
		itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void RegBase::getFuncs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	XDB::RegisterTable::NameSet sset;
	getReg().getRegisterTable().listRegNames(sset,true);
	int i(0);
	arr.resize(sset.size());
	for(XDB::RegisterTable::NameSet::const_iterator itr(sset.begin()), eitr(sset.end());
		itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void RegBase::getFunc(const Cosmos::Token&, int &val, Cosmos::CapContext&) 
{
	val = _currFunc;
}

void RegBase::getFunc(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getReg().getRegisterTable().getReg(_currFunc).getName();
}

const Cosmos::CapRoute::Node *RegBase::getXdb(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	Core::RegisterBus *bus(RegBusCap::Factory::find(cxt));
	if (bus) RegBusCap::Factory::stuff(val, *bus); // Stuff RegisterBus into val context.
	return RegXdbInfoCap::Factory::stuff(val, getReg().getRegisterTable().getReg(_currFunc));
}

//-----------------------------------------------------------------------------
void RegBase::wrRegI(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) 
		getReg().write(_currFunc, val);
}

void RegBase::wrArrI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arr, int,int,
					Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) 
		getReg().dmaWrite(_currFunc, arr);
}

//-----------------------------------------------------------------------------
void RegBase::wrRegLL(const Cosmos::Token&, Cosmos::long64 val, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) 
		getReg().write64(_currFunc, val);
}

void RegBase::wrArrLL(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong &arr, int,int, 
					 Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) {
		Cosmos::ConstArrayOfInt tmp((const int*)arr.getBuffer(), arr.size()*2, false);
		getReg().dmaWrite(_currFunc, tmp);
	}
}

//-----------------------------------------------------------------------------
void RegBase::dmaScat(const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong &arr, int,int, 
						  Cosmos::CapContext &cxt, bool vflg)
{
	const ConstDmaScatterArray tbl(((const DmaScatterData*)arr.getBuffer()), arr.size(), false);
	if (!vflg) 
		getReg().dmaScatter(tbl);
}

void RegBase::dmaScat(const Cosmos::Token&, Cosmos::CapContext &value, Cosmos::CapContext &cxt)
{
	const Core::DmaScatterBuffer *sbuf(ScatterBufCap::Factory::find(value));
	if (sbuf) 
		getReg().dmaScatter(*sbuf);
	else
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(dmaScatter) scatter buffer not available"),
						  ("AreaName= "+value.getAreaName()));
}

//-----------------------------------------------------------------------------
void RegBase::setCond(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	_waitCond = val ? Core::HwStatus::IsSet : Core::HwStatus::IsClear;
}

void RegBase::setTout(const Cosmos::Token&, double val, Cosmos::CapContext&, bool)
{
	if (val > _waitTimeout) _waitTimeout = val;
}

void RegBase::addHwState(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	HwStatItemCap *item(HwStatItemCap::Factory::find(val)); // Get Item from value.
	if (!item)
		COSMOS_USER_THROW(Cosmos::RuntimeError, 
						  (cxt.getAreaName()+".setArea(HwStatusItem) HwStatus Item not available"),
						  ("AreaName= "+val.getAreaName()));

	_iStatTbl.push_back(HwStatus::Event(item->getItem(), _waitCond));
}

void RegBase::addHwState(const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	Core::HwStatus::ItemPtr item(getReg().getStatusItem(val));
	_iStatTbl.push_back(HwStatus::Event(item, _waitCond));
}

void RegBase::tagDelay(const Cosmos::Token&, double delay, Cosmos::CapContext &cxt, bool)
{
	Core::HwStatus::TagPtr dlyTag(getReg().getTag((unsigned int)(delay*1e6)));
	unsigned int usTimeout((unsigned int)(_waitTimeout*1e6));
	for (; !_iStatTbl.empty(); _iStatTbl.pop_back()) // Append all wait-for items to the delay tag.
		dlyTag->append(_iStatTbl.back(), usTimeout);
	TesterBusCap::getHWC(cxt).usDelay() |= dlyTag.get(); // Add our delay to the context.

	_waitCond    = Core::HwStatus::IsSet;
	_waitTimeout = 0.1;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RegisterCap::Factory::Factory():
	CapFactory(_regCapPath.str())
{
	if (this != &_regFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(Register) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverAreaCallback<RegisterCap,RegisterCap::Factory>(tRBus,this, &RegisterCap::setBus,0));
	add(new Cosmos::CapDriverSCallback<RegisterCap,RegisterCap::Factory>(tName,this,0,&RegisterCap::getBusName));

	Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory> *rsrcCb;
	add(rsrcCb = new Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory>(tRsrc,this));
	rsrcCb->addArea(&RegisterCap::setRsrc, 0);
	rsrcCb->addS(&RegisterCap::setRsrc, 0);

	Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory> *funcCb;
	add(funcCb = new Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory>(tFunc,this));
	funcCb->addI(&RegisterCap::setFunc, &RegisterCap::getFunc, 0, &RegisterCap::getFuncs);
	funcCb->addS(&RegisterCap::setFunc, &RegisterCap::getFunc, 0, &RegisterCap::getFuncs);
	funcCb->addArea(0, &RegisterCap::getXdb);

	Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory> *hwCb;
	add(hwCb = new Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory>(tReg,this));
	hwCb->addI (&RegisterCap::wrRegI,  &RegisterCap::rdRegI,  &RegisterCap::wrArrI,  &RegisterCap::rdArrI);
	hwCb->addLL(&RegisterCap::wrRegLL, &RegisterCap::rdRegLL, &RegisterCap::wrArrLL, &RegisterCap::rdArrLL);

	Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory> *scatCb;
	add(scatCb = new Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory>(tScat,this));
	scatCb->addArea(&RegisterCap::dmaScat, &RegisterCap::getScat);
	scatCb->addLL(0,0,&RegisterCap::dmaScat);

	add(new Cosmos::CapDriverICallback<RegisterCap,RegisterCap::Factory>(tBlk,this,0,0,
																&RegisterCap::wrBlkI,&RegisterCap::rdBlkI));

	add(new Cosmos::CapDriverBCallback<RegisterCap,RegisterCap::Factory>(tWCnd,this, &RegisterCap::setCond,0));
	add(new Cosmos::CapDriverDCallback<RegisterCap,RegisterCap::Factory>(tWTmo,this, &RegisterCap::setTout,0));

	Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory> *hsCb;
	add(hsCb = new Cosmos::CapDriverAnyCallback<RegisterCap,RegisterCap::Factory>(tWItm,this));
	hsCb->addArea(&RegisterCap::addHwState,0);
	hsCb->addS   (&RegisterCap::addHwState,0);

	add(new Cosmos::CapDriverDCallback<RegisterCap,RegisterCap::Factory>(tTDly,this, &RegisterCap::tagDelay,0));
}

RegisterCap::Factory::~Factory()
{
}

void RegisterCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RegisterCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RegisterCap::Factory::getDescription() const 
{
	return _hwAccessDescription;
}

RegisterCap *RegisterCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RegisterCap *dvr(static_cast<RegisterCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RegisterCap);
	return dvr;
}

//--------------------------------------------------------------------------------------------		
RegisterCap::RegisterCap():
	RegBase(_regFactory)
{
}

RegisterCap::~RegisterCap()
{
}

//--------------------------------------------------------------------------------------------		
void RegisterCap::rdRegI(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	val = getReg().read(_currFunc);
}

void RegisterCap::rdArrI(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int len, Cosmos::CapContext &cxt)
{
	arr.resize(len);
	getReg().dmaRead(_currFunc, arr);
}

void RegisterCap::rdRegLL(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext &cxt)
{
	val = getReg().read64(_currFunc);
}

void RegisterCap::rdArrLL(const Cosmos::Token&, Cosmos::ArrayOfLongLong &arr, int,int len, Cosmos::CapContext &cxt)
{
	arr.resize(len);
	Cosmos::ArrayOfInt tmp((int*)arr.getBuffer(), arr.size()*2, false);
	getReg().dmaRead(_currFunc, tmp);
}

void RegisterCap::wrBlkI(const Cosmos::Token&, const Cosmos::ConstArrayOfInt &arr, int,int len, Cosmos::CapContext &cxt, bool vflg)
{
	if (!vflg) 
		getReg().postMemBlkWrite(_currFunc, arr);
}

void RegisterCap::rdBlkI(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int len, Cosmos::CapContext &cxt)
{
	arr.resize(len);
	getReg().postMemBlkRead(_currFunc, arr);
}

const Cosmos::CapRoute::Node *RegisterCap::getScat(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return ScatterBufCap::Factory::stuff(val, getReg());
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
ScatterBufCap::Factory::Factory(): 
	CapFactory(_sbufCapPath.str())
{
	if (this != &_sbufFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(ScatterBuffer) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverAreaCallback<ScatterBufCap,ScatterBufCap::Factory>(tRBus,this, &ScatterBufCap::setBus,0));
	add(new Cosmos::CapDriverSCallback<ScatterBufCap,ScatterBufCap::Factory>(tName,this,0,&ScatterBufCap::getBusName));

	add(new Cosmos::CapDriverLLCallback<ScatterBufCap,ScatterBufCap::Factory>(tRawT,this,0,0,0,&ScatterBufCap::rawTbl));

	Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory> *rsrcCb;
	add(rsrcCb = new Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory>(tRsrc,this));
	rsrcCb->addArea(&ScatterBufCap::setRsrc, 0);
	rsrcCb->addS(&ScatterBufCap::setRsrc, 0);

	Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory> *funcCb;
	add(funcCb = new Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory>(tFunc,this));
	funcCb->addI(&ScatterBufCap::setFunc, &ScatterBufCap::getFunc, 0, &ScatterBufCap::getFuncs);
	funcCb->addS(&ScatterBufCap::setFunc, &ScatterBufCap::getFunc, 0, &ScatterBufCap::getFuncs);
	funcCb->addArea(0, &ScatterBufCap::getXdb);

	Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory> *hwCb;
	add(hwCb = new Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory>(tReg,this));
	hwCb->addI (&ScatterBufCap::wrRegI,  0, &ScatterBufCap::wrArrI,  0);
	hwCb->addLL(&ScatterBufCap::wrRegLL, 0, &ScatterBufCap::wrArrLL, 0);

	Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory> *scatCb;
	add(scatCb = new Cosmos::CapDriverAnyCallback<ScatterBufCap,ScatterBufCap::Factory>(tScat,this));
	scatCb->addArea(&ScatterBufCap::dmaScat, 0);
	scatCb->addLL(0,0,&ScatterBufCap::dmaScat);
}

ScatterBufCap::Factory::~Factory()
{
}

void ScatterBufCap::Factory::doInit(Cosmos::CapContext&)
{
}

void ScatterBufCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &ScatterBufCap::Factory::getDescription() const 
{
	return _scatBufDescription;
}

ScatterBufCap *ScatterBufCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	ScatterBufCap *dvr(static_cast<ScatterBufCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" ScatterBuffer not available"), 
					  "Area only available from a Register");
}

const Core::DmaScatterBuffer *ScatterBufCap::Factory::find(Cosmos::CapContext &cxt)
{
	ScatterBufCap *dvr(static_cast<ScatterBufCap*>(cxt.getDriver(&_sbufFactory)));
	if (dvr) return &dvr->refBuf();
	return 0;
}

const Cosmos::CapRoute::Node *ScatterBufCap::Factory::stuff(Cosmos::CapContext &cxt, Core::Register &p)
{	// Stuff new driver into the context, referencing the given driver/rsrc.
	cxt.setDriver(&_sbufFactory, new ScatterBufCap(p));
	return _sbufFactory.getRouteNode(_sbufCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
ScatterBufCap::ScatterBufCap(Core::Register &reg):
	RegBase(_sbufFactory), _scatBuf(reg)
{
}

ScatterBufCap::~ScatterBufCap()
{
}

void ScatterBufCap::rawTbl(const Cosmos::Token&, Cosmos::ArrayOfLongLong &arr, int,int, Cosmos::CapContext&)
{
	Cosmos::ConstArrayOfLongLong buf((Cosmos::long64*)_scatBuf.rawTable().getBuffer(), 
									 _scatBuf.rawTable().size(), false);
	arr = buf; // return a copy of our internal scatter table.
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
RegBusCap::Factory::Factory():
	CapFactory(_rbusCapPath.str())
{
	if (this != &_rbusFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(RegisterBus) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverICallback<RegBusCap,RegBusCap::Factory>(tUid,  this, 0,&RegBusCap::getBusId));
	add(new Cosmos::CapDriverSCallback<RegBusCap,RegBusCap::Factory>(tName, this, 0,&RegBusCap::getBusName));

	Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory> *hwstCb;
	add(hwstCb = new Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory>(tHwStat,this));
	hwstCb->addArea(0,&RegBusCap::getStatus);
	hwstCb->addS(&RegBusCap::selectStatItem,0,0,&RegBusCap::getStatusItems);

	Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory> *brCb;
	add(brCb = new Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory>(tBsRsrc,this));
	brCb->addArea(0,&RegBusCap::getBaseRItem);
	brCb->addI(0,&RegBusCap::getBaseRsrc);

	Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory> *ridCb;
	add(ridCb = new Cosmos::CapDriverAnyCallback<RegBusCap,RegBusCap::Factory>(tRsrcId,this));
	ridCb->addArea(0,&RegBusCap::getRsrcId);
	ridCb->addS(0,&RegBusCap::getRsrcId);
}

RegBusCap::Factory::~Factory()
{
}

void RegBusCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RegBusCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RegBusCap::Factory::getDescription() const 
{
	return _regBusDescription;
}

RegBusCap *RegBusCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RegBusCap *dvr(static_cast<RegBusCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
    const Core::Resource &rsrc(TesterBusCap::getHWC(cxt).getResource());
    Core::RegisterBus *rbus(rsrc.currRegisterBus()); // get single bus related resource, if mixed Null is returned.
	if (rbus) {
        cxt.setDriver(&_rbusFactory, dvr = new RegBusCap(*rbus));
        return dvr;
    }
    std::stringstream detail;
    if (rsrc.empty()) detail<<"Resource not defined in context.";
    else detail<<"Context resource: "<<rsrc.getName()<<" defines multiple registerBuss";
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" RegisterBus not available"), detail.str());
}

Core::RegisterBus *RegBusCap::Factory::find(Cosmos::CapContext &cxt)
{
	RegBusCap *dvr(static_cast<RegBusCap*>(cxt.getDriver(&_rbusFactory)));
	if (dvr) return &dvr->getBus();
    return TesterBusCap::getHWC(cxt).getResource().currRegisterBus(); // get single bus related resource, if mixed Null is returned.
}

const Cosmos::CapRoute::Node *RegBusCap::Factory::stuff(Cosmos::CapContext &cxt, Core::RegisterBus &rbus)
{	// Stuff new driver into the context, referencing the given regBus.
	cxt.setDriver(&_rbusFactory, new RegBusCap(rbus));
	return _rbusFactory.getRouteNode(_rbusCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
RegBusCap::RegBusCap(Core::RegisterBus &rbus):
	CapDriver(_rbusFactory), _busRef(rbus)
{
}

RegBusCap::~RegBusCap()
{
}

//--------------------------------------------------------------------------------------------		
void RegBusCap::getBusId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = getBus().getUid();
}

void RegBusCap::getBusName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = getBus().getName(true);
}

void RegBusCap::selectStatItem(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_statItemName = val;
}

const Cosmos::CapRoute::Node *RegBusCap::getStatus(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return HwStatItemCap::Factory::stuff(val, getBus().getStatusItem(_statItemName));
}

void RegBusCap::getStatusItems(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	getBus().getStatusItems(arr);
}

void RegBusCap::getBaseRsrc(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
	val = getBus().getBaseRsrc();
}

const Cosmos::CapRoute::Node *RegBusCap::getBaseRItem(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
	return RsrcItemCap::Factory::stuff(val, ResourceManager::Reference().getResourceItem(getBus().getBaseRsrc()));
}

void RegBusCap::getRsrcId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
	val = getBus().getRsrcId().getName();
}

const Cosmos::CapRoute::Node *RegBusCap::getRsrcId(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&) {
	return ResourceCap::Factory::stuff(val, getBus().getRsrcId());
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
HwStatItemCap::Factory::Factory():
	CapFactory(_hwstCapPath.str())
{
	if (this != &_hwstFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(HwStatusItem) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<HwStatItemCap,HwStatItemCap::Factory>(tName,  this, 0,&HwStatItemCap::getName));
	add(new Cosmos::CapDriverSCallback<HwStatItemCap,HwStatItemCap::Factory>(tType,  this, 0,&HwStatItemCap::getType));
	add(new Cosmos::CapDriverBCallback<HwStatItemCap,HwStatItemCap::Factory>(tState, this, 0,&HwStatItemCap::getState));
}

HwStatItemCap::Factory::~Factory()
{
}

void HwStatItemCap::Factory::doInit(Cosmos::CapContext&)
{
}

void HwStatItemCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &HwStatItemCap::Factory::getDescription() const 
{
	return _hwStatDescription;
}

HwStatItemCap *HwStatItemCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	HwStatItemCap *dvr(static_cast<HwStatItemCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" HwStatusItem not available"), 
					  "Area only available from a RegisterBus object");
}

HwStatItemCap *HwStatItemCap::Factory::find(Cosmos::CapContext &cxt)
{
	return static_cast<HwStatItemCap*>(cxt.getDriver(&_hwstFactory));
}

const Cosmos::CapRoute::Node *HwStatItemCap::Factory::stuff(Cosmos::CapContext &cxt, Core::HwStatus::ItemPtr p)
{	// Stuff new driver into the context, referencing the given regBus.
	cxt.setDriver(&_hwstFactory, new HwStatItemCap(p));
	return _hwstFactory.getRouteNode(_hwstCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
HwStatItemCap::HwStatItemCap(Core::HwStatus::ItemPtr p):
	CapDriver(_hwstFactory), _item(p)
{
}

HwStatItemCap::~HwStatItemCap()
{
}

//--------------------------------------------------------------------------------------------		
void HwStatItemCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _item->getName();
}

void HwStatItemCap::getType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = hStatTCodes.name(_item->getType());
}

void HwStatItemCap::getState(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _item->isSet();
}

//-------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------		
RegXdbInfoCap::Factory::Factory():
	CapFactory(_rXdbCapPath.str())
{
	if (this != &_rXdbFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "TesterBus::CapFactory(RegXdbInfo) only supports singleton existence.",
					 "Multiple existence requested");

	// Register our callbacks.
	add(new Cosmos::CapDriverSCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tPath,this,0,&RegXdbInfoCap::getPath));
	add(new Cosmos::CapDriverICallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tMask,this,0,&RegXdbInfoCap::getMask));

	Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory> *fCb;
	add(fCb = new Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tFunc,this));
	fCb->addI(&RegXdbInfoCap::setFunc,&RegXdbInfoCap::getFunc,0,&RegXdbInfoCap::getFuncs);
	fCb->addS(&RegXdbInfoCap::setFunc,&RegXdbInfoCap::getFunc,0,&RegXdbInfoCap::getFuncs);

	Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory> *rsCb;
	add(rsCb = new Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tRsrc,this));
	rsCb->addB(0,&RegXdbInfoCap::hasRsrcs);
	rsCb->addI(0,0,0,&RegXdbInfoCap::getRsrcs);
	rsCb->addS(0,0,0,&RegXdbInfoCap::getRsrcs);

	Cosmos::Token aTok;
	std::string rwcAName(getName()+"."+tRWCtl.str());
	aTok = rwcAName.c_str();
	add(new Cosmos::CapDriverBCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tRWCtl,this,0,&RegXdbInfoCap::hasRWCtl));
	add(aTok, new Cosmos::CapDriverICallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tACtl,this,0,&RegXdbInfoCap::getACtrl));
	add(aTok, new Cosmos::CapDriverICallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tMask,this,0,&RegXdbInfoCap::getAMask));
	Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory> *rcCb;
	add(aTok, rcCb = new Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tCtrl,this));
	rcCb->addI(&RegXdbInfoCap::setCntrl,&RegXdbInfoCap::getCMask);
	rcCb->addS(0,&RegXdbInfoCap::getCType);
	add(aTok, new Cosmos::CapDriverICallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tEfct,this,0,&RegXdbInfoCap::getEffct));

	std::string hydAName(getName()+"."+tHydr.str());
	aTok = hydAName.c_str();
	add(new Cosmos::CapDriverBCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tHydr,this,0,&RegXdbInfoCap::isHydr));
	add(aTok, new Cosmos::CapDriverICallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tMask,this,0,&RegXdbInfoCap::getHMask));
	Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory> *hyCb;
	add(aTok, hyCb = new Cosmos::CapDriverAnyCallback<RegXdbInfoCap,RegXdbInfoCap::Factory>(tFunc,this));
	hyCb->addI(0,&RegXdbInfoCap::getHFunc);
	hyCb->addS(0,&RegXdbInfoCap::getHFunc);
	hyCb->addArea(0,&RegXdbInfoCap::getHXdb);
}

RegXdbInfoCap::Factory::~Factory()
{
}

void RegXdbInfoCap::Factory::doInit(Cosmos::CapContext&)
{
}

void RegXdbInfoCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &RegXdbInfoCap::Factory::getDescription() const 
{
	return _regXdbInfoDescription;
}

RegXdbInfoCap *RegXdbInfoCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	RegXdbInfoCap *dvr(static_cast<RegXdbInfoCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(this, dvr = new RegXdbInfoCap);
	return dvr;
}

const Cosmos::CapRoute::Node *RegXdbInfoCap::Factory::stuff(Cosmos::CapContext &cxt, const XDB::RegisterInfo &inf)
{	// Stuff new driver into the context, referencing the given regXdbInfo item
	cxt.setDriver(&_rXdbFactory, new RegXdbInfoCap(inf));
	return _rXdbFactory.getRouteNode(_rXdbCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
RegXdbInfoCap::RegXdbInfoCap(const XDB::RegisterInfo &inf):
	CapDriver(_rXdbFactory), _cntrl(0), _info(&inf)
{
}

RegXdbInfoCap::~RegXdbInfoCap()
{
}

//--------------------------------------------------------------------------------------------		
Core::RegisterBus &RegXdbInfoCap::getBus(Cosmos::CapContext &cxt) const
{
	Core::RegisterBus *bus(RegBusCap::Factory::find(cxt));
	if (!bus)
		bus = &TesterBusCap::getHWC(cxt).getResource().getFirstResourceItem().getRegisterBus();

	return *bus;
}

//--------------------------------------------------------------------------------------------		
void RegXdbInfoCap::setFunc (const Cosmos::Token&, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	_info = &XDB::RegisterInfo::nullReg(); // Null out current selection.
	_info = &getBus(cxt).getRegisterTable().getReg(val.c_str());
}

void RegXdbInfoCap::setFunc (const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
	_info = &XDB::RegisterInfo::nullReg(); // Null out current selection.
	_info = &getBus(cxt).getRegisterTable().getReg(val);
}

void RegXdbInfoCap::getFuncs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	XDB::RegisterTable::FuncSet sset;
	getBus(cxt).getRegisterTable().listRegFuncs(sset,true);
	int i(0);
	arr.resize(sset.size());
	for(XDB::RegisterTable::FuncSet::const_iterator itr(sset.begin()), eitr(sset.end());
		itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

void RegXdbInfoCap::getFuncs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	XDB::RegisterTable::NameSet sset;
	getBus(cxt).getRegisterTable().listRegNames(sset,true);
	int i(0);
	arr.resize(sset.size());
	for(XDB::RegisterTable::NameSet::const_iterator itr(sset.begin()), eitr(sset.end());
		itr != eitr; ++itr, ++i)
		arr[i] = *itr;
}

//----------------------------------------------------
void RegXdbInfoCap::getPath (const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	const XDB::RegisterTable &tbl(getBus(cxt).getRegisterTable());
	const XDB::RegisterInfo *reg(tbl.findReg(_info->getFunc()));
	if (reg != _info) val = "Not Found";
	else {
		val = "NeedsWork";
	}
}

void RegXdbInfoCap::getFunc (const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _info->getName();
}

void RegXdbInfoCap::getFunc (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _info->getFunc();
}

void RegXdbInfoCap::getMask (const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _info->controlableBits();
}

//----------------------------------------------------
void RegXdbInfoCap::hasRsrcs(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _info->getRsrcs().any();
}

void RegXdbInfoCap::getRsrcs(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_info->getRsrcs().empty()) {
		arr.clear();
		return;
	}
	int i(0);
	int baseRsrc(getBus(cxt).getBaseRsrc());
	arr.resize(_info->getRsrcs().numBits());
	for(Cosmos::BitMask::iterator itr(_info->getRsrcs().begin()); !itr.atEnd(); ++itr, ++i)
		arr[i] = baseRsrc + *itr;
}

void RegXdbInfoCap::getRsrcs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_info->getRsrcs().empty()) {
		arr.clear();
		return;
	}
	Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
	int i(0);
	int baseRsrc(getBus(cxt).getBaseRsrc());
	arr.resize(_info->getRsrcs().numBits());
	for(Cosmos::BitMask::iterator itr(_info->getRsrcs().begin()); !itr.atEnd(); ++itr, ++i)
		arr[i] = rmgr.getResourceItem(baseRsrc + *itr).getName();
}

//----------------------------------------------------
void RegXdbInfoCap::hasRWCtl(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _info->bitControl().allControl() != 0;
}

void RegXdbInfoCap::getACtrl(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _info->bitControl().allControl();
}

void RegXdbInfoCap::getAMask(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _info->bitControl().allManaged();
}

void RegXdbInfoCap::setCntrl(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_cntrl = val;
}

void RegXdbInfoCap::getEffct(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	unsigned int tmp(0xffffffff);
	val = _info->calcReadExpect(_cntrl, tmp);
}

void RegXdbInfoCap::getCType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _info->bitControl().getControlType(_cntrl);
}

void RegXdbInfoCap::getCMask(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _info->bitControl().getControlAffect(_cntrl);
}

//----------------------------------------------------
void RegXdbInfoCap::isHydr  (const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	val = _info->memHydrant() != 0;
}

void RegXdbInfoCap::getHFunc(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (!_info->memHydrant()) val.clear();
	else 
		val = getBus(cxt).getRegisterTable().getReg(_info->memHydrant()->hydPtrReg()).getName();
}

void RegXdbInfoCap::getHFunc(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_info->memHydrant()) val = -1;
	else 
		val = _info->memHydrant()->hydPtrReg();
}

void RegXdbInfoCap::getHMask(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_info->memHydrant()) val = 0;
	else 
		val = _info->memHydrant()->addrField();
}

const Cosmos::CapRoute::Node *RegXdbInfoCap::getHXdb(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	if (_info->memHydrant()) {
		Core::RegisterBus *bus(RegBusCap::Factory::find(cxt));
		if (bus) RegBusCap::Factory::stuff(val, *bus); // Stuff RegisterBus into val context.
		return Factory::stuff(val, getBus(cxt).getRegisterTable().getReg(_info->memHydrant()->hydPtrReg()));
	}

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+":getHydrant() Register is not a Hydrant"),
					  ("Reg= "+_info->getName()));
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
