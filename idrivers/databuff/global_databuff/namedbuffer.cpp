/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include <set>
#include "namedbuffer.h"
#include "cosmlib/time/CpuTickTime.h"
#include "data_buffer/BufferManager.h" //for access to data buffer API interface
#include "dev/UTLDatabuffSupport.h"
#include "support_lib/data_buffer/namedBufferSupport.h"
#include "target_name.h" // for BUILD_ID

//#define DEBUG_DATABUFF_RW

using LTXC::Cosmos::NameToken;
using LTXC::DataBuffer;
using LTXC::NamedBuffer::NamedBufferSupp;
using LTXC::NamedBuffer::RuntimeManager;
using DataType     = DataBuffer::DataType;
using PinId        = DataBuffer::PinId;
using BufferHandle = DataBuffer::BufferHandle;

namespace {
    UTL_DRIVER *driverInstance = NULL;
    UTL_PROPERTY_MANAGER *propMgr(NULL); // TODO needed?

    char const DRIVER_NAME[] = "global_databuff";
    // properties
    class NAMEDBUFFER_PR_COMMAND : public UTL_PROPERTY_STRUCT
    {
    public:
        NAMEDBUFFER_PR_COMMAND(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT(property_id, description)
        {/* Intentionally left blank */ }
        
        void Write(const UTL_GENERIC_STRUCT &value);
    };

    class NAMEDBUFFER_PR_GLOBAL_DATA : public UTL_PROPERTY_STRUCT
    {
    public:
        NAMEDBUFFER_PR_GLOBAL_DATA(UTL_DATABUFF_PR property_id, UTL_PROPERTY_DESCRIPTION description) :
        UTL_PROPERTY_STRUCT(property_id, description)
        {/* Intentionally left blank */ }
        
        void Write(const UTL_GENERIC_STRUCT &value);
    };

} //namespace

// function name must be get_<unique_driver_name>_driver_instance
extern "C" UTL_DRIVER *get_global_databuff_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new NAMEDBUFFER_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
  }
  return driverInstance;
}

NAMEDBUFFER_DRIVER::NAMEDBUFFER_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "databuff", BUILD_ID, UTL_DRIVER_TYPE_GLOBAL_PHYSICAL)
{
}

void NAMEDBUFFER_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
    OkayToUnload = false;
}

void NAMEDBUFFER_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
    switch (event)
    {
    case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
        RuntimeManager::get().clearPinMaps();
        break;
    case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
        RuntimeManager::get().clearForStartOfTest(); //clean out last run info
        break;
    default:
        break;
    }
}

void NAMEDBUFFER_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
    // Register properties here
    UTL_PROPERTY_DESCRIPTION const dmode(static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE));
    RegisterProperty(new NAMEDBUFFER_PR_COMMAND(UTL_DATABUFF_PR_COMMAND, dmode));
    RegisterProperty(new NAMEDBUFFER_PR_GLOBAL_DATA(UTL_DATABUFF_PR_GLOBAL_DATA, dmode));
    //GetPropertyManager()->DumpProperty(std::cout, UTL_PROPERTY_DUMP_ALL, UTL_VOID);
}

