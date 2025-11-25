/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "XseriesRegisterBus.h"
#include "testerbus/hwaccess/Register.h"
#include "testerbus/xdb/RegTypes.h"
#include "StepBusIo.h"
#include "hssbox.h"

using namespace LTXC;
using LTXC::Xseries::XseriesRegisterBus;
using LTXC::Xseries::XseriesSB1Bus;
using LTXC::Xseries::XseriesSsbiBus;

namespace {
    enum { 
        MAX_BURST_SIZE = (1024 * 512),
        MAX_BURST_SAMPLES = (MAX_BURST_SIZE / sizeof(unsigned short)),
        STEPBUS1_ADDRESS_START = 0x00010000,
        REGISTER_ADDRESS_SPACE = 0x00080000,

        SSBI_ADDR_OFFS = 0xf8000,  // Slot31 offset (31<<15)
        SSBI_BD_BCNT_H    = 0x0008 + SSBI_ADDR_OFFS,
        SSBI_BD_BCNT_L    = 0x000A + SSBI_ADDR_OFFS,
        SSBI_RB_ADDR_H    = 0x6004 + SSBI_ADDR_OFFS,
        SSBI_RB_ADDR_L    = 0x6006 + SSBI_ADDR_OFFS,
        SSBI_RTFIFO_BKOFF = 0x0028 + SSBI_ADDR_OFFS,

        LAST_ENUM };

    Core::RegisterBus *initStepBus() {

        hssinterface &hss(hssinterface::get());
        if (!hss.hwIsAvailable())
            return new Xseries::Sti1BusWrapper(); // Use StepBus1 if sim or no HW.

        Core::RegisterBus *rawBigBus(hss.getBigBox().rawBus());
        if (!rawBigBus)
            rawBigBus = new Xseries::HssBigWrapper(hss.getBigBox());

        Core::HwAccess reg;
        reg.setRegisterBus(*rawBigBus); // setRegBus needed to assure tracing operates properly.
        reg.write(SSBI_RTFIFO_BKOFF, 0x3f); // Assure RTFIFO backoff is set before anything else. (matches legacy setup).

        // Return true hw implementation. It will be wrapped for instrument registration.
        return &rawBigBus->wrappedBus();
    }

    Core::RegisterBus &getBigBus() {
        static Core::RegisterBus *self(initStepBus()); // Compiler assures 1 time thread-safe instantiation.
        return *self;
    }
}

//-------------------------------------------------------------------------
// Notes:
// The intent on a real Stepbus system is to divide
// both the bigbox and hugebox memory spaces into sections
// each representing one slot.
//
// For bigBus, ReadRegister() uses consecutive register numbers 0..511,
// which are added to the slot offset (0, 512, 1024, etc)
//
// This class checks each register address to be in range 0..511 (_last16bitRegAddr1).
// Attempts to go beyond the boundary are detected
// and reported (TBD: where? to the BusSm?)

//-------------------------------------------------------------------------
XseriesRegisterBus::XseriesRegisterBus(
	const Core::InstrumentInfo &iInfo,
	std::string bigHuge,
	int slot
)
	: _iInfo(&iInfo)
	, _rsrcId(0)
	, _busName(bigHuge)
	, _slotOffsetRegAddr1(512*slot)
	, _stepbusSlot(-1)
    , _regTbl(&XDB::RegisterTable::nullTable())
    , _rawBus(getBigBus())
    , _last16bitRegAddr1(511)
{
    hssinterface &hss(hssinterface::get());
    _hasDmaRd = (hss.hwIsAvailable() && (hss.getBigBox().rawBus() != 0));
}

XseriesRegisterBus::~XseriesRegisterBus()
{
}

// Point the bus to it's parent instrument (used by getName(fullPath))
void XseriesRegisterBus::updateInstrInfo(const Core::InstrumentInfo &iInfo)
{
	if (this == &getNullBus()) return; // Do not update the Null Bus.
	_iInfo = &iInfo;
	_busName = "BigBus"; // Reset to BigBus name since InstrInfo is now valid.
}

