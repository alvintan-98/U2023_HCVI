//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// AD9689RegBus.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

/*
  This object handles the Analog Devices family of ADC and DAC SPI interfaces as a standard Phoenix RegisterBus
  Using a standard SPI interface, the details of reading and writing registers on the converter device are hidden.
  In addition, there is support for the dual converters being addressed as a resource, so either one separately,
  or both together may be written via a single register write.
  Currently, it handles the AD9689 dual DAC and AD917x dual ADC devices.
  Some quirks to note in these devices, although the DAC and ADC devices are related and share many aspects of the
  register set, the SPI index or MAINDAC_PAGE register (address 9) are inconsistent (thanks Analog Devices :-( ),
  so each instantiation requires that the offset of the SPI select bits in register 8 must be passed in the
  constructor so we can handle the resource masking properly. In addition, they don't use write enable bits, so
  we must cache other fields of the MAINDAC_PAGE register to avoid clobbering it.
 */
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP?D
#include "AD9689RegBus.h" // Assure can compile standalone
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/xdb/RegTypes.h"
#include "cosmlib/bitmask/BitMask.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

using namespace LTXC;
using WDSP_DIG::AD9689RegBus;

namespace {
    enum { AD9xxxFuncMask = 0x00007fff,
           AD9xxxRdBit    = 0x00000080
         };
    Cosmos::BitMask rsrcRegs("2,0x3f,0x109,0x111,0x112,0x11c,0x245,0x247-0x24c,0x270-0x27a,0x550,0x701,0x73b,0x1908,0x1910,0x1a48,0x1a4c,0x1a4d,0xdf8,0xdf9,0xe00-0xe7f,0xf00-0xf7f"); // List of registers that have separate channels
    XDB::RegisterInfo scratchReg("SCRATCH_PAD", 0xA, 0, 0x000000ff);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
AD9689RegBus::AD9689RegBus(const Core::InstrumentInfo &iInfo, Phoenix::CpiSpi &spiBus, Core::RegisterBus &rBus, const std::string &name):
    _iInfo(iInfo), _spiBus(spiBus), _rBus(rBus), _busyFlg(0), _name(name),
    _rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()),
    _simMirror1(0), _simMirror2(0), savRcode(0)
{
    if (isSimMode()) {
        _simMirror1 = new SimMirror(1);
        _simMirror2 = new SimMirror(2);
    }
}

AD9689RegBus::~AD9689RegBus()
{
}

void AD9689RegBus::finalizeConstruction(Core::HwStatus::ItemPtr &bsy)
{
    _busyFlg = bsy;
}

std::string AD9689RegBus::getName(bool fullPath) const 
{
    if (fullPath) return getInstrInfo().getPathName()+"."+_name;
    return _name;
}

const Core::InstrumentInfo &AD9689RegBus::getInstrInfo() const
{
    return _iInfo;
}

int AD9689RegBus::getBaseRsrc() const 
{
    return _hwMsk.first();
}

const Cosmos::BitMask &AD9689RegBus::getBaseMask() const 
{
    return _hwMsk; 
}

const Core::ResourceId &AD9689RegBus::getRsrcId() const
{
    return *_rsrcId;
}

void AD9689RegBus::setResource(const Core::Resource &rsrc, Core::Register& reg)
{
    Cosmos::BitMask tmpRsrc(_hwMsk); // Mask to our resources.
    rsrc.andToMask(tmpRsrc, false); // Get siteless version first.
    unsigned int msk(tmpRsrc.extract(getBaseRsrc())); // Grab our bits directly from bitMask
    reg.setRsrcCode(msk); // Set rsrcMsk for reg-tracing and simMode, value not used by HW.
    Core::Register &creg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    if (&reg != &creg) creg.setRsrcCode(msk);
    savRcode = msk;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------

Core::HwStatus::TagPtr AD9689RegBus::busyTag(Core::Register &reg, int expDly)
{
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(_busyFlg, Core::HwStatus::IsClear), expDly*4);
    return tag;
}