void NAMEDBUFFER_PR_COMMAND::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DATABUFF_COMMAND_STRUCT const &commandStruct(static_cast<UTL_DATABUFF_COMMAND_STRUCT const &>(value));
    switch (commandStruct.Task) {
    case UTL_DATABUFF_CREATE_COMMAND_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
            NamedBufferSupp::prependFuncNameErrMsg("Create", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", commandStruct.BufName, __FILE__, __LINE__);
            return;
        }
        RuntimeManager::get().createBuffer(commandStruct.BufName, NamedBufferSupp::DATATYPE2DataType[commandStruct.DataType]);
        break;
    }
    case UTL_DATABUFF_DELETE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            //do nothing
        }
        else {
            RuntimeManager::get().deleteBuffer(commandStruct.BufName);
        }
        break;
    }
    case UTL_DATABUFF_IS_IN_CONTEXT_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            commandStruct.BoolVal = false;
        }
        else {
            RuntimeManager::NamedBuffer &myBuff(RuntimeManager::get().createBuffer(commandStruct.BufName));
            bool isInContext(myBuff.hasActiveData());
            commandStruct.BoolVal = isInContext;
        }
        break;
    }
    case UTL_DATABUFF_RELEASE_STORAGE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            //do nothing
        }
        else {
            DataBuffer::get().releaseStorage(commandStruct.BufName, true);
        }
        break;
    }
    case UTL_DATABUFF_REENABLE_EXECUTION_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            //do nothing
        }
        else {
            DataBuffer::get().reEnableExecution(commandStruct.BufName);
        }
        break;
    }
    case UTL_DATABUFF_GET_NAMES_TASK: {
        LTXC::NamedBuffer::StringList nameList(RuntimeManager::get().getBufferNames(commandStruct.BoolVal));
        commandStruct.NameList.Resize(nameList.size());
        int idx(0);
        for (auto itr(nameList.begin()); itr != nameList.end(); ++itr, ++idx) {
            commandStruct.NameList[idx] = itr->c_str();
        }
        break;
    }
    case UTL_DATABUFF_SET_ATTRIBUTE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
            NamedBufferSupp::prependFuncNameErrMsg("SetAttribute", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", commandStruct.BufName, __FILE__, __LINE__);
            return;
        }
        RuntimeManager::NamedBuffer &myBuff(RuntimeManager::get().createBuffer(commandStruct.BufName));
        myBuff.setAttribute(NameToken(commandStruct.String1), std::string(commandStruct.String2));
        break;
    }
    case UTL_DATABUFF_GET_ATTRIBUTE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
            NamedBufferSupp::prependFuncNameErrMsg("GetAttribute", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", commandStruct.BufName, __FILE__, __LINE__);
            return;
        }
        RuntimeManager::NamedBuffer &myBuff(RuntimeManager::get().createBuffer(commandStruct.BufName));
        commandStruct.StringReturn = myBuff.queryAttribute(NameToken(commandStruct.String1)).c_str();
        break;
    }
    case UTL_DATABUFF_ASSIGN_EXEC_OBJECT_TASK: {
        switch(commandStruct.ExecMode) {
        case DATABUFF_GLOBAL: {
            DataBuffer::get().assignExec(commandStruct.BufName, commandStruct.String1);
            break;
        }
        case DATABUFF_PER_PIN: {
            DataBuffer::get().assignPerPinExec(commandStruct.BufName, commandStruct.String1);
            break;
        }
        default: {
            break;
        }
        #if 0
        case DATABUFF_PER_SLICE: { //TODO when slices and multipin supported
            DataBuffer::get().assignPerSliceExec(commandStruct.BufName, commandStruct.String1);
            break;
        }
        case DATABUFF_PER_PIN_AND_SLICE: {
          break;
        }
        #endif
        }
    }
    case UTL_DATABUFF_GET_ASSIGNED_EXEC_OBJECT_TASK: {
        //TODO not implemented yet at /vobs/objects/data_buffer level
        break;
    }
    case UTL_DATABUFF_IS_DATA_COMPLETE_TASK: { //global data access
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            commandStruct.BoolVal = false;
        }
        else {
            BufferHandle buff(DataBuffer::get().getDataBuffer(commandStruct.BufName));
            commandStruct.BoolVal = buff.isDataComplete();
        }
        break;
    }
    case UTL_DATABUFF_WAIT_FOR_DATA_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            commandStruct.UnsignedReturn = 0;
        }
        else {
            BufferHandle buff(DataBuffer::get().getDataBuffer(commandStruct.BufName));
            if (commandStruct.UnsignedReturn == UTL_VOID) { // UnsignedReturn is the size to wait for
                commandStruct.UnsignedReturn = UnsignedS(buff.waitForCompletion(commandStruct.Timeout));
            }
            else {
                commandStruct.UnsignedReturn = UnsignedS(buff.waitForAvailable(commandStruct.UnsignedReturn, commandStruct.Timeout));
            }
        }
        break;
    }
    case UTL_DATABUFF_GET_DATA_TYPE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            commandStruct.DataType = DATABUFF_NON_DATA;
        }
        else {
            BufferHandle buff(DataBuffer::get().getDataBuffer(commandStruct.BufName));
            commandStruct.DataType = NamedBufferSupp::DataType2DATATYPE[buff.getDataType()];
        }
        break;
    }
    case UTL_DATABUFF_GET_DATA_SIZE_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            commandStruct.UnsignedReturn = 0;
        }
        else {
            BufferHandle buff(DataBuffer::get().getDataBuffer(commandStruct.BufName));
            commandStruct.UnsignedReturn = static_cast<unsigned>(buff.getArraySize());
        }
        break;
    }
    case UTL_DATABUFF_GET_PINS_TASK: {
        if (!NamedBufferSupp::isValidBufName(commandStruct.BufName)) {
            LTXC::NamedBuffer::StringList nameList(RuntimeManager::get().getPinNames());
            commandStruct.NameList.Resize(nameList.size());
            int idx(0);
            for (auto itr(nameList.begin()); itr != nameList.end(); ++itr, ++idx) {
                commandStruct.NameList[idx] = itr->c_str();
            }
        }
        else {
            RuntimeManager::NamedBuffer *buff(RuntimeManager::get().findBuffer(commandStruct.BufName));
            if (!buff) {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DATABUFF.GetPins(const StringS &BufName): Cannot get pin names for BufName because the buffer name does not correspond to an existing buffer.", UTL::UTL_VOID, UTL::NO_SITES, "BufName", commandStruct.BufName, __FILE__, __LINE__);
                return;
            }
            else {
                LTXC::NamedBuffer::PinIdList pinIdList(buff->availablePins());
                std::set<std::string> uniqueNames;
                for (auto pItr(pinIdList.begin()), eItr(pinIdList.end()); pItr != eItr; ++pItr) {
                    uniqueNames.insert(pItr->getPinName());
                }
                commandStruct.NameList.Resize(uniqueNames.size());
                int idx(-1);
                for (auto str(uniqueNames.begin()), etr(uniqueNames.end()); str != etr; ++str) {
                    commandStruct.NameList[++idx] = str->c_str();
                }
            }
        }
        break;
    }
    default:
        break;
    }
}

