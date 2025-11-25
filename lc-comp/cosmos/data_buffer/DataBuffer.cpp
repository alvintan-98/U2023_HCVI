/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "cosmlib/exception/Exceptions.h"
#include "data_buffer/BufferManager.h" // includes DataBuffer.h
#include <cstring>

//#define DEBUG_DATABUFFER

using LTXC::DataBuffer;
using LTXC::NamedBuffer::RuntimeManager;
using DataType     = DataBuffer::DataType;
using PinId        = DataBuffer::PinId;
using BufferHandle = DataBuffer::BufferHandle;
using BufferExec   = DataBuffer::BufferExec;
using TestGroup    = RuntimeManager::TestGroup;
using DataLink     = RuntimeManager::DataLink;

namespace {
  char const dataTypeName[] = "NonData\0DblData\0I64Data\0I32Data\0I16Data\0I08Data\0U64Data\0U32Data\0U16Data\0U08Data";
  int const dataTypeNameIdx[] {0      , 8      , 8*2    , 8*3    , 8*4    , 8*5    , 8*6    , 8*7    , 8*8    , 8*9};

  // defaults
  DataType const DATATYPE_DEF(DataType::NonData);
  unsigned int const SLICESIZE_DEF(0);
  unsigned int const SLICEID_DEF(0);
  unsigned int const NUMSLICES_DEF(1);
  bool const ISDATACOMPLETE_DEF(false);
  bool const ISWRITABLE_DEF(true);

  class PinIdNull : public DataBuffer::PinId {
  public: // warning: utlId & siteId defaults must match utl_PinSRec::NullPinSRec()
    PinIdNull() : DataBuffer::PinId(""/*name*/, 0/*uId*/, -1/*utlId*/, 0/*siteId*/) {}
  };
}

//----------------------------------------------------------------------
//  DataBuffer remote API interface.
//----------------------------------------------------------------------

// Get access to the interface for the current thread
DataBuffer &DataBuffer::get()
{
  static DataBuffer *self(new DataBuffer()); // compiler assures threadsafe one time allocation
  return *self;
}

//----------------------------------------------------------------------
// Pin information supporting mapping back to UTL PinML
//----------------------------------------------------------------------

// Returns static-const nullPinId
PinId const &PinId::getNullId()
{
  static PinId const *pinIdNull(new PinIdNull()); // compiler assures threadsafe one time allocation
  return *pinIdNull;
}

// PinId does not own cstring pointed to by _pinName. name (owned by RuntimeManager) assumed always valid
PinId::PinId(char const *name, unsigned int uniqueId, int utlId, int siteId) :
  _pinName(name), _uniqueId(uniqueId), _utlId(utlId), _siteId(siteId)
{
#ifdef DEBUG_DATABUFFER
  std::cout << "ctor " << *this << std::endl;
#endif
}

// no need for check agaisnt self, 4 primitive type assignments are fast.
// PinId does not own cstring pointed to by _pinName, thus simple assignment of _pinName is ok
PinId::PinId(PinId const &pinId) :
  _pinName(pinId._pinName), _uniqueId(pinId._uniqueId), _utlId(pinId._utlId), _siteId(pinId._siteId)
{
#ifdef DEBUG_DATABUFFER
  std::cout << "copy ctor " << *this << std::endl;
#endif
}

PinId &PinId::operator=(PinId const &pinId)
{
  if (this == &pinId)
  return *this;

  _pinName  = pinId._pinName; // PinId does not own cstring pointed to by _pinName, thus simple assignment
  _uniqueId = pinId._uniqueId;
  _utlId    = pinId._utlId;
  _siteId   = pinId._siteId;
  return *this;
}

PinId::~PinId()
{
}

bool PinId::isNull() const
{
  return getNullId() == *this;
}

namespace LTXC {
bool operator==(PinId const &lhs, PinId const &rhs)
{
  if (&lhs == &rhs)
    return true;
  return (!std::strcmp(lhs.getPinName(), rhs.getPinName()) &&
          lhs.getUniqueId() == rhs.getUniqueId() &&
          lhs.getUtlId()    == rhs.getUtlId() &&
          lhs.getSiteId()   == rhs.getSiteId());
}

bool operator!=(PinId const &lhs, PinId const &rhs)
{
  return !(lhs == rhs);
}

bool operator< (PinId const &lhs, PinId const &rhs)
{
  return lhs.getUniqueId() < rhs.getUniqueId();
}
}