std::string XseriesRegisterBus::getName(bool fullPath) const 
{
	std::string instrName;
	if (fullPath) {
		try {
			instrName = _iInfo->getName() + "." + _iInfo->getIndexName();
		}
		catch (...) {
			instrName = "NullInstr";
		}
		Cosmos::BaseException::clearException();
		instrName += ".";
	}
	return instrName + _busName;
}

// mapToStiTesterIo() converts the slot-relative address offset (0,1,..511)
// to a system-relative register number (slot0=0-511, slot1=512-1023, etc).
// The output is used as the regNum parameter to the the "non-slot" overloads
// of StiTesterIo, e.g. ReadRegister(regNum, &data) and WriteRegister(regNum, data).

unsigned int XseriesRegisterBus::mapToStiTesterIo(unsigned int regAddr1) // , Core::RegisterBus::RegException&, Core::Register&, bool)
{
	if (regAddr1 & ~_last16bitRegAddr1)
	{
		std::cout 
			<< "Invalid regNum in XseriesRegisterBus " << getName(true) << "(regNum=" << regAddr1
			<< ").  Valid regNum's are 0-" << _last16bitRegAddr1
			<< " inclusive" << std::endl;
	}
	return _slotOffsetRegAddr1 + regAddr1;
}

void XseriesRegisterBus::setResource(const Core::Resource&, Core::Register& reg)
{
	reg.setRsrcCode(0);
}

int XseriesRegisterBus::getBaseRsrc() const 
{
	return getRsrcId().getMask().first();
}

const Core::ResourceId &XseriesRegisterBus::getRsrcId() const
{
	return !_rsrcId ? _iInfo->getRsrcId() : *_rsrcId;
}

void XseriesRegisterBus::assignRsrcId(const Core::ResourceId &newId)
{
	if ((_rsrcId != 0) && _rsrcId->getMask().any() && 
		!_rsrcId->getMask().fullyContains(newId.getMask())) {
		std::stringstream detail;
		detail<<"NewId="<<newId<<", currId="<<*_rsrcId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":XseriesBus:assignRsrcId() Non-contained RsrcId detected"), detail.str());
	}
	_rsrcId = &newId;
}

void XseriesRegisterBus::write(unsigned int regAddr1, unsigned int value)
{
	regAddr1 = mapToStiTesterIo(regAddr1);
	_rawBus.write(regAddr1<<1, value);
}

unsigned int XseriesRegisterBus::read(unsigned int regAddr1)
{
	regAddr1 = mapToStiTesterIo(regAddr1);
    return _rawBus.read(regAddr1<<1);
}

// This assures the data path is flushed up to the current data.
Core::HwStatus::TagPtr XseriesRegisterBus::getTag(unsigned int udly) 
{
    return _rawBus.getTag(udly);
}

// private within XseriesRegisterBus
void XseriesRegisterBus::burstReadSetup(unsigned int addr1, unsigned int count)
{
    unsigned int cageOffset = addr1 & 0xFFFFC000;
	unsigned short length_hi = static_cast<unsigned short>((count - 1) >> 16   );
	unsigned short length_lo = static_cast<unsigned short>((count - 1) & 0xffff);
	unsigned int offsetAddr2 = (addr1 << 1);
	unsigned short addr2_hi  = static_cast<unsigned short>(offsetAddr2 >> 16   );
	unsigned short addr2_lo  = static_cast<unsigned short>(offsetAddr2 & 0xffff);

	// Write to the SSBA in slot 1 relative to the same cage (1,33,65,97)
	// TODO: What is SSBA register 4?
	// TODO: Do these writes have an order-dependency?
    static Core::RegisterBus &tracedBus(getBigBus().registerToBusManager());
    Core::HwAccess reg;
    reg.setRegisterBus(tracedBus); // setRegBus needed to assure tracing operates properly.
    Cosmos::MicroSecDelay::wait(1);
    reg.write((cageOffset + 0x0204)<<1, length_hi);  // SSBA (per-cage) - length
    reg.write((cageOffset + 0x0205)<<1, length_lo);   
	reg.write(SSBI_BD_BCNT_H, length_hi);  // SSBI - length
	reg.write(SSBI_BD_BCNT_L, length_lo);
	reg.write(SSBI_RB_ADDR_H, addr2_hi);
	reg.write(SSBI_RB_ADDR_L, addr2_lo);
}

