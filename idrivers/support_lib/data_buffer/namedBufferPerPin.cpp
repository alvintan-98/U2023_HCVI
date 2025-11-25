/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "namedBufferPerPin.h"
#include "data_buffer/BufferManager.h"
#include "dev/UTLDatabuffSupport.h"
#include "support_lib/data_buffer/namedBufferSupport.h"
#include "target_name.h" // for BUILD_ID

//#define DEBUG_DATABUFF_RW
//#define DEBUG_DATABUFF_COMMAND

using LTXC::DataBuffer;
using LTXC::NamedBuffer::NamedBufferSupp;
using LTXC::NamedBuffer::RuntimeManager;
using DataType     = DataBuffer::DataType;
using BufferHandle = DataBuffer::BufferHandle;

namespace {
  class DynamicPluginFactory : public UTL_DRIVER_MANAGER::PluginItf {
  public:
    DynamicPluginFactory(UTL_DRIVER *driver) :
      PluginItf(driver->GetDriverName()) {
      registerDriver(driver);
    }

    ~DynamicPluginFactory() {
    }

    LTXC::Cosmos::PooledString pluginPath() { return LTXC::Cosmos::PooledString::nullStr(); }

    // disallow any copy
    DynamicPluginFactory(DynamicPluginFactory const &) = delete;
    DynamicPluginFactory &operator=(DynamicPluginFactory const &) = delete;
  };

  class NAMEDBUFFER_PR_PINM_COMMAND : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    NAMEDBUFFER_PR_PINM_COMMAND(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(property_id, description) {
      // Intentionally left blank
    }
        
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  class NAMEDBUFFER_PR_PINML_COMMAND : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    NAMEDBUFFER_PR_PINML_COMMAND(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(property_id, description) {
      // Intentionally left blank
    }
        
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  class NAMEDBUFFER_PR_PINM_DATA : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    NAMEDBUFFER_PR_PINM_DATA(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(property_id, description) {
      // Intentionally left blank
    }
        
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  class NAMEDBUFFER_PR_PINML_DATA : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    NAMEDBUFFER_PR_PINML_DATA(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
      UTL_PROPERTY_STRUCT_PINML(property_id, description) {
      // Intentionally left blank
    }
        
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
}

NAMEDBUFFER_PERPIN_DRIVER::NAMEDBUFFER_PERPIN_DRIVER(char const *const drvName, utl_HWAttr const &hwAttr) :
  UTL_DRIVER((drvName + std::string("_databuff")).c_str(), "databuff", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  new DynamicPluginFactory(this); // auto add to silo

  UTL_RESOURCE_MANAGER *rsrcMgr(UTL_RESOURCE_MANAGER::instance());
  if (rsrcMgr) {
    std::vector<int> hwTypes;
    hwAttr.StuffHWTypes(hwTypes);
    for (auto hwTypeId : hwTypes)
      if (-1 != hwTypeId)
        RegisterHardwareType(rsrcMgr->GetHardwareTypeName(hwTypeId));
  }
}

void NAMEDBUFFER_PERPIN_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &, bool &OkayToUnload) // TODO needed?
{
  OkayToUnload = false;
  // not tied to a physical board thus nothing to do here
}

void NAMEDBUFFER_PERPIN_DRIVER::ProcessEvent(UTL_DRIVER_EVENT)
{
  // Intentionally left blank
}

void NAMEDBUFFER_PERPIN_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // resources already registered in caller

  //Register properties here
  UTL_PROPERTY_DESCRIPTION const WRITE_ONLY(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE));
  RegisterProperty(new NAMEDBUFFER_PR_PINM_COMMAND (UTL_DATABUFF_PR_PINM_COMMAND,  WRITE_ONLY));
  RegisterProperty(new NAMEDBUFFER_PR_PINML_COMMAND(UTL_DATABUFF_PR_PINML_COMMAND, WRITE_ONLY));
  RegisterProperty(new NAMEDBUFFER_PR_PINM_DATA (UTL_DATABUFF_PR_PINM_DATA,  WRITE_ONLY));
  RegisterProperty(new NAMEDBUFFER_PR_PINML_DATA(UTL_DATABUFF_PR_PINML_DATA, WRITE_ONLY));
  //GetPropertyManager()->DumpProperty(std::cout, UTL_PROPERTY_DUMP_ALL, UTL_VOID);
}

void NAMEDBUFFER_PR_PINM_COMMAND::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DATABUFF_PINM_COMMAND_STRUCT const &val(static_cast<UTL_DATABUFF_PINM_COMMAND_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_DATABUFF_IS_DATA_COMPLETE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINM_COMMAND::Write UTL_DATABUFF_IS_DATA_COMPLETE_TASK" << std::endl;
#endif
    val.BoolVal = false; //need to initialize to non UTL_VOID to use iterator
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWBoolMIter boolMIter(val.BoolVal, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *boolMIter = buff.isDataComplete();
    }
    break;
  }
  case UTL_DATABUFF_WAIT_FOR_DATA_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINM_COMMAND::Write UTL_DATABUFF_WAIT_FOR_DATA_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      val.UnsignedReturn = 0;
      return;
    }

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    if (val.UnsignedReturn == UTL_VOID) {
      val.UnsignedReturn = 0;
      utl_IRWUnsignedMIter countItr(val.UnsignedReturn, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
        *countItr = buff.waitForCompletion(val.Timeout);
      }
    }
    else {
      // generic layer guarantees val.UnsignedReturn.GetSize() == pins.GetNumPins()
      utl_IRWUnsignedMIter countItr(val.UnsignedReturn, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
        *countItr = buff.waitForAvailable(*countItr, val.Timeout);
      }
    }
    break;
  }
  case UTL_DATABUFF_GET_DATA_TYPE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINM_COMMAND::Write UTL_DATABUFF_GET_DATA_TYPE_TASK" << std::endl;