void AD9689RegBus::_write(Core::HWContext &hwc, unsigned int hwaddr, unsigned int wdata)
{
    unsigned char wDat[3];
    //Core::Register &reg(hwc.getRegister());
    wDat[0] = (hwaddr & 0x7F00) >> 8 ; // 15 bits of address
    wDat[1] = hwaddr & 0xFF;
    wDat[2] = wdata & 0xFF; // 8 bits of write data
    
    _spiBus.init(hwc, 25, Core::SPI_Bus::SPIMode0);
    _spiBus.write(hwc, wDat, 3, false);
    _spiBus.disable(hwc);
}

void AD9689RegBus::write(unsigned int hwaddr, unsigned int wdata)
{
    hwaddr &= AD9xxxFuncMask;
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int rsrcCode(savRcode);
    if (rsrcCode == 0)
	rsrcCode = 1; // rsrcCode == 0 means register bus, use first index
    if (_simMirror1) {
        _simMirror1->write(hwaddr, wdata, rsrcCode);
        _simMirror2->write(hwaddr, wdata, rsrcCode);
        return;
    }
    if ((int)hwaddr <= rsrcRegs.last() && rsrcRegs[hwaddr]) {
	_write(hwc, 0x8, rsrcCode); // Set the ADC channel index
    }

    _write(hwc, hwaddr, wdata);

    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
}

unsigned int AD9689RegBus::read(unsigned int hwaddr)
{
    hwaddr &= AD9xxxFuncMask;
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int rsrcCode(savRcode);
    if (rsrcCode == 0)
	rsrcCode = 1; // rsrcCode == 0 means register bus, use first index
    if (_simMirror1) 
        return _simMirror1->read(hwaddr, rsrcCode) | _simMirror2->read(hwaddr, rsrcCode);
    
    unsigned char wDat[2];
    union {
      unsigned int  whole;
      unsigned char byte[4];
    } rval;

    rval.whole = 0;
    if ((int)hwaddr <= rsrcRegs.last() && rsrcRegs[hwaddr]) {
	_write(hwc, 0x8, rsrcCode); // Set the ADC channel index
    }
    wDat[0] = ((hwaddr & 0xFF00) >> 8) | AD9xxxRdBit; // 15 bits of address, MSB first
    wDat[1] = hwaddr & 0xFF;

    _spiBus.init(hwc, 25, Core::SPI_Bus::SPIMode0);
    _spiBus.write(hwc, wDat, 2, true);
    _spiBus.read(hwc, rval.byte, 1, false);
    _spiBus.disable(hwc);
    
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.

    return rval.whole;
}

void AD9689RegBus::write64(unsigned int hwaddr, Cosmos::ulong64 wdata)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
		 (getName()+":AD9689RegBus:write64() Not supported"), "");
}

Cosmos::ulong64 AD9689RegBus::read64(unsigned int hwaddr)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":AD9689RegBus:read64() Not supported"), "");
    return 0ll;
}

// dmaWrite. Only the lower 8 bits of each array element are written to the ADC.
void AD9689RegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
    hwaddr &= AD9xxxFuncMask;
    Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int rsrcCode(savRcode);
    if (rsrcCode == 0)
	rsrcCode = 1; // rsrcCode == 0 means register bus, use first index
    if (_simMirror1) {
      for (int idx(0);idx < arr.size();idx++) {
        _simMirror1->write(hwaddr+idx, arr[idx], rsrcCode);
        _simMirror2->write(hwaddr+idx, arr[idx], rsrcCode);
      }
      return;
    }
    unsigned char wDat[3];
    if ((int)hwaddr <= rsrcRegs.last() && rsrcRegs[hwaddr]) {
	_write(hwc, 0x8, rsrcCode); // Set the ADC channel index
    }
    _write(hwc, 0, 0x24); // Make sure streaming increments address in ascending order
    wDat[0] = (hwaddr & 0xFF00) >> 8 ; // 15 bits of address
    wDat[1] = hwaddr & 0xFF;
    
    _spiBus.init(hwc, 25, Core::SPI_Bus::SPIMode0);
    _spiBus.write(hwc, wDat, 2, true);
    int idx;
    for (idx = 0;idx < arr.size()-2;idx+=3) {
	wDat[0] = arr[idx];
	wDat[1] = arr[idx+1];
	wDat[2] = arr[idx+2];
	_spiBus.write(hwc, wDat, 3, true);
    }
    for (int i(0);idx < arr.size();idx++,i++)
	wDat[i] = arr[idx];
    _spiBus.write(hwc, wDat, arr.size()-idx, false);
    _spiBus.disable(hwc);

    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.
}

