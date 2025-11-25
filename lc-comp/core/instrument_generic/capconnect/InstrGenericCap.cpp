/*************************************************************************\
* (c) Copyright 2010-2016 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrGenericCap.h" // Assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "testerbus/capconnect/RegisterCap.h"
#include "testerbus/capconnect/ResourceCap.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/instrument/InstrumentPogoMap.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include <iomanip>

#include "EepromCap.h"
#include "FpgaCap.h"
#include "HistoryCap.h"
#include "I2cCap.h"
#include "JTagCap.h"
#include "SpiCap.h"
#include "UsbCap.h"

using namespace LTXC;
using Core::InstrGeneric::Cap::InstrGenericCap;
using Core::InstrGeneric::Cap::InstrModuleCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _iGenCapPath ("InstrGeneric.Instrument");
	const Cosmos::Token _iModCapPath ("InstrGeneric.Module");
	const Cosmos::Token _iTBusCapPath("TesterBus.Instrument");
	const Cosmos::Token _iTCfgCapPath("TesterBus.Instrument.Config");
	const Cosmos::Token _tCold("Cold");

	Cosmos::CapImpl::DriverDesc _iGenDescription("\
InstrGeneric::Instrument:  Provides access to Instrument data.");
	Cosmos::CapImpl::DriverDesc _iModDescription("\
InstrGeneric::Module:  Provides access to Module data.");

	Cosmos::CapImpl::CallbackToken tCfgFlgs("ConfigFlags", "Flags to modify what Config errors are reported");
	Cosmos::CapImpl::CallbackToken tCfgErrs("ConfigErrors","Config errors for selected instruments (Resource)");
	Cosmos::CapImpl::CallbackToken tIHist  ("History",     "Get History object");
	Cosmos::CapImpl::CallbackToken tCalSt  ("CalStorage",  "Get CalStorage eeprom object");
	Cosmos::CapImpl::CallbackToken tTemp   ("Temperature", "Instrument temperature, hot(0) / cold(1)");
	Cosmos::CapImpl::CallbackToken tItbl   ("InstrSelect", "Instrument access via InstrumentTable");
	Cosmos::CapImpl::CallbackToken tSelect ("Select",      "Index for item lookup");
	Cosmos::CapImpl::CallbackToken tRegBus ("RegisterBus", "selected RegisterBus");
	Cosmos::CapImpl::CallbackToken tEeprom ("Eeprom",      "selected Eeprom");
	Cosmos::CapImpl::CallbackToken tI2c    ("I2cBus",      "selected I2cBus");
	Cosmos::CapImpl::CallbackToken tSpiDbg ("SpiDebug",    "selected SpiBus for debug access");
	Cosmos::CapImpl::CallbackToken tJTag   ("JTagPort",    "selected JTagPort");
	Cosmos::CapImpl::CallbackToken tUsbP   ("UsbPort",     "selected USB Port");
	Cosmos::CapImpl::CallbackToken tIMod   ("Module",      "selected Module");
	Cosmos::CapImpl::CallbackToken tFpga   ("Fpga",        "selected Fpga");
	Cosmos::CapImpl::CallbackToken tPogo   ("ResourceItem","ResourceItem by relative index(int) / pogoName(string)");
	Cosmos::CapImpl::CallbackToken tMktg   ("MarketingName","Instrument Marketing Name");

	// Instanciate (register) our factories.
	InstrGenericCap::Factory _iGenFactory;
	InstrModuleCap::Factory  _iModFactory;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrGenericCap::Factory::Factory():
	CapFactory(_iGenCapPath.str())
{
	if (this != &_iGenFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(InstrConfig) only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapFactoryAnyCallback<InstrGenericCap::Factory> *itblCb;
	add(itblCb = new Cosmos::CapFactoryAnyCallback<InstrGenericCap::Factory>(tItbl,this));
	itblCb->addI(&InstrGenericCap::Factory::selectSlot,0,0,&InstrGenericCap::Factory::listSlots);
	itblCb->addArea(0,&InstrGenericCap::Factory::getInst);

    add(new Cosmos::CapDriverAreaCallback<InstrGenericCap,InstrGenericCap::Factory>(tIHist,this, 0, &InstrGenericCap::getIHist));
	add(new Cosmos::CapDriverAreaCallback<InstrGenericCap,InstrGenericCap::Factory>(tCalSt,this, 0, &InstrGenericCap::getCalSt));
	add(new Cosmos::CapDriverDCallback   <InstrGenericCap,InstrGenericCap::Factory>(tTemp ,this, 0, &InstrGenericCap::getTemp));

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tSelect,this));
	selCb->addI(&InstrGenericCap::setSelect,0);
	selCb->addS(&InstrGenericCap::setSelect,0);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *rbusCb;
	add(rbusCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tRegBus,this));
	rbusCb->addArea(0,&InstrGenericCap::getRegBus);
	rbusCb->addS(0,0,0,&InstrGenericCap::listRegBuss);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *eepCb;
	add(eepCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tEeprom,this));
	eepCb->addArea(0,&InstrGenericCap::getEeprom);
	eepCb->addS(0,0,0,&InstrGenericCap::listEeproms);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *i2cCb;
	add(i2cCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tI2c,this));
	i2cCb->addArea(0,&InstrGenericCap::getI2c);
	i2cCb->addS(0,0,0,&InstrGenericCap::listI2cBuss);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *jtagCb;
	add(jtagCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tJTag,this));
	jtagCb->addArea(0,&InstrGenericCap::getJTag);
	jtagCb->addS(0,0,0,&InstrGenericCap::listJTagPorts);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *usbpCb;
	add(usbpCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tUsbP,this));
	usbpCb->addArea(0,&InstrGenericCap::getUsbP);
	usbpCb->addS(0,0,0,&InstrGenericCap::listUsbPorts);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *spiCb;
	add(spiCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tSpiDbg,this));
	spiCb->addArea(0,&InstrGenericCap::getSpi);
	spiCb->addS(0,0,0,&InstrGenericCap::listSpiBuss);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *imodCb;
	add(imodCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tIMod,this));
	imodCb->addArea(0,&InstrGenericCap::getIMod);
	imodCb->addS(0,0,0,&InstrGenericCap::listModules);

	Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory> *pogoCb;
	add(pogoCb = new Cosmos::CapDriverAnyCallback<InstrGenericCap,InstrGenericCap::Factory>(tPogo,this));
	pogoCb->addArea(0,&InstrGenericCap::getPogoRItm);
	pogoCb->addS(0,0,0,&InstrGenericCap::listPogos);

	add(new Cosmos::CapFactorySCallback<InstrGenericCap::Factory>(tCfgErrs,this,0,0,0,&InstrGenericCap::Factory::getCfgErrs));
	add(new Cosmos::CapFactoryICallback<InstrGenericCap::Factory>(tCfgFlgs,this,&InstrGenericCap::Factory::setCfgFlgs, 0));
	add(new Cosmos::CapDriverSCallback <InstrGenericCap,InstrGenericCap::Factory>(tMktg ,this, 0, &InstrGenericCap::getMktgName));

	alias(_iTBusCapPath, _iGenCapPath); // Alias the Instrument cap to the TesterBus Instrument.
	alias(_iGenCapPath,  _iTCfgCapPath); // Add the InstrConfig base class capabilities to the instrument.
}

InstrGenericCap::Factory::~Factory()
{
}

void InstrGenericCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrGenericCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrGenericCap::Factory::getDescription() const 
{
	return _iGenDescription;
}

InstrGenericCap *InstrGenericCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrGenericCap *dvr(static_cast<InstrGenericCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	TesterBus::Cap::InstrConfigCap *ic(TesterBus::Cap::InstrConfigCap::Factory::find(cxt));
	if (ic) {
		Instrument *instr(dynamic_cast<Instrument*>(&ic->getObj()));
		if (instr) 
			return new InstrGenericCap(*instr,cxt,ic);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" Instrument not available"), 
					  "Area must be obtained through a Resource indexed to an Instrument");
}

const Cosmos::CapRoute::Node *InstrGenericCap::Factory::stuff(Cosmos::CapContext &cxt, Core::Instrument &instr)
{
	new InstrGenericCap(instr, cxt, 0);
	return _iGenFactory.getRouteNode(_iGenCapPath, cxt);
}

void InstrGenericCap::Factory::getCfgErrs(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	std::vector<std::string> errList;
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	for(SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
		HWContext::ResourcePusher push(hwc, *sItr);
		std::stringstream errDetail;
		Instrument &inst(sItr.getInstrument());
		if (!inst.isConfigured())
			errDetail<<"  Instr not configured: "<<inst.getStateString(inst.getBus().isAlive(hwc))<<std::endl;
		sItr.getInstrument().displayConfig(hwc,errDetail,(ConfigDisplay::Flags)(ConfigDisplay::Errors | _cfgFlags),"  ");
		if (!errDetail.str().empty()) {
			std::stringstream idDetail; // Get Instrument Name for message.
			sItr.getInstrument().displayConfig(hwc,idDetail,ConfigDisplay::Name);
			errList.push_back(idDetail.str());
			errList.back() += errDetail.str();
		}
	}

	arr.resize(errList.size()); // Move errors to return array.
	for(int i(0); i < errList.size(); ++i)
		arr[i] = errList[i];
}

namespace {
    class CapCxtIval : public Cosmos::CapContextMemory {
        int _ival;
    public:
        CapCxtIval(const std::string &s, int val): Cosmos::CapContextMemory(s), _ival(val) { }
        ~CapCxtIval() { }
        int getVal() const { return _ival; }
        CapCxtIval(const CapCxtIval&) = delete; // No copies
        CapCxtIval &operator=(const CapCxtIval&) = delete; // No assignment
    };
}

void InstrGenericCap::Factory::selectSlot(const Cosmos::Token &tok, int val, Cosmos::CapContext &cxt, bool)
{
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    if (iTbl.getAllSlots()[val])
        cxt.setSharedMemory(this, new CapCxtIval(tok.c_str(), val));
    else 
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
                          "TesterBus.Instrument.InstrSelect Slot not available", ("Slot="+std::to_string(val)));
}

void InstrGenericCap::Factory::listSlots(const Cosmos::Token&, Cosmos::ArrayOfInt &arr, int,int, Cosmos::CapContext&)
{
    Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    const Cosmos::BitMask &slist(iTbl.getAllSlots());
    int i(0);
    arr.resize(slist.numBits());
    for(auto sitr(slist.begin()); !sitr.atEnd(); ++sitr, ++i)
        arr[i] = *sitr;
}

const Cosmos::CapRoute::Node *InstrGenericCap::Factory::getInst(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
    int slot(-1);
    CapCxtIval *ival(dynamic_cast<CapCxtIval*>(cxt.getSharedMemory(this)));
    if (ival) {
        slot = ival->getVal();
        Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
        Core::Instrument *inst(iTbl.getInstrument(slot));
        if (inst)
            return stuff(val, *inst);
    }
    COSMOS_USER_THROW(Cosmos::RuntimeError, 
                      "TesterBus.Instrument.InstrSelect Instrument not available", ("Slot="+std::to_string(slot)));
    return 0;
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrGenericCap::InstrGenericCap(Core::Instrument &i, Cosmos::CapContext &cxt, Core::TesterBus::Cap::InstrConfigCap *ic):
	InstrConfigCap(i,cxt,ic), _instr(i)
{
	cxt.setDriver(&_iGenFactory, this);
}

InstrGenericCap::~InstrGenericCap()
{
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrGenericCap::getIHist(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).
	return InstrHistoryCap::Factory::stuff(val, _instr.getInstrHistory());
}

const Cosmos::CapRoute::Node *InstrGenericCap::getCalSt(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).
	return EepromCap::Factory::stuff(val, _instr.getCalStorage());
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrGenericCap::getRegBus(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	if (idx.isInt())
		return TesterBus::Cap::RegBusCap::Factory::stuff(val, _instr.getRegisterBusByIndex(idx.iVal()));

	return TesterBus::Cap::RegBusCap::Factory::stuff(val, _instr.getRegisterBusByName(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getEeprom(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return EepromCap::Factory::stuff(val, _instr.getEeprom(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getI2c(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return I2cBusCap::Factory::stuff(val, _instr.getBus().getI2cBus(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getSpi(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	SPI_Bus *bus(0);
	Indexer idx(*this);
	Cosmos::Token tname(idx.sVal().c_str());
	const InstrumentBusSM::SpiRawAccessTable &tbl(_instr.getBus().getSpiDebugAccess());
	for(int i(0); i<(int)tbl.size(); ++i)
		if (tname == tbl[i]->name().c_str()) 
			return SpiBusCap::Factory::stuff(val, *tbl[i]);

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
                      (_instr.getName()+":SpiBus not found"), ("BusName: "+idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getJTag(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return JTagPortCap::Factory::stuff(val, _instr.getBus().getJTagPort(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getUsbP(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return UsbPortCap::Factory::stuff(val, _instr.getBus().getUsbPort(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getIMod (const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return InstrModuleCap::Factory::stuff(val, _instr.getModule(idx.sVal()));
}

const Cosmos::CapRoute::Node *InstrGenericCap::getPogoRItm(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	TesterBusCap::getHWC(val, _instr.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	if (!idx.isInt()) 
		return TesterBus::Cap::RsrcItemCap::Factory::stuff(val, _instr.getResourceItem(idx.sVal()));

	const ResourceItem &rItem(ResourceManager::Reference().getResourceItem(_instr.getBaseRsrc()+idx.iVal()));
	if (rItem.currInstrumentBase() == &_instr)
		return TesterBus::Cap::RsrcItemCap::Factory::stuff(val, rItem);

	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" ResourceItem not available"), "");
}

void InstrGenericCap::getTemp(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	Resource rsrc(_instr.getRsrcId());
	HWContext::ResourcePusher push(hwc, rsrc);
	Indexer idx(*this);
	val = _instr.getBus().getTemp(hwc, idx.isInt() ? (idx.iVal() != 1) : (_tCold != idx.sVal().c_str()));
}

void InstrGenericCap::listRegBuss(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentBusSM::RegBusTable &ilist(_instr.getBus().getRegBuses());
	if (ilist.empty()) 
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->getName(false);
	}
}

void InstrGenericCap::listEeproms(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const Instrument::EepromList &ilist(_instr.getEeproms());
	if (ilist.empty())
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->getName();
	}
}

void InstrGenericCap::listI2cBuss(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentBusSM::I2cBusTable &ilist(_instr.getBus().getI2cBuses());
	if (ilist.empty())
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->name();
	}
}

void InstrGenericCap::listSpiBuss(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentBusSM::SpiRawAccessTable &ilist(_instr.getBus().getSpiDebugAccess());
	if (ilist.empty())
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->name();
	}
}

void InstrGenericCap::listJTagPorts(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentBusSM::JTagPortTable &ilist(_instr.getBus().getJTagPorts());
	if (ilist.empty())
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->name();
	}
}

void InstrGenericCap::listUsbPorts(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentBusSM::UsbPortTable &ilist(_instr.getBus().getUsbPorts());
	if (ilist.empty()) 
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i]->getName();
	}
}

void InstrGenericCap::listModules(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const Instrument::InstrModList &ilist(_instr.getModules());
	arr.resize(ilist.size()+1);
	arr[0] = _instr.getBus().getName();
	for(unsigned int i(0); i < ilist.size(); ++i)
		arr[i+1] = ilist[i]->getName();
}

void InstrGenericCap::listPogos(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const InstrumentPogoMap::PogoList ilist(_instr.getInstrInfo().getPogoMap().listPogos());
	if (ilist.empty())
		arr.clear();
	else {
		arr.resize(ilist.size());
		for(unsigned int i(0); i < ilist.size(); ++i)
			arr[i] = ilist[i];
	}
}

void InstrGenericCap::getMktgName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _instr.getMarketingName();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrModuleCap::Factory::Factory(): CapFactory(_iModCapPath.str())
{
	if (this != &_iModFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(InstrModule) only supports singleton existence.",
					 "Multiple existence requested");

	Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory> *selCb;
	add(selCb = new Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory>(tSelect,this));
	selCb->addI(&InstrModuleCap::setSelect,0);
	selCb->addS(&InstrModuleCap::setSelect,0);

	Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory> *fpgaCb;
	add(fpgaCb = new Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory>(tFpga ,this));
	fpgaCb->addArea(0,&InstrModuleCap::getFpga);
	fpgaCb->addS(0,0,0,&InstrModuleCap::listFpgas);

	Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory> *eepCb;
	add(eepCb = new Cosmos::CapDriverAnyCallback<InstrModuleCap,InstrModuleCap::Factory>(tEeprom,this));
	eepCb->addArea(0,&InstrModuleCap::getEeprom);
	eepCb->addS(0,&InstrModuleCap::listEeproms);

	alias(_iModCapPath,  _iTCfgCapPath); // Add the InstrConfig base class capabilities to the module.
	add(new Cosmos::CapDriverDCallback   <InstrModuleCap,InstrModuleCap::Factory>(tTemp ,this, 0, &InstrModuleCap::getTemp));
}

InstrModuleCap::Factory::~Factory()
{
}

void InstrModuleCap::Factory::doInit(Cosmos::CapContext&)
{
}

void InstrModuleCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &InstrModuleCap::Factory::getDescription() const 
{
	return _iModDescription;
}

InstrModuleCap *InstrModuleCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	InstrModuleCap *dvr(static_cast<InstrModuleCap*>(cxt.getDriver(this)));
	if (dvr) return dvr;
	TesterBus::Cap::InstrConfigCap *ic(TesterBus::Cap::InstrConfigCap::Factory::find(cxt));
	if (ic) {
		InstrumentModule *iMod(dynamic_cast<InstrumentModule*>(&ic->getObj()));
		if (iMod) 
			return new InstrModuleCap(*iMod,cxt,ic);
	}
	COSMOS_USER_THROW(Cosmos::RuntimeError, 
					  (cxt.getAreaName()+" InstrumentModule not available"), 
					  "Area must be obtained through a Resource indexed to an Instrument");
}

const Cosmos::CapRoute::Node *InstrModuleCap::Factory::stuff(Cosmos::CapContext &cxt, Core::InstrumentModule &iMod)
{
	new InstrModuleCap(iMod, cxt, 0);
	return _iModFactory.getRouteNode(_iModCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
InstrModuleCap::InstrModuleCap(Core::InstrumentModule &iMod, Cosmos::CapContext &cxt, Core::TesterBus::Cap::InstrConfigCap *ic):
	InstrConfigCap(iMod, cxt, ic), _iMod(iMod)
{
	cxt.setDriver(&_iModFactory, this);
}

InstrModuleCap::~InstrModuleCap()
{
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrModuleCap::getFpga(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _iMod.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	return FpgaCap::Factory::stuff(val, _iMod.getFpga(idx.sVal()));
}

void InstrModuleCap::listFpgas(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	const FpgaList &fList(_iMod.getFpgaList());
	arr.resize(fList.size());
	for(unsigned int i(0); i < fList.size(); ++i)
		arr[i] = fList[i]->getName();
}

//-----------------------------------------------------------------------------
const Cosmos::CapRoute::Node *InstrModuleCap::getEeprom(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	TesterBusCap::getHWC(val, _iMod.getRsrcId()); // Stuff a HWContext into the CapContext (ifNeeded).

	Indexer idx(*this);
	Core::Eeprom *eep(_iMod.findEeprom(idx.sVal()));
	if (eep) return EepromCap::Factory::stuff(val, *eep);
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (_iMod.getName()+" Eeprom not available"), ("Eeprom: "+idx.sVal()));
}

void InstrModuleCap::listEeproms(const Cosmos::Token&, std::string &names, Cosmos::CapContext&)
{
	names = "";
	_iMod.findEeprom("", &names);
}

void InstrModuleCap::getTemp(const Cosmos::Token&, double &val, Cosmos::CapContext &cxt)
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	Resource rsrc(_iMod.getRsrcId());
	HWContext::ResourcePusher push(hwc, rsrc);
	Indexer idx(*this);
	val = _iMod.getTemp(hwc, idx.isInt() ? (idx.iVal() != 1) : (_tCold != idx.sVal().c_str()));
}

//--------------------------------------------------------------------------------------------		
//--------------------------------------------------------------------------------------------		