#endif
    val.DataType = DATABUFF_NON_DATA; //need to initialize to non UTL_VOID to use iterator
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWEnumMIter dataTypeMIter(val.DataType, pinItr); 
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *dataTypeMIter = NamedBufferSupp::DataType2DATATYPE[buff.getDataType()];
    }
    break;
  }
  case UTL_DATABUFF_GET_DATA_SIZE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINM_COMMAND::Write UTL_DATABUFF_GET_DATA_SIZE_TASK" << std::endl;
#endif
    val.UnsignedReturn = 0; //need to initialize to non UTL_VOID to use iterator
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWUnsignedMIter countItr(val.UnsignedReturn, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *countItr = static_cast<unsigned>(buff.getArraySize());
    }
    break;
  }
  case UTL_DATABUFF_CONTAINS_PIN_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINM_COMMAND::Write UTL_DATABUFF_CONTAINS_PIN_TASK" << std::endl;
#endif
    val.BoolVal = false; //need to initialize to non UTL_VOID to use iterator
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    RuntimeManager::NamedBuffer *buff(RuntimeManager::get().findBuffer(val.BufName));
    if (!buff) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.ContainsPin(const StringS& BufName, const PinM &Pin): Cannot check pin for BufName because the buffer name does not correspond to an existing buffer.", UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
        return;
    }
    else {
      LTXC::NamedBuffer::PinIdList pinIdList(buff->availablePins());
      utl_IPinMLIter pinItr;
      utl_IRWBoolMIter boolMIter(val.BoolVal, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        *boolMIter = false;
        const DataBuffer::PinId * pinId(NamedBufferSupp::get().findPinId(*pinItr)); //get pinId corresponding to pin from user
        for (auto const & id : pinIdList) {
            if (pinId->getUniqueId() == id.getUniqueId())
              *boolMIter = true;
        }
      }
    }
    break;
  }
  default:
    break; // TODO throw error not supported
  }
}

