/*************************************************************************\
 * (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
 *   This computer program includes Confidential, Proprietary Information
 *   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
 *   reproduction is prohibited unless authorized in writing by an officer
 *   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "RFDI_LoadBoard.h" // Assure can build standalone
#include "instrument_generic/generic/InstrumentHistory.h"
#include "instrument_generic/i2c/I2cDeviceScanner.h"
#include "cosmlib/string_util/OStreamFlags.h"

using namespace LTXC;

//-----------------------------------------------------------------------------
RFDirectDock::LoadBoard::LoadBoard(const Core::InstrumentId &brdId, 
                                   RFDirectDock::LoadBoard::HwInterface &hwIf, int eAddr, int eSize): 
    CommonSys::LoadBoard(brdId, hwIf),
    _rfBus(_instrInfo, hwIf, eAddr, eSize),
    _intercept1(_instrInfo, "Interceptor1", hwIf.getI2c(HwInterface::RFI2c1)),
    _intercept2(_instrInfo, "Interceptor2", hwIf.getI2c(HwInterface::RFI2c2)),
    _intercept3(_instrInfo, "Interceptor3", hwIf.getI2c(HwInterface::RFI2c3)),
    _intercept4(_instrInfo, "Interceptor4", hwIf.getI2c(HwInterface::RFI2c4)),
    _intercept5(_instrInfo, "Interceptor5", hwIf.getI2c(HwInterface::RFI2c5)),
    _intercept6(_instrInfo, "Interceptor6", hwIf.getI2c(HwInterface::RFI2c6)),
    _intercept7(_instrInfo, "Interceptor7", hwIf.getI2c(HwInterface::RFI2c7)),
    _intercept8(_instrInfo, "Interceptor8", hwIf.getI2c(HwInterface::RFI2c8))
{
    registerCore(_rfBus, _rfBus.getIdEeprom(), _rfBus.getHistory(), _rfBus.getCalData());
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c1));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c2));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c3));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c4));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c5));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c6));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c7));
    _rfBus.registerI2cBus(hwIf.getI2c(HwInterface::RFI2c8));
}

RFDirectDock::LoadBoard::~LoadBoard() 
{
}

const std::string &RFDirectDock::LoadBoard::getFactoryName() const
{
    static std::string facName("RFDirectDock");
    return facName;
}

RFDirectDock::LoadBoard::HwInterface &RFDirectDock::LoadBoard::getHwInterface()
{
    return _rfBus.getHwInterface();
}

Core::Eeprom &RFDirectDock::LoadBoard::getUserData()
{
    return _rfBus.getUserData();
}

//-----------------------------------------------------------------------------
void RFDirectDock::LoadBoard::hwProbe(Core::HWContext &hwc)
{
    _intercept1.hwProbe(hwc);
    _intercept2.hwProbe(hwc);
    _intercept3.hwProbe(hwc);
    _intercept4.hwProbe(hwc);
    _intercept5.hwProbe(hwc);
    _intercept6.hwProbe(hwc);
    _intercept7.hwProbe(hwc);
    _intercept8.hwProbe(hwc);
}

void RFDirectDock::LoadBoard::initialize(Core::HWContext &hwc)
{
}

void RFDirectDock::LoadBoard::fullReset(Core::HWContext &hwc)
{
}

void RFDirectDock::LoadBoard::print(std::ostream &str) const
{
    str << getFactoryName()<<": "
        << getInstrInfo().getIndexName()
        << " Slot[" << getSlotId() << "]:" << getId();
}

//-------------------------------------------------------------------------------------------------
const Core::InstrumentInfo &RFDirectDock::LoadBoard::getInstrInfo() const
{
    return CommonSys::LoadBoard::getInstrInfo();
}

const Core::InstrumentId &RFDirectDock::LoadBoard::getId() const
{
    return CommonSys::LoadBoard::getId();
}

Core::Instrument &RFDirectDock::LoadBoard::getInstrument()
{
    return CommonSys::LoadBoard::getInstrument();
}

//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
namespace {
    std::string makeEepName(int i2cAddr) {
        std::stringstream name;
        name<<"LbrdIdEep"<<i2cAddr;
        return name.str();
    }
}

RFDirectDock::LoadBoard::RFDiBusSM::RFDiBusSM(const Core::InstrumentInfo &iInfo,
                                              RFDirectDock::LoadBoard::HwInterface &hwIf, int eAddr, int eSize):
    Core::InstrumentBusSM(iInfo, "RFDiLoadBoard"),
    _hwIf(hwIf), _eepAddr((eAddr<0)?0:eAddr), _eeSize(eSize),
    _eep(iInfo, makeEepName(_eepAddr), ((eAddr<0)?hwIf.i2cBus():hwIf.idI2c()), _eepAddr, ((eSize<4096)?4096:eSize), 
         CommonSys::LBEepSec::calcPageSize((eSize<4096)?4096:eSize), Core::I2C_Bus::S400k),
    _idEp(new CommonSys::LBEepIdSec(_eep, _eepAddr)),
    _userData(_eep, _eepAddr),
    _calData(_eep, _eepAddr),
    _history(!_calData.getSize()?&Core::InstrumentHistory::getNullHistory() // No cal, no history either.
             : new Core::InstrumentHistory(new CommonSys::LBEepHistSec(_eep, _eepAddr))),
    _eLink(iInfo)
{
    //registerEeprom(_eep); // Register raw eeprom access to BusModule.
    if (_userData.getSize() > 0) { // No user space, no spare either.
        iInfo.getInstr().registerEeprom(_userData);
        iInfo.getInstr().registerEeprom(*new CommonSys::LBEepScratchSec(_eep, _eepAddr));
    }
    if (&hwIf.regBus() != &Core::RegisterBus::getNullBus())
        _regBuses.push_back(&hwIf.regBus()); // [0] - Lbrd Bus
    if (&hwIf.idI2c() != &Core::I2C_Bus::getNullBus())
        _i2cBuses.push_back(&hwIf.idI2c());  // [0] - Id I2c interface.
    if (&hwIf.i2cBus() != &Core::I2C_Bus::getNullBus())
        _i2cBuses.push_back(&hwIf.i2cBus()); // [1] - LbrdI2c for user
}

RFDirectDock::LoadBoard::RFDiBusSM::~RFDiBusSM()
{
}

void RFDirectDock::LoadBoard::RFDiBusSM::print(std::ostream &str) const
{
    if(Cosmos::OStreamFlags::isXml(str))
        str <<std::hex<< "<LbrdIf>"
            << getName() << "<RsrcId>"<<getRsrcId()<<"</RsrcId>"
            <<"</LbrdIf>";
    else
        str <<"LbrdIf:: " << getName() <<", RsrcId "<<getRsrcId();
}

Core::RegisterBus &RFDirectDock::LoadBoard::RFDiBusSM::getAssignedRegBus(int)
{
    return Core::RegisterBus::getNullBus();
}

bool RFDirectDock::LoadBoard::RFDiBusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(hwc.isSimMode() || _eep.isAvailable(hwc));
    if (_state == ConfigError && str) {
        if (_eeSize < CommonSys::LBEepSec::minCapacity())
            *str << "Invalid Eeprom, expect 24C512 for LoadBoard ID and UserData support, ";
    }
    if (str) *str << getStateString(alive);
    return alive;
}

Core::Eeprom *RFDirectDock::LoadBoard::RFDiBusSM::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

void RFDirectDock::LoadBoard::RFDiBusSM::hwProbe(Core::HWContext &hwc)
{
}

void RFDirectDock::LoadBoard::RFDiBusSM::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if (isAlive(hwc)) {
        _state = IsAlive;
        if (_eeSize >= CommonSys::LBEepSec::minCapacity()) 
            if (hwc.isSimMode() || _idEp.updateInstrId(hwc)) return;
    }
    _state = ConfigError; // Bad eeprom or bad ID info.
}

bool RFDirectDock::LoadBoard::RFDiBusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus&)
{
    return false;
}

//------------------------------------------------------------------------------------------------------
#ifdef skipit
//------------------------------------------------------------------------------------------------------
namespace {
    enum { I2cEeBaseAddr = 0xA0 
    };
}

RFDi_EepromAuto::RFDi_EepromAuto(const Core::InstrumentInfo &iInfo, const std::string &name, Core::I2C_Bus &i2c, int chipId):
    HwEeprom(iInfo, name, 524288), _i2c(i2c), _devAddr(I2cEeBaseAddr+(chipId*2)),
    _size(0), _pgSize(16), _speed(Core::I2C_Bus::S100k), _eeprom(NULL)
{
	if ((chipId < 0) || (chipId > 7)) {
		COSMOS_THROW(Cosmos::RuntimeError,
					 "I2C_EepromAuto:: Illegal chipId, expected 0-7",("Id="+std::to_string(chipId)));
	}
}

RFDi_EepromAuto::~RFDi_EepromAuto()
{
	if (_eeprom) delete _eeprom;
}

int RFDi_EepromAuto::getId() const 
{
    return (_devAddr - I2cEeBaseAddr) / 2;
}

void RFDi_EepromAuto::_waitForAccess(Core::HWContext &hwc, bool wflg, const std::string &name)
{
	// Max time-out for I2c IdEeprom (24xx32) == 5ms.
	// Wait upto 12ms for prior write to complete. 
	Cosmos::MicroSecDelay timeOut = 12000;
	int hardDly = ((wflg) ? 1000 : 250);
	bool tout = false;
	unsigned char cmd(_devAddr);
	int trys = 2, checks(0);
	while(trys > 0) {			// Wait for two tries after time-out.
		// Trigger busy poll on port by doing a device select.
		if (_i2c.write(hwc, &cmd, 1, true, true)) return;
		checks++;
		if (!tout) {
			tout = timeOut.isDone(); // Assure we get one last try on time-out.
			if (!tout) {
				Cosmos::MicroSecDelay::wait(hardDly); // Do a hard wait between polls.
				hardDly /= 2;
				if (hardDly < 250) hardDly = 250;
			}
		}
		else --trys;
	}
	/*Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<" wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError,
				 ("I2C_EepromAuto::"+getInstrInfo().getName()+":"+getName()+" "+name+" access TimeOut"), 
				 detail.str());*/
}

