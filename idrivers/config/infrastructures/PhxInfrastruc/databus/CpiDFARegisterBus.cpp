/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
#include <linux/ioctl.h>
#include "CpiDFARegisterBus.h"
#include <iomanip>
#include <phoenixItf_ioctl.h>
#include "testerbus/hwaccess/Register.h"
#define INSTALL_REGTABLE 1
#include "registers/DFA_ONLY.h"
#undef INSTALL_REGTABLE
#include "valgrind/memcheck.h"

using namespace LTXC;
using Phoenix::CpiDFARegBus;

//------------------------------------------------------------------------------
namespace {
  std::string _getName(int id) {
    id &= 7;
    std::string str("DFA0");
    str[3] += id;
    return str;
  }

  static XDB::RegisterTable &dfaRegs() {
    static XDB::RegisterTable *instance = new XDB::RegisterTable("DFA", DFA_ONLY::DFABUS::DFA::installRegTable);
    return *instance;
  }
}

//------------------------------------------------------------------------------
CpiDFARegBus::CpiDFARegBus(Phoenix::CpiRegBus &parBus):
    CpiRegBus(parBus.getInstrInfo(), parBus.getSegId(), parBus.getInstrPci(), parBus.getRegisterTable()),
    _parBus(parBus)
{
  using namespace DFA_ONLY::DFABUS::DFA;
  _parBus.registerStatusItem("DFA_BUSY",  Core::HwStatus::Info,  DFA_DMA_CSR,  DFA_DMA_CSR_BSY, 0, true);
  _parBus.mergeRegTable(dfaRegs());
}

CpiDFARegBus::~CpiDFARegBus()
{
}

//------------------------------------------------------------------------------
std::string CpiDFARegBus::getName(bool fullPath) const 
{
  if (fullPath) return getInstrInfo().getPathName()+"."+_getName(getSegId());
  return _getName(getSegId());
}

//------------------------------------------------------------------------------
Core::HwStatus::TagPtr  CpiDFARegBus::getTag(unsigned int usDly)
{
  return _parBus.getTag(usDly);
}

bool CpiDFARegBus::statusItemExists(const std::string &iname) const
{
  return _parBus.statusItemExists(iname);
}

Core::HwStatus::ItemPtr CpiDFARegBus::getStatusItem(const std::string &iname)
{
  return _parBus.getStatusItem(iname);
}

void CpiDFARegBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
  _parBus.getStatusItems(names);
}

//------------------------------------------------------------------------------
std::string CpiDFARegBus::getDmaExceptionDetail(unsigned int errCode, unsigned long long arrSize)
{
  Core::HwAccess reg;
  using namespace DFA_ONLY::DFABUS::DFA;
  reg.setRegisterBus(tracedSelf());
  unsigned int dstat(reg.read(DFA_DMA_CSR)); // read and clear error since we are throwing an exception at point of issue.
  reg.write(DFA_DMA_CSR, (DFA_DMA_CSR_MRX_ERR | DFA_DMA_CSR_RDR_ERR | DFA_DMA_CSR_CPL_ERR | DFA_DMA_CSR_SEQ_ERR));
  std::stringstream detail;
  detail << "DFA_DMA_CSR=0x" << std::hex << dstat << std::dec << ", array size = " << arrSize;
  bool err(dstat & (DFA_DMA_CSR_MRX_ERR | DFA_DMA_CSR_RDR_ERR | DFA_DMA_CSR_CPL_ERR |  DFA_DMA_CSR_SEQ_ERR));
  if (!err && (errCode & 0x40000000)) 
    detail << ", DFA DMA timeout but status reports success";
  else 
    detail << ", " << Cosmos::ErrorData::getSysErrNumString(errCode & 0xffff);

  return detail.str();
}

void CpiDFARegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
  if (arr.size() == 0) return;

  if (getOverRideMode() & CpiRegBus::DFA_OverRide) {
    _parBus.dmaWrite(hwaddr, arr); // Normal segbus DMA. Defer to base class
  }
  else { // DFA register hydrant, use special DMA
    int pollBit(-1);
    MirrorBit *curr(dynamic_cast<MirrorBit *> (_parBus.getStatusItem("DFA_BUSY").get()));
    if (curr) // Will be NULL in SIM
      pollBit = curr->getPBit();
    else
      return;
    if (pollBit < 0)
      COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaWrite status poller bit not setup"), "");
    const int *buffer(arr.getBuffer());
    long long arrSize(arr.size());
    const int xferChunk(1<<28); // Limit to 1GByte at a time
    while (arrSize > 0) { // Loop in chunks until all done. Needed for WDSP large transfers
      int xferSize(arrSize < xferChunk ? arrSize : xferChunk);
      PHX_IOCTL_PARMS dmaBuf(hwaddr, const_cast<int *>(buffer), xferSize*sizeof(int), 0, pollBit);
      VALGRIND_MAKE_MEM_DEFINED(&dmaBuf, sizeof(dmaBuf));
      int ioctlStat = _parBus.devIoctl(PHX_IOCTL_DFA_HYDRANT_WRITE, &dmaBuf);
      if (ioctlStat < 0 && errno == EINVAL) {
        COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaWrite unsupported operation. Check kernel driver revision"), "");
      }
      if (dmaBuf.count < 0) {  // An error occurred
        if ((dmaBuf.count & 0xFFFF) == EINTR) {
          COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiDFARegBus::dmaWrite interrupt"), "");
        }
        else {
          COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaWrite error"), 
             getDmaExceptionDetail(dmaBuf.count, arrSize));
        }
      }
      buffer += xferSize;
      arrSize -= xferSize;
    }
  }
}

void CpiDFARegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
  if (arr.size() == 0) return;

  if (getOverRideMode() & CpiRegBus::DFA_OverRide) {
    _parBus.dmaRead(hwaddr, arr); // Normal segbus DMA. Defer to base class
  }
  else {
    int pollBit(-1);
    MirrorBit *curr(dynamic_cast<MirrorBit *> (_parBus.getStatusItem("DFA_BUSY").get()));
    if (curr)
      pollBit = curr->getPBit();
    else
      return; // SIM
    if (pollBit < 0)
      COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaRead status poller bit not setup"), "");
    int *buffer(arr.getBuffer(false));
    long long arrSize(arr.size());
    const int xferChunk(1<<28); // Limit to 1GByte at a time
    while (arrSize > 0) { // Loop in chunks until all done. Needed for WDSP large transfers
      int xferSize(arrSize < xferChunk ? arrSize : xferChunk);
      PHX_IOCTL_PARMS dmaBuf(hwaddr, buffer, xferSize*sizeof(int), 0, pollBit);
      VALGRIND_MAKE_MEM_DEFINED(&dmaBuf, sizeof(dmaBuf));
      int ioctlStat = _parBus.devIoctl(PHX_IOCTL_DFA_HYDRANT_READ, &dmaBuf);
      if (ioctlStat < 0 && errno == EINVAL) {
        COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaWrite unsupported operation. Check kernel driver revision"), "");
      }
      if (dmaBuf.count < 0) {  // An error occurred
        if ((dmaBuf.count & 0xFFFF) == EINTR) {
          COSMOS_THROW(Cosmos::DmaInterrupt, (getName()+"CpiDFARegBus::dmaRead interrupt"), "");
        }
        else {
          COSMOS_THROW(Cosmos::HwError, (getName()+"CpiDFARegBus::dmaRead error"), 
             getDmaExceptionDetail(dmaBuf.count, arrSize));
        }
      }
      buffer += xferSize;
      arrSize -= xferSize;
    }
  }
}

void CpiDFARegBus::write  (unsigned int hwaddr, unsigned int value) {
  _parBus.write(hwaddr, value);
}

void CpiDFARegBus::write64(unsigned int hwaddr, Cosmos::ulong64 value) {
  _parBus.write64(hwaddr, value);
}

unsigned int CpiDFARegBus::read(unsigned int hwaddr) {
  return _parBus.read(hwaddr);
}

Cosmos::ulong64 CpiDFARegBus::read64(unsigned int hwaddr) {
  return _parBus.read64(hwaddr);
}
