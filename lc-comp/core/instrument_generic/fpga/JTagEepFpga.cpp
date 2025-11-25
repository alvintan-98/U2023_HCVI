/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagEepFpga.h" // Assure can compile standalone
#include "JTagEepLoader.h"
#include <iomanip>

using namespace LTXC;
using Core::JTagEepFpga;

//-----------------------------------------------------------------------------
JTagEepFpga::JTagEepFpga(const Core::InstrumentInfo &iInfo, const std::string &name):
	JTagFpga(iInfo, name), _eepDev(0), _loadPort(0)
{
}

JTagEepFpga::~JTagEepFpga()
{
}

void JTagEepFpga::setJTagEeprom(Core::JTagDevBase &eep)
{
	if (!_eepDev)
		_eepDev = &eep;
	else 
		if (_eepDev != &eep)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("FPGA:"+instrInfo().getName()+" JtagEeprom already defined"),
						 (getName()+" == "+_eepDev->getName()));
}

void JTagEepFpga::setLoadPort(Core::Fpga::LoadAssist &ldp)
{
	if (!_loadPort)
		_loadPort = &ldp;
	else 
		if (_loadPort != &ldp)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("FPGA:"+instrInfo().getName()+" loadport already defined"), "");
}

//-----------------------------------------------------------------------------
Core::JTagDevBase *JTagEepFpga::getJTagProgDevice() const 
{
	return _eepDev;
}

Core::Fpga::LoadAssist *JTagEepFpga::getLoadAssist() const
{
	return _loadPort;
}

Core::FpgaLoader *JTagEepFpga::getFpgaLoader() const
{
	return new JTagEepLoader();
}

bool JTagEepFpga::isLoadCompatible(const Core::Fpga *rhs) const
{
	return false; // For now, Eep loaded FPGA's are NOT group loadable.
}

bool JTagEepFpga::isProgrammed(Core::HWContext&) const
{ // An Eeprom loaded Fpga is always in a programmed state after power-on.
	return true;
}

//-----------------------------------------------------------------------------
