/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "instrument_generic/caldata/CalDataCharacterizer.h"
#include "instrument_generic/fpga/FpgaLoader.h"
#include "testerbus/instrument/InstrumentPogoMap.h"
#include <map>
#include "testerbus/itacap/ItaFactory.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "cosmlib/string_util/OStreamFlags.h"

#include "InstrumentBusSM.h"
#include "IdEeprom.h"

#include <memory>


using namespace LTXC;
using Core::Instrument;
//-------------------------------------------------------------------------------
Instrument::Instrument(const Core::InstrumentId &brdId): 
	_busSM(0), _idEep(0), _iHist(0), _calStore(0)
{
	_instrInfo._instrId = brdId;
	_instrInfo._parent  = this;

	// Establish initial name for proper error messages during instanciation.
	//  Name is updated at registerCore once instrument is fully instantiated.
	_instrInfo._name    = getId().getFullName();
}

Instrument::~Instrument()
{
	for(ResourceItemList::iterator itr(_instrRsrcs.begin()), 
			eitr(_instrRsrcs.end()); itr != eitr; ++itr)
		delete *itr;
}

//----------------------------------------------------
Core::IdEeprom &Instrument::getIdEeprom() const {
	if (_idEep) return *_idEep;

	COSMOS_THROW(Cosmos::RuntimeError, ("Config::"+getInstrName()+" configErr"), 
				 "IdEeprom not available.");
}

Core::InstrumentHistory &Instrument::getInstrHistory() const
{
	if (_iHist) return *_iHist;

	COSMOS_THROW(Cosmos::RuntimeError, ("Config::"+getInstrName()+" configErr"), 
				 "Instrument History not available.");
}

Core::Eeprom &Instrument::getCalStorage() const {
	if (_calStore) return *_calStore;

	COSMOS_THROW(Cosmos::RuntimeError, ("Config::"+getInstrName()+" configErr"), 
				 "CalStore Eeprom not available.");
}

Core::InstrumentBusSM &Instrument::getBus() const
{
	if (_busSM) return *_busSM;

	COSMOS_THROW(Cosmos::RuntimeError, ("Config::"+getInstrName()+" configErr"), 
				 "BusSM module not available.");
}

Core::RegisterBus &Instrument::getRegisterBusByName(const std::string &name) const
{
	return getBus().getRegisterBus(name);
}

Core::RegisterBus &Instrument::getRegisterBusByIndex(int idx) const
{
	const InstrumentBusSM::RegBusTable &regTbl(getBus().getRegBuses());
	if ((idx >= 0) && (idx < (int)regTbl.size())) return *regTbl[idx];

	std::stringstream detail;
	detail <<"BusIndex "<<idx<<" not available";
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+" registerBus access error"), detail.str());
}

Instrument::InstrModList Instrument::listModules(bool includeBus) const
{
	const InstrModList &mods(getModules());
	InstrModList myList;
	if (includeBus) {			// Put modules in order of Bus/Others.
		myList.push_back(&getBus());
		std::copy(mods.begin(), mods.end(), std::back_inserter(myList));
	}
	else myList = mods;
	return myList;
}

Core::InstrumentModule *Instrument::findModule(std::string const &modName) const
{
	if (_busSM) {
		Core::InstrumentModule &bus(getBus());
		if (modName == bus.getName()) return &bus;
	}
	const InstrModList &mods(getModules());
	for(InstrModList::const_iterator mod(mods.begin()),
			modEnd(mods.end()); mod != modEnd; ++mod)
		if (modName == (*mod)->getName()) return (*mod);
	return 0;
}

Core::InstrumentModule &Instrument::getModule(std::string const &modName) const
{
	InstrumentModule *mod(findModule(modName));
	if (mod) return *mod;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+" Module not available"), ("Module: "+modName));
}

Core::Eeprom *Instrument::findEeprom(std::string const &eepName) const
{
	const EepromList &ilist(getEeproms());
	for(EepromList::const_iterator eep(ilist.begin()), 
			eepEnd(ilist.end()); eep != eepEnd; ++eep)
		if (eepName == (*eep)->getName()) return (*eep);
	return 0;
}

