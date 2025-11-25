/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "support_lib/data_buffer/namedBufferSupport.h" // Assure can build standalone
#include "data_buffer/BufferManager.h"

using LTXC::Cosmos::Mutex;
using LTXC::DataBuffer;
using LTXC::NamedBuffer::NamedBufferSupp;
using LTXC::NamedBuffer::RuntimeManager;
using PinMapContext = NamedBufferSupp::PinMapContext;
using DataType = DataBuffer::DataType;
using PinId    = DataBuffer::PinId;

namespace {
  class NamedBufferSuppRoot {
    NamedBufferSuppRoot() {}
    ~NamedBufferSuppRoot() {}
  public:
    static NamedBufferSuppRoot &get() {
      static NamedBufferSuppRoot *self(new NamedBufferSuppRoot); // Compiler assures thread safe one-time allocation
      return *self;
    }

    Mutex _mu;

    NamedBufferSuppRoot(NamedBufferSuppRoot const &) = delete;
    NamedBufferSuppRoot &operator=(NamedBufferSuppRoot const &) = delete;
  };
}

DataType const NamedBufferSupp::DATATYPE2DataType[] = {DataType::NonData, DataType::DblData, DataType::I64Data, DataType::I32Data, DataType::I16Data, DataType::I8Data, DataType::U64Data, DataType::U32Data, DataType::U16Data, DataType::U8Data};
UTL::DATABUFF_DATATYPE const NamedBufferSupp::DataType2DATATYPE[] = {UTL::DATABUFF_NON_DATA, UTL::DATABUFF_DOUBLE_DATA, UTL::DATABUFF_INT_64_DATA, UTL::DATABUFF_INT_32_DATA, UTL::DATABUFF_INT_16_DATA, UTL::DATABUFF_INT_8_DATA, UTL::DATABUFF_UNSIGNED_64_DATA, UTL::DATABUFF_UNSIGNED_32_DATA, UTL::DATABUFF_UNSIGNED_16_DATA, UTL::DATABUFF_UNSIGNED_8_DATA};
std::string const NamedBufferSupp::invalidBufNameErrMsg("BufName shall not be empty or UTL_VOID");

void NamedBufferSupp::readBuffer(char *dest, char const *src, unsigned long long sizeDest, unsigned long long sizeSrc, int failValue)
{
  memcpy(dest, src, sizeSrc);
  if (sizeDest > sizeSrc) {
    dest += sizeSrc;
    memset(dest, failValue, sizeDest - sizeSrc);
  }
#ifdef DEBUG_DATABUFF_RW
  dest -= sizeSrc;
  if (memcmp(dest, src, sizeSrc))
  std::cout << "dest = " << dest << " src = " << src
            << " sizeDest = " << sizeDest << " sizeSrc = " << sizeSrc << std::endl;
#endif
}

bool NamedBufferSupp::isValidBufName(const UTL::StringS &BufName)
{
  return (BufName.Length() && BufName != UTL::UTL_VOID);
}

void NamedBufferSupp::prependFuncNameErrMsg(const std::string &funcName, std::string &errMsg)
{
  errMsg.insert(0, "DATABUFF."+funcName+"(): ");
}

//------------------------------------------------------------------------------------------
NamedBufferSupp &NamedBufferSupp::get() 
{
  static NamedBufferSupp *self(new NamedBufferSupp);
  return *self;
}

NamedBufferSupp::NamedBufferSupp()
{
  getPinId(utl_PinSRec::NullPinSRec());
}

NamedBufferSupp::~NamedBufferSupp()
{
}

void NamedBufferSupp::clearPinMaps()
{
  RuntimeManager::get().clearPinMaps();
  NamedBufferSuppRoot &root(NamedBufferSuppRoot::get());
  Mutex::Lock lockit(root._mu);
  _pinSRecIdTable.clear();
  _contextPinMappers.clear();
  getPinId(utl_PinSRec::NullPinSRec());
}

PinId const &NamedBufferSupp::getPinId(utl_PinSRec const &psrec)
{
  NamedBufferSuppRoot &root(NamedBufferSuppRoot::get());
  Mutex::Lock lockit(root._mu);

  PinId const *pinId(_findPinId(psrec));
  if (pinId)
    return *pinId;

  // pinId was not found
  pinId = RuntimeManager::get().createPinId(psrec.GetPinName(), psrec.GetResource(), psrec.GetSite());
  PinIdMap::iterator itr(_pinSRecIdTable.emplace(psrec, pinId).first);
  //std::cout <<"getPinId("<<psrec.GetPinName()<<","<<psrec.GetResource()<<","<<psrec.GetSite()<<")\n"<<RuntimeManager::get()<<"\n"<<(*this)<<std::endl;
  return *(itr->second);
}

