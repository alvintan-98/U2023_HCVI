/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "LBEepSec.h" // Assure can build standalone
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>

using namespace LTXC;
using CommonSys::LBEepSec;
using CommonSys::LBEepScratchSec;
using CommonSys::LBEepIdSec;
using CommonSys::LBEepHistSec;
using CommonSys::LBEepUserSec;
using CommonSys::LBEepCalSec;

//-----------------------------------------------------------------------------
namespace {
    enum { MinCapacity = 4096, RecommendedCapacity = 65536 };
    const std::string sScratch ("Scratch");
    const std::string sId      ("Id");
    const std::string sUser    ("User");
    const std::string sHist    ("Hist");
    const std::string sCal     ("Cal");

	std::string makeName(LBEepSec::SecType t, int stackPos, const std::string &base) {
		std::stringstream sstr;
		if (stackPos == 0) sstr<< "Lbrd";
        else if (stackPos < 0) sstr<<base;
		else sstr<<"Adapter"<<stackPos;
		sstr<< "-" << LBEepSec::secName(t);
		return sstr.str();
	}

	unsigned int getIdSize(LBEepSec::SecType t, Core::Eeprom &hw, bool userTakesAll=false, int realSize=-1)
	{
        int size = (realSize > 0) ? realSize : hw.getSize();
		if (size < MinCapacity) {
			std::cout<< "**** Load Board Eeprom capacity must be at least " << MinCapacity 
					 << " bytes. Actual capacity is " << size << " ****" << std::endl;
		}
		if (size == 4096 || userTakesAll) {
			switch(t) {
			case LBEepSec::Scratch : return (   256   ); //    0-255
			case LBEepSec::InstrId : return ( 512-256 ); //  256-511
			case LBEepSec::User    : return (size-4-512 ); // 512-4091 or end-4 if userTakesAll
			case LBEepSec::Hist    : return (    0    ); //zero size
			case LBEepSec::Cal     : return (    0    ); //zero size
			}
		}
		else {
			switch(t) {
			case LBEepSec::Scratch : return (   256   ); //    0-255
			case LBEepSec::InstrId : return ( 512-256 ); //  256-511
			case LBEepSec::Cal     : return (2048-512 ); // 512-2047
			case LBEepSec::Hist    : return (4092-2048); //2048-4091
			case LBEepSec::User    : return (size-4-4096); //4096 to end-4
			}
		}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }

    unsigned int getIdAddr(LBEepSec::SecType t, Core::Eeprom &hw, bool userTakesAll=false, int realSize=-1)
	{
        int size = (realSize > 0) ? realSize : hw.getSize();

    	if (size == 4096 || userTakesAll) {
    		switch(t) {
    		case LBEepSec::Scratch : return    0; //    0-255
    		case LBEepSec::InstrId : return  256; //  256-512
    		case LBEepSec::User    : return  512; // 512-4091
    		case LBEepSec::Hist    : return    0; //zero size
    		case LBEepSec::Cal     : return    0; //zero size
    		}
    	}
    	else {
    		switch(t) {
    		case LBEepSec::Scratch : return    0; //    0-255
    		case LBEepSec::InstrId : return  256; //  256-512
			case LBEepSec::Cal     : return  512; // 512-2047
			case LBEepSec::Hist    : return 2048; //2048-4091
    		case LBEepSec::User    : return 4096; //4096-end
    		}
    	}
		COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec:: Illegal type","");
    }
} // end unnamed namespace

int LBEepSec::minCapacity()         { return MinCapacity; }
int LBEepSec::recommendedCapacity() { return RecommendedCapacity; }

//-----------------------------------------------------------------------------

LBEepSec::LBEepSec(LBEepSec::SecType t, int stackPos, Core::HwEeprom &hw, unsigned int addr, unsigned int size):
    EepromSection(hw, makeName(t,stackPos,hw.getName()), addr, size)
{
}

LBEepSec::~LBEepSec()
{
}

int LBEepSec::calcPageSize(int eeSize)
{
	if (eeSize >= 131072) return 256; // 128-up KB
	if (eeSize >= 65536)  return 128; //  64    KB
	if (eeSize >= 16384)  return  64; //  16-32 KB
	if (eeSize >=  4096)  return  32; //   4-8  KB
	return 16;                        //    2   KB (minimum supported by this code)
}

Core::I2C_Bus::Speed LBEepSec::calcSpeed(int eeSize)
{
	if (eeSize == 2048) {
		// For DMD and Xseries legacy loadboards.
		// Both use 24LC16, 2K byte eeprom, with 1-byte address.
		// Loadboards have 10k pullup which limits speed to S100k.
		// Smaller eeproms have (never?) been used and are not supported.
		return Core::I2C_Bus::S100k;
	}
	if (eeSize >= 64000) {
		return Core::I2C_Bus::S1M; // 64k eeproms support 1M speed down to 2.5V
	}
	return Core::I2C_Bus::S400k;	// Other eeprom types need 5V for 1M so default to 400k.
}

int LBEepSec::determineSize(Core::HWContext &hwc, Core::Eeprom &eep)
{
    return determineSize(hwc, eep, false);
}