Core::Eeprom &Instrument::getEeprom(std::string const &eepName) const
{
	Eeprom *eep(findEeprom(eepName));
	if (eep) return *eep;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+" Eeprom not available"), ("Eeprom: "+eepName));
}

//----------------------------------------------------
bool Instrument::registerDrivers() 
{
	instantiateDrivers(); // Call instrument specific method.

	// Then for each ItaFactory, call it's update dependencies method.  
	//  Factories/drivers that have a hard dependence on other drivers
	//  can update a direct access reference for optimized throughput.
	const InstrumentTypeInfo &tInfo(getInstrTypeInfo());
	std::vector<std::string> dvrList;
	tInfo.getFactoryList(dvrList);
	for(unsigned int i = 0; (i < dvrList.size()); ++i)
		tInfo.getFactory(dvrList[i].c_str()).updateDependencies();

	return true;
}

//-----------------------------------------------------------------------------
//xxxx void Instrument::getThreadableRsrcTable(Core::ThreadableRsrcTable &threadRsrcs)
//xxxx{
//xxxx	threadRsrcs.clear(); // Default is threadable item per-board.
//xxxx}

//-----------------------------------------------------------------------------
void Instrument::_dispConfig(Core::HWContext &hwc, std::ostream &str, 
							 Core::ConfigDisplay::Flags fFlgs, const std::string &offs) const
{
	getBus().displayConfig(hwc, str, fFlgs, offs);
	for (InstrModList::const_iterator mod(_modList.begin()), 
			 modEnd(_modList.end()); mod != modEnd; ++mod)
		if ((*mod)->doesExist()) (*mod)->displayConfig(hwc, str, fFlgs, offs);
}

//-----------------------------------------------------------------------------
const Core::ResourceItem &Instrument::getResourceItem(const std::string &pogoId) const
{
	const ResourceItem *rItem = getInstrInfo().getPogoMap().findResourceItem(pogoId);
	if (rItem != 0) return *rItem;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+" not a defined resource"), ("Pogo: "+pogoId));
}

std::string Instrument::getPogoId(const Core::ResourceItem &rItem)
{
	std::string pname(getInstrInfo().getPogoMap().getPogo(rItem));
	if (!pname.empty()) return pname;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getInstrName()+" not a resource of instrument"), 
				 ("Rsrc: "+rItem.getName()));
}

//-----------------------------------------------------------------------------
void Instrument::displayConfig(Core::HWContext &context, std::ostream &str, 
							   Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
	InstrCal *ical(InstrCal::findCalTable(getSlotId()));
	if(Cosmos::OStreamFlags::isXml(str)) { // For XML, Display everything requested in one pass.
		str << "  <"<<xmlTagName()<<">"<<std::endl;
		std::string offs("    ");
		if (flgs & ConfigDisplay::Id || flgs & ConfigDisplay::Name)
		  str << offs << *this << std::endl;
		_dispConfig(context, str, flgs, offs);
#if 0
		// SPR 160590:  Temporarily suppress cal state error messages, until DCV
		// has a strategy for preventing and handling them.
		if (ical && (ical->getCalState() != InstrCal::STATUS_OK)) 
			str<<offs<<"<CalDataErr>"<<ical->getCalStateString()<<"</CalDataErr>"<<std::endl;
#endif
		displayExtra(context, str, flgs, offs);
		str <<"  </"<<xmlTagName()<<">"<<std::endl;
		return;
	}

	std::string offs(offsIn);
	if (flgs & ConfigDisplay::Id) {
		str << offs << *this << std::endl;
		offs += "  ";
	}
	else if (flgs & ConfigDisplay::Name) {
		str << offs << getInstrInfo() << std::endl;
		offs += "  ";
	}
	if (flgs & ConfigDisplay::Errors) {
		_dispConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::Errors | ConfigDisplay::FlagMask)), offs);