//----------------------------------------------------------------------
// Owns buffer data access in a given thread.
//----------------------------------------------------------------------
BufferHandle::BufferHandle(BufferHandle const &handle) :
  _sliceId(handle._sliceId), _isWritable(handle._isWritable),
  _internals(handle._internals)
{
  static_cast<DataLink*>(_internals)->incRefCount();
}

BufferHandle &BufferHandle::operator=(BufferHandle const &handle)
{
  if (this == &handle)
    return *this;

  _sliceId = handle._sliceId;
  _isWritable = handle._isWritable;
  if (_internals)
    static_cast<DataLink*>(_internals)->destroy();
  _internals = handle._internals; // sharing! (incr ref count)
  static_cast<DataLink*>(_internals)->incRefCount();
  return *this;
}

BufferHandle::BufferHandle(void *ptr, bool wEnable) :
  _sliceId(SLICEID_DEF), _isWritable(wEnable),
  _internals(ptr)
{
  static_cast<DataLink*>(_internals)->incRefCount();
}

void *BufferHandle::getInternals() const
{
  return _internals;
}

// When buffer handle goes away, Buffer is no longer locked to thread.
BufferHandle::~BufferHandle()
{
  if (_internals)
    static_cast<DataLink*>(_internals)->destroy();
}

char const *BufferHandle::getBufferName() const
{
  return static_cast<DataLink const *>(_internals)->getParent().getName().c_str();
}

char const *BufferHandle::getAttribute(char const *const token) const
{
  return static_cast<DataLink const *>(_internals)->getParent().getAttribute(token).c_str();
}

bool BufferHandle::isNull() const
{
  return !_internals;
}

bool BufferHandle::isValid() const // = !isNull()
{
  return !isNull();
}

DataType BufferHandle::getDataType() const
{
  return static_cast<DataLink const *>(_internals)->getDataType();
}

char const *BufferHandle::getDataTypeName() const
{
  return RuntimeManager::NamedBuffer::getDataTypeName(getDataType());
}

PinId const &BufferHandle::getPinId() const
{
  return static_cast<DataLink const *>(_internals)->getPinId();
}

// Requested array size
unsigned long long BufferHandle::getArraySize() const
{
  return getSliceSize() * getNumSlices();
}

// Actual/allocated array size in bytes.
unsigned long long BufferHandle::getSliceSize() const
{
  return static_cast<DataLink const *>(_internals)->getSliceSize();
}

unsigned int BufferHandle::getNumSlices() const
{
  return static_cast<DataLink const *>(_internals)->getNumSlices();
}

std::size_t BufferHandle::getDataTypeBytes() const
{
  return static_cast<DataLink const *>(_internals)->getDataTypeBytes();
}

bool BufferHandle::isDataComplete() const
{
  return static_cast<DataLink const *>(_internals)->isComplete();
}

// Indexing methods work on readonly and writable buffers.
void BufferHandle::setSliceId(unsigned int sliceId)
{
  unsigned int numSlices(getNumSlices());
  if (!numSlices)
    return; // silent noop

  if (sliceId >= numSlices) {
    COSMOS_USER_THROW(Cosmos::ValidationError, "BufferHandle::setSliceId(): Invalid sliceId", "sliceId "+std::to_string(sliceId)+" should be between "+std::to_string(SLICEID_DEF)+" and (getNumSlices()-1) "+std::to_string(--numSlices));
  }
  _sliceId = sliceId;
}

void BufferHandle::setPinId(PinId const &pinId)
{
  if (pinId == getPinId())
    return;

  RuntimeManager::NamedBuffer &parent(static_cast<DataLink *>(_internals)->getParent());
  if (_internals)
    static_cast<DataLink *>(_internals)->destroy();
  _internals = parent.getDataLink(RuntimeManager::get().getCurrentThreadGroupId(), pinId);
  static_cast<DataLink *>(_internals)->incRefCount();
}

// Waits for all attached writers to complete.
unsigned long long BufferHandle::waitForCompletion(double secondsTimeOut, bool isPerSlice) const
{
  DataLink const *const dataLink(static_cast<DataLink const *>(_internals));
  Cosmos::ulong64 const expectedBytes(((isPerSlice) ? _sliceId+1 : 0) * dataLink->getSliceSize() * dataLink->getDataTypeBytes());
  // expectedBytes=0 means wait for IsComplete flag, regardless of expectedBytes
  unsigned long long availBytes(dataLink->waitFor(expectedBytes, secondsTimeOut));
  unsigned dtypeBytes(dataLink->getDataTypeBytes()); // Re get the data size after the wait, it may have been updated.
  return (!dtypeBytes) ? 0 : availBytes/dtypeBytes;
}

