#include <string>
#include "StepBus3Hss.h"
//#include "eeio.h"

#include "infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "XDB/Xseries/derived/registers/STEPBUS3.h"
#include <sys/types.h>

using namespace LTXC;

namespace {
    //------------------------------------------------------------------------------
    enum { DMA_BUFSIZE = 1024 * 1024,
           NUM_READ_BUFFS  = 4,
           NUM_WRITE_BUFFS = 4,
           BIG_BOX_NUM = 256,
           HUGE_BOX_NUM = 512,

           HUGE_ADDR_MASK = 0x0fffffc, //32bit aligned address - 32bit registers
           BIG_ADDR_MASK  = 0x0fffffc, //32bit aligned address - 16bit registers

           BIG_ADDR_OFFS  = 0x1000000,  // 256 << 16
           HUGE_ADDR_OFFS = 0x2000000,  // 512 << 16

           LASTLCLENUM };

    //------------------------------------------------------------------------------
    const char *extractBase(const char *name) {
        const char *lptr(name);
        char c;
        for(const char *cptr(name); (c = *cptr++) != 0; )
            if (c == ':') lptr = cptr;
        return lptr; // Pointer to base name= Pre::Base
    }

    class Null_BigBox : public hssbigbox {
        const char *_name;
        const char *name() const { return _name; }
        void poke ( const unsigned int, const unsigned short) {}
        void peek ( const unsigned int, unsigned short &data ) { data = 0; }
        void burst_read(const unsigned int, const unsigned int count, unsigned short * data ) {
            for(int i(0); i<count; ++i)
                *data++ = 0;
        }
        ~Null_BigBox() {}
    public: 
        Null_BigBox(): _name("NullHss::BigBox") {}
    private: // Disallow copies of any kind
        Null_BigBox(const Null_BigBox&);
        Null_BigBox &operator=(const Null_BigBox&);
    };

    class Null_HugeBox : public hsshugebox {
        const char *_name;
        const char *name() const { return _name; }
        void poke ( const unsigned int, const unsigned int)  {}
        void peek ( const unsigned int, unsigned int  &data ) { data = 0; }
        ~Null_HugeBox() {}
    public: 
        Null_HugeBox(): _name("NullHss::HugeBox") {}
    private: // Disallow copies of any kind
        Null_HugeBox(const Null_HugeBox&);
        Null_HugeBox &operator=(const Null_HugeBox&);
    };

    class SSB3InstrRoot {
        Core::Instrument *_instr;
        Core::RegisterBus *_seg1;
        Core::InstrumentId _instrId;
        SSB3InstrRoot() {
            _instr = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(1);
            _seg1 = _instr ? _instr->getBus().findRegisterBus("Seg1") : &Core::RegisterBus::getNullBus();
            if (_instr) _instrId = _instr->getId();
        }
        ~SSB3InstrRoot() {
        }
    public:
        static SSB3InstrRoot &get() {
            static SSB3InstrRoot *self(new SSB3InstrRoot);
            return *self;
        }

        Core::RegisterBus          &seg1() const { return *_seg1; }
        const Core::InstrumentId &ssb3Id() const { return _instrId; }

        SSB3InstrRoot(const SSB3InstrRoot&) = delete;
        SSB3InstrRoot &operator=(const SSB3InstrRoot&) = delete;
    };

    // 32bit access, used for HugeBus and Pci32 access.
    class SB332bAccess : public hsshugebox, public Core::RegisterBus {
        const char      *_fullName;
        volatile caddr_t _baseAddr;
        unsigned int     _addrMask;

        //-------------------------------------------------------
        // hsshugebox virtual methods:
        const char                *name() const { return _fullName; }
        LTXC::Core::RegisterBus *rawBus() { return this; }
        // Assure old-style access gets traced.
        void poke (unsigned int addr, unsigned int data)   { tracedSelf().write(addr,data); }
        void peek (unsigned int addr, unsigned int &data ) { data= tracedSelf().read(addr); }

        //-------------------------------------------------------
        // Core::RegisterBus virtual methods:
        std::string getName(bool fullName) const { return fullName?name():extractBase(name()); }
        void setResource(const Core::Resource&, Core::Register &reg) { reg.setRsrcCode(0); }
        void write(unsigned int hwaddr, unsigned int data) {
            *((volatile unsigned int *)((hwaddr&_addrMask) + _baseAddr)) = data ;            
        }
        unsigned int read(unsigned int hwaddr) {
            return *((volatile unsigned int *)((hwaddr&_addrMask)+ _baseAddr));
        }
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            return SSB3InstrRoot::get().seg1().getTag(usDly);
        }