void NAMEDBUFFER_PR_PINML_COMMAND::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DATABUFF_PINML_COMMAND_STRUCT const &val(static_cast<UTL_DATABUFF_PINML_COMMAND_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_DATABUFF_IS_DATA_COMPLETE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINML_COMMAND::Write UTL_DATABUFF_IS_DATA_COMPLETE_TASK" << std::endl;
#endif
    val.BoolVal.Resize(pins.GetNumPins(), false);
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWBoolM1DIter boolM1DIter(val.BoolVal, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *boolM1DIter = buff.isDataComplete();
    }
    break;
  }
  case UTL_DATABUFF_WAIT_FOR_DATA_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINML_COMMAND::Write UTL_DATABUFF_WAIT_FOR_DATA_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      if (val.UnsignedReturn == UTL_VOID)
        val.UnsignedReturn.Resize(pins.GetNumPins());
        val.UnsignedReturn = 0;
      return;
    }

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    if (val.UnsignedReturn == UTL_VOID) {
      val.UnsignedReturn.Resize(pins.GetNumPins());
      utl_IRWUnsignedM1DIter countItr(val.UnsignedReturn, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
        *countItr = buff.waitForCompletion(val.Timeout);
      }
    }
    else {
      // generic layer guarantees val.UnsignedReturn.GetSize() == pins.GetNumPins()
      utl_IRWUnsignedM1DIter countItr(val.UnsignedReturn, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
        *countItr = buff.waitForAvailable(*countItr, val.Timeout);
      }
    }
    break;
  }
  case UTL_DATABUFF_GET_DATA_TYPE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINML_COMMAND::Write UTL_DATABUFF_GET_DATA_TYPE_TASK" << std::endl;
#endif
    val.DataType.Resize(pins.GetNumPins(), DATABUFF_NON_DATA);
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWEnumM1DIter dataTypeM1DIter(val.DataType, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *dataTypeM1DIter = NamedBufferSupp::DataType2DATATYPE[buff.getDataType()];
    }
    break;
  }
  case UTL_DATABUFF_GET_DATA_SIZE_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINML_COMMAND::Write UTL_DATABUFF_GET_DATA_SIZE_TASK" << std::endl;
#endif
    val.UnsignedReturn.Resize(pins.GetNumPins(), 0);
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    utl_IRWUnsignedM1DIter countItr(val.UnsignedReturn, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      *countItr = buff.getArraySize();
    }
    break;
  }
  case UTL_DATABUFF_CONTAINS_PIN_TASK: {
#ifdef DEBUG_DATABUFF_COMMAND
    std::cout << "NAMEDBUFFER_PR_PINML_COMMAND::Write UTL_DATABUFF_CONTAINS_PIN_TASK" << std::endl;
#endif
    val.BoolVal.Resize(pins.GetNumPins(), false);
    if (!NamedBufferSupp::isValidBufName(val.BufName))
      break;

    RuntimeManager::NamedBuffer *buff(RuntimeManager::get().findBuffer(val.BufName));
    if (!buff) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.ContainsPin(const StringS &BufName, const PinML& Pins): Cannot check pins for BufName because the buffer name does not correspond to an existing buffer.", UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
        return;
    }
    else {
      LTXC::NamedBuffer::PinIdList pinIdList(buff->availablePins());
      utl_IPinMLIter pinItr;
      utl_IRWBoolM1DIter boolM1DIter(val.BoolVal, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        *boolM1DIter = false;
        const DataBuffer::PinId * pinId(NamedBufferSupp::get().findPinId(*pinItr)); //get pinId corresponding to pin from user
        for (auto const & id : pinIdList) {
            if (pinId->getUniqueId() == id.getUniqueId())
              *boolM1DIter = true;
        }
      }
    }
    break;
  }
  default:
    break; // TODO throw error not supported
  }
}

