/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "IdEepromCap.h" // Assure can compile standalone.
#include "core/instrument_generic/generic/IdEeprom.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/capconnect/InstrumentCap.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "testerbus/manager/InstrumentTable.h"
#include "cosmlib/silo/Silo.h"
#include "cap/worker/driver/CapDriverCapability.h"

using namespace LTXC;
using Core::InstrGeneric::Cap::IdUpdaterCap;

namespace {
	const Cosmos::Token _idUpdCapPath ("InstrGeneric.IdUpdater");

	Cosmos::CapImpl::DriverDesc _idEepDescription("\
InstrGeneric.IdUpdater: Provides configuration update capability to HW IdEeproms.");

	enum { fParent, fPartName, fPartNum, fSerNum, fVar, fRev, fSwDrv, fInfo };
	Cosmos::TokenCodeSet cFldCodes; // CodeSet for Device type
	const Cosmos::TokenCode _cPar  ("Parent",    fParent,   cFldCodes);
	const Cosmos::TokenCode _cPName("PartName",  fPartName, cFldCodes);
	const Cosmos::TokenCode _cPNum ("PartNum",   fPartNum,  cFldCodes);
	const Cosmos::TokenCode _cSNum ("SerialNum", fSerNum,   cFldCodes);
	const Cosmos::TokenCode _cVar  ("Variation", fVar,      cFldCodes);
	const Cosmos::TokenCode _cRev  ("Revision",  fRev,      cFldCodes);
	const Cosmos::TokenCode _cSwDrv("SwDriver",  fSwDrv,    cFldCodes);
	const Cosmos::TokenCode _cInfo ("Info",      fInfo,     cFldCodes);

	const Cosmos::Token _tInstr("Instr");

	Cosmos::CapImpl::CallbackToken tSlot("Slot",   "Slot to access Id for.");
	Cosmos::CapImpl::CallbackToken tMod ("Module", "Module to access Id for.");
	Cosmos::CapImpl::CallbackToken tInfo("Info",   cFldCodes.list("Id info (field>=value):",true).c_str());

	IdUpdaterCap::Factory _idUpFactory;

	std::string _iToStr(int i) {
		std::stringstream sstr;
		sstr<<i;
		return sstr.str();
	}
}

IdUpdaterCap::Factory::Factory():
	CapFactory(_idUpdCapPath.str())
{
	if (this != &_idUpFactory) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+" factory, duplicate existence not allowed"), "");

	// Factories main responsibilty is to register the tokens at instantiation time.
	Cosmos::CapDriverAnyCallback<IdUpdaterCap,IdUpdaterCap::Factory> *imodCb;
	add(imodCb = new Cosmos::CapDriverAnyCallback<IdUpdaterCap,IdUpdaterCap::Factory>(tMod,this));
	imodCb->addArea(&IdUpdaterCap::setMArea,0);
	imodCb->addS(&IdUpdaterCap::setMName,&IdUpdaterCap::getMName, 0,&IdUpdaterCap::getMods);

	add(new Cosmos::CapDriverICallback<IdUpdaterCap,IdUpdaterCap::Factory>(tSlot,this, &IdUpdaterCap::setSlot, &IdUpdaterCap::getSlot));
	add(new Cosmos::CapDriverSCallback<IdUpdaterCap,IdUpdaterCap::Factory>(tInfo,this, 0,0,&IdUpdaterCap::setInfo, &IdUpdaterCap::getInfo));
}

IdUpdaterCap::Factory::~Factory()
{
}

const Cosmos::CapImpl::DriverDesc &IdUpdaterCap::Factory::getDescription() const
{
	return _idEepDescription;
}

void IdUpdaterCap::Factory::doInit(Cosmos::CapContext&)
{
}
void IdUpdaterCap::Factory::doReset(Cosmos::CapContext&)
{
}

//--------------------------------------------------------------------------------------------
IdUpdaterCap *IdUpdaterCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	IdUpdaterCap *dvr = static_cast<IdUpdaterCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new IdUpdaterCap(0));
	return dvr;
}