    public:
        SB332bAccess(const char *n, caddr_t a, unsigned int m):
            _fullName(n), _baseAddr(a), _addrMask(m) { }
        ~SB332bAccess() {}

    private: // Disallow copies of any kind.
        SB332bAccess(const SB332bAccess&);
        SB332bAccess &operator=(const SB332bAccess&);
    };
            
    // 16bit access, used for BigBus access.
    class SB316bAccess : public hssbigbox, public Core::RegisterBus {
        Core::PciDevice    &_myPciDev;
        const char      *_fullName;
        volatile caddr_t _baseAddr;
        unsigned int     _addrMask;
        Cosmos::Mutex _mutex;
        //-------------------------------------------------------
        // hssbigbox virtual methods:
        const char                *name() const { return _fullName; }
        LTXC::Core::RegisterBus *rawBus() { return this; }
        // Assure old-style access gets traced.
        void poke (unsigned int addr, unsigned short data)   { tracedSelf().write(addr,data); }
        void peek (unsigned int addr, unsigned short &data ) { data= tracedSelf().read(addr); }

        //-------------------------------------------------------
        // Core::RegisterBus virtual methods:
        std::string getName(bool fullName) const { return fullName?name():extractBase(name()); }
        void setResource(const Core::Resource&, Core::Register &reg) { reg.setRsrcCode(0); }
        void write(unsigned int hwaddr, unsigned int data) {
			hwaddr<<=1; // Move to 32bit register alignment (truncates Box selection bits to 3).
            *((volatile unsigned int *)((hwaddr&_addrMask) + _baseAddr)) = data ;            
        }
        unsigned int read(unsigned int hwaddr) {
			hwaddr<<=1; // Move to 32bit register alignment (truncates Box selection bits to 3).
            return *((volatile unsigned int *)((hwaddr&_addrMask)+ _baseAddr));
        }
        Core::HwStatus::TagPtr getTag(unsigned int usDly) {
            return SSB3InstrRoot::get().seg1().getTag(usDly);
        }
        void dmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt&);

    public:
        SB316bAccess(Core::PciDevice&, const char*, caddr_t, unsigned int);
        ~SB316bAccess() {}

    private: // Disallow copies of any kind.
        SB316bAccess(const SB316bAccess&);
        SB316bAccess &operator=(const SB316bAccess&);
    };
}

hssbigbox &StepBus3Hss::nullBigBox() {
    static Null_BigBox *self(new Null_BigBox); // Compiler assures 1 time thread-safe instantiation.
    return *self;
}

hsshugebox &StepBus3Hss::nullHugeBox() {
    static Null_HugeBox *self(new Null_HugeBox); // Compiler assures 1 time thread-safe instantiation.
    return *self;
}

//------------------------------------------------------------------------------
// SB316bAccess dma handling:
SB316bAccess::SB316bAccess(Core::PciDevice &p, const char *n, caddr_t a, unsigned int m):
    _myPciDev(p), _fullName(n), _baseAddr(a), _addrMask(m) 
{
}

void SB316bAccess::dmaRead(unsigned int addr, Cosmos::ArrayOfInt &arr)
{
    Cosmos::Mutex::Lock lock(_mutex); // Lock access to dma.  Only 1 can run at a time.
    Core::RegisterBus &seg1(SSB3InstrRoot::get().seg1());
    addr<<=1;          // Convert to 32bit register space
    addr &= _addrMask; // Truncate Box selection to 3 bits. (upper bits)
    addr |= BIG_ADDR_OFFS; 
    using namespace STEPBUS3::SEG1::SB3;
    int burstCount = arr.size()*2;
    Core::HwAccess reg;
    reg.setRegisterBus(seg1); // Use reg obj to trigger tracing so we see the SB3-CNT control.
    reg.write(SB3_BCNT, SB3_BCNT_ON_WE | SB3_BCNT_ON | SB3_BCNT_DAT_WE | (SB3_BCNT_DAT & burstCount));
    reg.read(SB3_BCNT); // dummy read to ensure all writes complete before starting DMA
    bool badDma(true);
    try {
        seg1.wrappedBus().dmaRead(addr,arr); // Do DMA without tracing. We are traced by the caller.
        badDma = false;
    }
    catch(const Cosmos::BaseException &e) {
        std::string emsg("DMAError:"+e.getErrorData().getDetail());
        std::cout<<emsg<<std::endl;
        seg1.tracerMark(emsg);
    }

    reg.write(SB3_BCNT, SB3_BCNT_ON_WE | SB3_BCNT_DAT_WE);
    if (badDma && (reg.read(0x1000000) != 0x7a))
        reg.write(0x10, 0x80000000); // Try a simple bus recovery. This will not clear any user programmed regs.
}