void NAMEDBUFFER_PR_PINM_DATA::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DATABUFF_PINM_DATA_STRUCT const &val(static_cast<UTL_DATABUFF_PINM_DATA_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_DATABUFF_WRITE_FLOAT_TASK: {
    try {
#ifdef DEBUG_DATABUFF_RW
      std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_WRITE_FLOAT_TASK" << std::endl;
#endif
      if (!NamedBufferSupp::isValidBufName(val.BufName)) {
        std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
        errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinM &Pin, const FloatM1D &Data): ");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
        return;
      }
      if (val.FloatWData == UTL_VOID)
        return; //TODO error with extended validation
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter dataItr(val.FloatWData, pinItr);
      unsigned const datSize(val.FloatWData.GetSize(1));
      NamedBufferSupp &buffMgr(NamedBufferSupp::get());
      DataBuffer &dataBuff(DataBuffer::get());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::DblData)); // get writable buff per pin
        buff.setArraySize(datSize);
        std::memcpy(buff.getDblArray(), dataItr, datSize * buff.getDataTypeBytes());
        buff.setDataComplete(true);
      }
    }
    catch (LTXC::Cosmos::BaseException &exc) {
      exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const PinM &Pin, const FloatS1D &Data): ", false);
      throw exc;
    }
    break;
  }
  case UTL_DATABUFF_WRITE_INT_TASK: {
    try {
#ifdef DEBUG_DATABUFF_RW
      std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_WRITE_INT_TASK" << std::endl;
#endif
      if (!NamedBufferSupp::isValidBufName(val.BufName)) {
        std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
        errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinM &Pin, const IntM1D &Data): ");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
        return;
      }
      if (val.IntWData == UTL_VOID)
        return; //TODO error with extended validation
      utl_IPinMLIter pinItr;
      utl_IRIntM1DIter dataItr(val.IntWData, pinItr);
      unsigned int const datSize(val.IntWData.GetSize(1));
      NamedBufferSupp &buffMgr(NamedBufferSupp::get());
      DataBuffer &dataBuff(DataBuffer::get());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::I32Data)); // get writable buff per pin
        buff.setArraySize(datSize * sizeof(int) / buff.getDataTypeBytes());
        std::memcpy(buff.getI32Array(), dataItr, buff.getArraySize() * buff.getDataTypeBytes());
        buff.setDataComplete(true);
      }
    }
    catch (LTXC::Cosmos::BaseException &exc) {
      exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const PinM &Pin, const IntS1D &Data): ", false);
      throw exc;
    }
    break;
  }
  case UTL_DATABUFF_WRITE_UNSIGNED_TASK: {
#ifdef DEBUG_DATABUFF_RW
      std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_WRITE_UNSIGNED_TASK" << std::endl;
#endif
    try {
      if (!NamedBufferSupp::isValidBufName(val.BufName)) {
        std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
        errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinM &Pin, const UnsignedM1D &Data): ");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
        return;
      }
      if (val.UnsignedWData == UTL_VOID)
        return; //TODO error with extended validation
      utl_IPinMLIter pinItr;
      utl_IRUnsignedM1DIter dataItr(val.UnsignedWData, pinItr);
      unsigned int const datSize(val.UnsignedWData.GetSize(1));
      NamedBufferSupp &buffMgr(NamedBufferSupp::get());
      DataBuffer &dataBuff(DataBuffer::get());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::U32Data)); // get writable buff per pin
        buff.setArraySize(datSize * sizeof(unsigned int) / buff.getDataTypeBytes());
        std::memcpy(buff.getU32Array(), dataItr, buff.getArraySize() * buff.getDataTypeBytes());
        buff.setDataComplete(true);
      }
    }
    catch (LTXC::Cosmos::BaseException &exc) {
      exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const PinM &Pin, const UnsignedS1D &Data): ", false);
      throw exc;
    }
    break;
  }
  case UTL_DATABUFF_READ_FLOAT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_READ_FLOAT_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinM &Pin, FloatM1D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    utl_IPinMLIter pinItr;
    unsigned usrBufSize(val.FloatRData.GetSize(1));
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      if (usrBufSize < datSize) { //only change user size if it is too small
        val.FloatRData.Resize(datSize, UTL_FAIL_VALUE);
        usrBufSize = datSize;
      }
      buff.setSliceId(0);
      if (datSize || usrBufSize) { //if both user data and buf data is empty, do nothing
        double *usrPtr, *usrStopPtr;
        FloatS1DRef tmpRef = val.FloatRData[pinItr->GetSite()];
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        std::memcpy(usrPtr, buff.getConstDblArray(), datSize*buff.getDataTypeBytes());
        for (usrPtr += datSize; usrPtr < usrStopPtr; ++usrPtr)
          *usrPtr = UTL_FAIL_VALUE;
      }
    }
    break;
  }
  case UTL_DATABUFF_READ_INT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_READ_INT_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinM &Pin, IntM1D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      unsigned long long usrBufSize32(0); //to resize IntRData which is I32
      switch (buff.getDataType()) {
      case DataType::I64Data:
        usrBufSize32 = datSize * 2;       break;
      case DataType::I32Data:
        usrBufSize32 = datSize    ;       break;
      case DataType::I16Data:
        usrBufSize32 = (datSize + 1) / 2; break;
      case DataType::I8Data:
        usrBufSize32 = (datSize + 3) / 4; break;
      default: {
        std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type IntM1D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with signed integer type");
        NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), *GetDriver()->GetPropertyManager()->GetCurrentPins(), UTL::NO_SITES, "BufName", val.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
        return;
      }
      }
      unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
      unsigned long long const usrBufSizeByte(val.IntRData.GetSize(1) * sizeof(int));
      if (usrBufSizeByte || datSizeByte) { //if both user data and buf data is empty, do nothing
        if (usrBufSizeByte < datSizeByte) //only change user size if it is too small
          val.IntRData.Resize(usrBufSize32, 0xFFFFFFFF);
        buff.setSliceId(0);
        int *usrPtr, *usrStopPtr;
        IntS1DRef tmpRef = val.IntRData[pinItr->GetSite()];
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
      }
    }
    break;
  }
  case UTL_DATABUFF_READ_UNSIGNED_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINM_DATA::Write UTL_DATABUFF_READ_UNSIGNED_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinM &Pin, UnsignedM1D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      unsigned long long usrBufSize32(0); //to resize UnsignedRData which is I32
      switch (buff.getDataType()) {
      case DataType::U64Data:
        usrBufSize32 = datSize * 2;       break;
      case DataType::U32Data:
        usrBufSize32 = datSize    ;       break;
      case DataType::U16Data:
        usrBufSize32 = (datSize + 1) / 2; break;
      case DataType::U8Data:
        usrBufSize32 = (datSize + 3) / 4; break;
      default: {
        std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type UnsignedM1D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with signed integer type");
        NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
        return;
      }
      }
      unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
      unsigned long long const usrBufSizeByte(val.UnsignedRData.GetSize(1) * sizeof(unsigned int));
      if (usrBufSizeByte || datSizeByte) { //if both user data and buf data is empty, do nothing
        if (usrBufSizeByte < datSizeByte) //only change user size if it is too small
          val.UnsignedRData.Resize(usrBufSize32, 0xFFFFFFFF);
        buff.setSliceId(0);
        unsigned int *usrPtr, *usrStopPtr;
        UnsignedS1DRef tmpRef = val.UnsignedRData[pinItr->GetSite()];
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
      }
    }
    break;
  }
  default:
    break; // should never reach here
  }
}

