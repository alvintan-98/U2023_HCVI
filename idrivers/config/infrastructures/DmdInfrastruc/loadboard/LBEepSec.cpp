/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "LBEepSec.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"

using namespace LTXC;
using namespace Diamond;

using Diamond::LBEepSec;
using Diamond::LBEepIdSec;
using Diamond::LBEepScratchSec;
using Diamond::LBEepUserSec;
using Diamond::LBEepHistSec;
using Diamond::LBEepCalSec;

//-----------------------------------------------------------------------------
namespace {

	// Space allocations for DMD loadboards

	unsigned int getIdSize(CommonSys::LBEepSec::SecType t, Core::Eeprom & eep)
	{
		int size = eep.getSize();

		if (size == 1024 || size == 2048)
		{
			switch(t) {
			case LBEepSec::InstrId: return (   256   ); //    0-255
			case LBEepSec::Scratch: return ( 512-256 ); //  256-511
			case LBEepSec::User   : return (size-512 ); //  512-end
			case LBEepSec::Hist   : return (    0    ); //zero size
			case LBEepSec::Cal    : return (    0    ); //zero size
			}
		}
		else if (size == 4096)
		{
			switch(t) {
			case LBEepSec::Scratch : return (   256   ); //    0-255
			case LBEepSec::InstrId : return ( 512-256 ); //  256-511
			case LBEepSec::User    : return (4092-512 ); // 512-4091
			case LBEepSec::Hist    : return (    0    ); //zero size
			case LBEepSec::Cal     : return (    0    ); //zero size
			}
		}
		else
		{
			switch(t) {
			case LBEepSec::Scratch : return (   256   ); //    0-255
			case LBEepSec::InstrId : return ( 512-256 ); //  256-511
			case LBEepSec::Cal     : return (2048-512 ); // 512-2047
			case LBEepSec::Hist    : return (4092-2048); //2048-4091
			case LBEepSec::User    : return (size-4096); //4096-end
			}
		}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }

	// Space allocations for DMD loadboards

    unsigned int getIdAddr(CommonSys::LBEepSec::SecType t, Core::Eeprom & eep)
	{
    	int size = eep.getSize();

    	if (size == 1024 || size == 2048)
    	{
    		switch(t) {
    		case LBEepSec::InstrId: return    0; //    0-255
    		case LBEepSec::Scratch: return  256; //  256-512
    		case LBEepSec::User   : return  512; // 512-1024
    		case LBEepSec::Hist   : return    0; //zero size
    		case LBEepSec::Cal    : return    0; //zero size
    		}
    	}
    	else if (size == 4096)
    	{
    		switch(t) {
    		case LBEepSec::Scratch : return    0; //    0-255
    		case LBEepSec::InstrId : return  256; //  256-512
    		case LBEepSec::User    : return  512; // 512-4091
    		case LBEepSec::Hist    : return    0; //zero size
    		case LBEepSec::Cal     : return    0; //zero size
    		}
    	}
    	else
    	{
    		switch(t) {
    		case LBEepSec::Scratch : return    0; //    0-255
    		case LBEepSec::InstrId : return  256; //  256-512
			case LBEepSec::Cal     : return  512; // 512-2047
			case LBEepSec::Hist    : return 2048; //2048-4091
    		case LBEepSec::User    : return  4096;//4096-end
    		}
    	}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }
} // end unnamed namespace

//-----------------------------------------------------------------------------

LBEepSec::LBEepSec(SecType t, Core::HwEeprom &hwEep, unsigned int addr, unsigned int size):
    CommonSys::LBEepSec(t, 0, hwEep, addr, size)
{
}

LBEepSec::~LBEepSec()
{
}

//-----------------------------------------------------------------------------

LBEepScratchSec::LBEepScratchSec(Core::HwEeprom &hwc):
	LBEepSec(Scratch, hwc, getIdAddr(Scratch,hwc), getIdSize(Scratch,hwc))
{
}


LBEepScratchSec::~LBEepScratchSec() {
}

//-----------------------------------------------------------------------------

LBEepIdSec::LBEepIdSec(Core::HwEeprom &hwc):
	LBEepSec(InstrId, hwc, getIdAddr(InstrId,hwc), getIdSize(InstrId,hwc))
{
}


LBEepIdSec::~LBEepIdSec() {
}

//-----------------------------------------------------------------------------

LBEepUserSec::LBEepUserSec(Core::HwEeprom &hwc):
	LBEepSec(User, hwc, getIdAddr(User,hwc), getIdSize(User,hwc))
{
}


LBEepUserSec::~LBEepUserSec() {
}

//-----------------------------------------------------------------------------

LBEepHistSec::LBEepHistSec(Core::HwEeprom &hwc):
	LBEepSec(Hist, hwc, getIdAddr(Hist,hwc), getIdSize(Hist,hwc))
{
}


LBEepHistSec::~LBEepHistSec() {
}

//-----------------------------------------------------------------------------

LBEepCalSec::LBEepCalSec(Core::HwEeprom &hwc):
	LBEepSec(Cal, hwc, getIdAddr(Cal,hwc), getIdSize(Cal,hwc))
{
}


LBEepCalSec::~LBEepCalSec() {
}

//-----------------------------------------------------------------------------