void NAMEDBUFFER_PR_GLOBAL_DATA::Write(const UTL_GENERIC_STRUCT &value)
{
    UTL_DATABUFF_GLOBAL_DATA_STRUCT const &globalDataStruct(static_cast<UTL_DATABUFF_GLOBAL_DATA_STRUCT const &>(value));
    if (!NamedBufferSupp::isValidBufName(globalDataStruct.BufName)) { //handle invalid BufName for all cases before doing anything else
        std::string errMsg(NamedBufferSupp::invalidBufNameErrMsg);
        if (globalDataStruct.Task == UTL_DATABUFF_WRITE_FLOAT_TASK || globalDataStruct.Task == UTL_DATABUFF_WRITE_INT_TASK || globalDataStruct.Task == UTL_DATABUFF_WRITE_UNSIGNED_TASK)
            NamedBufferSupp::prependFuncNameErrMsg("Write", errMsg);
        else if (globalDataStruct.Task == UTL_DATABUFF_READ_FLOAT_TASK || globalDataStruct.Task == UTL_DATABUFF_READ_INT_TASK || globalDataStruct.Task == UTL_DATABUFF_READ_UNSIGNED_TASK)
            NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
        else {
            //should never be here or a new task was added
        }
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", globalDataStruct.BufName, __FILE__, __LINE__);
        return;
    }
    switch (globalDataStruct.Task) {
    case UTL_DATABUFF_WRITE_FLOAT_TASK: {
        try {
            if (globalDataStruct.FloatWData == UTL_VOID)
                return; //TODO error with extended validation
            BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName, DataBuffer::PinId::getNullId(), true, DataType::DblData)); //get writable buff
            int datSize(globalDataStruct.FloatWData.GetSize());
            buff.setArraySize(datSize);
            double const *wmPtr, *wmStopPtr;
            globalDataStruct.FloatWData.GetPointers(wmPtr, wmStopPtr);
            std::memcpy(buff.getDblArray(), wmPtr, (wmStopPtr-wmPtr) * buff.getDataTypeBytes());
            buff.setDataComplete(true);
        }
        catch (LTXC::Cosmos::BaseException &exc) {
	    exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const FloatS1D &Data): ", false);
            throw exc;
        }
        break;
    }
    case UTL_DATABUFF_WRITE_INT_TASK: {
        try {
            if (globalDataStruct.IntWData == UTL_VOID)
                return; //TODO error with extended validation
            BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName, DataBuffer::PinId::getNullId(), true, DataType::I32Data)); //get writable buff
            int datSize(globalDataStruct.IntWData.GetSize());
            buff.setArraySize(datSize * sizeof(int) / buff.getDataTypeBytes());
            int const *wmPtr, *wmStopPtr;
            globalDataStruct.IntWData.GetPointers(wmPtr, wmStopPtr);
            char const *wPtr(reinterpret_cast<char const *>(wmPtr)), *wStopPtr(reinterpret_cast<char const *>(wmStopPtr));
            std::memcpy(buff.getI32Array(), wPtr, wStopPtr-wPtr); //wStopPtr-wPtr is in bytes
            buff.setDataComplete(true);
        }
        catch (LTXC::Cosmos::BaseException &exc) {
	    exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const IntS1D &Data): ", false);
            throw exc;
        }
        break;
    }
    case UTL_DATABUFF_WRITE_UNSIGNED_TASK: {
        try {
            if (globalDataStruct.UnsignedWData == UTL_VOID)
                return; //TODO error with extended validation
            BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName, DataBuffer::PinId::getNullId(), true, DataType::U32Data)); //get writable buff
            int datSize(globalDataStruct.UnsignedWData.GetSize());
            buff.setArraySize(datSize * sizeof(unsigned int) / buff.getDataTypeBytes());
            unsigned int const *wmPtr, *wmStopPtr;
            globalDataStruct.UnsignedWData.GetPointers(wmPtr, wmStopPtr);
            char const *wPtr(reinterpret_cast<char const *>(wmPtr)), *wStopPtr(reinterpret_cast<char const *>(wmStopPtr));
            std::memcpy(buff.getU32Array(), wPtr, wStopPtr-wPtr); //wStopPtr-wPtr is in bytes
            buff.setDataComplete(true);
        }
        catch (LTXC::Cosmos::BaseException &exc) {
	    exc.prependDetail("void DATABUFF.Write(const StringS &BufName, const UnsignedS1D &Data): ", false);
            throw exc;
        }
        break;
    }
    case UTL_DATABUFF_READ_FLOAT_TASK: {
        BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName));
        if (!buff.isDbl()) {
            std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type FloatS1D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with double type");
            NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", globalDataStruct.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
            return;
        }
        unsigned long long datSize(buff.getArraySize());
        unsigned int usrBufSize(globalDataStruct.FloatRData.GetSize());