#if 0
		// SPR 160590:  Temporarily suppress cal state error messages, until DCV
		// has a strategy for preventing and handling them.
		if (ical && (ical->getCalState() != InstrCal::STATUS_OK)) 
			str<<offs<<"CalDataError: "<<ical->getCalStateString()<<std::endl;
#endif
	}
	if (flgs & ConfigDisplay::Config) 
		_dispConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::Config | ConfigDisplay::FlagMask)), offs);
	if (flgs & ConfigDisplay::BusSM)
		getBus().displayConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::BusSM | ConfigDisplay::FlagMask)), offs);
	if (flgs & ConfigDisplay::Mods)
		_dispConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::Id | ConfigDisplay::FlagMask)), offs);
	if (flgs & ConfigDisplay::Fpgas) 
		_dispConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::Fpgas | ConfigDisplay::FlagMask)), offs);
	if (flgs & ConfigDisplay::ExtraRaw) 
		_dispConfig(context, str, static_cast<ConfigDisplay::Flags>(flgs & (ConfigDisplay::ExtraRaw | ConfigDisplay::FlagMask)), offs);

	displayExtra(context, str, flgs, offs);
}

namespace {
	const std::string _instXmlTag("Instrument");
}

const std::string &Instrument::xmlTagName() const
{
	return _instXmlTag;
}

//---------------------------------------------------
void Instrument::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<InstId>"<<getInstrInfo();
		if (!getUniqueId().empty()) 
			str << "<Uid>"<<getUniqueId()<<"</Uid>";
		str << "</InstId>";
	}
	else {
		str << getInstrInfo() 
			<< ", FRU " << getId().partNum()
			<< ", SN# " << getId().serialNum()
			<< ", VRev " << getId().getFullVRev();
		const std::string &swDrv(getId().swDriver());
		if (!swDrv.empty())
			str << ", SwDriver: " << swDrv;
		const std::string &iComment(getId().comment());
		if (!iComment.empty())
		  str << ", Comment \"" << iComment << "\"";
		if (!getUniqueId().empty()) 
			str << ", UniqId " << getUniqueId();
	}
}

//----------------------------------------------------------------------
// Registration interface, called once at instrument instantiation time.
void Instrument::registerCore(Core::InstrumentBusSM   &bus,  Core::IdEeprom &id, 
							  Core::InstrumentHistory &hist, Core::Eeprom   &cal) {
	_busSM = &bus;
	_idEep = &id;
	_iHist = &hist;
	_calStore = &cal;
	id.registerId(_instrInfo._instrId);

	// Name is set after Id is registered incase it remapped by instrument.
	_instrInfo._name = getMarketingName();
}
 
const std::string &Instrument::getMarketingName() const
{
	return getId().getFullName();
}

void Instrument::registerModule(Core::InstrumentModule &mod) {
	_modList.push_back(&mod);
}

void Instrument::registerEeprom(Core::Eeprom &eep) {
	_eepList.push_back(&eep);
}

//void Instrument::registerPogoClass(Core::InstrPogoClass *pClass) {
//_instrInfo._pogoClass = pClass;
//}

void Instrument::updateManagedRsrcs(const Core::ResourceId &rid) {
	_instrInfo._managedId = &rid;
}

void Instrument::registerRsrcList(const Cosmos::BitMask &rlist) {
	_instrInfo._rsrcList = rlist;
}

void Instrument::registerUniqueId(const std::string &uid) {
	_instrInfo._uniqueId = uid;
}

void Instrument::registerIndexName(const std::string &idx) {
	_instrInfo._indexName = idx;
}

//----------------------------------------------------------------------
//----------------------------------------------------------------------
void Instrument::addFpgasToList(Core::FpgaList &fpgaList, const std::string &name)
{
	if (_busSM) _busSM->addFpgasToList(fpgaList, name);
	for (InstrModList::iterator mod(_modList.begin()), 
			 modEnd(_modList.end()); mod != modEnd; ++mod)
		(*mod)->addFpgasToList(fpgaList, name);
}