const Cosmos::CapRoute::Node *IdUpdaterCap::Factory::stuff(Cosmos::CapContext &cxt, Core::IdEeprom &id)
{
	cxt.setDriver(&_idUpFactory, new IdUpdaterCap(&id));
	return _idUpFactory.getRouteNode(_idUpdCapPath, cxt);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
IdUpdaterCap::IdUpdaterCap(Core::IdEeprom *id):
	CapDriver(_idUpFactory), _updater(_instId), _instr(0), _mod(0), _idEep(id)
{
}

IdUpdaterCap::~IdUpdaterCap()
{
}

//--------------------------------------------------------------------------------------------
void IdUpdaterCap::instrUpd(Cosmos::CapContext &cxt) // Update instr to resource selection.
{
	HWContext &hwc(TesterBusCap::getHWC(cxt));
	if (hwc.getResource().empty()) return; // No resource selected, nothing to change.
	
	Core::Instrument *instr(&hwc.getResource().getFirstResourceItem().getInstrument());
	if (instr != _instr) {
		_mod   = 0;				// Instr changed by resource, reset to top-level moduleId.
		_instr = instr;
		TesterBusCap::getHWC(cxt, instr->getRsrcId()); // Stuff the instr Rsrc into the context.
	}
	_idEep = &instr->getIdEeprom(); // The loadboard instrument may have switched _idEep's
}

void IdUpdaterCap::setSlot(const Cosmos::Token &tok, int val, Cosmos::CapContext &cxt, bool)
{
	_idEep = 0;
	_instr = 0;
	_mod   = 0;
	if (val < 0) return;

	Instrument *instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(val);
	if (instr) {
		_instr = instr;
		_idEep = &instr->getIdEeprom();
		TesterBusCap::getHWC(cxt, instr->getRsrcId()); // Stuff the instr Rsrc into the context.
		return;
	}
	else {
		TesterBusCap::getHWC(cxt, Resource()); // Stuff a NullRsrc into the context.

		// Scan unconfig modules for selected slot.
		for(Cosmos::Silo::Map::const_iterator itr(Core::TesterBus::InstrConfigurator::getSilo().begin()),
				etr(Core::TesterBus::InstrConfigurator::getSilo().end()); itr != etr; ++itr) { 
			Core::TesterBus::InstrConfigurator *cfgr(static_cast<Core::TesterBus::InstrConfigurator*>(itr->second));
			const Core::TesterBus::InstrConfigurator::ModuleMap &ucMods(cfgr->getUnconfiguredModules());
			Core::TesterBus::InstrConfigurator::ModuleMap::const_iterator ucitr(ucMods.find(val));
			if (ucitr != ucMods.end()) {
				IdEeprom *eep(ucitr->second->findIdEeprom());
				if (eep) {
					_mod   = ucitr->second;
					_idEep = eep;
					return;
				}
			}
		}
	}
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (_idUpdCapPath.str()+"."+tok.str()+" no instrument or module found at slot"), ("Slot="+_iToStr(val)));
}

void IdUpdaterCap::getSlot(const Cosmos::Token&, int &val, Cosmos::CapContext &cxt)
{
	instrUpd(cxt);
	if        (_mod) val =   _mod->getSlotId();
	else if (_instr) val = _instr->getSlotId();
	else val = -1;
}

void IdUpdaterCap::setMArea(const Cosmos::Token &tok, Cosmos::CapContext &val, Cosmos::CapContext &cxt)
{
	_instr = 0;
	_mod   = 0;
	_idEep = 0;
	TesterBus::Cap::InstrConfigCap *icCap(TesterBus::Cap::InstrConfigCap::Factory::find(val));
	if (icCap) 
		_mod = dynamic_cast<InstrumentModule*>(&icCap->getObj());

	if (!_mod) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" No module provided in area:"), "");

	_idEep = _mod->findIdEeprom();
	if (!_idEep) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" IdEeprom not available"),
					 ("Object="+icCap->getObj().getName()));
}

void IdUpdaterCap::setMName(const Cosmos::Token &tok, const std::string &val, Cosmos::CapContext &cxt, bool)
{
	instrUpd(cxt);
	Cosmos::Token mtok(val.c_str());
	if (_instr) {
		_idEep = 0;
		_mod   = 0;
		if ((_tInstr == mtok) || val.empty())
			_idEep = &_instr->getIdEeprom();	// Repoint to toplevel instrument Id incase was not.
		else {
			Instrument::InstrModList modList(_instr->listModules(true));
			for(Instrument::InstrModList::iterator modIter(modList.begin()); modIter != modList.end(); modIter++) {
				InstrumentModule *mod((*modIter));
				IdEeprom *eeprom = mod->findIdEeprom();
				if (eeprom && (&mod->getId() != &_instr->getId()) // Only do anything if module has unique Id.
					&& (mtok == mod->getName().c_str())) { 
					_mod   = mod;
					_idEep = eeprom;
				}
			}
		}
		if (!_idEep) 
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (_idUpdCapPath.str()+"."+tok.str()+" Module not found"),
						 (_instr->getIndexName()+": "+_instr->getName()+" Module="+val));
	}
	else if (!_mod) {
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" No instrument selected"), "");
	}
	else if ((_tInstr != mtok) && !val.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" Module not available"), ("Module="+val));
}

void IdUpdaterCap::getMName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (_mod) {
		if (!_instr) val = _tInstr.str();
		else val = _mod->getName();
	}
	else if (_instr) val = _tInstr.str();
	else val.clear();
}