#ifdef DEBUG_DATABUFF_RW
        std::cout << "UTL_DATABUFF_READ_FLOAT_TASK: datSize = " << datSize << " , usrBufSize = " << usrBufSize << std::endl;
#endif
        if (usrBufSize < datSize) //only change user size if it is too small
            globalDataStruct.FloatRData.Resize(datSize);
        buff.setSliceId(0);
        if (datSize || usrBufSize) { //if either user data or buf data is empty, do nothing
            double const *datPtr(buff.getConstDblArray());
            double *usrPtr, *usrStopPtr;
            globalDataStruct.FloatRData.GetPointers(usrPtr, usrStopPtr);
            size_t numBytes(datSize*buff.getDataTypeBytes());
#ifdef DEBUG_DATABUFF_RW
            std::cout << "datPtr = " << datPtr << std::endl;
            std::cout << "usrPtr = " << usrPtr << " usrStopPtr = " << usrStopPtr << std::endl;
            std::cout << "numBytes = " << numBytes << std::endl;
#endif
            std::memcpy(usrPtr, datPtr, numBytes);
            usrPtr+=datSize;
#ifdef DEBUG_DATABUFF_RW
            std::cout << "usrPtr = " << usrPtr << " usrStopPtr = " << usrStopPtr << std::endl;
            std::cout << "*usrPtr = " << *usrPtr << std::endl;
#endif
            for (; usrPtr < usrStopPtr; ++usrPtr) {
                *usrPtr = UTL_FAIL_VALUE;
            }
#ifdef DEBUG_DATABUFF_RW
            std::cout << "User FloatRData = "<< globalDataStruct.FloatRData<< std::endl;
#endif
        }
        break;
    }
    case UTL_DATABUFF_READ_INT_TASK: {
        BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName));
        unsigned long long const datSize(buff.getArraySize()); // in terms of buffer DataType
        unsigned long long usrBufSize32(0); // to resize IntRData which is I32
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
            std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type IntS1D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with signed integer type");
            NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", globalDataStruct.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
            return;
        }
        }
        unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
        unsigned long long const usrBufSizeByte(globalDataStruct.IntRData.GetSize() * sizeof(int));
        if (usrBufSizeByte || datSizeByte) {
            if (usrBufSizeByte < datSizeByte)
                globalDataStruct.IntRData.Resize(usrBufSize32); // IntRData is I32
            buff.setSliceId(0);
            int *usrPtr, *usrStopPtr;
            globalDataStruct.IntRData.GetPointers(usrPtr, usrStopPtr);
            NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
        }
        break;
    }
    case UTL_DATABUFF_READ_UNSIGNED_TASK: {
        BufferHandle buff(DataBuffer::get().getDataBuffer(globalDataStruct.BufName));
        unsigned long long const datSize(buff.getArraySize()); // in terms of buffer DataType
        unsigned long long usrBufSize32(0); // to resize UnsignedRData which is U32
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
            std::string errMsg("DataType of DataBuffer BufName is not compatible with Data of type UnsignedS1D.  Call another version of DATABUFF.Read() or call DATABUFF.Create() or DATABUFF.Write() with unsigned integer type");
            NamedBufferSupp::prependFuncNameErrMsg("Read", errMsg);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg.c_str(), UTL::UTL_VOID, UTL::NO_SITES, "BufName", globalDataStruct.BufName, "DataType", DatabuffDataTypeS(NamedBufferSupp::DataType2DATATYPE[buff.getDataType()]), __FILE__, __LINE__);
            return;
        }
        }
        unsigned long long const datSizeByte(datSize * buff.getDataTypeBytes());
        unsigned long long const usrBufSizeByte(globalDataStruct.UnsignedRData.GetSize() * sizeof(unsigned int));
        if (usrBufSizeByte || datSizeByte) {
            if (usrBufSizeByte < datSizeByte)
                globalDataStruct.UnsignedRData.Resize(usrBufSize32); // UnsignedRData is U32
            buff.setSliceId(0);
            unsigned int *usrPtr, *usrStopPtr;
            globalDataStruct.UnsignedRData.GetPointers(usrPtr, usrStopPtr);
            NamedBufferSupp::readBuffer(reinterpret_cast<char *>(usrPtr), buff.getConstI8Array(), usrBufSizeByte, datSizeByte); // getConstI*Array() returns the same ptr address
        }
        break;
    }
    default: {
        break;
    }
    }
}
