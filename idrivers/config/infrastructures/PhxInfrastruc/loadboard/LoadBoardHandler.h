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
 *  Phoenix implementation of the LoadBoardHandler Instrument.
 *
 *   The loadboardHandler sits in the TesterBus::InstrumentTable
 *   providing a static-const instantance that once created never changes
 *   (object address), obeying the rules of a standard instrument.
 *
 *   The handler manages the dynamic change-ability of the loadboard
 *   while allowing specialized loadboard drivers to dynamically change,
 *   such as those used for specialized DiagCal / User loadboards.
 *
 *   For the basic loadboard with an eeprom only, 
 *    the loadboard Handler provides all access needed by the system
 *    to the loadboard(Instrument) Id, History, and CalData contents.
 *
*/
#include "config/infrastructures/PhxInfrastruc/loadboard/LoadBoard.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"

namespace LTXC {
namespace Phoenix {

class LoadBoardHandler : public CommonSys::LoadBoardHandler {
public:
	LoadBoardHandler(LoadBoard::HwInterface&);
	~LoadBoardHandler();

protected:
	//    - Serial operates individually on each instance.
	virtual void selfInit (Core::HWContext&);
	virtual void _setupLoadboard(Core::HWContext&);

private:
	// http://www.atmel.com/dyn/resources/prod_documents/doc5297.pdf
	// AT24C512B Two-wire Serial EEPROM 512K (65,536 x 8)
	// 1 MHz (2.5V, 5.5V), 400 kHz (1.8V) Compatibility
	// 128-byte Page Write Mode (Partial Page Writes Allowed)
	//
	Core::I2C_EepromT1   _lbrdEep;   // Raw loadboard eeprom (address 0xa0)
	Core::IdEeprom       _lbrdIdEep; // ID section of the above

	// Disallow copies of any kind.
	LoadBoardHandler(const LoadBoardHandler&);
	LoadBoardHandler &operator=(const LoadBoardHandler&);

}; // end class LoadBoardHandler

} // end namespace Phoenix
} // end namespace LTXC 