//----------------------------------------------------
namespace {
	class DefaultPogoMap : public Core::InstrumentPogoMap {
		~DefaultPogoMap() {};  // Only deletable by baseclass mechanism.
	public:
		DefaultPogoMap(const Core::InstrumentInfo &i): 
			InstrumentPogoMap(PLANAR_SURFACE, i) {}

		const Core::ResourceItem *findResourceItem(const std::string&) const {
			return 0;
		}
		std::string getPogo(const Core::ResourceItem &rItem) const {
			return "";
		}
		Core::InstrumentPogoMap::PogoList listPogos() const {
			return PogoList();
		}
		void print(std::ostream &str) const {
			str<<surfaceName(getSurfaceType());
		}

	private: // Disallow copies of any kind.
		DefaultPogoMap(const DefaultPogoMap&);
		DefaultPogoMap &operator=(const DefaultPogoMap&);
	};
}

void Instrument::insertPogoMap(Core::InstrumentPogoMap *map)
{
	if (!map) 
		map = new DefaultPogoMap(_instrInfo);

	_instrInfo._pogoMap = map;
}

void Instrument::addAttributes(const AttributeMap &map)
{
    _instrInfo.addAttributes(map);
}

//----------------------------------------------------------------------
// gatherAllFpgas: It is for config, called per Type.
//  It operates on ALL instruments of given type.
//  It uses InstrumentTable itemId access, since resource mapping not setup yet.
void Instrument::gatherAllFpgas(Core::HWContext &hwc, Core::FpgaList &fpgaList, std::string const &name)
{
	TesterBus::InstrumentTable &instrTbl = TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask itemMask(instrTbl.getSlots(this));

	for(Cosmos::BitMask::iterator itemItr(itemMask.begin()); !itemItr.atEnd(); ++itemItr)
		instrTbl.getInstrument(*itemItr)->addFpgasToList(fpgaList, name);
}

//---------------------------------------------------
// gatherAllModuleFpgas: It is for config, called per Type.
//  It operates on ALL instruments of given type.
//  It uses InstrumentTable itemId access, since resource mapping not setup yet.
void Instrument::gatherAllModuleFpgas(Core::HWContext &hwc, Core::FpgaList &fpgaList, std::string const &name)
{
	TesterBus::InstrumentTable &instrTbl = TesterBus::InstrumentTable::getInstrumentTable();
	Cosmos::BitMask itemMask(instrTbl.getSlots(this));

	for(Cosmos::BitMask::iterator itemItr(itemMask.begin()); !itemItr.atEnd(); ++itemItr) {
		InstrModList &mList = instrTbl.getInstrument(*itemItr)->_modList;
		for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			(*mod)->addFpgasToList(fpgaList, name);
	}
}

//---------------------------------------------------
// initializeConfig: It is for config, called per Type.
//  It operates on ALL instruments of given type.
//  Normal usage, after config, where resource object support is in place.
void Instrument::initializeConfig(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	// Prior to any module, perform configInit on the instrument.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
	    doConfigInit(itemIter.getInstrument(), hwc, cmode);
	}
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		Instrument &instr(itemIter.getInstrument());
		doConfigInit(instr.getBus(), hwc, cmode);
	    InstrModList &mList = instr._modList;
	    for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			doConfigInit(*(*mod), hwc, cmode);
	}
}

//---------------------------------------------------
// finalizeConfig: It is for config, called per Type.
//  It operates on ALL instruments of given type.
//  Normal usage, after config, where resource object support is in place.
void Instrument::finalizeConfig(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		Instrument &instr(itemIter.getInstrument());
		doConfigFinal(instr.getBus(), hwc, cmode);
	    InstrModList &mList = instr._modList;
	    for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			doConfigFinal(*(*mod), hwc, cmode);
	}
	// After all modules, perform the finalization on the instrument.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
	    doConfigFinal(itemIter.getInstrument(), hwc, cmode);
	}
}

