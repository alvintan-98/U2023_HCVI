/*************************************************************************\   
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/    
#include "StackupAdapter.h" // Assure can compile standalone.

using namespace LTXC;
using namespace CommonSys;

//-----------------------------------------------------------------------------
StackupAdapter::StackupAdapter(
	const Core::InstrumentInfo &iInfo,
	const std::string &name
) :
    InstrumentModule(iInfo, name)
{ 
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

StackupAdapter::~StackupAdapter() 
{
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

Core::InstrumentHistory &StackupAdapter::getHistory()
{
	if (_history) {
		return (*_history);
	}
	return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom           &StackupAdapter::getUserData()
{
	if (_userData) {
		return (*_userData);
	}
	return Core::Eeprom::getNullEeprom();
}

Core::Eeprom         &StackupAdapter::getCalStorage()
{
	if (_calStore) {
		return (*_calStore);
	}
	return Core::Eeprom::getNullEeprom();
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------