void RFDi_EepromAuto::_checkForError(Core::HWContext &hwc, const std::string &name)
{
	std::string errStr;
	bool err(_i2c.hasError(hwc, &errStr));

	if (err)
		COSMOS_THROW(Cosmos::HwError, 
					 ("RFDi_EepromAuto::"+getInstrInfo().getName()+":"+getName()+" "+name+" access error"), errStr);
}

//-----------------------------------------------------------------------------
bool RFDi_EepromAuto::isAvailable(Core::HWContext &hwc) const
{
	unsigned char cmd(_devAddr);
    Cosmos::Mutex::Lock lock(_i2c.getMutex());
	_i2c.init(hwc,_speed);		// Select port and set scan speed.
	// Trigger busy poll on port by doing a device select.
	bool avail(_i2c.write(hwc, &cmd, 1, true, true) || // Try 2 times.
			   _i2c.write(hwc, &cmd, 1, true, true));
	_i2c.disable(hwc);			// Done, disable access.
	return avail;
}

//-----------------------------------------------------------------------------
bool RFDi_EepromAuto::detect(Core::HWContext &hwc, bool redo)
{
	if (!isAvailable(hwc))
		return false;

	if (_eeprom) {
        if (redo) return true;

		delete _eeprom;
		_eeprom = NULL;
        _size   = 0;
	}

	if (!hwc.isSimMode()) {
		const Core::InstrumentInfo &iInfo(getInstrInfo());
		Core::Resource lbrdHandlers("LoadBoardHandler");
		Core::HWContext::ResourcePusher pusher(hwc, lbrdHandlers);

        int chipId(getId());
		if (is1byteEeprom(hwc)) { // check whether the eeprom is 1-byte addressing
            _speed = Core::I2C_Bus::S100k; // 1-byte eep  Speed is 100k typ
            _size  = 256;
            if (!(getId()&1)) { // If not an Odd id, merge adjacent pages.
                Cosmos::BitMask scanIds, availIds;
                if (chipId == 0) scanIds = "0xA2,0xA4,0xA6,0xA8,0xAA,0xAC,0xAE";
                if (chipId == 2) scanIds = "0xA6";
                if (chipId == 4) scanIds = "0xAA,0xAC,0xAE";
                if (chipId == 6) scanIds = "0xAE";
                if (Core::I2C_DeviceScanner(_i2c, _speed).scan(hwc, scanIds, availIds)) {
                    if (availIds == scanIds) // All possible are there, grow to full size.
                        for(int adj(_devAddr+2); availIds[adj]; _size += 256, adj+=2); 
                    else if (availIds[_devAddr+2]) {
                        if (!availIds[_devAddr+4])     _size = 512; // Next adjacent is available only.
                        else if (availIds[_devAddr+6]) _size = 1024; // Dev0-Next 3 adjacent are available but not all 8.
                    }
                }
            }
            // create a I2C_EepromT0 to work with 1-byte eeprom
            _eeprom = new Core::I2C_EepromT0(iInfo, getName(), _i2c, chipId, _size, _speed);
		}
		else { // 2-byte addressing eeprom case
            _speed = Core::I2C_Bus::S400k; // 2-byte eep  Speed is 400k min
            enum { MarkMask=0xfe0000ff, MarkKey=0xC00000DE, SizeMask= 0x01ffff00, SizeShift=8 };
            unsigned int sizeMark;
            unsigned char wcmd[3];
            wcmd[0] = _devAddr;
            wcmd[1] = 0xff;
            wcmd[2] = 0xfc; //address maxSize -4
            unsigned char rcmd(wcmd[0] | 1);
            {
                Cosmos::Mutex::Lock portLock(_i2c.getMutex()); // Get access to port.
                _i2c.init(hwc,_speed);		// Select port and set scan speed.
                _waitForAccess(hwc, false, "markRead"); // Wait till ready, exception if not.
                // Read mark at 64k-4.  This will truncate to the actual end marker.
                _i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, (unsigned char*)&sizeMark, 4);
                _i2c.disable(hwc);		// Select port and set scan speed.
            }
            _size = 0;
            if ((sizeMark & MarkMask) == MarkKey) 
                _size = (sizeMark & SizeMask) >> SizeShift; // Return the actual size. 

            Cosmos::BitMask bits;
            bits = _size; // Use BitMask so easily determine if single bit is selected.
            if (!bits.isSingle()) { // No size mark or invalid size mark.
                Cosmos::Mutex::Lock lock(_i2c.getMutex());
                _i2c.init(hwc,_speed);		// Select port and set scan speed.
                wcmd[1] = 0x00; // Read address 251 to establish wrapping reference.
                wcmd[2] = 0xfb; //  address 251 - can be written without corrupting user data
                unsigned char wrapSave(0);
                _waitForAccess(hwc, false, "wrapSetup");
                _i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, &wrapSave, 1); //wrapSave = read result from address 251
                unsigned char curr251(wrapSave); // Walk size small to large to find where address wraps.
                if      (_checkEndWrap(hwc,  4096-1, curr251)) _size =   4096; // 24C32 
                else if (_checkEndWrap(hwc,  8192-1, curr251)) _size =   8192; // 24C64 
                else if (_checkEndWrap(hwc, 16384-1, curr251)) _size =  16384; // 24C128
                else if (_checkEndWrap(hwc, 32768-1, curr251)) _size =  32768; // 24C256
                else if (_checkEndWrap(hwc, 65536-1, curr251)) _size =  65536; // 24C512
                else _size = 0;

                _waitForAccess(hwc, false, "constructor");
                _i2c.blockWrite(hwc, wcmd, 3, &wrapSave, 1); //restore the 251 data.
                if (_size > 0) {
                    wcmd[1] = (((_size-1) >> 8) & 0xff); // Point to last 4 bytes to write mark.
                    wcmd[2] = 0xfc; //address maxSize -4
                    sizeMark = MarkKey;
                    sizeMark |= _size << SizeShift;
                    _waitForAccess(hwc, true, "markWrite"); // Wait till ready, exception if not.
                    _i2c.blockWrite(hwc, wcmd, 3, (unsigned char*)&sizeMark, 4); //store the size mark as last 4 bytes.
                }
                _waitForAccess(hwc, true, "doneDetect"); // Wait till ready, exception if not.
                _i2c.disable(hwc);
			}
            if (_size > 0) {
                _pgSize = CommonSys::LBEepSec::calcPageSize(_size);
                _speed  = CommonSys::LBEepSec::calcSpeed   (_size);
                // create a I2C_EepromT1 to work with 2-byte eeprom
                _eeprom = new Core::I2C_EepromT1(iInfo, getName(), _i2c, getId(), _size, _pgSize, _speed);
            }
        }
	}
	return (_eeprom ? true : false);
}