void NAMEDBUFFER_PR_PINML_DATA::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DATABUFF_PINML_DATA_STRUCT const &val(static_cast<UTL_DATABUFF_PINML_DATA_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_DATABUFF_WRITE_FLOAT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    int const prec(std::cout.precision());
    std::cout.precision(3);
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_WRITE_FLOAT_TASK "<< val.FloatWData << std::endl;
    utl_IRFloatM2DIter dataItr(val.FloatWData, pinItr); // Not working see SPR 184272 
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const FloatM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    utl_IPinMLIter pinItr;
    unsigned const datSize(val.FloatWData.GetSize(1));
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::DblData)); // get writable buff per pin
      buff.setArraySize(datSize);
      double *usrPtr, *usrStopPtr;
      FloatS2D tmpRef = val.FloatWData[pinItr->GetSite()];
      tmpRef.GetPointers(usrPtr, usrStopPtr);
#ifdef DEBUG_DATABUFF_RW
      double *bPtr, *srPtr, *srStopPtr;
      std::cout << pinItr->GetPinIndex() << 'S'<<pinItr->GetSite()<< ", usize,"<<val.FloatWData.GetSize(1)<< ", bsize,"<<buff.getArraySize()
                << ", dataItr," << dataItr<<','<<*dataItr
                <<", FloatS2D,"<<usrPtr<<','<<usrStopPtr << ',';
