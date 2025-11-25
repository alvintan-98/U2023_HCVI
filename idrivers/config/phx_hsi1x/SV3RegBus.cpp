/*************************************************************************\    
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SV3RegBus.h" // Assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "testerbus/resource/ResourceManager.h"
#include "instrument_generic/generic/Instrument.h"
#include <iomanip>

#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"

#define INSTALL_REGTABLE 1
#include "SV3D_RegDefinition.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Helios::SV3RegBus;

namespace {
    const XDB::RegisterTable &sv3RTbl() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("Helios", HELIOS::SV3D::installRegTable);
        return *instance;
    }

    // LogFlags:
    //  Bit0 (1) = log register act tranactions.
    //  Bit1 (2) = log all transactions that needed to wait.
    //  Bit2 (4) = only log transactions with waits over 200us.
    //       (6) = log time information for all transactions.
    static int logFlags(Cosmos::EnvAccess::getInt("HELIOS_REG_LOG", 0));

    enum { SV3RsrcMask  = 0xffff0000,
           SV3TargMask  = 0x000000ff, // Target value used in RegAddress 
           SV3FuncMask  = 0x0000ffff,
           SV3SimMask   = 0x00003fff, // Limit to 32 sim registers.
           SV3RsrcShift = 16,
           GroupWriteWait = 500,  // Group write delay, break point around 37us.
           TransactionWait = 50,   // 25us Transaction wait-tag, break point around 15us.
           DataReadWait = 200, 
           LastLclEnum };
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
SV3RegBus::SV3RegBus(
  const Core::InstrumentInfo &instInfo,
  Core::RegisterBus &regBus,
  Core::SPI_Bus &spiBus,
  bool busA)
  :
  _instInfo(instInfo),
  _spiBus(instInfo, regBus, spiBus, busA?0:1),
  _regBus(regBus),
  _busyFlg(0),
  _name(busA?"SV3BusA":"SV3BusB"),
    _rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()),
    _regTbl(&sv3RTbl()), _simMirror(0), _latchedErrors(0), _lastHeader(0),
    _lastHdrTime(0), _lastDatTime(0), _lastAckTime(0)
{
    if (isSimMode())
        _simMirror = new SimMirror(*this);
}

SV3RegBus::~SV3RegBus()
{
}

void SV3RegBus::finalizeConstruction(Core::HwStatus::ItemPtr &bsy)
{
    _busyFlg = bsy;
}

std::string SV3RegBus::getName(bool fullPath) const 
{
    if (fullPath) return getInstrInfo().getPathName()+"."+_name;
    return _name;
}

const Core::InstrumentInfo &SV3RegBus::getInstrInfo() const
{
  return _instInfo;
}

int SV3RegBus::getBaseRsrc() const 
{
    return _hwMsk.first();
}

const Cosmos::BitMask &SV3RegBus::getBaseMask() const 
{
    return _hwMsk; 
}

const Core::ResourceId &SV3RegBus::getRsrcId() const
{
    return *_rsrcId;
}

unsigned int SV3RegBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register &reg, bool)
{
    return (funcC & SV3FuncMask) | (reg.getRsrcCode() & SV3RsrcMask); // Or in RSRC mask.
}

void SV3RegBus::setResource(const Core::Resource &rsrc, Core::Register& reg)
{
    Cosmos::BitMask tmpRsrc(_hwMsk);	// Mask to our resources.
    rsrc.andToMask(tmpRsrc, false); // Get siteless version first.
    if (tmpRsrc.isMulti()) // If not single, use site masking.
        tmpRsrc &= rsrc.getSiteRsrcs();

  // SV3 resource is lane based after HSI2x updates are applied.
  unsigned int msk(tmpRsrc.extract(getBaseRsrc())); // Grab our 16bits directly from bitMask
    msk &= SV3RsrcMask >> SV3RsrcShift;

    reg.write(HELIOS::SV3D::CFG_TARGT_MSK, msk);
    msk <<= SV3RsrcShift;
    reg.setRsrcCode(msk); // Set rsrcMsk for reg-tracing and simMode, value not used by HW.
    Core::Register &creg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    if (&reg != &creg) creg.setRsrcCode(msk);
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
bool SV3RegBus::_needsWordByteSwap(unsigned int addr) const
{
    addr &= 0xffff;
    if (addr == 0x304) return true;
    if (addr >= 0x400) return true;
    return false;
}

Cosmos::ulong64 SV3RegBus::_sendHeader(Core::HWContext &hwc, unsigned int typeVal, unsigned int hwaddr, 
                                       unsigned int targVal, unsigned int data) 
{
    union {
        unsigned char      btbl[8];
        unsigned int       wtbl[2];
        unsigned long long whole;
    } splitter;
    splitter.whole=0;
    splitter.btbl[0] = typeVal;
    splitter.btbl[1] = (hwaddr & 0xff00) >> 8;
    splitter.btbl[2] = (hwaddr & 0x00ff);
    splitter.btbl[3] = targVal & 0x00ff;
    for(int x(7); (data!=0) && (x>3); --x, data>>=8)
        splitter.btbl[x] = (data & 0xff);

    Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_regBus);
    if (_busyFlg->isSet() || ((logFlags&6)==6)) { // If busy, wait otherwise the transaction would be ignored and could lock the Device.
        Cosmos::CpuTickTime dlyStart;
        Core::HwStatus::TagPtr tag(reg.getTag(100)); // Timeout is 2 second
        tag->append(Core::HwStatus::Event(_busyFlg, Core::HwStatus::IsClear), 2000000);
        reg.waitForTag(tag);
        Cosmos::CpuTickTime dlyStop;
    bool dlyErr = (_busyFlg->isSet() && ((splitter.whole & 0xffffff) != 0x020100)); // Skip ack check on GblStat read, since it is used for busy check.
        double transDly(0);
        if (_lastAckTime.count() != 0) 
            transDly = dlyStop.time(_lastAckTime);

        bool doPrint(dlyErr || (logFlags &3) || ((logFlags &4) && (transDly > 200e-6)));
        if(doPrint) {
            if (!dlyErr) std::cout<<getName();
            else std::cout<<"**** "<<getName()<<" Wait-TimeOut:";
            std::cout<<" Times: Hdr=";
            if (_lastDatTime.count() > _lastHdrTime.count())
                std::cout<<Cosmos::SecondsValue(_lastDatTime.time(_lastHdrTime))
                         <<" Data="<<Cosmos::SecondsValue(_lastAckTime.time(_lastDatTime));
            else if (_lastAckTime.count() > _lastHdrTime.count())
                std::cout<<Cosmos::SecondsValue(_lastAckTime.time(_lastHdrTime));

            std::cout<<" Wait="<<Cosmos::SecondsValue(dlyStop.time(dlyStart))<<" Total=";
            if (_lastHdrTime.count() > 0ll)
                std::cout<<Cosmos::SecondsValue(dlyStop.time(_lastHdrTime));
            else
                std::cout<<"N/A";

      std::cout<<std::hex<<std::setfill('0')<<std::right;
            if (_lastHeader != 0) {
                union {
                    unsigned int       wtbl[2];
                    unsigned long long whole;
                } hsplit;
                hsplit.whole = _lastHeader;
                std::cout<<", LastCmd="<<std::setw(8)<<hsplit.wtbl[1]<<" "<<std::setw(8)<<hsplit.wtbl[0];
            }
            std::cout<<", SendCmd="<<std::setw(8)<<splitter.wtbl[1]<<" "<<std::setw(8)<<splitter.wtbl[0];
            std::cout<<std::setfill(' ')<<std::dec<<std::endl;
        }
    }
    _lastHdrTime.tag();
    _spiBus.write(hwc, splitter.btbl, sizeof(splitter.btbl), 0);
    return splitter.whole;
}

namespace {
    const char *decodeTransType(int ttype) {
        switch(ttype) {
        case 0: return "RegRd";
        case 1: return "RegWr";
        case 2: return "DatRd";
        case 3: return "DatWr";
        default: return "**Unknown**";
        }
    }
}

Core::HwStatus::TagPtr SV3RegBus::busyTag(Core::Register &reg, int expDly)
{
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(_busyFlg, Core::HwStatus::IsClear), expDly*4);
    return tag;
}

unsigned int SV3RegBus::_checkAck(Core::HWContext &hwc, Cosmos::ulong64 hdrInfo, 
                                  unsigned int rsrcMsk, const int* const darr, int dsiz)
{
    union {
        unsigned char      btbl[8];
        unsigned int       wtbl[2];
        unsigned long long whole;
    } splitter, hdSplit;
    Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_regBus);
    reg.waitForTag(busyTag(reg, 500));
    _lastHeader = hdrInfo;
    _lastAckTime.tag();
    _spiBus.read(hwc, splitter.btbl, sizeof(splitter), 0);
    bool doPrint(logFlags &1);
    if (!doPrint && ((hdrInfo & 0xffffff) != 0x020100)) // Skip ack check on GblStat read, since it is used for busy check.
        doPrint |=  (splitter.wtbl[1] != 0x07000000); // A bad ack forces an error print.
    if(doPrint) {
        Cosmos::CpuTickTime tag;
        int ttype(hdrInfo & 0x7);
        if (splitter.wtbl[1] == 0x07000000) std::cout<<getName()<<" "<<decodeTransType(ttype);
        else std::cout<<"**** "<<getName()<<" "<<decodeTransType(ttype)<<" AckError:"; // Always label bad, even if status check.
        hdSplit.whole = hdrInfo;
    std::cout<<std::hex<<std::setfill('0')<<std::right
                 <<" Cmd="<<std::setw(8)<<hdSplit.wtbl[1]<<" "<<std::setw(8)<<hdSplit.wtbl[0];
        rsrcMsk &= SV3RsrcMask;
        if (rsrcMsk != 0) std::cout<<" RsrcMsk="<<std::setw(4)<<(rsrcMsk>>SV3RsrcShift);
        std::cout<<" Ack="<<std::setw(8)<<splitter.wtbl[1]<<" "<<std::setw(8)<<splitter.wtbl[0];
        if (dsiz > 0) std::cout<<" Data="<<std::setw(8)<<darr[0];
        if (dsiz > 1) std::cout<<" "<<std::setw(8)<<darr[1];
        if (dsiz > 2) std::cout<<" ...";
        std::cout<<std::setfill(' ')<<std::dec<<std::endl;
    }
    unsigned int rval(splitter.btbl[0]); // Get MSB 
    if ((hdrInfo & 0xff) == 0) // Only swizzle if 32bit read operation
        for(int x(1); x < 4; ++x) {
            rval <<= 8;
            rval |= splitter.btbl[x];
        }
    return rval;
}

void SV3RegBus::write(unsigned int hwaddr, unsigned int wdata)
{
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->write(hwaddr, wdata);
        return;
    }
 
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.
    
    if ((hwaddr & SV3FuncMask) == HELIOS::SV3D::CFG_TARGT_MSK) 
        savRCode &= SV3RsrcMask; // Target goes out with 0 target.
    
    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 1, hwaddr, savRCode, wdata)); // Write word operation
    _checkAck(hwc, hdrInfo, savRCode,0,0);
    _spiBus.disable(hwc);

    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.

    if ((hwaddr & SV3FuncMask) == HELIOS::SV3D::CFG_TARGT_MSK)
        savRCode |= (wdata & SV3TargMask); // Update target for items needing it.
    reg.setRsrcCode(savRCode); // Then restore.
}

unsigned int SV3RegBus::read(unsigned int hwaddr)
{
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) 
        return _simMirror->read(hwaddr);
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.

    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 0, hwaddr, savRCode, 0)); // Read word operation
    unsigned int rval(_checkAck(hwc,hdrInfo,savRCode,0,0));
    _spiBus.disable(hwc);
    
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
    reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.

    return rval;
}

void SV3RegBus::write64(unsigned int hwaddr, Cosmos::ulong64 wdata)
{
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->write64(hwaddr, wdata);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.
    
    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 3, hwaddr, savRCode, sizeof(wdata))); // Block write operation.
    Core::HwStatus::TagPtr tag(busyTag(reg, 200));

    union {
        unsigned char   btbl[sizeof(Cosmos::ulong64)];
        int             itbl[2];
        Cosmos::ulong64 whole;
    } splitter; // Byteswap the data to write.
    for(int i(sizeof(Cosmos::ulong64)); --i>=0; wdata>>=8)
        splitter.btbl[i] = wdata & 0xff;

    reg.waitForTag(tag);
    _lastDatTime.tag();
    _spiBus.write(hwc, splitter.btbl, sizeof(splitter.btbl), 0);
    _checkAck(hwc,hdrInfo,savRCode,splitter.itbl,2);
    _spiBus.disable(hwc);

    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
    reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.
}

Cosmos::ulong64 SV3RegBus::read64(unsigned int hwaddr)
{
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror)
        return _simMirror->read64(hwaddr);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.

    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 2, hwaddr, savRCode, sizeof(Cosmos::ulong64))); // Block Read operation.
    Core::HwStatus::TagPtr tag(busyTag(reg, 250));

    union {
        unsigned char   btbl[sizeof(Cosmos::ulong64)];
        int             itbl[2];
        Cosmos::ulong64 whole;
    } splitter; // Byteswap the data to write.

    reg.waitForTag(tag);
    _lastDatTime.tag();
    _spiBus.read(hwc, splitter.btbl, sizeof(splitter.btbl), 0);
    _checkAck(hwc,hdrInfo,savRCode,splitter.itbl,2);
    _spiBus.disable(hwc);
    
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
    reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.

    Cosmos::ulong64 rval(splitter.btbl[0]);
    for(unsigned int i(1); i<sizeof(splitter.btbl); ++i) { // Byte-swap result
        rval <<= 8;
        rval |= splitter.btbl[i];
    }
    return rval;
}

void SV3RegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
    if (arr.size() <= 0) return;
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->simDmaWrite(hwaddr, arr);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.
    unsigned int wbytes(arr.size()*4);
    
    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 3, hwaddr, savRCode, wbytes)); // Block write operation.
    reg.waitForTag(busyTag(reg, 250));

    unsigned char wbuf[3]; // For byte-swapping, send in blocks of 3bytes to match SPI HW interface 
    const unsigned char *bPtr((const unsigned char *)arr.getBuffer());
    int ws(wbytes);
    _lastDatTime.tag();
    if (_needsWordByteSwap(hwaddr)) {
        union {
            unsigned char btbl[4];
            unsigned int  data;
        } splitter;
        bPtr = wbuf;
        ws = 0;
        for(int i(0); i<arr.size(); ++i) { // SW time is hidden behind HW which will flow control
            splitter.data = arr[i]; // Send data MSB first.
            for(int x(4); --x>=0; wbuf[ws++] = splitter.btbl[x]) 
                if (ws >= 3) { // as each group of 3 bytes is constructed send it, maintain CS on (=1)
                    _spiBus.write(hwc, wbuf, ws, 1); 
                    ws=0;
                }
        }
    }
    _spiBus.write(hwc, bPtr, ws, 0); // Terminate transaction (CS off =0)
    _checkAck(hwc,hdrInfo,savRCode,arr.getBuffer(),arr.size());
    _spiBus.disable(hwc);
    
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
    reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.
}

void SV3RegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr) 
{
    if (arr.size() <= 0) return;
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->simDmaRead(hwaddr, arr);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.
    unsigned int rbytes(arr.size()*4);

    _spiBus.init(hwc);
    Cosmos::ulong64 hdrInfo(_sendHeader(hwc, 2, hwaddr, savRCode, rbytes)); // Block Read operation.
    reg.waitForTag(busyTag(reg, 300));
    _lastDatTime.tag();
    _spiBus.read(hwc, ((unsigned char*)arr.getBuffer()), rbytes, 0);
    _checkAck(hwc,hdrInfo,0,arr.getBuffer(),arr.size());
    _spiBus.disable(hwc);
    
    if (_needsWordByteSwap(hwaddr)) 
        for(int i(arr.size()); --i>=0; ) { // Byte-swap result

            unsigned int dIn(arr[i]), dOut(0);
            for(int x(4); --x>=0; dIn>>=8) {
                dOut <<=8;
                dOut |= dIn & 0xff;
            }
            arr[i] = dOut; // BigEndian adjusted value.
        }

    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
    reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.
}

void SV3RegBus::memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt& arr)             // uaed to read 32 bit data in parallel  from pattern memory
{
  if (arr.size() <= 0) return;
  using namespace PHX_HSI1X::SEG1::HELIOS; // Select SV3D- SPI PortA / PortB
  Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
  if (_simMirror) {
    _simMirror->simDmaRead(SV_DAT, arr);
    return;
  }

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(getInstrInfo().getInstr().getRegisterBusByName("Seg1"));
  unsigned int savRCode(reg.getRsrcCode()); // Save RsrcCode.

  if ((baseOffs&0xFFF) == 0)
    reg.write(SV_DAT_P, 0x1000);

  int* data = arr.getBuffer();
  for(int index = 0; index < arr.size(); index++) {
    data[index] = reg.read(SV_DAT);
  }

  reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
  reg.setRsrcCode(savRCode); // Also restore saved RsrcCode.
}

//---------------------------------------------------------------------------
// Tag / Status items access deligates to the parent Bus.
Core::HwStatus::TagPtr SV3RegBus::getTag(unsigned int udly) 
{
  return _regBus.getTag(udly);
}

bool SV3RegBus::statusItemExists(const std::string &name) const
{
  return _regBus.statusItemExists(name);
}

Core::HwStatus::ItemPtr SV3RegBus::getStatusItem(const std::string &name)
{
  return _regBus.getStatusItem(name);
}

void SV3RegBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
  _regBus.getStatusItems(names);
}

Core::HwStatus::ItemPtr SV3RegBus::registerStatusItem(Core::HwRegisterStatus::Pointer)
{ // Throw exception. Status definition is not allowed, must be done on parent Bus.
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "SV3RegBus:registerStatusItem not supported", 
               ("Register status Item to parent CPI bus: "+_regBus.getName()));
}

//---------------------------------------------------------------------------
namespace {
    int findSingleBit(unsigned int msk) {
        for(int id(0); (msk != 0); msk>>=1, id++) {
            if (msk & 1) {
                if (msk == 1) return id; // Single bit id.
                break; // Multi-bit
            }
        }
        return -1;
    }
}

std::string SV3RegBus::determineRegisterName(unsigned int hwaddr)
{
    std::string path;
    unsigned int rsrcMask(hwaddr & SV3RsrcMask);
    unsigned int funcCode(hwaddr & SV3FuncMask);

    const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
    if (reg) path+=reg->getName();
    else     path+=RegisterBus::determineRegisterName(funcCode);

    if (rsrcMask == SV3RsrcMask) path+="[All]";
    else if (rsrcMask != 0) {
        std::stringstream rname;
        rsrcMask>>= SV3RsrcShift;

        int rid = findSingleBit(rsrcMask);
        if (rid >= 0) rname<<"["<<rid<<"]"; // channel Id.
        else rname<<"[0x"<<std::hex<<rsrcMask<<std::dec<<"]";
        path+=rname.str();
    }
    std::stringstream rnameHex;
    rnameHex<<" 0x" <<std::hex<< hwaddr<<std::dec;
    path+=rnameHex.str();
    return path;
}

const XDB::RegisterTable &SV3RegBus::getRegisterTable()
{
    return *_regTbl;
}

//---------------------------------------------------------------------------
void SV3RegBus::setupBusInfo(const Cosmos::BitMask &bMsk)
{
    _hwMsk = bMsk;
}

void SV3RegBus::assignRsrcId(const Core::ResourceId &newId)
{
    _rsrcId = &newId;
}

//-----------------------------------------------------------------------
//---------------------------------------------------------------------------
SV3RegBus::SpiPort::SpiPort(
  const Core::InstrumentInfo &instInfo,
  Core::RegisterBus &rbus,
  Core::SPI_Bus &spiBus,
  int id)
  :
  CpiShadowSpi(instInfo), 
  _rbus(rbus), _id(id)
{
  setShadow(spiBus);
}

SV3RegBus::SpiPort::~SpiPort()
{
}

void SV3RegBus::SpiPort::init(Core::HWContext &hwc, int spd, Core::SPI_Bus::SpiMode m)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_rbus);
    using namespace PHX_HSI1X::SEG1::HELIOS; // Select SV3D- SPI PortA / PortB
    reg.write(SV_CSR, SV_CSR_SPI_SEL_WE | (_id*SV_CSR_SPI_SEL));

    CpiShadowSpi::init(hwc, 4/*MHz*/, SPI_Bus::SPIMode0);
}