PinId const *NamedBufferSupp::findPinId(utl_PinSRec const &psrec)
{
  NamedBufferSuppRoot &root(NamedBufferSuppRoot::get());
  Mutex::Lock lockit(root._mu);
  return _findPinId(psrec);
}

PinId const *NamedBufferSupp::_findPinId(utl_PinSRec const &psrec) const
{ // this is running inside a lock
  PinIdMap::const_iterator itr(_pinSRecIdTable.find(psrec));
  if (itr != _pinSRecIdTable.end())
    return itr->second;

  for (auto itr(_contextPinMappers.begin()), etr(_contextPinMappers.end()); itr != etr; ++itr) { 
    PinId const *id((*itr)->findPin(psrec)); // If context maps exist, look at them.
    if (id != 0) return id;
  }
  return 0;
}

//------------------------------------------------------------------------------------------
bool NamedBufferSupp::LessPinSRec::operator()(utl_PinSRec const &lhs, utl_PinSRec const &rhs) const
{
  if (lhs.GetResource() <  rhs.GetResource()) return true;
  if (lhs.GetResource() != rhs.GetResource()) return false;
  if (lhs.GetPgid() <  rhs.GetPgid()) return true;
  if (lhs.GetPgid() != rhs.GetPgid()) return false;
  return lhs.GetSite() < rhs.GetSite();
}

//------------------------------------------------------------------------------------------
PinMapContext::PinMapContext()
{ // Intentionally left blank.
}

PinMapContext::~PinMapContext() 
{
  deRegisterMap();
}

void PinMapContext::addMapping(utl_PinSRec const &usrPin, utl_PinSRec const &mapPin)
{
  _contextMap[mapPin] = &NamedBufferSupp::get().getPinId(usrPin);
}

void PinMapContext::registerMap()
{
  NamedBufferSuppRoot &root(NamedBufferSuppRoot::get());
  NamedBufferSupp &mgr(NamedBufferSupp::get());
  Mutex::Lock lockit(root._mu);
  mgr._contextPinMappers.push_back(this);
}

void PinMapContext::deRegisterMap()
{
  NamedBufferSuppRoot &root(NamedBufferSuppRoot::get());
  NamedBufferSupp &mgr(NamedBufferSupp::get());
  Mutex::Lock lockit(root._mu);

  auto itr = mgr._contextPinMappers.begin();
  for(; itr != mgr._contextPinMappers.end(); itr++)
  {
    if(*itr == this)
        break;
    
  }
  mgr._contextPinMappers.erase(itr);
}

PinId const *PinMapContext::findPin(utl_PinSRec const &psrec) const
{
  auto const &itr(_contextMap.find(psrec));
  return itr != _contextMap.end() ? itr->second : 0;
}

//------------------------------------------------------------------------------------------
namespace LTXC {
  namespace NamedBuffer { 
std::ostream &operator<<(std::ostream &stm, NamedBufferSupp::PinIdMap const &self)
{
  stm << "["<< self.size() << "],";
  for (auto const &psrecId : self) {
    utl_PinSRec const &psrec(psrecId.first);
    PinId const *const pinId(psrecId.second);
    stm << "\n   [utl_PinSRec (" << &psrec << "){name," << psrec.GetPinName() << ", res," << psrec.GetResource() << ", SITE_" << psrec.GetSite() << "}]=(" << pinId << ')' << *pinId << ',';
  }
  return stm << "\n}";
}

std::ostream &operator<<(std::ostream &stm, NamedBufferSupp::PinMapContext const &self)
{
  return stm << "  PinMapContext { contextMap"<< self._contextMap << "\n}";
}

std::ostream &operator<<(std::ostream &stm, NamedBufferSupp const &self)
{
  stm << "NamedBufferSupp {";
  stm << "\n pinSRecIdTable"<< self._pinSRecIdTable;
  stm << ",\n contextPinMappers["<< self._contextPinMappers.size() << "],";
  for (auto const &cxt : self._contextPinMappers)
    stm << ',' << *cxt;
  return stm << "\n}";
}
  }
}