#endif
      usrPtr+=pinItr->GetPinIndex()*datSize;
      std::memcpy(buff.getDblArray(), usrPtr, datSize * buff.getDataTypeBytes());
      buff.setDataComplete(true);
#ifdef DEBUG_DATABUFF_RW
      for (unsigned int idx(0); idx < datSize; ++idx, ++usrPtr)
        std::cout <<','<<*usrPtr;
      FloatS1D tmpRefa = val.FloatWData[pinItr->GetSite()][pinItr->GetPinIndex()]; //do not use. makes a copy
      tmpRefa.GetPointers(srPtr, srStopPtr);
      std::cout <<", FloatS1D,"<<srPtr<<','<<srStopPtr;
      for (unsigned int idx(0); idx < datSize; ++idx, ++srPtr)
        std::cout <<','<<*srPtr;
      std::cout <<", buff";
      bPtr = buff.getDblArray();
      for (unsigned int idx(0); idx < datSize; ++idx, ++bPtr)
        std::cout <<','<<*bPtr;
      std::cout<<std::endl;
#endif
    }
#ifdef DEBUG_DATABUFF_RW
    std::cout.precision(prec); 
#endif
    break;
  }
  case UTL_DATABUFF_WRITE_INT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_WRITE_INT_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const IntM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    try {
      if (val.IntWData == UTL_VOID)
        return; //TODO error with extended validation
      utl_IPinMLIter pinItr;
      unsigned int const datSize(val.IntWData.GetSize(1));
      NamedBufferSupp &buffMgr(NamedBufferSupp::get());
      DataBuffer &dataBuff(DataBuffer::get());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::I32Data)); // get writable buff per pin
        buff.setArraySize(datSize * sizeof(int) / buff.getDataTypeBytes());
        int *usrPtr, *usrStopPtr;
        IntS2D tmpRef = val.IntWData[pinItr->GetSite()];
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        usrPtr+=pinItr->GetPinIndex()*datSize;
        std::memcpy(buff.getI32Array(), usrPtr, datSize*sizeof(int));
        buff.setDataComplete(true);
      }
    }
    catch (LTXC::Cosmos::BaseException &exc) {
      exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const PinM &Pin, const IntS1D &Data): ", false);
      throw exc;
    }
    break;
  }
  case UTL_DATABUFF_WRITE_UNSIGNED_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_WRITE_UNSIGNED_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Write(const StringS &BufName, const PinML &Pins, const UnsignedM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    try {
      if (val.UnsignedWData == UTL_VOID)
        return; //TODO error with extended validation
      utl_IPinMLIter pinItr;
      unsigned int const datSize(val.UnsignedWData.GetSize(1));
      NamedBufferSupp &buffMgr(NamedBufferSupp::get());
      DataBuffer &dataBuff(DataBuffer::get());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr), true, DataType::U32Data)); // get writable buff per pin
        buff.setArraySize(datSize * sizeof(unsigned int) / buff.getDataTypeBytes());
        unsigned int *usrPtr, *usrStopPtr;
        UnsignedS2D tmpRef = val.UnsignedWData[pinItr->GetSite()];
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        usrPtr+=pinItr->GetPinIndex()*datSize;
        std::memcpy(buff.getU32Array(), usrPtr, datSize*sizeof(unsigned int));
        buff.setDataComplete(true);
      }
    }
    catch (LTXC::Cosmos::BaseException &exc) {
      exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const PinM &Pin, const UnsignedS1D &Data): ", false);
      throw exc;
    }
    break;
  }
  case UTL_DATABUFF_READ_FLOAT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    int const prec(std::cout.precision());
    std::cout.precision(3);
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_READ_FLOAT_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinML &Pins, FloatM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    if (val.FloatRData == UTL_VOID || val.FloatRData.GetSize(2) < pins.GetNumPins())
      val.FloatRData.ResizeDimension(2, pins.GetNumPins());
    utl_IPinMLIter pinItr;
    unsigned const usrBufSize(val.FloatRData.GetSize(1));
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      if (usrBufSize < datSize) //only change user size if it is too small
        val.FloatRData.ResizeDimension(1, datSize, UTL_FAIL_VALUE);
