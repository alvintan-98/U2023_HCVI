/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 * Implementation of the Plx8648 evaluation board
 * This is used only for development and testing of the instrument configuration process
 * This allows us to recognize, load plugin, and instantiate an instrument based on the Plx8648 evaluation board in lieu of an actual
 * Phoenix instrument since the hardware was not ready as of the time of the software development
 * It is lightweight so no harm leaving it in and also serves as a real world example
 *
*/
#include "Plx8648EvalBrd.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"

using namespace LTXC;
using Phoenix::Plx8648EvalBrd;

namespace {
	// Program the "Parent" field of SPI EEPROM on eval board to "PLX8648" and "Part" field to "Eval"
	Phoenix::InstrumentFactory<Plx8648EvalBrd>  Plx8648Fac("PLX8648_Eval");
}

Plx8648EvalBrd::Plx8648EvalBrd(const Core::InstrumentId &brdId, Phoenix::InstrumentPciFabric &pci): 
	Instrument(brdId), 
	_myBus(_instrInfo, pci.getSlotDevice())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
}

const std::string &Plx8648EvalBrd::getInstallDir() const
{
	return Plx8648Fac.findInstallDir();
}

// to be instanciated for this instrument type. Its constructor automatically places it in the instrument factory silo
const std::string &Plx8648EvalBrd::getFactoryName() const 
{
	return Plx8648Fac.name();	// Required method.
}

bool Plx8648EvalBrd::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	return _myBus.checkAndClearStatus(estat);
}

void Plx8648EvalBrd::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