void SV3RegBus::SpiPort::disable(Core::HWContext &hwc)
{
    CpiShadowSpi::disable(hwc); // no reason to change Helios-SPI mux on disable
}

void SV3RegBus::SpiPort::write(Core::HWContext &hwc, const unsigned char data[], int sz, bool carry)
{
    // Local copy of CPI spi to add delay to handle delays needed for SV3 to talk consitently.
    using namespace CPIN_ONLY::SEG1::CPIN;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rbus);

    if (sz > 0) {
        reg.write(SPI_WR, SPI_WR_CS); // Turn CS on to wake up command Processor.
    reg.waitForTag(reg.getTag(2)); // Handshake to slow down interface.
    }

	for(int idx(0); idx < sz; ) {
		int wz = sz - idx;
		union {
			unsigned int  whole;
			unsigned char byte[4];
		} wdata;
		wdata.whole = 0;
		if (wz > 3) {
			wz   = 3;			// Limit to 3 bytes at a time.
			wdata.whole = *((const unsigned int*)&data[idx]);
			wdata.whole &= 0x00ffffff;
			idx += wz;
		}
		else 
			for(int i(0); i < wz; ++i, ++idx)
				wdata.byte[i] = data[idx];

		wdata.whole |= SPI_WR_CS | (wz << SPI_WR_SHFT_CNT_OFFSET);
		reg.write(SPI_WR, wdata.whole); // Write data.
  }
  if (!carry) {
    reg.waitForTag(reg.getTag(2)); // Handshake to slow down interface.
		reg.write(SPI_WR, 0); // Done, disable CS.
  }
}

