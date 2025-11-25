//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ClkJesdRegBus.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CATFISH
#include "ClkJesdRegBus.h" // Assure can compile standalone
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/MicroSecDelay.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/xdb/RegTypes.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

#include "registers/WDSP_DIG.h"

using namespace LTXC;
using WDSP_DIG::ClkJesdRegBus;
using namespace WDSP_DIG::SPIBUS::KAYAK;

namespace {
    enum { ClkJesdFuncMask = 0x00001fff,
           ClkJesdSimMask  = 0x00003fff // Limit to 32 sim registers.
         };
  void waitJesdCsr(Core::Register &reg)
  {
    for (int tmo(10); (reg.read(KAYAK_STATUS_Kayak) & KAYAK_STATUS_Kayak_CLK_JESD_BUSY) && tmo >= 0; tmo--)
      Cosmos::MicroSecDelay::wait(100);
  }
    XDB::RegisterInfo scratchReg("SCRATCH_PAD", 0x8, 0, 0x000000ff);
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
ClkJesdRegBus::ClkJesdRegBus(Core::InstrumentInfo &iInfo, Core::RegisterBus &myBus, Cosmos::Mutex &clkMutex, bool digBus, const std::string &name):
  _iInfo(iInfo), _myBus(myBus), _clkMutex(clkMutex), _digBus(digBus), _name(name),
  _rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()),
  _simMirror(0)
{
    if (isSimMode())
        _simMirror = new SimMirror();
}

ClkJesdRegBus::~ClkJesdRegBus()
{
}

void ClkJesdRegBus::finalizeConstruction()
{
}

std::string ClkJesdRegBus::getName(bool fullPath) const 
{
    if (fullPath) return _iInfo.getPathName()+"."+_name;
    return _name;
}

int ClkJesdRegBus::getBaseRsrc() const 
{
    return _hwMsk.first();
}

const Cosmos::BitMask &ClkJesdRegBus::getBaseMask() const 
{
    return _hwMsk; 
}

const Core::ResourceId &ClkJesdRegBus::getRsrcId() const
{
    return *_rsrcId;
}

void ClkJesdRegBus::setResource(const Core::Resource &rsrc, Core::Register& reg)
{
}

//---------------------------------------------------------------------------

//Core::HwStatus::TagPtr ClkJesdRegBus::busyTag(Core::Register &reg, int expDly)
//{
//    Core::HwStatus::TagPtr tag(reg.getTag(0));
//    tag->append(Core::HwStatus::Event(_busyFlg, Core::HwStatus::IsClear), expDly*4);
//    return tag;
//}

//---------------------------------------------------------------------------
void ClkJesdRegBus::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    const Core::InstrumentTypeInfo &iTInfo(_iInfo.getTypeInfo());
    Core::TestSupport::RegRsrcIter rItr;
    rItr = new Core::TestSupport::BusInstrIter(iTInfo, getName(false));
    using Core::TestSupport::RegisterObj;
    rset.insert(RegisterObj(iTInfo, "DigClkBus", 0x000000ff, RegisterObj::DiagOnly, 
			    scratchReg, 0, rItr));
}

//---------------------------------------------------------------------------
void ClkJesdRegBus::write(unsigned int hwaddr, unsigned int wdata)
{
    Cosmos::Mutex::Lock lock(_clkMutex); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->write(hwaddr, wdata);
        return;
    }

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    reg.write(CLK_JESD_ADR_Kayak, CLK_JESD_ADR_Kayak_ADR_WE | (hwaddr & CLK_JESD_ADR_Kayak_ADR)); // 13 bits of address
    reg.write(CLK_JESD_WDATA_Kayak, CLK_JESD_WDATA_Kayak_VAL_WE | (wdata & CLK_JESD_WDATA_Kayak_VAL));
    reg.write(CLK_JESD_CSR_Kayak, CLK_JESD_CSR_Kayak_JESD_SEL_WE | (_digBus ? CLK_JESD_CSR_Kayak_JESD_SEL : 0) // Select the desired control
	      | CLK_JESD_CSR_Kayak_RW_WE); // Write operation

    waitJesdCsr(reg);
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.

}

unsigned int ClkJesdRegBus::read(unsigned int hwaddr)
{
    Cosmos::Mutex::Lock lock(_clkMutex); // Lock for sim or real mode.
    if (_simMirror) 
        return _simMirror->read(hwaddr);

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    unsigned int rVal;
    reg.setRegisterBus(_myBus);
    reg.write(CLK_JESD_ADR_Kayak, CLK_JESD_ADR_Kayak_ADR_WE | (hwaddr & CLK_JESD_ADR_Kayak_ADR)); // 13 bits of address
    reg.write(CLK_JESD_CSR_Kayak, CLK_JESD_CSR_Kayak_JESD_SEL_WE | (_digBus ? CLK_JESD_CSR_Kayak_JESD_SEL : 0) // Select the desired control
	      | CLK_JESD_CSR_Kayak_RW_WE | CLK_JESD_CSR_Kayak_RW); // Read operation

    waitJesdCsr(reg);
    rVal = reg.read(CLK_JESD_RDATA_Kayak);
    reg.setRegisterBus(tracedSelf()); // Restore traced self to reg.

    return rVal;
}

void ClkJesdRegBus::write64(unsigned int hwaddr, Cosmos::ulong64 wdata)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
		 (getName()+":ClkJesdRegBus:write64() Not supported"), "");
}

Cosmos::ulong64 ClkJesdRegBus::read64(unsigned int hwaddr)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":ClkJesdRegBus:read64() Not supported"), "");
    return 0ll;
}

void ClkJesdRegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
    COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":ClkJesdRegBus:dmaWrite() Not supported"), "");
}

void ClkJesdRegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr) 
{
    COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":ClkJesdRegBus:dmaRead() Not supported"), "");
}

//---------------------------------------------------------------------------
// Tag / Status items access deligates to the parent Bus.
Core::HwStatus::TagPtr ClkJesdRegBus::getTag(unsigned int udly) 
{
    return _myBus.getTag(udly);
}

//---------------------------------------------------------------------------
void ClkJesdRegBus::setupBusInfo(const Cosmos::BitMask &bMsk)
{
    _hwMsk = bMsk;
}

void ClkJesdRegBus::assignRsrcId(const Core::ResourceId &newId)
{
    _rsrcId = &newId;
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
void ClkJesdRegBus::SimMirror::write(unsigned int hwaddr, unsigned int data)
{
  std::map<unsigned int, unsigned int>::iterator iter;
  iter = _mirrorMap.find(hwaddr);
  if (iter == _mirrorMap.end())
    _mirrorMap.insert(std::pair<unsigned int, unsigned int>(hwaddr, data));
  else
    _mirrorMap[hwaddr] = data;
}

unsigned int ClkJesdRegBus::SimMirror::read(unsigned int hwaddr) 
{
  std::map<unsigned int, unsigned int>::iterator iter;
  iter = _mirrorMap.find(hwaddr);
  if (iter == _mirrorMap.end())
    return 0;
  else
    return _mirrorMap[hwaddr]; 
}

//-----------------------------------------------------------------------g
