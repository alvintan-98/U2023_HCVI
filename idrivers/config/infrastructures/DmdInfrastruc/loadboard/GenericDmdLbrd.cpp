/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "GenericDmdLbrd.h" // Assure can compile standalone.
#include "instrument_generic/generic/InstrumentHistory.h"

using namespace LTXC;
using Diamond::GenericDmdLbrd;

using Diamond::LBEepSec;
using Diamond::LBEepIdSec;
using Diamond::LBEepScratchSec;
using Diamond::LBEepUserSec;
using Diamond::LBEepHistSec;
using Diamond::LBEepCalSec;

//-----------------------------------------------------------------------------
namespace {
    const Core::InstrumentId GenericDmdLbrdId("LTXC","GenericDmdLbrd","00.AA");
}

//-----------------------------------------------------------------------------
GenericDmdLbrd::GenericDmdLbrd(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf):
    LoadBoard(brdId, hwIf), 
    _brdEep(_instrInfo, "GenericDmdLbrd", hwIf.idI2c(), 0),
    _idTrans(new LBEepIdSec(_brdEep)),
    _userData(_brdEep), _calData(_brdEep), _histData(_brdEep)
{
    _idTrans.registerId(_lbrdId);

    registerCore(_myBus, _idTrans, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());

    _myBus.finalizeConstruction(hwIf);
}

//-----------------------------------------------------------------------------
// Destructor
GenericDmdLbrd::~GenericDmdLbrd()
{
}

//-----------------------------------------------------------------------------
// getFactoryName()
const std::string &GenericDmdLbrd::getFactoryName() const
{
    return GenericDmdLbrdId.getSystemDriverName();
}

//-----------------------------------------------------------------------------
// hwProbe()
void GenericDmdLbrd::hwProbe(Core::HWContext &hwc)
{
    _brdEep.detect(hwc);
    if (_brdEep.getSize() > 0)
    {
    	_myBus.registerEeprom(_brdEep); // Register the raw eeprom.
    	Core::Eeprom *d1(new LBEepScratchSec(_brdEep));
    	if (d1->getSize() > 0) registerEeprom(*d1);
    	else delete d1;

    	if (_userData.getSize() > 0) registerEeprom(_userData);
    	if (_calData.getSize() > 0) registerEeprom(_calData);
    	if (_histData.getSize() > 0) registerEeprom(_histData);
    }
}

//-----------------------------------------------------------------------------
void GenericDmdLbrd::initialize (Core::HWContext &hwc) 
{
	Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// fullReset(Core::HWContext &hwc) 
void GenericDmdLbrd::fullReset(Core::HWContext &hwc) 
{
	Instrument::resetSerial(hwc);
}

//-----------------------------------------------------------------------------
// fastReset(Core::HWContext &hwc) 
void GenericDmdLbrd::fastReset(Core::HWContext &hwc) 
{
}

//-----------------------------------------------------------------------------