void IdUpdaterCap::getMods(const Cosmos::Token &tok, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	instrUpd(cxt);
	if (_instr) {
		Instrument::InstrModList modList(_instr->listModules(true));
		int count(0);
		// determine count
		for(Instrument::InstrModList::iterator modIter(modList.begin()), modEnd(modList.end()); modIter != modEnd; ++modIter) {
			InstrumentModule *mod((*modIter));
			if (mod->findIdEeprom() && (&mod->getId() != &_instr->getId())) // Only do anything if module has unique Id.
				++count;
		}
		arr.resize(count); // warning: resize() is more like capacity(), size only grows, not shrink like std containers' resize
		count = -1;
		// fill in arr
		for(Instrument::InstrModList::iterator modIter(modList.begin()), modEnd(modList.end()); modIter != modEnd; ++modIter) {
			InstrumentModule *mod((*modIter));
			if (mod->findIdEeprom() && (&mod->getId() != &_instr->getId())) // Only do anything if module has unique Id.
				arr[++count] = (*modIter)->getName();
		}
	}
	else if (_mod) {
		arr.resize(1);
		arr[0] = _tInstr.str();
	}
	else
		arr.clear();
}

//--------------------------------------------------------------------------------------------
void IdUpdaterCap::setInfo(const Cosmos::Token &tok, const Cosmos::ConstArrayOfString &arr, int,int, Cosmos::CapContext &cxt, bool)
{
	if (_idEep) {
		HWContext &hwc(TesterBusCap::getHWC(cxt));
		if (_mod)                   _mod->validId(hwc); // Assure driver is set for access.
		else if (_instr) _instr->getBus().validId(hwc);
		if (!hwc.isSimMode()) _idEep->updateInstrId(hwc);
		_instId = _idEep->getId(); // Update with existing data, whether we had a good read or not.
		for(int i(0); i < arr.size(); i++) {
			const Cosmos::TokenCode *code(0);
			int eqLoc(arr[i].find('='));
			if (eqLoc > 0) 
				code = cFldCodes.find(arr[i].substr(0,eqLoc).c_str());

			if (code) {
				std::string pValue(arr[i].substr(eqLoc+1));
				if      (code->code() == fParent)   _updater.setParent(pValue); 
				else if (code->code() == fPartName) _updater.setPartName(pValue); 
				else if (code->code() == fVar)      _updater.setVarId(pValue); 
				else if (code->code() == fRev)	    _updater.setRevId(pValue); 
				else if (code->code() == fPartNum)  _updater.setPartNum(pValue); 
				else if (code->code() == fSerNum)   _updater.setSerialNum(pValue); 
				else if (code->code() == fSwDrv)    _updater.setSwDriver(pValue); 
				else if (code->code() == fInfo)     _updater.setComment(pValue); 
				else code = 0;
			}
			if (!code)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (_idUpdCapPath.str()+"."+tok.str()+" Invalid field command"), ("Command= "+arr[i]));
		}
		_updater.initNames(); // Init names after update.
		_idEep->updateEepromInfo(hwc, _instId); // Write data to eeprom.
	}
	else 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" Id not selected"), "");
}

void IdUpdaterCap::getInfo(const Cosmos::Token &tok, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext &cxt)
{
	if (_idEep) {
		HWContext &hwc(TesterBusCap::getHWC(cxt));
		if (_mod)                   _mod->validId(hwc); // Assure driver is set for access.
		else if (_instr) _instr->getBus().validId(hwc);
		if (!hwc.isSimMode()) _idEep->updateInstrId(hwc);
		_instId = _idEep->getId(); // Copy id whether we had a good read or not.

		int count(0);
		// determine count
		if (!_instId.parentName().empty())  ++count;
		if (!_instId.partName().empty())    ++count;
		if (!_instId.variationId().empty()) ++count;
		if (!_instId.revisionId().empty())  ++count;
		if (!_instId.serialNum().empty())   ++count;
		if (!_instId.partNum().empty())     ++count;
		if (!_instId.swDriver().empty())    ++count;
		if (!_instId.comment().empty())     ++count;

		arr.resize(count); // warning: resize() is more like capacity(), size only grows, not shrink like std containers' resize
		count = 0;
		if (!_instId.parentName().empty())  arr[count++] = (_cPar.str()  +"="+_instId.parentName());
		if (!_instId.partName().empty())    arr[count++] = (_cPName.str()+"="+_instId.partName());
		if (!_instId.variationId().empty()) arr[count++] = (_cVar.str()  +"="+_instId.variationId());
		if (!_instId.revisionId().empty())  arr[count++] = (_cRev.str()  +"="+_instId.revisionId());
		if (!_instId.serialNum().empty())   arr[count++] = (_cSNum.str() +"="+_instId.serialNum());
		if (!_instId.partNum().empty())     arr[count++] = (_cPNum.str() +"="+_instId.partNum());
		if (!_instId.swDriver().empty())    arr[count++] = (_cSwDrv.str()+"="+_instId.swDriver());
		if (!_instId.comment().empty())     arr[count++] = (_cInfo.str() +"="+_instId.comment());
	}
	else 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_idUpdCapPath.str()+"."+tok.str()+" Id not selected"), "");
}

//----------------------------------------------------------------------------------
