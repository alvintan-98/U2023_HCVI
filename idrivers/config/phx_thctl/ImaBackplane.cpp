/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ImaBackplane.h" // Assure can build standalone

using namespace LTXC;
using Phoenix::ImaBackplane;

//----------------------------------------------------------------------------------
namespace {
	const Core::InstrumentId dfltId("LTXC","ImaBackplane","A.1");
	std::string nullStr;
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
ImaBackplane::ImaBackplane(const Core::InstrumentId &id, Core::I2C_Bus &i2c):
	Instrument(id), _bpBus(_instrInfo), 
	_bpEep(_instrInfo, "Backplane", i2c, 0, 8192), // Eeprom is 8k bytes.
	_bpDiag(_bpEep, "BackplaneId-Scratch", ScratchStart, ScratchSize),
	_bpId  (new Core::EepromSection(_bpEep, "Id",      IdStart, IdSize)),
	_bpHist(new Core::EepromSection(_bpEep, "History", HistoryStart, 
									_bpEep.getSize()-ScratchSize-IdSize))
{
	registerCore(_bpBus, _bpId, _bpHist, Core::Eeprom::getNullEeprom());
	registerEeprom(_bpDiag);
}

ImaBackplane::~ImaBackplane()
{
}

//----------------------------------------------------------------------------------
bool ImaBackplane::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
	return false; 				// No Error.
}

const Core::InstrumentId &ImaBackplane::getDefaultId()
{
	return dfltId;
}

const std::string &ImaBackplane::getInstallDir() const
{
	return nullStr;
}

const std::string &ImaBackplane::getFactoryName() const 
{
	return dfltId.getSystemDriverName();
}

void ImaBackplane::hwProbe(Core::HWContext&)
{
}

void ImaBackplane::instantiateDrivers()
{
}

void ImaBackplane::initialize(Core::HWContext&)
{
}

void ImaBackplane::fullReset(Core::HWContext&)
{
}

void ImaBackplane::fastReset(Core::HWContext&)
{
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
ImaBackplane::BusModule::BusModule(Core::InstrumentInfo &iInfo):
	InstrumentBusSM(iInfo, "BackplaneEeprom"), _eLink(iInfo)
{
}

ImaBackplane::BusModule::~BusModule()
{
}

//----------------------------------------------------------------------------------
Core::RegisterBus &ImaBackplane::BusModule::getAssignedRegBus(int)
{
	return Core::RegisterBus::getNullBus();
}

//----------------------------------------------------------------------------------
//----------------------------------------------------------------------------------