//---------------------------------------------------
// verifyConfig: It is for config, called per Type.
//  It operates on ALL instruments of given type.
//  Normal usage, after config, where resource object support is in place.
bool Instrument::verifyConfig(Core::HWContext &hwc)
{
	bool err(false);
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		Instrument &instr(itemIter.getInstrument());
		err |= !instr.getBus().verifyConfig(hwc);
	    InstrModList &mList = instr._modList; // Do not short-circuit so all modules are called.
	    for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			err |= !(*mod)->verifyConfig(hwc);
	}
	return !err; // Return true if we verify correctly.  False == Error.
}

//---------------------------------------------------
// gatherFpgas: It is for config, called per Type.
//  Gather all fpgas, including the BusSM and any module fpgas.
//  Normal usage, after config, where resource object support is in place.
void Instrument::gatherFpgas(Core::HWContext &hwc, Core::FpgaList &fpgaList, std::string const &name)
{
	// for each item.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter)
		itemIter.getInstrument().addFpgasToList(fpgaList, name);
}

//---------------------------------------------------
// gatherModuleFpgas: It is for config, called per Type.
//  Gather all fpgas, excluding the BusSM fpgas.
//  Normal usage, after config, where resource object support is in place.
void Instrument::gatherModuleFpgas(Core::HWContext &hwc, Core::FpgaList &fpgaList, std::string const &name)
{
	// for each item.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		InstrModList &mList = itemIter.getInstrument()._modList;
		// TODO: exclude modules which resources are not part of the passed in resources
		for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			(*mod)->addFpgasToList(fpgaList, name);
	}
}

//---------------------------------------------------
// initSerial: It is for general usage, called per Type.
//  It operates on the Resource Group given in the HWContext.
//  Normal usage, after config, where resource object support is in place.
void Instrument::initSerial(Core::HWContext &hwc)
{
	// for each item. Do instrument first.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		itemIter.getInstrument().selfInit(hwc);
	}
	// Then do all modules. 
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		Instrument &instr(itemIter.getInstrument());
		doSelfInit(instr.getBus(), hwc);
		InstrModList &mList = instr._modList;
		for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			doSelfInit(*(*mod), hwc);
		instr.selfFinalInit(hwc);
	}
}

//---------------------------------------------------
// resetSerial: It is for general usage, called per Type.
//  It operates on the Resource Group given in the HWContext.
//  Normal usage, after config, where resource object support is in place.
void Instrument::resetSerial(Core::HWContext &hwc)
{
	// for each item. Do instrument first.
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		itemIter.getInstrument().selfReset(hwc);
	}
	// Then do all modules. 
	for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		HWContext::ResourcePusher pusher(hwc, *itemIter);
		Instrument &instr(itemIter.getInstrument());
		doSelfReset(instr.getBus(), hwc);
		InstrModList &mList = instr._modList;
		for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod)
			doSelfReset(*(*mod), hwc);
		instr.selfFinalReset(hwc);
	}
}

//---------------------------------------------------
// ProbeConfig: is PER-SLOT/INSTANCE interface.
// Rem: During bus config, resources area not setup yet so access must be per ItemId.
//  Probe for instrument sub-units, 
//   Instanciating them as found, and also initialize Instrument SystemMonitoring.
void Instrument::probeConfig(Core::HWContext &hwc)
{
	// Since resource manager is not setup yet, create a temporary 
	//  rsrc for the slot and probe the instrument.
	ResourceItem temprsrc (getBaseRsrc(), _instrInfo, getBus().getAssignedRegBus(getBaseRsrc()));
	Resource rsrcItem (temprsrc);
	HWContext::ResourcePusher push(hwc, rsrcItem);

    // Look for possible no probe flag to help debug a cmiService startup crash due to HW issues.
    HWContext::Memory *noHwProbe(hwc.getNamedMemory("cmiHwNoProbe"));
	if (!noHwProbe) hwProbe(hwc);

	// Now create generic ResourceItems for those not already created by Instrument hwProbe
	Cosmos::BitMask needList(_instrInfo._rsrcList);
	needList += getSlotId();	// The full list of needed resourceItems includes the slotId itself.
	Cosmos::BitMask availList;
	for(ResourceItemList::iterator itr(_instrRsrcs.begin()), itrEnd(_instrRsrcs.end()); itr !=itrEnd; ++itr) 
		availList += (*itr)->getRsrcNum();

	Cosmos::BitMask errList(availList);
	errList -= needList;
	if (errList.any())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getInstrName()+"::probeConfig configuration err"),
					 "Resource setup mismatch");

	needList -= availList;
	_instrInfo._rsrcList += needList; // Assure rsrcList matches instrRsrc list.
	for(Cosmos::BitMask::iterator nItr(needList.begin()); !nItr.atEnd(); ++nItr)
		_instrRsrcs.push_back(new ResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

	probeWrapup(hwc);
}

