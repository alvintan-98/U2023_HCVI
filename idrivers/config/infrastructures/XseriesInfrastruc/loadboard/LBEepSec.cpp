/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "LBEepSec.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"

using namespace LTXC;
using namespace Xseries;

using Xseries::LBEepSec;
using Xseries::LBEepIdSec;
using Xseries::LBEepScratchSec;
using Xseries::LBEepUserSec;
using Xseries::LBEepHistSec;
using Xseries::LBEepCalSec;

//-----------------------------------------------------------------------------
namespace {

	// Space allocations for Xseries loadboards

	unsigned int getIdSize(CommonSys::LBEepSec::SecType t, Core::Eeprom & eep)
	{
		int size = eep.getSize();

		switch(t) {
		case LBEepSec::InstrId: return (   256   ); //    0-255
		case LBEepSec::Scratch: return ( 512-256 ); //  256-511
		case LBEepSec::User   : return (size-512 ); //  512-end
		case LBEepSec::Hist   : return (    0    ); //zero size
		case LBEepSec::Cal    : return (    0    ); //zero size
		}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }

	// Space allocations for Xseries loadboards

    unsigned int getIdAddr(CommonSys::LBEepSec::SecType t, Core::Eeprom &)
	{
		switch(t) {
		case LBEepSec::InstrId: return    0; //    0-255
		case LBEepSec::Scratch: return  256; //  256-511
		case LBEepSec::User   : return  512; //  512-end
		case LBEepSec::Hist   : return    0; //zero size
		case LBEepSec::Cal    : return    0; //zero size
		}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }
} // end unnamed namespace

//-----------------------------------------------------------------------------

LBEepSec::LBEepSec(SecType t, unsigned int externAddr, Core::HwEeprom &hwEep, unsigned int offset, unsigned int size):
    CommonSys::LBEepSec(t, externAddr, hwEep, offset, size)
{
}

LBEepSec::~LBEepSec()
{
}

// 1-byte addressing eeproms are used in Xseries loadboards
// Scan the I2C bus to compute the size of the 24LC02/04/08/16 eeprom
// at external address 0 on this bus.  Assume 256 bytes per address.
int LBEepSec::determineSize(Core::HWContext &hwc, Core::I2C_Bus &i2c)
{
	Cosmos::BitMask scanIds("0xa0,0xa2..0xae");
	Cosmos::BitMask availIds;
	Core::I2C_DeviceScanner(i2c).scan(hwc, scanIds, availIds);
	if (availIds.isInclusive(scanIds))
		return 2048;
	if (availIds.isInclusive(Cosmos::BitMask("0xa0,0xa2..0xa6")))
		return 1024;
	if (availIds.isInclusive(Cosmos::BitMask("0xa0,0xa2")))
		return 512;
	if (availIds.isInclusive(Cosmos::BitMask("0xa0")))
		return 256;
	return 0;
} // end determineSize()


//-----------------------------------------------------------------------------

LBEepScratchSec::LBEepScratchSec(Core::HwEeprom &rawEep, unsigned int externAddr):
	LBEepSec(Scratch, externAddr, rawEep, getIdAddr(Scratch,rawEep), getIdSize(Scratch,rawEep))
{
}


LBEepScratchSec::~LBEepScratchSec() {
}

//-----------------------------------------------------------------------------

LBEepIdSec::LBEepIdSec(Core::HwEeprom &rawEep, unsigned int externAddr):
	LBEepSec(InstrId, externAddr, rawEep, getIdAddr(InstrId,rawEep), getIdSize(InstrId,rawEep))
{
}


LBEepIdSec::~LBEepIdSec() {
}

//-----------------------------------------------------------------------------

LBEepUserSec::LBEepUserSec(Core::HwEeprom &rawEep, unsigned int externAddr):
	LBEepSec(User, externAddr, rawEep, getIdAddr(User,rawEep), getIdSize(User,rawEep))
{
}


LBEepUserSec::~LBEepUserSec() {
}

//-----------------------------------------------------------------------------

LBEepHistSec::LBEepHistSec(Core::HwEeprom &rawEep, unsigned int externAddr):
	LBEepSec(Hist, externAddr, rawEep, getIdAddr(Hist,rawEep), getIdSize(Hist,rawEep))
{
}


LBEepHistSec::~LBEepHistSec() {
}

//-----------------------------------------------------------------------------

LBEepCalSec::LBEepCalSec(Core::HwEeprom &rawEep, unsigned int externAddr):
	LBEepSec(Cal, externAddr, rawEep, getIdAddr(Cal,rawEep), getIdSize(Cal,rawEep))
{
}


LBEepCalSec::~LBEepCalSec() {
}

//-----------------------------------------------------------------------------
