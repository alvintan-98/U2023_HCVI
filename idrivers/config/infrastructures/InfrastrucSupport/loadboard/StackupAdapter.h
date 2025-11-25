#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  Base class for CommonSys (PHX/DMD/Xseries)Stackup Adapter
 *
*/
#include "instrument_generic/generic/InstrumentHistory.h"
#include "LBEepSec.h"
#include "LoadBoard.h"

namespace LTXC {
namespace CommonSys {

class StackupAdapter : public Core::InstrumentModule {
public:
	StackupAdapter(const Core::InstrumentInfo&,
		const std::string&);
	~StackupAdapter();

	const Core::InstrumentId &getId() const { return _modId; }
	bool validId(Core::HWContext&) { return true; } // I was created because I have a valid ID

	Core::InstrumentHistory &getHistory();
	Core::Eeprom           &getUserData();
	Core::Eeprom         &getCalStorage();

protected:
	Core::InstrumentId _modId;
	Core::InstrumentHistory *_history;
	LBEepSec *_userData;
	LBEepSec *_calStore;

private:
	// Disallow copies of any kind.
	StackupAdapter(const StackupAdapter&);
	StackupAdapter &operator=(const StackupAdapter&);
};

} // end namespace CommonSys
} // end namespace LTXC