void Instrument::probeWrapup(Core::HWContext &hwc)
{
	_modWrapup(getBus(), hwc);
	for(InstrModList::iterator mod(_modList.begin()), modEnd(_modList.end()); mod != modEnd; ++mod)
		_modWrapup(*(*mod), hwc);
}

void Instrument::_modWrapup(Core::InstrumentModule &mod, Core::HWContext &hwc) 
{
	if (!mod.doesExist()) return;

	// Inform the modules that the config probing is complete, incase they care.
	doProbeWrapup(mod, hwc); 

	// Have each module add it's test registers to the list.
	mod.addTestRegisters(_testRegs);
	mod.addTestHydrants (_testHydrants);
}

//---------------------------------------------------
// hwConfig: These operate on the Resource Group given in the HWContext.
//  Configure instrument, loading all Fpga's.
//   Includes initialization after configuation.
Instrument::IConfigState Instrument::hwConfig(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	int cStat(Instrument::NoChange);

	initializeConfig(hwc, cmode); // Do pre-Fpga load configuration initialization.
	if (cmode >= Load) {
		std::string fpgaName("*");
		FpgaList fpgasToLoad;
		for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
			HWContext::ResourcePusher pusher(hwc, *itemIter);
			InstrModList &mList = itemIter.getInstrument()._modList;
			// TODO: exclude modules which resources are not part of the passed in resources
			for(InstrModList::iterator mod(mList.begin()), modEnd(mList.end()); mod != modEnd; ++mod) {
				fpgasToLoad.clear();
				(*mod)->addFpgasToList(fpgasToLoad, fpgaName);
				
				if (fpgasToLoad.empty()) 
					doConfigFinal(*(*mod), hwc, cmode);
				else 
					for(int tcnt(0); tcnt < 3; ++tcnt) {
						if (tcnt > 0) {
							doConfigInit(*(*mod), hwc, Load);
							hwc.getCOut()<<"**** Module config error, retrying "<<tcnt+1
										 <<" : "<<getIndexName()<<":"<<getName()
										 <<"."<<(*mod)->getName()<<" = ";
							(*mod)->isAlive(hwc, &hwc.getCOut());
							hwc.getCOut()<<std::endl;
						}
						InstrumentConfig::ConfigMode lmode(tcnt>0?Load:cmode);
						bool force((lmode == Reload));
						FpgaList notLoaded, errFpgas;
						FpgaLoader genericLoader;
						if (genericLoader.loadFpgaList(hwc, fpgasToLoad, force, true, notLoaded, errFpgas, this, lmode))
							cStat |= Instrument::HwLoaded;

						if (!notLoaded.empty()) cStat |= Instrument::HwNoLoad;
						if (!errFpgas.empty())  cStat |= Instrument::HwErrors;

						// Update modules with loaded / notLoaded / error condition.
						genericLoader.setFpgaParentState(fpgasToLoad, notLoaded, errFpgas);
						doConfigFinal(*(*mod), hwc, lmode);

						if ((getState(*(*mod)) != ConfigError) || hwc.isSimMode())
							break; // No configError, go to next module

						// Only retry on configError. 
						//  If still showing needsFpga, the there is an image issue a retry will not fix.
					}
			}
		}
		for(InstrItemRsrcIter itemIter(hwc.getResource()); !itemIter.atEnd(); ++itemIter) {
		  HWContext::ResourcePusher pusher(hwc, *itemIter);
		  doConfigFinal(itemIter.getInstrument(), hwc, cmode);
		}
	}
	else
	  finalizeConfig(hwc, cmode);

	if (!verifyConfig(hwc)) cStat |= Instrument::VerifyErrors;
	
	return (Instrument::IConfigState) cStat;
}