#ifdef DEBUG_DATABUFF_RW
      std::cout << pinItr->GetPinIndex() << 'S'<<pinItr->GetSite()<< ", usizeo,"<<usrBufSize<< ", usizen,"<<val.FloatRData.GetSize(1)<< ", bsize,"<<buff.getArraySize();
#endif
      buff.setSliceId(0);
      if (datSize || usrBufSize) { //if both user data and buf data is empty, do nothing
        double *usrPtr, *usrStopPtr;
        //FloatS2DRef tmpRef = val.FloatRData[pinItr->GetSite()];
        //tmpRef.GetPointers(usrPtr, usrStopPtr);
        //usrPtr += pinItr->GetPinIndex() * val.FloatRData.GetSize(1);
        //usrStopPtr = usrPtr + val.FloatRData.GetSize(1);
        //TODO which is faster
        FloatS1DRef tmpRef = val.FloatRData[pinItr->GetSite()][pinItr->GetPinIndex()]; //does not make copy
        tmpRef.GetPointers(usrPtr, usrStopPtr);

        std::memcpy(usrPtr, buff.getConstDblArray(), datSize*buff.getDataTypeBytes());
        for (usrPtr += datSize; usrPtr < usrStopPtr; ++usrPtr)
          *usrPtr = UTL_FAIL_VALUE;
#ifdef DEBUG_DATABUFF_RW
        double const *bPtr;
        std::cout <<", FloatS1DRef,"<<usrPtr<<','<<usrStopPtr;
        for (unsigned int idx(0); idx < datSize; ++idx, ++usrPtr)
            if (*usrPtr == UTL_FAIL_VALUE)
                std::cout <<",UFV";
            else
                std::cout <<','<<*usrPtr;
        std::cout <<", buff";
        bPtr = buff.getConstDblArray();
        for (unsigned int idx(0); idx < datSize; ++idx, ++bPtr)
            std::cout <<','<<*bPtr;
#endif
       }
#ifdef DEBUG_DATABUFF_RW
       std::cout<<", "<<buff<<std::endl;
#endif
    }
#ifdef DEBUG_DATABUFF_RW
    std::cout.precision(prec);