void AD9689RegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr) 
{
    COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":AD9689RegBus:dmaRead() Not supported"), "");
}

//---------------------------------------------------------------------------
// Tag / Status items access deligates to the parent Bus.
Core::HwStatus::TagPtr AD9689RegBus::getTag(unsigned int udly) 
{
    return _rBus.getTag(udly);
}

bool AD9689RegBus::statusItemExists(const std::string &name) const
{
    return _rBus.statusItemExists(name);
}

Core::HwStatus::ItemPtr AD9689RegBus::getStatusItem(const std::string &name)
{
    return _rBus.getStatusItem(name);
}

void AD9689RegBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
    _rBus.getStatusItems(names);
}

Core::HwStatus::ItemPtr AD9689RegBus::registerStatusItem(Core::HwRegisterStatus::Pointer)
{ // Throw exception. Status definition is not allowed, must be done on parent Bus.
    COSMOS_THROW(Cosmos::RuntimeError, 
                 "AD9689RegBus:registerStatusItem not supported", 
                 ("Register status Item to parent CPI bus: "+_rBus.getName()));
}

//---------------------------------------------------------------------------
void AD9689RegBus::setupBusInfo(const Cosmos::BitMask &bMsk)
{
    _hwMsk = bMsk;
}

void AD9689RegBus::assignRsrcId(const Core::ResourceId &newId)
{
    _rsrcId = &newId;
}

//---------------------------------------------------------------------------
void AD9689RegBus::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    const Core::InstrumentTypeInfo &iTInfo(_iInfo.getTypeInfo());
    Phoenix::TestSupport::SegBusRegRsrcIter *rItr(new Phoenix::TestSupport::SegBusRegRsrcIter(iTInfo,5,7));
    using Core::TestSupport::RegisterObj;
    rset.insert(RegisterObj(iTInfo, "AdcBus", 0x000000ff, RegisterObj::DiagOnly, 
			    scratchReg, 0, rItr));
}
//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
void AD9689RegBus::SimMirror::write(unsigned int hwaddr, unsigned int data, unsigned int rsrcCode)
{
  if ((int)hwaddr <= rsrcRegs.last() && rsrcRegs[hwaddr]) { // See if recourced register
      if (!(_bitCode & rsrcCode)) // If not participating, do nothing
	  return;
  }
  else if (_bitCode == 2) // If not a resourced register, only operate on channel 1
      return;
  std::map<unsigned int, unsigned int>::iterator iter;
  iter = _mirrorMap.find(hwaddr);
  if (iter == _mirrorMap.end())
    _mirrorMap.insert(std::pair<unsigned int, unsigned int>(hwaddr, data));
  else
    _mirrorMap[hwaddr] = data;
}

unsigned int AD9689RegBus::SimMirror::read(unsigned int hwaddr, unsigned int rsrcCode) 
{
  if ((int)hwaddr <= rsrcRegs.last() && rsrcRegs[hwaddr]) { // See if recourced register
      if (!(_bitCode & rsrcCode)) // If not participating, do nothing
	  return 0;
  }
  else if (_bitCode == 2) // If not a resourced register, only operate on channel 1
      return 0;
  std::map<unsigned int, unsigned int>::iterator iter;
  iter = _mirrorMap.find(hwaddr);
  if (iter == _mirrorMap.end())
    return 0;
  else
    return _mirrorMap[hwaddr]; 
}

//-----------------------------------------------------------------------g