void XseriesRegisterBus::dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt& arr)
{
	regAddr1 = mapToStiTesterIo(regAddr1);

    if (_hasDmaRd)
        burstReadSetup(regAddr1, arr.size()*2);
    _rawBus.dmaRead(regAddr1<<1, arr);
}


// Return a pointer to the XDB register table.
const XDB::RegisterTable &XseriesRegisterBus::getRegisterTable()
{
    return *_regTbl;
}

// Update (replace) the XDB register table for this Xseries bus segment.
void XseriesRegisterBus::updateRegTable(const XDB::RegisterTable &tbl)
{
    _regTbl = &tbl;
}

// Convert register address to string name.
std::string XseriesRegisterBus::determineRegisterName(unsigned int hwaddr)
{
    std::string path;
    unsigned int funcCode(hwaddr &  FuncMask);
    const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
    if (reg)
        path+=reg->getName();
    else
        path+=RegisterBus::determineRegisterName(funcCode);

    // Xseries instruments do not have resource codes, so there's nothing to
    // do here.  For native Phoenix registers, we would append additional
    // info to the path string.

    return path;
}

//---------------------------------------------------------------------------
// The XseriesSB1Bus registers require a pre read to pipe-line the read data back correctly.
XseriesSB1Bus::XseriesSB1Bus(const Core::InstrumentInfo &iInfo, std::string bigHuge, int slot):
	XseriesRegisterBus(iInfo, bigHuge, slot)
{
}

XseriesSB1Bus::~XseriesSB1Bus()
{
}

unsigned int XseriesSB1Bus::read(unsigned int regAddr1)
{
	regAddr1 = mapToStiTesterIo(regAddr1) <<1;
    _rawBus.read(regAddr1); // Do dummy pre read.
	if (regAddr1 >= 0x200) _rawBus.read(regAddr1); // Do another dummy pre-read, for RFModule register reads
    return _rawBus.read(regAddr1);
}

void XseriesSB1Bus::dmaRead(unsigned int regAddr1, Cosmos::ArrayOfInt &arr)
{
    unsigned short *data = (unsigned short*)arr.getBuffer();
    int count = arr.size() *2;
	regAddr1 = mapToStiTesterIo(regAddr1);
    _rawBus.read(regAddr1<<1); // Do dummy pre read.
    for(int i(0); i<count; ++i)
		data[i] = _rawBus.read(regAddr1);
}

//---------------------------------------------------------------------------
// The XseriesSsbiBus is only available on real a Xseries tester (with SSBA).
// Phoenix simply does not have an SSBI bus (or SSBA).
//
// Ssbi registers occupy the address space for cage 31, slots 0, 8, 16, and 24.
// The slot portion of the address mask 0x18 = (0x31ff >> 9)
// is intended to include slots 0, 8, 16, and 24
// but exclude 1-7, 9-15, 17-23, and 25-31
//
// The enum's used for SSBI are multiples of 2 (addr2's);
// mapToStiTesterIo() divides them by 2 before calling StepBus2Io methods.

XseriesSsbiBus::XseriesSsbiBus(const Core::InstrumentInfo &iInfo)
	: XseriesSB1Bus(iInfo, "SsbiBus", /*slot=*/ 31*32)
{
	unsigned int regAddr1 = (24*512 + 511); // 0x31ff
	_last16bitRegAddr1 = regAddr1;
}

XseriesSsbiBus::~XseriesSsbiBus()
{
}

// The XseriesSsbiBus:: version of mapToStiTesterIo()
// converts the incoming "addr2" address offset (0,2,4 .. 0x63fe)
// to "addr1" format
unsigned int XseriesSsbiBus::mapToStiTesterIo(unsigned int regAddr2)
{
	return XseriesSB1Bus::mapToStiTesterIo(regAddr2/2);
}

//---------------------------------------------------------------------------