// Waits for all attached writers to complete.
unsigned long long BufferHandle::waitForAvailable(unsigned long long numSamples, double secondsTimeOut, bool isPerSlice) const
{
  DataLink const *const dataLink(static_cast<DataLink const *>(_internals));
  if (isPerSlice) {
    unsigned long long const sliceSize(dataLink->getSliceSize());
    if (numSamples > sliceSize)
      numSamples = sliceSize;
    numSamples += _sliceId * sliceSize;
  }
  else {
    unsigned long long const arraySize(getArraySize());
    if (numSamples > arraySize)
      numSamples = arraySize;
  }
  Cosmos::ulong64 const expectedBytes(numSamples * dataLink->getDataTypeBytes());
  unsigned long long availBytes(dataLink->waitFor(expectedBytes, secondsTimeOut));
  unsigned dtypeBytes(dataLink->getDataTypeBytes()); // Re get the data size after the wait, it may have been updated.
  return (!dtypeBytes) ? 0 : availBytes/dtypeBytes;
}

template<typename T>
T *BufferHandle::getArray() const
{
  DataLink const *const dataLink(static_cast<DataLink const *>(_internals));
  return static_cast<T *>(dataLink->accessData()) + dataLink->getSliceSize() * _sliceId;
}

template<typename T>
T *BufferHandle::getArray()
{
  if (!_isWritable) {
    COSMOS_USER_THROW(Cosmos::ValidationError, "BufferHandle::getArray(): BufferHandle is not writable", "getArray() returning a writable array requires a writable BufferHandle returned by getDataBuffer(buffName) or getDataBuffer(buffName, pinId, true)");
  }
  DataLink const *const dataLink(static_cast<DataLink const *>(_internals));
  return static_cast<T *>(dataLink->accessData()) + dataLink->getSliceSize() * _sliceId;
}

double             const *BufferHandle::getConstDblArray() const { return getArray<double const>(); }
long long          const *BufferHandle::getConstI64Array() const { return getArray<long long const>(); }
int                const *BufferHandle::getConstI32Array() const { return getArray<int const>(); }
short              const *BufferHandle::getConstI16Array() const { return getArray<short const>(); }
char               const *BufferHandle::getConstI8Array() const  { return getArray<char const>(); }
unsigned long long const *BufferHandle::getConstU64Array() const { return getArray<unsigned long long const>(); }
unsigned int       const *BufferHandle::getConstU32Array() const { return getArray<unsigned int const>(); }
unsigned short     const *BufferHandle::getConstU16Array() const { return getArray<unsigned short const>(); }
unsigned char      const *BufferHandle::getConstU8Array()  const { return getArray<unsigned char const>(); }
double             *BufferHandle::getDblArray() { return getArray<double>(); }
long long          *BufferHandle::getI64Array() { return getArray<long long>(); }
int                *BufferHandle::getI32Array() { return getArray<int>(); }
short              *BufferHandle::getI16Array() { return getArray<short>(); }
char               *BufferHandle::getI8Array()  { return getArray<char>(); }
unsigned long long *BufferHandle::getU64Array() { return getArray<unsigned long long>(); }
unsigned int       *BufferHandle::getU32Array() { return getArray<unsigned int>(); }
unsigned short     *BufferHandle::getU16Array() { return getArray<unsigned short>(); }
unsigned char      *BufferHandle::getU8Array()  { return getArray<unsigned char>(); }

void BufferHandle::setArraySize(unsigned int sliceSize, unsigned int numSlices)
{
  setPinId(getPinId()); // assigns _internals if needed
  static_cast<DataLink *>(_internals)->resize(RuntimeManager::get().getCurrentThreadGroupId(), numSlices, sliceSize);
}

// Set data complete when done
void BufferHandle::setDataComplete(bool isComplete)
{
  if (isComplete) {
    DataLink *const dataLink(static_cast<DataLink *>(_internals));
    unsigned int const slices(_sliceId + 1);
    dataLink->setAvailBytes(slices * dataLink->getSliceSize() * dataLink->getDataTypeBytes(), slices == dataLink->getNumSlices());
  }
}

