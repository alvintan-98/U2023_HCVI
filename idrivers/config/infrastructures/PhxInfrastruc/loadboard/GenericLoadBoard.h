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
 *  Generic LoadBoard driver for the Phoenix system
 *   The Generic loadboard is a specialized loadboard 
 *   designed to handle up to 7 Mezzanines on the load board.
 *
*/
#include "LoadBoard.h"

namespace LTXC {
namespace Phoenix {

class GenericLoadBoard : public LoadBoard {
public:
	GenericLoadBoard(const Core::InstrumentId&, LoadBoard::HwInterface&, int eeSize);
	~GenericLoadBoard();
	
	const std::string &getFactoryName() const;

	// Determine what Mezzanines are present.
	void hwProbe(Core::HWContext&);

	void fullReset(LTXC::Core::HWContext&);
	void fastReset(LTXC::Core::HWContext&);

private:
	// Disallow copies of any kind.
	GenericLoadBoard(const GenericLoadBoard&);
	GenericLoadBoard &operator=(const GenericLoadBoard&);

}; // end class GenericLoadBoard

} // end namespace Phoenix
} // end namespace LTXC
