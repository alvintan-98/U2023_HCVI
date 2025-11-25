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
 *  Xseries implementation of the LoadBoardHandler Instrument.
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
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "instrument_generic/i2c/I2cEepromT0.h"                                    // For eeproms with 1-byte address
#include "instrument_generic/i2c/I2cEepromT1.h"                                    // For eeproms with 2-byte address

namespace LTXC {
namespace Xseries {

class LoadBoardHandler : public CommonSys::LoadBoardHandler {
public:
	LoadBoardHandler(LoadBoard::HwInterface&);
	~LoadBoardHandler();

    // Need to look for loadboard at startup to allow Full Loadboard based Instuments to be properly instantiated.
    //  DUT power must be available at TestProgram load time for this to work properly.
	void instantiateDependencies(ConfigMode, Core::InstrumentIDMap const &simInstrIDs);

protected:
	//    - Serial operates individually on each instance.
	virtual void selfInit (Core::HWContext&);
	virtual void _setupLoadboard(Core::HWContext&); // This is the normal setup Call, used by the baseClass.

private:
	CommonSys::LoadBoard *detectLoadboard(Core::HWContext&, bool inSysStartup); // This is the main setup method.

	// The first loadboard eeprom on each I2C (main and aux) must be an I2C_EepromT0 (1-byte address).
	// It must be on the main I2C starting at external address 0.
	// It can occupy external address space (0) 24C02, (0-1) 24C04, (0-3) 24C08, or (0-7) 24C16
	// Sizes are from 256 bytes (24C02) to 2K bytes (24C16).
	Core::I2C_EepromT0   _mainEep1;      // Raw eeprom at external address 0 on the main I2C
	XseriesIdTranslator  _mainIdEep;     // ID section of the above (_lbrdId is in the base class)
	Core::I2C_EepromT0   _aux_Eep1;      // Raw eeprom at external address 0 on the aux I2C
	XseriesIdTranslator  _aux_IdEep;     // ID section of the above
	Core::InstrumentId   _aux_Id;        // The ID object (after readin from _aux_Eep1)

	// A second loadboard eeprom on each I2C is optional. It must be an I2C_EepromT1 (2-byte address)
	// See Xseries::LoadBoard in LoadBoard.cpp

	// The second eeprom cannot exist if the first one a 24C16, which hogs all the addresses
	Core::I2C_EepromT1  *_mainEep2;      // Raw eeprom at _mainEep2Addr on the main I2C
	unsigned int         _mainEep2Addr;  // External address; 0 = not present
	Core::I2C_EepromT1  *_aux_Eep2;      // Raw eeprom at _aux_Eep2Addr on the main I2C
	unsigned int         _aux_Eep2Addr;  // External address; 0 = not present

	// The pointers to the eeprom sections are inherited from the base class.

	// Disallow copies of any kind.
	LoadBoardHandler(const LoadBoardHandler&);
	LoadBoardHandler &operator=(const LoadBoardHandler&);

}; // end class LoadBoardHandler

} // end namespace Xseries
} // end namespace LTXC 