int LBEepSec::determineSize(Core::HWContext &hwc, Core::Eeprom &eep, bool restore4k)
{
	if (hwc.isSimMode()) {
        int eSize(eep.getSize());
        return (eSize > RecommendedCapacity || eSize < MinCapacity) ? RecommendedCapacity : eSize;
    }
	try {
		enum { MarkMask=0xfe0000ff, MarkKey=0xC00000DE, SizeMask= 0x01ffff00, SizeShift=8 };
		unsigned int sizeMark(0); // Read mark at 64k.  This will truncate to the actual end marker.
		eep.read(hwc, 65532, ((unsigned char*)&sizeMark), 4);
        if ((sizeMark & MarkMask) == MarkKey) 
			return (sizeMark & SizeMask) >> SizeShift; // Return the actual size.

		unsigned int save4k(0);
		unsigned int save8k;
		unsigned int save16k;
		unsigned int save32k;
		if (restore4k) 
            eep.read(hwc, 4092, ((unsigned char*) &save4k), 4);
		eep.read(hwc,  8188, ((unsigned char*) &save8k), 4);
		eep.read(hwc, 16380, ((unsigned char*)&save16k), 4);
		eep.read(hwc, 32764, ((unsigned char*)&save32k), 4);

		unsigned int mark;
		enum { Code64k = (65536<<SizeShift)|MarkKey,
			   Code32k = (32768<<SizeShift)|MarkKey,
			   Code16k = (16384<<SizeShift)|MarkKey,
			   Code8k  = ( 8192<<SizeShift)|MarkKey,
			   Code4k  = ( 4096<<SizeShift)|MarkKey }; // Write largest mark first, smaller will overwrite
		mark=Code64k; eep.write(hwc, 65532, ((unsigned char*)&mark), 4); 
		mark=Code32k; eep.write(hwc, 32764, ((unsigned char*)&mark), 4); 
		mark=Code16k; eep.write(hwc, 16380, ((unsigned char*)&mark), 4); 
		mark=Code8k;  eep.write(hwc,  8188, ((unsigned char*)&mark), 4); 
		mark=Code4k;  eep.write(hwc,  4092, ((unsigned char*)&mark), 4); 

		eep.read(hwc, 65532, ((unsigned char*)&sizeMark), 4);
        switch (sizeMark) {
        case Code64k: eep.write(hwc, 32764, ((unsigned char*)&save32k), 4); // Restore 32k value.
        case Code32k: eep.write(hwc, 16380, ((unsigned char*)&save16k), 4); // Restore 16k value.
        case Code16k: eep.write(hwc,  8188, ((unsigned char*) &save8k), 4); // Restore  8k value.
        case Code8k:  
            if (restore4k) eep.write(hwc,  4092, ((unsigned char*) &save4k), 4); // Restore 4k value.
            else eep.write(hwc, 4092, ((unsigned char*) &sizeMark), 4); // Put mark in 4k position.
        case Code4k:  return (sizeMark & SizeMask) >> SizeShift; // Return the actual size.
        default: break;
        }
	}
	catch(Cosmos::BaseException &err) {
		std::cout << "**LbrdIdEeprom read error: "<< err.getErrorData().getDetail() 
				  << ", " << eep << std::endl;
	}
	Cosmos::BaseException::clearException();
	return MinCapacity-1;		// Bad read / exception, return minSize, no restore needed.
}

//-----------------------------------------------------------------------------

LBEepScratchSec::LBEepScratchSec(Core::HwEeprom &hw, int id):
	LBEepSec(Scratch, id, hw, getIdAddr(Scratch,hw), getIdSize(Scratch,hw))
{
}

LBEepIdSec::LBEepIdSec(Core::HwEeprom &hw, int id):
	LBEepSec(InstrId, id, hw, getIdAddr(InstrId,hw), getIdSize(InstrId,hw))
{
}

LBEepUserSec::LBEepUserSec(Core::HwEeprom &hw, int id):
	LBEepSec(User, id, hw, getIdAddr(User,hw), getIdSize(User,hw))
{
}
LBEepUserSec::LBEepUserSec(Core::HwEeprom &hw, int id, bool userTakesAll, int realSize):
	LBEepSec(User, id, hw, getIdAddr(User,hw,userTakesAll,realSize), getIdSize(User,hw,userTakesAll,realSize))
{
}

LBEepHistSec::LBEepHistSec(Core::HwEeprom &hw, int id):
	LBEepSec(Hist, id, hw, getIdAddr(Hist,hw), getIdSize(Hist,hw))
{
}

LBEepCalSec::LBEepCalSec(Core::HwEeprom &hw, int id):
	LBEepSec(Cal, id, hw, getIdAddr(Cal,hw), getIdSize(Cal,hw))
{
}

//-----------------------------------------------------------------------------
LBEepScratchSec::~LBEepScratchSec() {
}

LBEepIdSec::~LBEepIdSec() {
}

LBEepUserSec::~LBEepUserSec() {
}

LBEepHistSec::~LBEepHistSec() {
}

LBEepCalSec::~LBEepCalSec() {
}

//-----------------------------------------------------------------------------
const std::string &LBEepScratchSec::secName() {
	return LBEepSec::secName(Scratch);
}

const std::string &LBEepIdSec::secName() {
	return LBEepSec::secName(InstrId);
}

const std::string &LBEepUserSec::secName() {
	return LBEepSec::secName(User);
}

const std::string &LBEepHistSec::secName() {
	return LBEepSec::secName(Hist);
}

const std::string &LBEepCalSec::secName() {
	return LBEepSec::secName(Cal);
}

const std::string &LBEepSec::secName(SecType t) {
	switch (t) {
		case Scratch  : return sScratch;
		case InstrId  : return sId;
		case User     : return sUser;
		case Hist     : return sHist;
		case Cal      : return sCal;
	}
	COSMOS_THROW(Cosmos::RuntimeError, "LBEepSec::secName(): Illegal type","");
}

//-----------------------------------------------------------------------------