//---------------------------------------------------
// loadFpga:
//  For debug purpose. Allow manual control to load an fpga, passing in the fpga file
void Instrument::loadFpga(Core::HWContext &hwc, std::string const &fpgaName, bool force, std::string const &fpgaFile)
{
	FpgaList fpgasToLoad;
	gatherFpgas(hwc, fpgasToLoad, fpgaName);
	if (fpgasToLoad.empty()) 
		COSMOS_THROW(Cosmos::RuntimeError, (getInstrName()+"::LoadFpga unknown Fpga"), ("Fpga: "+fpgaName));

	std::unique_ptr<FpgaLoader> refLoader;
	if (!fpgaFile.empty()) {
		Fpga *refFpga(*fpgasToLoad.begin());
		for(FpgaList::iterator itr(fpgasToLoad.begin() + 1), itrEnd(fpgasToLoad.end()); itr != itrEnd; ++itr)
			if (!refFpga->isLoadCompatible(*itr))
				COSMOS_THROW(Cosmos::RuntimeError,
							 (getInstrName() + " incompatible Fpgas to load"),
							 ("RefFpga: "+refFpga->getName()+", Fpga: "+(*itr)->getName()));

		refLoader.reset(refFpga->getFpgaLoader());
		if (!refLoader.get()) {
			COSMOS_THROW(Cosmos::RuntimeError, (refFpga->getName()+" has no FpgaLoader"), "");
		}
	}

	// Initialize all modules that are going to be reloaded.
	for(FpgaList::iterator itr(fpgasToLoad.begin()), itrEnd(fpgasToLoad.end()); itr != itrEnd; ++itr)
		doConfigInit(*(*itr)->getParentModule(), hwc, Full);

	FpgaList notLoaded, errFpgas;
	FpgaLoader genericLoader;
	if (!refLoader.get())
		genericLoader.loadFpgaList(hwc, fpgasToLoad, force, true, notLoaded, errFpgas);
	else if (!refLoader->loadFpga(hwc, fpgasToLoad, errFpgas)) {
		std::copy(fpgasToLoad.begin(), fpgasToLoad.end(), std::back_inserter(notLoaded));
	}

	// Update modules with loaded / notLoaded / error condition.
	genericLoader.setFpgaParentState(fpgasToLoad, notLoaded, errFpgas);

	// Finalize config on all modules reloaded.
	for(FpgaList::iterator itr(fpgasToLoad.begin()), itrEnd(fpgasToLoad.end()); itr != itrEnd; ++itr)
		doConfigFinal(*(*itr)->getParentModule(), hwc, Full);

	initialize(hwc); // Done with Hardware config, initialize board.
}

