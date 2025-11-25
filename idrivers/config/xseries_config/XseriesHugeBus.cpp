/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "XseriesHugeBus.h" // First to assure can compile standalone
#include "testerbus/hwaccess/Register.h"
#include "testerbus/resource/SitelessHwResource.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/xdb/RegTypes.h"
#include "hssbox.h"

using namespace LTXC;
using Xseries::XseriesHugeBus;

//-------------------------------------------------------------------------

namespace {
    class hugeWrapper : public Core::RegisterBus {
        hsshugebox &_hss;

        void write(unsigned int hwaddr, unsigned int data) {
            _hss.poke(hwaddr, data);
        }
        unsigned int read(unsigned int hwaddr) {
            unsigned int rval;
            _hss.peek(hwaddr, rval);
            return rval;
        }
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            // Do a dummy read of location 0(slot0/vendorId) on the .
            read(0);
            // This assures the data path is flushed up to the current data.
            return new Core::BasicDelayTag(usDly);
        }

        // these interfaces are never used here, but need valid impls.
        std::string getName(bool fullName) const { return "HugeWrapper"; }
        void setResource(const Core::Resource&, Core::Register&) { }

        hugeWrapper(hsshugebox &h): _hss(h) {}
        ~hugeWrapper() {}

        static Core::RegisterBus *findBus() {
            hsshugebox &hhuge(hssinterface::get().getHugeBox());
            if (!hhuge.rawBus())
                return new hugeWrapper(hhuge);
            else // Return wrapped bus so not traced more than once.
                return &hhuge.rawBus()->wrappedBus();
        }

    public:
        static Core::RegisterBus &getBus() {
            static Core::RegisterBus *self(findBus()); // Compiler assures 1time thread safe creation.
            return *self;
        }

    private: // Disallow copies of any kind.
        hugeWrapper(const hugeWrapper&);
        hugeWrapper &operator=(const hugeWrapper&);
    };

    // HugeBus register Bus is system wide.  Resource# is based on Slot # and board type.
    //  HSIO = 32 rsrc per instr (8 * diff * In/Out
    //  FX1  = 16 rsrc per instr
    //  FX2  = 32 rsrc per instr (0-15, 512-527) to overlay with FX1 channels.
    enum { MaxSlots = 128 };
    int slotOffsTbl[MaxSlots] = { 0, 0, 0, 0,  0, 0,0,0, 0,0,0,0, 0, 6, 4, 2,  // slots   0-15
                                  0, 0, 1, 3,  5, 7,0,0, 0,0,0,0, 0, 0, 0, 0,  // slots  16-31
                                  0, 0, 0, 0,  0, 0,0,0, 0,0,0,0, 0,14,12,10,  // slots  32-47
                                  8, 0, 9,11, 13,15,0,0, 0,0,0,0, 0, 0, 0, 0,  // slots  48-63
                                  0, 0, 0, 0,  0, 0,0,0, 0,0,0,0, 0,22,20,18,  // slots  64-79
                                  16,0,17,19, 21,23,0,0, 0,0,0,0, 0, 0, 0, 0,  // slots  80-95
                                  0, 0, 0, 0,  0, 0,0,0, 0,0,0,0, 0,30,28,26,  // slots  96-111
                                  24,0,25,27, 29,31,0,0, 0,0,0,0, 0, 0, 0, 0 };// slots 112-127
}

XseriesHugeBus::XseriesHugeBus()
    : _rsrcId(&Core::ResourceManager::Reference().getNullResourceItem())
    , _rawHss(hugeWrapper::getBus())
    , _regTbl(&XDB::RegisterTable::nullTable())
    , _mergeTbl(0)
{
}

XseriesHugeBus::~XseriesHugeBus()
{
}

std::string XseriesHugeBus::getName(bool fullName) const
{
    if (fullName) return "XseriesSystem:HugeBus";
    return "HugeBus";
}