BufferExec::BufferExec(char const *name):
  _name(name), _wakeupByteSize(0)
{
  RuntimeManager::get().registerExecObject(*this);
}

BufferExec::~BufferExec()
{
  RuntimeManager::get().deleteExecObject(*this);
}

DataBuffer::DataBuffer()
{
}

DataBuffer::~DataBuffer()
{
}

BufferHandle DataBuffer::getDataBuffer(char const *buffName, DataType dataType)
{
  RuntimeManager::NamedBuffer &buf(RuntimeManager::get().createBuffer(buffName, dataType));
  DataLink *link(buf.getDataLink(RuntimeManager::get().getCurrentThreadGroupId(), PinId::getNullId()));
  return RuntimeManager::BufferStuffer(link, ISWRITABLE_DEF);
}

BufferHandle DataBuffer::getDataBuffer(char const *buffName, PinId const &pinId, bool isWritable, DataType dataType)
{
  RuntimeManager::NamedBuffer &buf(RuntimeManager::get().createBuffer(buffName, dataType));
  DataLink *link(buf.getDataLink(RuntimeManager::get().getCurrentThreadGroupId(), pinId));
  return RuntimeManager::BufferStuffer(link, isWritable);
}

void DataBuffer::assignExec(char const *buffName, char const *execName)
{
  RuntimeManager::get().assignExec(buffName, execName, false);
}

void DataBuffer::assignPerPinExec(char const *buffName, char const *execName)
{
  RuntimeManager::get().assignExec(buffName, execName, false);
}

// Informs buffer that data can be released
void DataBuffer::releaseStorage(char const *buffName, bool forceDelete)
{
  RuntimeManager::get().createBuffer(buffName).clearData(false, forceDelete);
}

void DataBuffer::reEnableExecution(char const *buffName)
{
  RuntimeManager::get().createBuffer(buffName).reEnableExecution();
}

void DataBuffer::displayStatus(bool isDetail)
{
  RuntimeManager::get().displayStatus(std::cout, isDetail);
}

namespace LTXC {
std::ostream &operator<<(std::ostream &stm, DataType const &self)
{
  return stm << '{' << (dataTypeName + dataTypeNameIdx[self]) << ',' << static_cast<int>(self) << '}';
}

std::ostream &operator<<(std::ostream &stm, PinId const &self)
{
  stm << "PinId {name," << self.getPinName() << ", uid," << self.getUniqueId() << ", utlId," << self.getUtlId();
  if (!self.getSiteId())
    stm << ", NO_SITES";
  else
    stm << ", SITE_" << self.getSiteId();
  return stm << (self.isNull()  ? ",  " : ", !") << "null}";
}

std::ostream &operator<<(std::ostream &stm, BufferHandle const &self)
{
  stm << "BufferHandle {name," << self.getBufferName()
      << ", " << self.getDataType() << ',' << self.getDataTypeName()
      << (self.isNull()  ? ",  " : ", !") << "null"
      << (self.isValid() ? ",  " : ", !") << "valid"
      << ", DataLink,(" << ((!self._internals) ? 0 : static_cast<DataLink const *>(self._internals)->getRefCount()) << ',' << self._internals
      << "), " << self.getPinId()
      << ", numSlices," << self.getNumSlices() << ", sliceSize," << self.getSliceSize()
      << ", arraySize," << self.getArraySize() << ", sliceId," << self.getSliceId()
      << (self.isDataComplete()  ? ",  " : ", !") << "complete"
      << (self.isWritable()  ? ",  " : ", !") << "writable";
  if (self.isDbl()) stm << ", Dbl";
  if (self.isI64()) stm << ", I64";
  if (self.isI32()) stm << ", I32";
  if (self.isI16()) stm << ", I16";
  if (self.isI8 ()) stm << ", I08";
  if (self.isU64()) stm << ", U64";
  if (self.isU32()) stm << ", U32";
  if (self.isU16()) stm << ", U16";
  if (self.isU8 ()) stm << ", U08";
  return stm << ", dataPtr," << self.getConstDblArray() << '}';
}

std::ostream &operator<<(std::ostream &stm, BufferExec const &self)
{
  return stm << "BufferExec {name," << self.getName()<< '}';
}

std::ostream &operator<<(std::ostream &stm, DataBuffer const &self)
{
  return stm << "DataBuffer {" << RuntimeManager::get() << '}';
}
}