void SV3RegBus::SpiPort::read(Core::HWContext &hwc, unsigned char data[], int sz, bool carry)
{
    using namespace CPIN_ONLY::SEG1::CPIN;
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_rbus);

	if (sz <= 0) {
		if (!carry) 
			reg.write(SPI_WR, 0); // Done, disable CS.
		return;
	}
    reg.write(SPI_WR, SPI_WR_CS); // Turn CS on to wake up command Processor.
  reg.waitForTag(reg.getTag(2)); // Handshake to slow down interface.

	union {
		unsigned int  whole;
		unsigned char byte[4];
	} rdata;
	int idx(0);
	int az((4-(reinterpret_cast<uintptr_t>(&data[0]) & 3))&3); // #bytes to align buffer.
	if (az > sz) az = sz;
	sz -= az;				// Block bytes to read.
	if(az > 0) { // Read a few bytes to align the buffer.
		reg.write(SPI_WR, SPI_WR_CS | SPI_WR_RD_RST | (az << SPI_WR_SHFT_CNT_OFFSET));
		rdata.whole = reg.read(SPI_RD);
		for(int i(0); i < az; ++idx, ++i)
			data[idx] = rdata.byte[i];
	}

	int dz(sz/4);				// Get DMA word size.
	if (dz > 0) {
		Cosmos::ArrayOfInt aInt((int*)(&data[idx]), dz, false);
		reg.dmaRead(SPI_RD_DMA, aInt);
		idx += dz*4;
	}
	sz &= 3;					// Get remaining bytes.
	if (sz > 0) {				// Read remaining bytes.
		reg.write(SPI_WR, SPI_WR_CS | SPI_WR_RD_RST | (sz << SPI_WR_SHFT_CNT_OFFSET));
		rdata.whole = reg.read(SPI_RD);
		for(int i(0); i < sz; ++idx,i++)
			data[idx] = rdata.byte[i];
	}
	if (!carry)
		reg.write(SPI_WR, 0); // Done, disable CS.
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
SV3RegBus::SimMirror::SimMirror(SV3RegBus &par):
    _parent(par)
{
    buildSimTable(par.getRegisterTable(), SV3SimMask);
    setRsrcFuncMsk(Cosmos::BitMask("0-15"), SV3SimMask);
}