unsigned int XseriesHugeBus::mapToHw(unsigned int baseAddr, Core::RegisterBus::RegException&, Core::Register &reg, bool)
{
    int rmsk(0x7ff8);
    int rcode(reg.getRsrcCode()&rmsk);
    if ((rcode != 0) && ((baseAddr & 0x7ffc) != 0x4000)) { // Skip rsrc add if rsrc==0 or FMT==0
        for(int fmt(0x4); ((fmt & 0x8000) == 0) && ((baseAddr & fmt) == 0); fmt<<=1, rmsk<<=1);
        return baseAddr | (rcode & rmsk); // Mask to the format instance.
    }
    return baseAddr; 
}

void XseriesHugeBus::setResource(const Core::Resource& rsrc, Core::Register& reg)
{
    static Core::SitelessHwResource hsio(Core::Resource("HSIO"));
    const Core::ResourceItem &ritem(rsrc.getFirstResourceItem());
    int rsrcCode(0);
    int slot(ritem.getSlotId());
    if (slot < MaxSlots) {
        rsrcCode = ritem.getInstrRelativeId();
        if (hsio.contains(ritem)) 
            rsrcCode += (slotOffsTbl[slot] * 32);
        else {
            if (rsrcCode >= 16) rsrcCode += 496; // Rem FX2 upper 16pins are hw# 512..
            rsrcCode += (slotOffsTbl[slot] * 16);
        }
    }
	reg.setRsrcCode(rsrcCode << 3); // Shift into position for HwAddr.
}

int XseriesHugeBus::getBaseRsrc() const 
{
    int brsrc (_rsrcId->getMask().first());
    if (brsrc < 0) return 0;
    return brsrc;
}

const Core::ResourceId &XseriesHugeBus::getRsrcId() const
{
    return *_rsrcId;
}

void XseriesHugeBus::write(unsigned int regAddr1, unsigned int value)
{
    _rawHss.write(regAddr1, value);
}

unsigned int XseriesHugeBus::read(unsigned int regAddr1)
{
	return _rawHss.read(regAddr1);
}

// This assures the data path is flushed up to the current data.
Core::HwStatus::TagPtr XseriesHugeBus::getTag(unsigned int usDly) 
{
	return _rawHss.getTag(usDly);
}

// Return a pointer to the XDB register table.
const XDB::RegisterTable &XseriesHugeBus::getRegisterTable()
{
    return *_regTbl;
}

// Grow the XDB register table to cover all HugeBus instruments.
void XseriesHugeBus::updateRegTable(const XDB::RegisterTable &tbl)
{
	if (tbl.empty() || (&tbl == _regTbl)) return;
	if (_regTbl->empty())
        _regTbl = &tbl;
	else if (!_mergeTbl) {
		_mergeTbl = new XDB::RegisterTable(tbl, *_regTbl);
        _regTbl = _mergeTbl;
	}
	else
        _mergeTbl->merge(tbl);
}

// Convert register address to string name.
std::string XseriesHugeBus::determineRegisterName(unsigned int hwaddr)
{
    int rmsk(0x7ff8);
    for(int fmt(0x4); ((fmt & 0x8000) == 0) && ((hwaddr & fmt) == 0); fmt<<=1, rmsk<<=1);
    rmsk &= 0x7ff8;
    std::string path;
    const XDB::RegisterInfo *rdat(getRegisterTable().findReg((hwaddr & ~rmsk), &path));

    std::stringstream sstr;
    if (rdat) {
        if (!path.empty()) sstr<<path<<".";
        sstr<<rdat->getName();
        if (rmsk != 0) sstr <<"["<<((hwaddr&rmsk)>>3)<<"]";
    }
    else sstr<<"UnknownReg";
    sstr<<" 0x"<<std::hex<<hwaddr<<std::dec;
    return sstr.str();
}

//---------------------------------------------------------------------------