//---------------------------------------------------
// set Hardware related Features which may require fpga reloads
void Instrument::setHwFeatures(Core::HWContext &hwc, Core::Fpga::FeatureList const &feats)
{
	// Validate
	std::string fpgaName("*");
	FpgaList fpgasToLoad;
	gatherModuleFpgas(hwc, fpgasToLoad, fpgaName);

	// Check weither DEFAULT feature is requested or not in order to reload
	// the Fpgas previously loaded during hwConfig()
	//   Note: Applied if one of the requested feature is equals to "DEFAULT"
	bool defaultHwFeature = false;
	FeatureList::const_iterator featItr(feats.begin());
	FeatureList::const_iterator const featEnd(feats.end());
	while (featItr != featEnd) {
		if (*featItr == "DEFAULT") {
			defaultHwFeature = true;
			break;
		}
		++featItr;
	}

	// Not DEFAULT feature
	if (!defaultHwFeature) {
		// remove fpgas not supporting features
		FpgaList::iterator fpgaItr(fpgasToLoad.begin());
		FpgaList::iterator fpgaEnd(fpgasToLoad.end());
		while (fpgaItr != fpgaEnd) {
			if (!(*fpgaItr)->matchFeatures(feats)) {
				// features does not match supported feature of fpga: do not load fpga
				fpgaItr = fpgasToLoad.erase(fpgaItr); // point to next fpga in list
				fpgaEnd = fpgasToLoad.end();
			}
			else
				++fpgaItr;
		}

		if (fpgasToLoad.empty()) {
			std::ostringstream msg;
			msg << "Feature list: ";
			for(FeatureList::const_iterator fItr(feats.begin()), fEnd(feats.end()); fItr != fEnd; ++fItr)
				msg << *fItr << " ";
			COSMOS_THROW(Cosmos::RuntimeError, (getInstrName()+" does not support features"), msg.str());
		}
	}
	// Default fpgas needs to be reloaded and simulation
	// (skipped if default fpgas needs to be reloaded and in simulation because
	// the list of fpgas is erroneous - no way to collect the already fpgas
	// loaded information)
	else if (hwc.isSimMode()) {
		return;
	}

	// Get the fpga list excluding the ones already loaded
	fpgasToLoad = FpgaLoader().getFpgaListToLoad(hwc, fpgasToLoad, false, true);

	// Return if no fpgas to load
	if (fpgasToLoad.empty())
		return;

	// Initialize all modules that are going to be reloaded.
	for(FpgaList::iterator itr(fpgasToLoad.begin()), itrEnd(fpgasToLoad.end()); itr != itrEnd; ++itr)
		doConfigInit(*(*itr)->getParentModule(), hwc, Full);

	FpgaList notLoaded, errFpgas;
	FpgaLoader genericLoader;
	bool force = false;
	genericLoader.loadFpgaList(hwc, fpgasToLoad, force, false, notLoaded, errFpgas);

	// Update modules with loaded / notLoaded / error condition.
	genericLoader.setFpgaParentState(fpgasToLoad, notLoaded, errFpgas);

	// Finalize config on all modules reloaded.
	for(FpgaList::iterator itr(fpgasToLoad.begin()), itrEnd(fpgasToLoad.end()); itr != itrEnd; ++itr)
		doConfigFinal(*(*itr)->getParentModule(), hwc, Full);

	{
		// use the whole slot resource to reset correctly, this function is always called per slot
		std::ostringstream slot;
		//slot << "Slot" << getItemId();
		Resource slotRsrc(slot.str());
		HWContext::ResourcePusher pusher(hwc, slotRsrc);

		initialize(hwc); // Done with Hardware config, initialize board.
		// getInstrTypeInfo().getFactory("Config").setS("Reset", hw::driver::Reset::Full.String(), *context);
	}
}

//---------------------------------------------------
void Instrument::setFeatures(Core::HWContext &hwc, const Core::Fpga::FeatureList &feats)
{
	Fpga::FeatureList lfeats(feats);
	setSwFeatures(hwc, lfeats);
	// lfeats know only contains Hw related features
	if (!lfeats.empty())
		setHwFeatures(hwc, lfeats);
	_features = feats;
}

//---------------------------------------------------
void Instrument::validateState(Core::HWContext &hwc, Core::InstrumentConfig::SystemState state)
{
	if (_busSM)
		doValidateState(*_busSM, hwc, state);
}

//---------------------------------------------------
void Instrument::powerOnReset(Core::HWContext &hwc)
{ // Simple pass thru at instrument generic level to allow instrument specialization.
	getBus().powerOnReset(hwc);
}

//---------------------------------------------------