//------------------------------------------------------------------------------
// StepBus3Hss::
bool StepBus3Hss::hwIsAvailable() const 
{
    return _pciDev != 0;
}

hsshugebox &StepBus3Hss::getHugeBox()
{
    static hsshugebox &hugeBus = _hugeRegBus ? *_hugeRegBus : nullHugeBox();
    return hugeBus;
}

hssbigbox &StepBus3Hss::getBigBox() 
{
    static hssbigbox &bigBox = _bigRegBus ? *_bigRegBus : nullBigBox();
    return bigBox;
}

const char* StepBus3Hss::name() const
{
    return "StepBus3Hss::Interface";
}

bool StepBus3Hss::configDmaBuffer()
{
    return true; // Dma properly configured.
}

bool StepBus3Hss::enableHugeBox() 
{
    return true;
}

const Core::InstrumentId &StepBus3Hss::getInterfaceId() const
{
    return SSB3InstrRoot::get().ssb3Id();
}

StepBus3Hss& StepBus3Hss::getBus()
{
    static StepBus3Hss *self(new StepBus3Hss);
    return *self;
}


bool StepBus3Hss::checkForStepBus3()
{
    return getBus().hwIsAvailable();
}

void StepBus3Hss::recoverBus()
{
    StepBus3Hss &sb3(getBus());
    if (!sb3.hwIsAvailable())
        return;
    SB332bAccess sb31("StepBus3Hss::Seg1", (caddr_t)sb3._pciDev->getBar(1), 0x3fffffc); // for temp access to seg1 page0 only
    SB332bAccess sb30("StepBus3Hss::Seg0", (caddr_t)sb3._pciDev->getBar(0), 0x7ffc);
    Core::RegisterBus &seg1(sb31);
    Core::RegisterBus &seg0(sb30);
    using namespace STEPBUS3::SEG0::SB3;
    int slot0Reg0(0);
    int trys(3);  

    do {
        using namespace STEPBUS3::SEG1::SB3;
        seg1.write(SB3_BCNT, SB3_BCNT_ON_WE | SB3_BCNT_DAT_WE);
        seg0.write(CKR_RST, 1);
        Cosmos::MicroSecDelay::wait(50000); // 50ms delay.
        // Read backplane (slot0) Id. This is on the BigBus internal to SSB3 FPGA so always exists.
        slot0Reg0 = seg1.read(0x1000000);
    } while ((slot0Reg0 != 0x7a) && (--trys >= 0));
}


StepBus3Hss::StepBus3Hss():
    _pciDev(0), _bigRegBus(0), _hugeRegBus(0)
{

    Phoenix::CpiDevTree &devTree = Phoenix::CpiDevTree::Reference();
    Phoenix::ClaimablePciDevice::PciMap sb3Map = devTree.getStepBus3Map();
    for (Phoenix::ClaimablePciDevice::PciMap::iterator itr = sb3Map.begin(); itr != sb3Map.end(); ++itr)
        if (itr->second->getType() == Phoenix::ClaimablePciDevice::StepBus3CPI) {
            _pciDev = itr->second;
            break;
        }	
    if (!_pciDev) return; // No PCIe interface found with the SSB3 FPGA ID.

    SB332bAccess *b32(new SB332bAccess(         "StepBus3HssIf::RawHuge", (caddr_t)_pciDev->getBar(1) + HUGE_ADDR_OFFS, HUGE_ADDR_MASK));
    SB316bAccess *b16(new SB316bAccess(*_pciDev, "StepBus3HssIf::RawBig", (caddr_t)_pciDev->getBar(1) + BIG_ADDR_OFFS,  BIG_ADDR_MASK));
    _hugeRegBus = b32;
    _bigRegBus  = b16;
    b32->registerToBusManager();
    b16->registerToBusManager();
    hssinterface::registerInterface(*this); // Register for SB3 access thru the hssinterface::get() method
}

StepBus3Hss::~StepBus3Hss()
{
    delete _hugeRegBus;
    delete _bigRegBus;
    delete _pciDev; // Destroy help last.
}