SV3RegBus::SimMirror::~SimMirror()
{
}

unsigned int SV3RegBus::SimMirror::calcRegIndex(unsigned int hwaddr) 
{
    return hwaddr & _funcMask; 
}

void SV3RegBus::SimMirror::defineRsrcRegs(const XDB::RegisterTable &, XDB::RegisterTable::FuncSet &funcs)
{
 funcs.insert(HELIOS::SV3D::CFG_TARGT_MSK);
}

void SV3RegBus::SimMirror::insertRsrcRegs(const XDB::RegisterTable &rtbl)
{
    // Nothing special for 16bit rsrc mask register.
}

void SV3RegBus::SimMirror::determineIList(unsigned int hwaddr, const Core::SimRegMirror::SimReg *simReg, Cosmos::BitMask &iList)
{
    unsigned int rmask((hwaddr & SV3RsrcMask) >> SV3RsrcShift);
    if (!rmask) rmask = 1; // Assure rsrc0 is always selected.
    iList = rmask; // Directly insert the bit mask.
}

void SV3RegBus::SimMirror::simDmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
    const XDB::RegisterInfo *rInfo(_parent.getRegisterTable().findReg(hwaddr & SV3FuncMask));
    if ((rInfo != 0) && rInfo->getRsrcs().isMulti()) {
        int idx(0);
        for(unsigned int bmsk(1 << SV3RsrcShift); bmsk != 0 && idx < arr.size(); bmsk<<=1, ++idx) 
            if (hwaddr & bmsk) {
                write(HELIOS::SV3D::CFG_TARGT_MSK, (hwaddr & bmsk) >> SV3RsrcShift);
                write((hwaddr & SV3FuncMask) | bmsk, arr[idx]); // Values get written based on array lane index.
            }
    }
    else 
        SimRegMirror::dmaWrite(hwaddr, arr);
}

void SV3RegBus::SimMirror::simDmaRead (unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
    const XDB::RegisterInfo *rInfo(_parent.getRegisterTable().findReg(hwaddr & SV3FuncMask));
    if ((rInfo != 0) && rInfo->getRsrcs().isMulti()) {
        int idx(0);
        for(unsigned int bmsk(1 << SV3RsrcShift); bmsk != 0 && idx < arr.size(); bmsk<<=1, ++idx) 
            if (hwaddr & bmsk) {
                write(HELIOS::SV3D::CFG_TARGT_MSK, (hwaddr & bmsk) >> SV3RsrcShift);
                arr[idx] = read((hwaddr & SV3FuncMask) | bmsk);// Values return based on array lane index.
            }
            else arr[idx] = 0;
    }
    else 
        SimRegMirror::dmaRead(hwaddr, arr);
}

//-----------------------------------------------------------------------g
