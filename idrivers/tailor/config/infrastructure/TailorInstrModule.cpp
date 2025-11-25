/*************************************************************************\    
* (c) Copyright 2014-2015 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TailorInstrModule.h" // Assure can compile standalone
#include "TailorInstrument.h"

using namespace LTXC;
using Tailor::TailorInstrModule;

//-----------------------------------------------------------------------------
TailorInstrModule::TailorInstrModule(const Core::InstrumentId &id, Tailor::TailorHwInterface &hw):
    InstrumentModule(hw.parentInstrInfo(), id.partName()), _hwItf(hw),
	_eep(getInstrInfo(), getName(), _hwItf.getI2cBus(), 0, TailorInstrModule::IdEepromSize, 32),
	_idEp(new Core::EepromSection(_eep, getName()+"Id", TailorInstrModule::IdStart, TailorInstrModule::IdSize)),
    _modId(id), _spareSpace(0)
{
	_idEp.registerId(_modId);
    int spareSize   = _eep.getSize() - TailorInstrModule::IdSize - TailorInstrModule::ScratchSize;
    int scratchStrt = _eep.getSize() - TailorInstrModule::ScratchSize;
    _spareSpace = new Core::EepromSection(_eep, getName()+"-Spare", TailorInstrModule::IdSize, spareSize);

    registerEeprom(*new Core::EepromSection(_eep, getName()+"-Scratch", scratchStrt, TailorInstrModule::ScratchSize));
	registerEeprom(*_spareSpace);
}

TailorInstrModule::~TailorInstrModule()
{
}

Core::Eeprom &TailorInstrModule::getSpareEepromSpace()
{
    return *_spareSpace;
}

Core::Eeprom *TailorInstrModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

void TailorInstrModule::registerEeprom(Core::Eeprom &eep)
{
	getInstrInfo().getInstr().registerEeprom(eep);
}

void TailorInstrModule::registerModule(Core::InstrumentModule &mod)
{
	getInstrInfo().getInstr().registerModule(mod);
}

void TailorInstrModule::registerEventExtender(EventExtender &evExt)
{
    TailorCPInEvents *myEvents(dynamic_cast<Tailor::TailorCPInEvents *>(&(getInstrInfo().getInstr().getBus().getEventLink())));
    if (myEvents) {
        myEvents->registerExtender(evExt);
    }
}

//-----------------------------------------------------------------------------

TailorInstrModule::EventExtender::EventExtender()
{
    // Intentionally left blank
}

TailorInstrModule::EventExtender::~EventExtender()
{
    // Intentionally left blank
}

//-----------------------------------------------------------------------------




