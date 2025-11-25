/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CpiEep.h" // Assure can build standalone

using namespace LTXC;
using Phoenix::CpiIdEep;
using Phoenix::CpiFlash;

//-----------------------------------------------------------------------------
namespace {
	const std::string sScratch     ("InstId-Scratch");
	const std::string sInstrId     ("InstId");
	const std::string sAdapterId   ("AdapterId");
	const std::string sInterposerId("InterposerId");
	const std::string sFlyoverId   ("FlyoverId");
	const std::string sBaseId      ("BaseId");
	const std::string sSpare       ("InstId-Spare");
	const std::string &getIdName(CpiIdEep::SecType t) {
		switch(t) {
		case CpiIdEep::Scratch: return sScratch;
		case CpiIdEep::InstrId: return sInstrId;
		case CpiIdEep::AdapterId: return sAdapterId;
		case CpiIdEep::InterposerId: return sInterposerId;
		case CpiIdEep::FlyoverId: return sFlyoverId;
		case CpiIdEep::BaseId: return sBaseId;
		case CpiIdEep::Spare  : return sSpare;
		}
		COSMOS_THROW(Cosmos::RuntimeError, "CpiIdEep:: Illegal type","");
	}
	unsigned int getIdSize(CpiIdEep::SecType t, Core::Eeprom &hw) {
		switch(t) {
		case CpiIdEep::Scratch: return 256;
		case CpiIdEep::InstrId: return 1024;
		case CpiIdEep::AdapterId: return 256;
		case CpiIdEep::InterposerId: return 256;
		case CpiIdEep::FlyoverId: return 256;
		case CpiIdEep::BaseId: return 256;
		case CpiIdEep::Spare  : return hw.getSize()-2304;
		}
		COSMOS_THROW(Cosmos::RuntimeError, "CpiIdEep:: Illegal type","");
	}
	unsigned int getIdAddr(CpiIdEep::SecType t, Core::Eeprom &hw) {
		switch(t) {
		case CpiIdEep::Scratch: return 0;
		case CpiIdEep::InstrId: return 256;
		case CpiIdEep::AdapterId: return 1280;
		case CpiIdEep::InterposerId: return 1536;
		case CpiIdEep::FlyoverId: return 1792; 
		case CpiIdEep::BaseId: return 2048; 
		case CpiIdEep::Spare  : return 2304;
		}
		COSMOS_THROW(Cosmos::RuntimeError, "CpiIdEep:: Illegal type","");
	}
}

//-----------------------------------------------------------------------------
CpiIdEep::CpiIdEep(const Core::InstrumentInfo &iInfo, CpiIdEep::SecType t, Core::HwEeprom &hw):
	EepromSection(hw, getIdName(t), getIdAddr(t,hw), getIdSize(t,hw))
{
}

CpiIdEep::~CpiIdEep()
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	const std::string sDScratch("Data-Scratch");
	const std::string sCalData("CalData");
	const std::string sHistory("History");
	const std::string sCode   ("Code");
	const std::string &getFName(CpiFlash::SecType t) {
		switch(t) {
		case CpiFlash::Scratch: return sDScratch;
		case CpiFlash::CalData: return sCalData;
		case CpiFlash::History: return sHistory;
		case CpiFlash::Code   : return sCode;
		}
		COSMOS_THROW(Cosmos::RuntimeError, "CpiFlash:: Illegal type","");
	}
	enum { SegSize = 0x10000, MaxHistSize = 0x200000 };
	unsigned int getHistSize(int esize) {
		int hsize(esize/4);
		return (hsize > MaxHistSize) ? MaxHistSize : hsize;
	}
}

//-----------------------------------------------------------------------------
CpiFlash::CpiFlash(const Core::InstrumentInfo &iInfo, CpiFlash::SecType t, Core::HwEeprom &hw):
	EepromSection(hw, getFName(t), 0,0), _secType(t)
{
}

CpiFlash::~CpiFlash()
{
}

int CpiFlash::getBaseAddr() const
{
	int esize(getBaseEeprom().getSize());
	switch(_secType) {
	case CpiFlash::Scratch: return 0;
	case CpiFlash::Code   : return 0;
	case CpiFlash::CalData: return SegSize;
	case CpiFlash::History: return esize - getHistSize(esize);
	default:
		COSMOS_THROW(Cosmos::RuntimeError, "CpiFlash:: Unknown type","");
	}
}

int CpiFlash::getSize() const
{
	int esize(getBaseEeprom().getSize());
	switch(_secType) {
	case CpiFlash::Scratch: return SegSize; // 64k matching minimum section erase size.
	case CpiFlash::CalData: return esize - (getHistSize(esize) + SegSize);
	case CpiFlash::History: return getHistSize(esize);
	case CpiFlash::Code   : return esize;
	default:
		COSMOS_THROW(Cosmos::RuntimeError, "CpiFlash:: Unknown type","");
	}
}

//-----------------------------------------------------------------------------