//Description of EEPROM type detection algorithm:
// If a 2 byte eeprom, no data is ever written we only write 2bytes of address several times.
// 1. Assume that eeprom is 1-byte addressing
// 2. Read two bytes from addresses 128 and 129 - read(128, save1[0]), read(129, save1[1])
// 3. Save the data of addresse 128(to restore if the eeprom is 1-byte addressing) - save=save1[0]
// 4. Take a data(save2), which is different(by 2) from data of addresse 129 - save2=save1[1] +/- 2
// 5. Write the data save2 to address 128 - write(128, save2):
//		-if eeprom is 1-byte, then the data will be changed to save2
//		-if eeprom is 2-byte, then there will be no change and the address "xxyy" will be chosen, where xx=MSB=128 and yy=LSB=save2
//		  and current address will be incremented(xxyy + 1)
// 6. Read again two bytes from addresses 128 and 129 - read(128, save1[0]), read(129, save1[1])
// 7. Compare save1[0] with save2, if doesn't match:
//		-then the eeprom is 2-byte addressing(end of algorithm)
//		-else it can be either 1-byte eeprom or 2-byte eeprom, but tha data from address "xxyy + 1" is equal to save2
// 8. Decrement save2 by 1 and write it to address 128 - write(128, save2):
//		-if eeprom is 1-byte, then the data will be changed to save2
//		-if eeprom is 2-byte, then there will be no change and the address "xxyy - 1" will be chosen, and current address will be "xxyy"
// 9. Read two bytes from addresses 128 and 129 - read(128, save3[0]), read(129, save3[1])
// 10.Compare save3[1] with save1[0], if matches:
//		-then the eeprom is 2-byte addressing, because save1[0] and save1[1] are two sequential data from address "xxyy + 1" and
//		  save3[0] and save3[1] are two sequential data from previous "xxyy" address, so save1[0] == save3[1](end of algorithm)
//		-else the eeprom is 1-byte addressing, because save1[0] == save1[1] +/- 2 and save3[1] == save1[1], so save1[0] != save3[1]
// 11.Restore saved data - write(128, save) (end of algorithm)
bool RFDi_EepromAuto::is1byteEeprom(Core::HWContext &hwc)
{
	unsigned char wcmd1[2];
	wcmd1[0] = _devAddr;  // If a 2 byte eeprom, no data is ever written we only write 2bytes of address several times.

	wcmd1[1] = 0x80; //address 128 - can be written without corrupting user data
	unsigned char rcmd1(wcmd1[0] | 1);
	unsigned char save, save1[2], save2, save3[2];

    Cosmos::Mutex::Lock lock(_i2c.getMutex());
	_i2c.blockRead(hwc, wcmd1, 2, &rcmd1, 1, &save1[0], 2);
	save = save1[0]; //save to restore

	if (save1[1] > 2)
		save2 = save1[1] - 2;
	else
		save2 = save1[1] + 2;

    bool is1Byte(false);
	//change the first data if the eeprom is 1-byte addressing
	//in case of 2-byte the save2 will be second byte of address,
	//so the address 80xx will be chosen, where xx = save2
	_waitForAccess(hwc, false, "constructor");
	_i2c.blockWrite(hwc, wcmd1, 2, &save2, 1);

	_waitForAccess(hwc, true, "constructor");
	_i2c.blockRead(hwc, wcmd1, 2, &rcmd1, 1, &save1[0], 2);

	if (save1[0] == save2) {
        --save2; //in case of 2-byte the address 80xx will be chosen, where xx=save2 - 1 (that is previous address)
        _waitForAccess(hwc, false, "constructor");
        _i2c.blockWrite(hwc, wcmd1, 2, &save2, 1);

        _waitForAccess(hwc, true, "constructor");
        _i2c.blockRead(hwc, wcmd1, 2, &rcmd1, 1, &save3[0], 2);
        if (save3[1] != save1[0]) {
            is1Byte = true; // must be 1-byte addressing eeprom
            _waitForAccess(hwc, false, "constructor");
            _i2c.blockWrite(hwc, wcmd1, 2, &save, 1); //restoring saved data
            _waitForAccess(hwc, true, "constructor");
        }
    }
    _i2c.disable(hwc); // Disable 
    return is1Byte;
}