#endif
    break;
  }
  case UTL_DATABUFF_READ_INT_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_READ_INT_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinML &Pins, IntM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    if (val.IntRData == UTL_VOID || val.IntRData.GetSize(2) < pins.GetNumPins())
      val.IntRData.ResizeDimension(2, pins.GetNumPins());
    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      unsigned long long usrBufSize32(0); //to resize IntRData which is I32
      switch (buff.getDataType()) {
      case DataType::I64Data:
          usrBufSize32 = datSize * 2;       break;
      case DataType::I32Data:
          usrBufSize32 = datSize    ;       break;
      case DataType::I16Data:
          usrBufSize32 = (datSize + 1) / 2; break;
      case DataType::I8Data:
          usrBufSize32 = (datSize + 3) / 4; break;
      default: {
          std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type IntM2D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with signed integer type");
          NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
          return;
      }
      }
      unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
      unsigned long long const usrBufSizeByte(val.IntRData.GetSize(1) * sizeof(int));
      if (usrBufSizeByte || datSizeByte) { //if both user data and buf data is empty, do nothing
        if (usrBufSizeByte < datSizeByte) //only change user size if it is too small
          val.IntRData.ResizeDimension(1, usrBufSize32, 0xFFFFFFFF);
        buff.setSliceId(0);
        int *usrPtr, *usrStopPtr;
        IntS1DRef tmpRef = val.IntRData[pinItr->GetSite()][pinItr->GetPinIndex()]; //does not make copy
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
      }
    }
    break;
  }
  case UTL_DATABUFF_READ_UNSIGNED_TASK: {
#ifdef DEBUG_DATABUFF_RW
    std::cout << "NAMEDBUFFER_PR_PINML_DATA::Write UTL_DATABUFF_READ_UNSIGNED_TASK" << std::endl;
#endif
    if (!NamedBufferSupp::isValidBufName(val.BufName)) {
      std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
      errMsg.insert(0, "DATABUFF.Read(const StringS &BufName, const PinML &Pins, UnsignedM2D &Data): ");
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, __FILE__, __LINE__);
      return;
    }
    if (val.UnsignedRData == UTL_VOID || val.UnsignedRData.GetSize(2) < pins.GetNumPins())
      val.UnsignedRData.ResizeDimension(2, pins.GetNumPins());
    utl_IPinMLIter pinItr;
    NamedBufferSupp &buffMgr(NamedBufferSupp::get());
    DataBuffer &dataBuff(DataBuffer::get());
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      BufferHandle buff(dataBuff.getDataBuffer(val.BufName, buffMgr.getPinId(*pinItr)));
      unsigned long long const datSize(buff.getArraySize());
      unsigned long long usrBufSize32(0); //to resize UnsignedRData which is U32
      switch (buff.getDataType()) {
      case DataType::U64Data:
          usrBufSize32 = datSize * 2;       break;
      case DataType::U32Data:
          usrBufSize32 = datSize    ;       break;
      case DataType::U16Data:
          usrBufSize32 = (datSize + 1) / 2; break;
      case DataType::U8Data:
          usrBufSize32 = (datSize + 3) / 4; break;
      default: {
          std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type UnsignedM2D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with signed integer type");
          NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", val.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
          return;
      }
      }
      unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
      unsigned long long const usrBufSizeByte(val.UnsignedRData.GetSize(1) * sizeof(unsigned));
      if (usrBufSizeByte || datSizeByte) { //if both user data and buf data is empty, do nothing
        if (usrBufSizeByte < datSizeByte) //only change user size if it is too small
          val.UnsignedRData.ResizeDimension(1, usrBufSize32, 0xFFFFFFFF);
        buff.setSliceId(0);
        unsigned int *usrPtr, *usrStopPtr;
        UnsignedS1DRef tmpRef = val.UnsignedRData[pinItr->GetSite()][pinItr->GetPinIndex()]; //does not make copy
        tmpRef.GetPointers(usrPtr, usrStopPtr);
        NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
      }
    }
    break;
  }
  default:
    break; // should never reach here
  }
}