//-----------------------------------------------------------------------------
//Size determination algorithm is described in header file
bool RFDi_EepromAuto::_checkEndWrap(Core::HWContext &hwc, int end_addr, unsigned char &curr251)
{
	unsigned char wcmd[3];
	unsigned char wrapDat[253];
	wcmd[0] = _devAddr | ((end_addr >> 15) & 0xe); //0xa0, 0xa2, 0xa4, 0xa6, 0xa8, 0xaa, 0xac, 0xae
	wcmd[1] = (end_addr >> 8) & 0xff; //second byte of end_addr
	wcmd[2] = end_addr & 0xff; //LSB of end_addr
	unsigned char rcmd(wcmd[0] | 1);
	_waitForAccess(hwc, false, "constructor");
	_i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, &wrapDat[0], 253); //read from the last address, wraps to 252.
	if (curr251 != wrapDat[252]) 
        return false; // Wrap does not match cannot be this size.

    curr251 = (curr251 == 0x44) ? 0x33 : 0x44; // Swap 251 data.
    wcmd[0] = _devAddr;
    wcmd[1] = 0x00;
    wcmd[2] = 0xfb; // Write byte 252.
    rcmd = wcmd[0] | 1;
    _waitForAccess(hwc, false, "constructor");
    _i2c.blockWrite(hwc, wcmd, 3, &curr251, 1); //change the data at address 251

    //_waitForAccess(hwc, false, "constructor");
    //_i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, &curr251, 1); //Read changed 251 data.

    wcmd[0] = _devAddr | ((end_addr >> 15) & 0xe);
    wcmd[1] = (end_addr >> 8) & 0xff;
    wcmd[2] = end_addr & 0xff;
    rcmd = wcmd[0] | 1;
    _waitForAccess(hwc, false, "constructor");
    _i2c.blockRead(hwc, wcmd, 3, &rcmd, 1, &wrapDat[0], 253);

    return curr251 == wrapDat[252]; // If we match after update, the this is the correct size.
}

//-----------------------------------------------------------------------------
int RFDi_EepromAuto::eRead(Core::HWContext &hwc, int addr, unsigned char dtbl[], int size)
{
	if (!isAvailable(hwc) || _eeprom == NULL)
			COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromAuto::Read ","No available eeprom");

	return _eeprom->read(hwc, addr, dtbl, size);
}

//-----------------------------------------------------------------------------
int RFDi_EepromAuto::eWrite(Core::HWContext &hwc, int addr, const unsigned char dtbl[], 
						 int size, bool, bool byPage)
{
	if (!isAvailable(hwc) || _eeprom == NULL)
			COSMOS_THROW(Cosmos::RuntimeError, "I2C_EepromAuto::Write ","No available eeprom");

	return _eeprom->write(hwc, addr, dtbl, size);
}

//-----------------------------------------------------------------------------
#endif
