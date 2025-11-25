/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include <algorithm> //for transform
#include "cap/worker/driver/CapFactory.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cosmlib/array/ArrayDefinitions.h"
#include "data_buffer/BufferManager.h"
#include "data_buffer/MemoryPool.h"
#include "testerbus/capconnect/TesterBusCap.h"

using namespace LTXC;
using LTXC::DataBuffer;
using LTXC::NamedBuffer::MemoryPool;
using LTXC::NamedBuffer::RuntimeManager;
using DataType     = DataBuffer::DataType;
using PinId        = DataBuffer::PinId;
using BufferHandle = DataBuffer::BufferHandle;
using BufferStuffer = RuntimeManager::BufferStuffer;

namespace {
    class BuffMgrCmds : Cosmos::CapDriver {
    public:
        class Factory : public Cosmos::CapFactory {
            void doInit(Cosmos::CapContext&) {/*Intentionally left blank*/}
            void doReset(Cosmos::CapContext&) {/*Intentionally left blank*/}
            const Cosmos::CapImpl::DriverDesc &getDescription() const;

        public:
            Factory();
            ~Factory() {/*Intentionally left blank*/}
            Factory(const Factory&) = delete;            // No copies
            Factory &operator=(const Factory&) = delete; // No assignment

            BuffMgrCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
        };
    private:
        BuffMgrCmds();
        ~BuffMgrCmds() {/*Intentionally left blank*/}; //Only deleted by base-class definition

        //CAP Interfaces
        void getBufNames(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&);

        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void doDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        void doMemPoolDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void doMemPoolDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        BuffMgrCmds(const BuffMgrCmds&) = delete; // No copies
        BuffMgrCmds &operator=(const BuffMgrCmds&) = delete; // No assignment.
         
    };

    class NamedBuffCmds : Cosmos::CapDriver {
    public:
        class Factory : public Cosmos::CapFactory {
            void doInit(Cosmos::CapContext&) {/*Intentionally left blank*/}
            void doReset(Cosmos::CapContext&) {/*Intentionally left blank*/}
            const Cosmos::CapImpl::DriverDesc &getDescription() const;

        public:
            Factory();
            ~Factory() {/*Intentionally left blank*/}
            Factory(const Factory&) = delete;            // No copies
            Factory &operator=(const Factory&) = delete; // No assignment

            NamedBuffCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
        };
    private:
        RuntimeManager::NamedBuffer *_buff;
        std::string selectString;
        DataType dataType; //only used on creation of a NamedBuffer
        int _uidKey;

        NamedBuffCmds(RuntimeManager::NamedBuffer *);
        ~NamedBuffCmds() {/*Intentionally left blank*/}; //Only deleted by base-class definition

        //CAP Interfaces
        void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate);
        void getUid(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getUsageId(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getDataType(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void getDataType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void setDataType(const Cosmos::Token&, int val, Cosmos::CapContext&, bool);
        void setDataType(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool);
        void createBuffer(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &cxt, bool);

        void getDataPids (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
        void getDataPid (const Cosmos::Token&, int&, Cosmos::CapContext&);
        void setDataPid (const Cosmos::Token&, int, Cosmos::CapContext&, bool validate);
        void selectPinName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool validate);
        const Cosmos::CapRoute::Node *getDataLinkArea(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

        void getAttributeKeys (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
        void getAttributeKey(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void setAttributeKey(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate);
        void getAttributeValue(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void setAttributeValue(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate);

        void getExecs (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void doDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        NamedBuffCmds(const NamedBuffCmds&) = delete; // No copies
        NamedBuffCmds &operator=(const NamedBuffCmds&) = delete; // No assignment.
         
    };

    class DataLinkCmds : Cosmos::CapDriver {
    public:
        class Factory : public Cosmos::CapFactory {
            void doInit(Cosmos::CapContext&) {/*Intentionally left blank*/}
            void doReset(Cosmos::CapContext&) {/*Intentionally left blank*/}
            const Cosmos::CapImpl::DriverDesc &getDescription() const;

        public:
            Factory();
            ~Factory() {/*Intentionally left blank*/}
            Factory(const Factory&) = delete;            // No copies
            Factory &operator=(const Factory&) = delete; // No assignment

            DataLinkCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
            static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, RuntimeManager::DataLink *);
            //static const PinId &getPinId(Cosmos::CapContext&);
        };
    private:
        std::string bufName; //cannot store BufferHandle or BufferStuffer because this would block the RuntimeManager from deleting the buffer
        PinId pinId;

        DataLinkCmds(RuntimeManager::DataLink *);
        ~DataLinkCmds() {/*Intentionally left blank*/}; //Only deleted by base-class definition

        //CAP Interfaces
        void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void getUid(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getTestGroup(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getUsageId(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getDataType(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void getDataTypeName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void getNumSlices(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void getSliceSize(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void isDataComplete(const Cosmos::Token&, bool &val, Cosmos::CapContext&);
        void getReferenceCount(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void getOData (const Cosmos::Token&, Cosmos::ArrayOfOctet&, int,int, Cosmos::CapContext&);
        void getIData (const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
        void getDData (const Cosmos::Token&, Cosmos::ArrayOfDouble&, int,int, Cosmos::CapContext&);
        void getLLData (const Cosmos::Token&, Cosmos::ArrayOfLongLong&, int,int, Cosmos::CapContext&);
        void setOData (const Cosmos::Token&, const Cosmos::ConstArrayOfOctet&, int, int, Cosmos::CapContext&, bool);
        void setIData (const Cosmos::Token&, const Cosmos::ConstArrayOfInt&, int, int, Cosmos::CapContext&, bool);
        void setDData (const Cosmos::Token&, const Cosmos::ConstArrayOfDouble&, int, int, Cosmos::CapContext&, bool);
        void setLLData (const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong&, int, int, Cosmos::CapContext&, bool);
        void getAvailSize(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void getArraySize(const Cosmos::Token&, long long &val, Cosmos::CapContext&);
        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void doDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        //const Cosmos::CapRoute::Node *getPinId(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
        DataLinkCmds(const DataLinkCmds&) = delete; // No copies
        DataLinkCmds &operator=(const DataLinkCmds&) = delete; // No assignment.
         
    };
    class PinIdCmds : Cosmos::CapDriver {
    public:
        class Factory : public Cosmos::CapFactory {
            void doInit(Cosmos::CapContext&) {/*Intentionally left blank*/}
            void doReset(Cosmos::CapContext&) {/*Intentionally left blank*/}
            const Cosmos::CapImpl::DriverDesc &getDescription() const;

        public:
            Factory();
            ~Factory() {/*Intentionally left blank*/}
            Factory(const Factory&) = delete;            // No copies
            Factory &operator=(const Factory&) = delete; // No assignment

            PinIdCmds *driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*);
            static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, const DataBuffer::PinId &pid);
            static const PinId *find(Cosmos::CapContext&);
        };
    private:
        const DataBuffer::PinId *_pinId;
        std::string _pinName;
        unsigned int _uid;
        int _site;
        PinIdCmds(const DataBuffer::PinId &id = PinId::getNullId());
        ~PinIdCmds() {/*Intentionally left blank*/}; //Only deleted by base-class definition

        //CAP Interfaces
        void setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool);
        void getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&);
        void getNames(const Cosmos::Token&, Cosmos::ArrayOfString&, int, int, Cosmos::CapContext&);
        void setUid(const Cosmos::Token&, int val, Cosmos::CapContext&, bool);
        void getUid(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void getUids(const Cosmos::Token&, Cosmos::ArrayOfInt&, int, int, Cosmos::CapContext&);
        void getSiteIds(const Cosmos::Token&, Cosmos::ArrayOfInt&, int, int, Cosmos::CapContext&);
        void getUtlId(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void setSiteId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool);
        void getSiteId(const Cosmos::Token&, int &val, Cosmos::CapContext&);
        void isValidPinId(const Cosmos::Token&, bool &val, Cosmos::CapContext&);
        void doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &, bool);
        void doDisplay(Cosmos::Token const &, std::string &, Cosmos::CapContext &);

        PinIdCmds(const PinIdCmds&) = delete; // No copies
        PinIdCmds &operator=(const PinIdCmds&) = delete; // No assignment.
         
    };

    //-------------------------------------------------------------------------------------------------
    // Loadtime Instantiation area:  All items here must be able to instantiate with dependency order.
    const Cosmos::Token _databuffMgrCapPath("UTL.Databuff");
    const Cosmos::Token _namedbuffCapPath("UTL.Databuff.NamedBuffer");
    const Cosmos::Token _dataLinkCapPath("UTL.Databuff.NamedBuffer.DataLink");
    const Cosmos::Token _pinIdCapPath("UTL.Databuff.PinId");

    Cosmos::CapImpl::DriverDesc _databuffMgrCapDescription("Databuff: Provides access to NamedBuffer RuntimeManager area");
    Cosmos::CapImpl::DriverDesc _namedbuffCapDescription("Databuff: Provides access to NamedBuffer area");
    Cosmos::CapImpl::DriverDesc _dataLinkCapDescription("Databuff: Provides access to DataLink");
    Cosmos::CapImpl::DriverDesc _pinIdCapDescription("Databuff: Provides access to PinId area");

    Cosmos::CapImpl::CallbackToken tAllBuffers("AllBuffers", "All Known Unison NamedBuffers");
    Cosmos::CapImpl::CallbackToken tActiveBuffers("ActiveBuffers", "Currently Active Unison NamedBuffers");
    Cosmos::CapImpl::CallbackToken tDisplay("Display", "Display internal debug information");
    Cosmos::CapImpl::CallbackToken tName("Name", "Object Name");
    Cosmos::CapImpl::CallbackToken tUid("Uid", "Object Unique ID");
    Cosmos::CapImpl::CallbackToken tUsageId("UsageId", "Object Usage ID");
    Cosmos::CapImpl::CallbackToken tDataType("DataType", "NamedBuffer Data Type");
    Cosmos::CapImpl::CallbackToken tCreate("Create", "Create NamedBuffer if it does not exist. DataType must be set prior to calling create. Also, a valid pinId must be set using one of the following methods. 1) getIarray with PinId.Uid, setI PinId.Uid 2) getSarray with PinId.Name for valid pin names, setS PinId.Name, getIarray PinId.SiteId for valid sites, setI PinId.SiteId. Note that when both SiteId=0 and PinName="" this refers to a global buffer");
    Cosmos::CapImpl::CallbackToken tAttributeKey("AttributeKey", "NamedBuffer Attribute key, getSArray returns keys");
    Cosmos::CapImpl::CallbackToken tAttributeValue("AttributeValue", "NamedBuffer value of Attribute[key]");
    Cosmos::CapImpl::CallbackToken tPerPinExecs("PerPinExecs", "NamedBuffer PerPinExecs");
    Cosmos::CapImpl::CallbackToken tPerSliceExecs("PerSliceExecs", "NamedBuffer PerSliceExecs");
    Cosmos::CapImpl::CallbackToken tMultiPinExecs("MultiPinExecs", "NamedBuffer MultiPinExecs");
    Cosmos::CapImpl::CallbackToken tPinId("PinId", "PinId Information");
    Cosmos::CapImpl::CallbackToken tDataLink("DataLink", "DataLink[uidKey], getIArray returns uidKeys. Do not create new CapArea::Pointers except for rootArea set to UTL.Databuff and dataLinkCap from this getArea");
    Cosmos::CapImpl::CallbackToken tData("Data", "Data");
    Cosmos::CapImpl::CallbackToken tAvailSize("AvailableSize", "Number of elements available");
    Cosmos::CapImpl::CallbackToken tArraySize("ArraySize", "Number of elements requested");
    Cosmos::CapImpl::CallbackToken tUtlId("UtlId", "PinId UtlId");
    Cosmos::CapImpl::CallbackToken tSiteId("SiteId", "PinId SiteId");
    Cosmos::CapImpl::CallbackToken tValid("Valid", "Get whether currently selected pinId is valid");
    Cosmos::CapImpl::CallbackToken tTestGroup("TestGroup", "TestGroup Id");
    Cosmos::CapImpl::CallbackToken tNumSlices("NumSlices", "Number of slices");
    Cosmos::CapImpl::CallbackToken tSliceSize("SliceSize", "Actual/allocated array size in bytes");
    Cosmos::CapImpl::CallbackToken tDataComplete("DataComplete", "Get whether data is complete");
    Cosmos::CapImpl::CallbackToken tReferenceCount("ReferenceCount", "Get reference count");
    Cosmos::CapImpl::CallbackToken tMemPoolDisplay("MemPool.Display", "Display memory pool usage");

    // After all tokens / paths are defined, trigger the Factories.
    BuffMgrCmds::Factory _databuffMgrCapFac; // Instantiate when library loads.
    NamedBuffCmds::Factory    _namedbuffCapFac; // Instantiate when library loads.
    DataLinkCmds::Factory _dataLinkCapFac; // Instantiate when library loads.
    PinIdCmds::Factory _pinIdCapFac; // Instantiate when library loads.
}

BuffMgrCmds::Factory::Factory():
    CapFactory(_databuffMgrCapPath.str())
{
    if (this != &_databuffMgrCapFac)
        COSMOS_THROW(Cosmos::RuntimeError, "Databuff::CapFactory() only supports singleton existence.", "Multiple existence requested");
    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback<BuffMgrCmds, BuffMgrCmds::Factory>(tDisplay, this, &BuffMgrCmds::doDisplay, &BuffMgrCmds::doDisplay));
    add(new Cosmos::CapDriverSCallback<BuffMgrCmds, BuffMgrCmds::Factory>(tAllBuffers, this, 0, 0, 0, &BuffMgrCmds::getBufNames));
    add(new Cosmos::CapDriverSCallback<BuffMgrCmds, BuffMgrCmds::Factory>(tActiveBuffers, this, 0, 0, 0, &BuffMgrCmds::getBufNames));
    add(new Cosmos::CapDriverSCallback<BuffMgrCmds, BuffMgrCmds::Factory>(tMemPoolDisplay, this, &BuffMgrCmds::doMemPoolDisplay, &BuffMgrCmds::doMemPoolDisplay));
}

const Cosmos::CapImpl::DriverDesc &BuffMgrCmds::Factory::getDescription() const
{
    return _databuffMgrCapDescription;
}

BuffMgrCmds *BuffMgrCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
    BuffMgrCmds *dvr(static_cast<BuffMgrCmds*>(cxt.getDriver(this)));
    if (!dvr) cxt.setDriver(this, dvr = new BuffMgrCmds());
        return dvr;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
BuffMgrCmds::BuffMgrCmds():
	CapDriver(_databuffMgrCapFac)
{
}

void BuffMgrCmds::getBufNames(const Cosmos::Token& tkn, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
    RuntimeManager& rMgr(RuntimeManager::get());
    std::vector<std::string> bufNames(rMgr.getBufferNames(tkn==tAllBuffers));
    unsigned int numBufNames(bufNames.size());
    arr.resize(numBufNames);
    for (unsigned int idx(0); idx < numBufNames; ++idx) {
        arr[idx] = bufNames[idx];
    }
}

void BuffMgrCmds::doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &cxt, bool)
{
    Core::TesterBusCap::getDisplayStream(cxt) << RuntimeManager::get() << std::endl; // cout is default, but can capture to a file
}

void BuffMgrCmds::doDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
    std::ostringstream stm;
    stm << RuntimeManager::get();
    val = stm.str();
}

void BuffMgrCmds::doMemPoolDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &cxt, bool)
{
    std::ostream &stm(Core::TesterBusCap::getDisplayStream(cxt)); // cout is default, but can capture to a file
    MemoryPool::get().display(stm);
    stm << std::endl;
}

void BuffMgrCmds::doMemPoolDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
    std::ostringstream stm;
    MemoryPool::get().display(stm);
    val = stm.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------

NamedBuffCmds::Factory::Factory():
    CapFactory(_namedbuffCapPath.str())
{
    if (this != &_namedbuffCapFac)
        COSMOS_THROW(Cosmos::RuntimeError, "Namedbuff::CapFactory() only supports singleton existence.", "Multiple existence requested");
    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tName, this, &NamedBuffCmds::setName, &NamedBuffCmds::getName));
    add(new Cosmos::CapDriverLLCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tUid, this, 0, &NamedBuffCmds::getUid));
    add(new Cosmos::CapDriverLLCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tUsageId, this, 0, &NamedBuffCmds::getUsageId));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tAttributeKey, this, &NamedBuffCmds::setAttributeKey, &NamedBuffCmds::getAttributeKey, 0, &NamedBuffCmds::getAttributeKeys));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tAttributeValue, this, &NamedBuffCmds::setAttributeValue, &NamedBuffCmds::getAttributeValue));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tPerPinExecs, this, 0, 0, 0, &NamedBuffCmds::getExecs));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tPerSliceExecs, this, 0, 0, 0, &NamedBuffCmds::getExecs));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tMultiPinExecs, this, 0, 0, 0, &NamedBuffCmds::getExecs));
    //add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tPinName, this, &NamedBuffCmds::selectPinName, &NamedBuffCmds::getPinName, 0, &NamedBuffCmds::getPinNames));
    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tCreate, this, &NamedBuffCmds::createBuffer, 0, 0, 0));

    Cosmos::CapDriverAnyCallback<NamedBuffCmds,NamedBuffCmds::Factory> *dataTypeCb;
    add(dataTypeCb = new Cosmos::CapDriverAnyCallback<NamedBuffCmds,NamedBuffCmds::Factory>(tDataType,this));
    dataTypeCb->addI(&NamedBuffCmds::setDataType, &NamedBuffCmds::getDataType);
    dataTypeCb->addS(&NamedBuffCmds::setDataType, &NamedBuffCmds::getDataType);

    Cosmos::CapDriverAnyCallback<NamedBuffCmds,NamedBuffCmds::Factory> *dlinkCb;
    add(dlinkCb = new Cosmos::CapDriverAnyCallback<NamedBuffCmds,NamedBuffCmds::Factory>(tDataLink,this));
    dlinkCb->addI(&NamedBuffCmds::setDataPid, &NamedBuffCmds::getDataPid, 0, &NamedBuffCmds::getDataPids);
    dlinkCb->addArea(0, &NamedBuffCmds::getDataLinkArea);

    add(new Cosmos::CapDriverSCallback<NamedBuffCmds, NamedBuffCmds::Factory>(tDisplay, this, &NamedBuffCmds::doDisplay, &NamedBuffCmds::doDisplay));
}

const Cosmos::CapImpl::DriverDesc &NamedBuffCmds::Factory::getDescription() const
{
    return _namedbuffCapDescription;
}

NamedBuffCmds *NamedBuffCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
    NamedBuffCmds *dvr(static_cast<NamedBuffCmds*>(cxt.getDriver(this)));
    if (!dvr) cxt.setDriver(this, dvr = new NamedBuffCmds(0));
    return dvr;
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
NamedBuffCmds::NamedBuffCmds(RuntimeManager::NamedBuffer *buff):
	CapDriver(_namedbuffCapFac), _buff(buff)
{
}

void NamedBuffCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (!_buff)
        val.clear();
    else
        val = _buff->getName();
}

void NamedBuffCmds::setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate)
{
    if (val.empty())
        _buff = 0;
    else
        _buff = RuntimeManager::get().findBuffer(val.c_str());
}

void NamedBuffCmds::getUid(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    val = (!_buff) ? 0 : _buff->getUid(); // 0: invalid uid
}

void NamedBuffCmds::getUsageId(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    val = (!_buff) ? 0 : _buff->getUsageId(); // 0: invalid usageId
}

void NamedBuffCmds::getDataType(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = (!_buff) ? DataType::NonData : _buff->getDataType();
}

void NamedBuffCmds::getDataType(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = RuntimeManager::NamedBuffer::getDataTypeName((!_buff) ? DataType::NonData : _buff->getDataType());
}

void NamedBuffCmds::setDataType(const Cosmos::Token&, int val, Cosmos::CapContext& cxt, bool)
{
    if (val != DataType::NonData && val != DataType::DblData && val != DataType::I64Data && val != DataType::I32Data && val != DataType::I16Data && val != DataType::I8Data && val != DataType::U64Data && val != DataType::U32Data && val != DataType::U16Data && val != DataType::U8Data) {
        std::stringstream detail;
        detail<<" val: "<<val;
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Invalid data type"), detail.str());
    }
    else {
        dataType = static_cast<DataType>(val);
    }
}

void NamedBuffCmds::setDataType(const Cosmos::Token&, const std::string &valO, Cosmos::CapContext& cxt, bool)
{
    std::string val(valO); //make copy so we can modify
    transform(val.begin(), val.end(), val.begin(), ::toupper);
    if (val != "NON_DATA" && val != "DOUBLE_DATA" && val != "INT_64_DATA" && val != "INT_32_DATA" && val != "INT_16_DATA" && val != "INT_8_DATA" && val != "UNSIGNED_64_DATA" && val != "UNSIGNED_32_DATA" && val != "UNSIGNED_16_DATA" && val != "UNSIGNED_8_DATA") {
        std::stringstream detail;
        detail<<" val: "<<val;
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Invalid data type"), detail.str());
    }
    else {
        if (val == "NON_DATA")
            dataType = DataType::NonData;
        else if (val == "DOUBLE_DATA")
            dataType = DataType::DblData;
        else if (val == "INT_64_DATA")
            dataType = DataType::I64Data;
        else if (val == "INT_32_DATA")
            dataType = DataType::I32Data;
        else if (val == "INT_16_DATA")
            dataType = DataType::I16Data;
        else if (val == "INT_8_DATA")
            dataType = DataType::I8Data;
        else if (val == "UNSIGNED_64_DATA")
            dataType = DataType::U64Data;
        else if (val == "UNSIGNED_32_DATA")
            dataType = DataType::U32Data;
        else if (val == "UNSIGNED_16_DATA")
            dataType = DataType::U16Data;
        else if (val == "UNSIGNED_8_DATA")
            dataType = DataType::U8Data;
    }
}

void NamedBuffCmds::createBuffer(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &cxt, bool)
{
    if (!val.size()) {
        std::stringstream detail;
        detail<<"Buffer:"<<val<<" dataType: "<< dataType;
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer name must not be empty"), detail.str());
    }
    const PinId *currPin (PinIdCmds::Factory::find(cxt));
    if (!currPin) {
        COSMOS_USER_THROW(Cosmos::RuntimeError, 
        (cxt.getAreaName()+" Invalid PinId"), "Cannot create new buffer without valid pin Id. Call getIarray with PinId.Uid for valid uids. Then setI with a valid uid.  Alternatively, setI using SiteId and PinId.Name where SiteId=0 and PinId.Name="" represents a global buffer");
        return;
    }
    DataBuffer::get().getDataBuffer(val.c_str(), *currPin, true, dataType); //create buff if it does not exist
    _buff = RuntimeManager::get().findBuffer(val.c_str());
    _uidKey = currPin->getUniqueId();
    DataLinkCmds::Factory::stuff(cxt, _buff->findDataLink(_uidKey));
}

//returns existing pinUids
void NamedBuffCmds::getDataPids (const Cosmos::Token&, Cosmos::ArrayOfInt& arr, int,int, Cosmos::CapContext&)
{
    if (!_buff)
        arr.clear();
    else {
        NamedBuffer::PinIdList idList(_buff->availablePins());
        arr.resize(idList.size());
        int idx(-1);
        for (auto const & id : idList) {
            arr[++idx] = id.getUniqueId();
        }
    }
}

void NamedBuffCmds::getDataPid (const Cosmos::Token&, int &val, Cosmos::CapContext&cxt)
{ 
    val = _uidKey;
}

void NamedBuffCmds::setDataPid (const Cosmos::Token&, int val, Cosmos::CapContext& cxt, bool validate)
{
    if (!_buff)
        return;
        //throw exc buff name not set or call create
    NamedBuffer::PinIdList const idList(_buff->availablePins());
    unsigned int const uval(static_cast<unsigned int>(val));
    bool found(false);
    auto itr(idList.begin()), iEnd(idList.end());
    while (itr != iEnd && !found) {
       if (itr->getUniqueId() == uval)
           found = true;
       else
           ++itr;
    }
    if (!found) {
        std::stringstream detail;
        detail<<"PinUid: "<< val;
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
        (cxt.getAreaName()+" Invalid PinUid. Call getIarray with \"DataLink\" for valid pinUids"), detail.str());
    }
    _uidKey = val;  //cache only if NamedBuffer contains DataLink of uidKey
    PinIdCmds::Factory::stuff(cxt, *itr);
}

const Cosmos::CapRoute::Node *NamedBuffCmds::getDataLinkArea(const Cosmos::Token&, Cosmos::CapContext& newCxt, Cosmos::CapContext& myCxt)
{	
  RuntimeManager::DataLink *dlink(!_buff ? 0 : _buff->findDataLink(_uidKey));
  if (!dlink)
    return 0;
  {
    Cosmos::CapContext::RouteLocationSaver saver(newCxt); //to stop stuffer from altering routing location
    PinIdCmds::Factory::stuff(newCxt, dlink->getPinId());
  }
  return DataLinkCmds::Factory::stuff(newCxt, dlink);
}

void NamedBuffCmds::getAttributeKeys (const Cosmos::Token&, Cosmos::ArrayOfString& arr, int,int, Cosmos::CapContext&)
{
    if (!_buff)
        arr.clear();
    else {
        NamedBuffer::AttributeTable attrTable(_buff->getAttributes());
        std::set<std::string> sortedKeys;
        for(std::map<Cosmos::KeyNameToken::Index,std::string>::iterator itr = attrTable.begin(); itr != attrTable.end(); ++itr) {
            sortedKeys.insert(itr->first.get().str());
        }
        arr.resize(sortedKeys.size());
        int idx(-1);
        for (auto const &key : sortedKeys) {
            arr[++idx] = key;
        }
    }
}

void NamedBuffCmds::getAttributeKey(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    val = selectString;
}

void NamedBuffCmds::setAttributeKey(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate)
{
    selectString = val;
}

void NamedBuffCmds::getAttributeValue(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    if (!_buff)
        val.clear();
    else {
        val = _buff->queryAttribute(selectString.c_str());
    }
}

void NamedBuffCmds::setAttributeValue(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool validate)
{
    if (_buff)
        _buff->setAttribute(selectString.c_str(), val);
}

void NamedBuffCmds::getExecs (const Cosmos::Token& tkn, Cosmos::ArrayOfString& arr, int,int, Cosmos::CapContext&)
{
    if (!_buff)
        arr.clear();
    else {
        std::vector<std::string> execs;
        if (tkn == tPerPinExecs)
            execs = _buff->getPerPinExecs();
        else if (tkn == tPerSliceExecs)
            execs = _buff->getPerSliceExecs();
        else
            execs = _buff->getMultiPinExecs();

        arr.resize(execs.size());
        int idx(-1);
        for(std::vector<std::string>::iterator itr = execs.begin(); itr != execs.end(); ++itr) {
            arr[++idx] = *itr;
        }
    }
}

void NamedBuffCmds::doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &cxt, bool)
{
    if (!_buff)
        return;
    Core::TesterBusCap::getDisplayStream(cxt) << *_buff << std::endl; // cout is default, but can capture to a file
}
void NamedBuffCmds::doDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
    if (!_buff)
        return;
    std::ostringstream stm;
    stm << *_buff;
    val = stm.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------

DataLinkCmds::Factory::Factory():
    CapFactory(_dataLinkCapPath.str())
{
    if (this != &_dataLinkCapFac)
        COSMOS_THROW(Cosmos::RuntimeError, "DataLink::CapFactory() only supports singleton existence.", "Multiple existence requested");
    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback<DataLinkCmds, DataLinkCmds::Factory>(tName, this, 0, &DataLinkCmds::getName));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tUid, this, 0, &DataLinkCmds::getUid));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tUsageId, this, 0, &DataLinkCmds::getUsageId));
    //add(new Cosmos::CapDriverAreaCallback<DataLinkCmds, DataLinkCmds::Factory>(tPinId, this, 0, &DataLinkCmds::getPinId));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tTestGroup, this, 0, &DataLinkCmds::getTestGroup));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tAvailSize, this, 0, &DataLinkCmds::getAvailSize));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tArraySize, this, 0, &DataLinkCmds::getArraySize));
    add(new Cosmos::CapDriverLLCallback<DataLinkCmds, DataLinkCmds::Factory>(tSliceSize, this, 0, &DataLinkCmds::getSliceSize));
    add(new Cosmos::CapDriverICallback<DataLinkCmds, DataLinkCmds::Factory>(tNumSlices, this, 0, &DataLinkCmds::getNumSlices));
    add(new Cosmos::CapDriverBCallback<DataLinkCmds, DataLinkCmds::Factory>(tDataComplete, this, 0, &DataLinkCmds::isDataComplete));
    add(new Cosmos::CapDriverICallback<DataLinkCmds, DataLinkCmds::Factory>(tReferenceCount, this, 0, &DataLinkCmds::getReferenceCount));

    Cosmos::CapDriverAnyCallback<DataLinkCmds,DataLinkCmds::Factory> *dataTypeCb;
    add(dataTypeCb = new Cosmos::CapDriverAnyCallback<DataLinkCmds,DataLinkCmds::Factory>(tDataType,this));
    dataTypeCb->addI(0, &DataLinkCmds::getDataType);
    dataTypeCb->addS(0, &DataLinkCmds::getDataTypeName);

    Cosmos::CapDriverAnyCallback<DataLinkCmds,DataLinkCmds::Factory> *dataAccessCb;
    add(dataAccessCb = new Cosmos::CapDriverAnyCallback<DataLinkCmds,DataLinkCmds::Factory>(tData,this));
    dataAccessCb->addO(0, 0, &DataLinkCmds::setOData, &DataLinkCmds::getOData);
    dataAccessCb->addI(0, 0, &DataLinkCmds::setIData, &DataLinkCmds::getIData);
    dataAccessCb->addD(0, 0, &DataLinkCmds::setDData, &DataLinkCmds::getDData);
    dataAccessCb->addLL(0, 0, &DataLinkCmds::setLLData, &DataLinkCmds::getLLData);

    add(new Cosmos::CapDriverSCallback<DataLinkCmds, DataLinkCmds::Factory>(tDisplay, this, &DataLinkCmds::doDisplay, &DataLinkCmds::doDisplay));
}

const Cosmos::CapImpl::DriverDesc &DataLinkCmds::Factory::getDescription() const
{
    return _namedbuffCapDescription;
}

DataLinkCmds *DataLinkCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
    DataLinkCmds *dvr(static_cast<DataLinkCmds*>(cxt.getDriver(this)));
    if (dvr) 
        return dvr;
    COSMOS_USER_THROW(Cosmos::RuntimeError, 
    (cxt.getAreaName()+" DataLink not available"), "Area must be obtained through a NamedBuffer object");
}

const Cosmos::CapRoute::Node *DataLinkCmds::Factory::stuff(Cosmos::CapContext &cxt, RuntimeManager::DataLink *dlink)
{
    DataLinkCmds *dvr(static_cast<DataLinkCmds*>(cxt.getDriver(&_dataLinkCapFac)));
    if (!dvr)
        cxt.setDriver(&_dataLinkCapFac, new DataLinkCmds(dlink));
    return _dataLinkCapFac.getRouteNode(_dataLinkCapPath, cxt);
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------

DataLinkCmds::DataLinkCmds(RuntimeManager::DataLink *dlink):
	CapDriver(_dataLinkCapFac), pinId(PinId::getNullId()), bufName()
{
    if (dlink) {
        bufName = dlink->getParent().getName();
        pinId = dlink->getPinId();
    }
}

void DataLinkCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext& cxt)
{
    val = bufName;
}

void DataLinkCmds::getUid(const Cosmos::Token&, long long &val, Cosmos::CapContext& cxt)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false)); //need BufferStuffer for getDataLink()
    val = (!buff.isValid()) ? 0 : buff.getDataLink()->getUid(); // 0: invalid uid
}

void DataLinkCmds::getTestGroup(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    val = (!buff.isValid()) ? 0 : buff.getDataLink()->getTestGroup().groupId(); // 0: invalid TestGroup
}

void DataLinkCmds::getUsageId(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    val = (!buff.isValid()) ? 0 : buff.getDataLink()->getUsageId(); // 0: invalid usageId
}

void DataLinkCmds::getDataType(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    val = (!buff.isValid()) ? DataType::NonData : buff.getDataType();
}

void DataLinkCmds::getDataTypeName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    val = RuntimeManager::NamedBuffer::getDataTypeName((!buff.isValid()) ? DataType::NonData : buff.getDataType());
}

void DataLinkCmds::setDData (const Cosmos::Token&,const Cosmos::ConstArrayOfDouble& arr, int offset, int size, Cosmos::CapContext& cxt, bool)
{
    //for now, ignore int args. can enhance if desired
    BufferStuffer buff(DataBuffer::get().getDataBuffer(bufName.c_str(), pinId, true, DataType::DblData)); //get writable buff
    if (!bufName.size()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer name must not be empty"), detail.str());
    }
    buff.setArraySize(arr.size());
    if (buff.getDblArray() != arr.getBuffer()) //special case to avoid Valgrind overlap issue when these pointers are the same
        std::memcpy(buff.getDblArray(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes());
    buff.setDataComplete(true);
}

void DataLinkCmds::setOData (const Cosmos::Token&,const Cosmos::ConstArrayOfOctet& arr, int offset, int size, Cosmos::CapContext& cxt, bool)
{
    //for now, ignore int args. can enhance if desired
    BufferHandle buff(DataBuffer::get().getDataBuffer(bufName.c_str(), pinId, true)); //get writable buff
    if (!bufName.size()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer name must not be empty"), detail.str());
    }
    if (!buff.isI8() && !buff.isU8()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer must be INT_8_DATA or UNSIGNED_8_DATA"), detail.str());
    }
    buff.setArraySize(arr.size());
    if (buff.getU8Array() != arr.getBuffer())
        std::memcpy(buff.getU8Array(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes()); //get*8Array returns the same address
    buff.setDataComplete(true);
}

void DataLinkCmds::setIData (const Cosmos::Token&,const Cosmos::ConstArrayOfInt& arr, int offset, int size, Cosmos::CapContext& cxt, bool)
{
    //for now, ignore int args. can enhance if desired
    BufferHandle buff(DataBuffer::get().getDataBuffer(bufName.c_str(), pinId, true)); //get writable buff
    if (!bufName.size()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer name must not be empty"), detail.str());
    }
    if (!buff.isI32() && !buff.isU32() && !buff.isI16() && !buff.isU16()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer must be INT_32_DATA, UNSIGNED_32_DATA, INT_16_DATA, or UNSIGNED_16_DATA"), detail.str());
    }
    if (buff.isI32() || buff.isU32()) {
        buff.setArraySize(arr.size());
        if (buff.isI32()) {
            if (static_cast<const int *>(buff.getI32Array()) != arr.getBuffer())
                std::memcpy(buff.getI32Array(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes());
        }
        else {
            if (reinterpret_cast<const int *>(buff.getU32Array()) != arr.getBuffer())
                std::memcpy(buff.getU32Array(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes());
        }
    }
    else {
        buff.setArraySize(arr.size()*2); //each arr has 2 I16 packed inside
        if (buff.isI16()) {
            if (reinterpret_cast<const int *>(buff.getI16Array()) != arr.getBuffer())
                std::memcpy(buff.getI16Array(), arr.getBuffer(), arr.size()*2*buff.getDataTypeBytes());
        }
        else {
            if (reinterpret_cast<const int *>(buff.getU16Array()) != arr.getBuffer())
                std::memcpy(buff.getU16Array(), arr.getBuffer(), arr.size()*2*buff.getDataTypeBytes());
        }
    }
    buff.setDataComplete(true);
}

void DataLinkCmds::setLLData (const Cosmos::Token&, const Cosmos::ConstArrayOfLongLong& arr, int offset, int size, Cosmos::CapContext& cxt, bool)
{
    //for now, ignore int args. can enhance if desired
    BufferStuffer buff(DataBuffer::get().getDataBuffer(bufName.c_str(), pinId, true));
    if (!bufName.size()) {
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer name must not be empty"), detail.str());
    }
    if (!buff.isI64() && !buff.isU64()) {
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" dataType: "<<buff.getDataTypeName();
        COSMOS_USER_THROW(Cosmos::ValueSyntax, 
      		  (cxt.getAreaName()+" Buffer must be INT_64_DATA or UNSIGNED_64_DATA"), detail.str());
    }
    buff.setArraySize(arr.size());
    if (buff.isI64()) {
        if (buff.getI64Array() != arr.getBuffer())
            std::memcpy(buff.getI64Array(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes());
    }
    else {
        if (reinterpret_cast<const long long *>(buff.getU64Array()) != arr.getBuffer())
            std::memcpy(buff.getU64Array(), arr.getBuffer(), arr.size()*buff.getDataTypeBytes());
    }
    buff.setDataComplete(true);
}

void DataLinkCmds::getDData (const Cosmos::Token&, Cosmos::ArrayOfDouble& arr, int offset, int size, Cosmos::CapContext& cxt)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isDbl()) {
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" dataType: "<<buff.getDataTypeName();
	COSMOS_USER_THROW(Cosmos::ValueSyntax, 
			  (cxt.getAreaName()+" DataType is not double"), detail.str());
    }
    else if (size < 0) {
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Negative size request"), "");
    }
    else if (offset > static_cast<int>(buff.getArraySize())){
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" availableSize: "<<buff.getArraySize();
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Offset larger than available size"), detail.str());
    }
    ulong64 readSize(size) /*size to copy*/, dataSize(size) /*size of result data*/;
    if (!readSize) {
        readSize = buff.getArraySize();
        dataSize = readSize - offset; // DataSize can be bigger than array when -offset.
        if (offset > 0) readSize -= offset; // ReadSize is reduced with +offset.
    }
    else if (offset >= 0) {
        if (readSize + offset > buff.getArraySize()) 
            dataSize = readSize = buff.getArraySize() - offset; 
    }
    else {
        if (readSize > buff.getArraySize())
            readSize = buff.getArraySize();
        dataSize = readSize - offset;
    }
    if (static_cast<ulong64>(arr.size()) < dataSize) { //only resize if arr too small
        arr.resize(dataSize);
    }
    const double *dptr(buff.getConstDblArray());
    double *aptr(arr.getBuffer());
    if (offset >= 0) dptr += offset;
    else             aptr -= offset;
    memcpy(aptr, dptr, readSize * buff.getDataTypeBytes());
}

void DataLinkCmds::getOData (const Cosmos::Token&, Cosmos::ArrayOfOctet& arr, int offset, int size, Cosmos::CapContext& cxt)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isI8() && !buff.isU8()) {
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" dataType: "<<buff.getDataTypeName();
	COSMOS_USER_THROW(Cosmos::ValueSyntax, 
			  (cxt.getAreaName()+" DataType is not I8 or U8"), detail.str());
    }
    else if (size < 0) {
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Negative size request"), "");
    }
    else if (offset > static_cast<int>(buff.getArraySize())){
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" availableSize: "<<buff.getArraySize();
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Offset larger than available size"), detail.str());
    }
    ulong64 readSize(size) /*size to copy*/, dataSize(size) /*size of result data*/;
    if (!readSize) {
        readSize = buff.getArraySize();
        dataSize = readSize - offset; // DataSize can be bigger than array when -offset.
        if (offset > 0) readSize -= offset; // ReadSize is reduced with +offset.
    }
    else if (offset >= 0) {
        if (readSize + offset > buff.getArraySize()) 
            dataSize = readSize = buff.getArraySize() - offset; 
    }
    else {
        if (readSize > buff.getArraySize())
            readSize = buff.getArraySize();
        dataSize = readSize - offset;
    }
    if (static_cast<ulong64>(arr.size()) < dataSize) { //only resize if arr too small
        arr.resize(dataSize);
    }
    const unsigned char *dptr((buff.isI8()) ? reinterpret_cast<const unsigned char *>(buff.getConstI8Array()) : buff.getConstU8Array());
    unsigned char *aptr(arr.getBuffer());
    if (offset >= 0) dptr += offset;
    else             aptr -= offset;
    memcpy(aptr, dptr, readSize * buff.getDataTypeBytes());
}

void DataLinkCmds::getIData (const Cosmos::Token&, Cosmos::ArrayOfInt& arr, int offset, int size, Cosmos::CapContext& cxt)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isI32() && !buff.isU32() && !buff.isI16() && !buff.isU16()) {
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" dataType: "<<buff.getDataTypeName();
	COSMOS_USER_THROW(Cosmos::ValueSyntax, 
			  (cxt.getAreaName()+" DataType is not I32, U32, I16, or U16"), detail.str());
    }
    else if (size < 0) {
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Negative size request"), "");
    }
    else if (offset > static_cast<int>(buff.getArraySize())){
        std::stringstream detail;
        detail<<"Buffer:"<<bufName<<" availableSize: "<<buff.getArraySize();
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Offset larger than available size"), detail.str());
    }

    ulong64 readSize(size) /*size to copy*/, dataSize(size) /*size of result data*/;
    if (!readSize) {
        readSize = buff.getArraySize();
        dataSize = readSize - offset; // DataSize can be bigger than array when -offset.
        if (offset > 0) readSize -= offset; // ReadSize is reduced with +offset.
    }
    else if (offset >= 0) {
        if (readSize + offset > buff.getArraySize()) 
            dataSize = readSize = buff.getArraySize() - offset; 
    }
    else {
        if (readSize > buff.getArraySize())
            readSize = buff.getArraySize();
        dataSize = readSize - offset;
    }
    if (buff.isI32() || buff.isU32()) {
        if (static_cast<ulong64>(arr.size()) < dataSize) { //only resize if arr too small
            arr.resize(dataSize);
        }
        const int *dptr((buff.isI32()) ? buff.getConstI32Array() : reinterpret_cast<const int *>(buff.getConstU32Array()));
        int *aptr(arr.getBuffer());
        if (offset >= 0) dptr += offset;
        else             aptr -= offset;
        memcpy(aptr, dptr, readSize * buff.getDataTypeBytes());
    }
    else if (buff.isI16() || buff.isU16()) {
        if (static_cast<ulong64>(arr.size()) < ((dataSize+1)/2) ) {
            arr.resize((dataSize+1)/2); //round up if size is odd
        }
        const short *dptr((buff.isI16()) ? buff.getConstI16Array() : reinterpret_cast<const short *>(buff.getConstU16Array()));
        short *aptr(reinterpret_cast<short *>(arr.getBuffer()));
        if (offset >= 0) dptr += offset;
        else             aptr -= offset;
        memcpy(aptr, dptr, readSize * buff.getDataTypeBytes());
    }
}
void DataLinkCmds::getLLData (const Cosmos::Token&, Cosmos::ArrayOfLongLong& arr, int offset, int size, Cosmos::CapContext& cxt)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isI64() && !buff.isU64()) {
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" dataType: "<<buff.getDataTypeName();
	COSMOS_USER_THROW(Cosmos::ValueSyntax, 
			  (cxt.getAreaName()+" DataType is not I64 or U64"), detail.str());
    }
    else if (size < 0) {
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Negative size request"), "");
    }
    else if (offset > static_cast<int>(buff.getArraySize())){
        std::stringstream detail;
        detail<<"Buffer:"<<buff.getBufferName()<<" availableSize: "<<buff.getArraySize();
	COSMOS_USER_THROW(Cosmos::OutOfBounds, 
			  (cxt.getAreaName()+" Offset larger than available size"), detail.str());
    }
    ulong64 readSize(size) /*size to copy*/, dataSize(size) /*size of result data*/;
    if (!readSize) {
        readSize = buff.getArraySize();
        dataSize = readSize - offset; // DataSize can be bigger than array when -offset.
        if (offset > 0) readSize -= offset; // ReadSize is reduced with +offset.
    }
    else if (offset >= 0) {
        if (readSize + offset > buff.getArraySize()) 
            dataSize = readSize = buff.getArraySize() - offset; 
    }
    else {
        if (readSize > buff.getArraySize())
            readSize = buff.getArraySize();
        dataSize = readSize - offset;
    }
    if (static_cast<ulong64>(arr.size()) < dataSize) { //only resize if arr too small
        arr.resize(dataSize);
    }
    const long long *dptr((buff.isI64()) ? buff.getConstI64Array() : reinterpret_cast<const long long *>(buff.getConstU64Array()));
    long long *aptr(arr.getBuffer());
    if (offset >= 0) dptr += offset;
    else             aptr -= offset;
    memcpy(aptr, dptr, readSize * buff.getDataTypeBytes());
}

void DataLinkCmds::getAvailSize(const Cosmos::Token& tkn, long long &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = 0;
    }
    else {
        val = buff.waitForAvailable(0, 0);
    }
}

void DataLinkCmds::getArraySize(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = 0;
    }
    else {
        val = buff.getArraySize();
    }
}

void DataLinkCmds::getSliceSize(const Cosmos::Token&, long long &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = 0;
    }
    else {
        val = buff.getSliceSize();
    }
}

void DataLinkCmds::getNumSlices(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = 0;
    }
    else {
        val = buff.getNumSlices();
    }
}

void DataLinkCmds::isDataComplete(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = false;
    }
    else {
        val = buff.isDataComplete();
    }
}

void DataLinkCmds::getReferenceCount(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferStuffer buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    if (!buff.isValid()) {
        val = 0;
    }
    else {
        val = buff.getDataLink()->getRefCount();
    }
}

void DataLinkCmds::doDisplay(Cosmos::Token const &, std::string const &, Cosmos::CapContext &cxt, bool)
{
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    Core::TesterBusCap::getDisplayStream(cxt) << buff << std::endl; // cout is default, but can capture to a file
}
void DataLinkCmds::doDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
    std::ostringstream stm;
    DataBuffer &dataBuff(DataBuffer::get());
    BufferHandle buff(dataBuff.getDataBuffer(bufName.c_str(), pinId, false));
    stm << buff;
    val = stm.str();
}

//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------
PinIdCmds::Factory::Factory():
    CapFactory(_pinIdCapPath.str())
{
    if (this != &_pinIdCapFac)
        COSMOS_THROW(Cosmos::RuntimeError, "Databuff::PinId::CapFactory() only supports singleton existence.", "Multiple existence requested");
    // Register our callbacks.
    add(new Cosmos::CapDriverSCallback<PinIdCmds, PinIdCmds::Factory>(tName, this, &PinIdCmds::setName, &PinIdCmds::getName, 0, &PinIdCmds::getNames));
    add(new Cosmos::CapDriverICallback<PinIdCmds, PinIdCmds::Factory>(tUid, this, &PinIdCmds::setUid, &PinIdCmds::getUid, 0, &PinIdCmds::getUids));
    add(new Cosmos::CapDriverICallback<PinIdCmds, PinIdCmds::Factory>(tUtlId, this, 0, &PinIdCmds::getUtlId));
    add(new Cosmos::CapDriverICallback<PinIdCmds, PinIdCmds::Factory>(tSiteId, this, &PinIdCmds::setSiteId, &PinIdCmds::getSiteId, 0, &PinIdCmds::getSiteIds));
    add(new Cosmos::CapDriverBCallback<PinIdCmds, PinIdCmds::Factory>(tValid, this, 0, &PinIdCmds::isValidPinId));
    add(new Cosmos::CapDriverSCallback<PinIdCmds, PinIdCmds::Factory>(tDisplay, this, &PinIdCmds::doDisplay, &PinIdCmds::doDisplay));
}

const Cosmos::CapImpl::DriverDesc &PinIdCmds::Factory::getDescription() const
{
    return _pinIdCapDescription;
}

PinIdCmds *PinIdCmds::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
    PinIdCmds *dvr(static_cast<PinIdCmds*>(cxt.getDriver(this)));
    if (!dvr) 
      cxt.setDriver(this, dvr=new PinIdCmds());
    return dvr;
}

const Cosmos::CapRoute::Node *PinIdCmds::Factory::stuff(Cosmos::CapContext &cxt, const DataBuffer::PinId &pid)
{
    PinIdCmds *dvr(static_cast<PinIdCmds*>(cxt.getDriver(&_pinIdCapFac)));
    if (!dvr) 
      cxt.setDriver(&_pinIdCapFac, dvr=new PinIdCmds(pid));

    return _pinIdCapFac.getRouteNode(_pinIdCapPath, cxt);
}

const PinId *PinIdCmds::Factory::find(Cosmos::CapContext& cxt)
{
  PinIdCmds *dvr(static_cast<PinIdCmds*>(cxt.getDriver(&_pinIdCapFac)));
  if (!dvr)
    return 0;
  else
    return dvr->_pinId;
}
//-------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------

PinIdCmds::PinIdCmds(const PinId &id):
	CapDriver(_pinIdCapFac), _pinId(0), _pinName(id.getPinName()), _uid(id.getUniqueId()), _site(id.getSiteId())
{
    _pinId = RuntimeManager::get().findPinId(_uid);
}

void PinIdCmds::setName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
    _pinName = val;
    _pinId = RuntimeManager::get().findPinId(_pinName, _site);

    if (_pinId)
        _uid = _pinId->getUniqueId(); //site is already current if we found non-null pinId
}

void PinIdCmds::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext& cxt)
{
    val = _pinName;
}

void PinIdCmds::getNames(const Cosmos::Token&, Cosmos::ArrayOfString& arr, int,int, Cosmos::CapContext&)
{
    std::vector<std::string> pinNames(RuntimeManager::get().getPinNames());
    arr.resize(pinNames.size());
    for (int idx(0), len(arr.size()); idx < len; ++idx) {
        arr[idx] = pinNames[idx];
    }
}

void PinIdCmds::setUid(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _uid = val;
    _pinId = RuntimeManager::get().findPinId(val);
    if (_pinId) {
        _pinName = _pinId->getPinName();
        _site = _pinId->getSiteId();
    }
}

void PinIdCmds::getUid(const Cosmos::Token&, int &val, Cosmos::CapContext& cxt)
{
    val = _uid;
}

void PinIdCmds::getUids(const Cosmos::Token&, Cosmos::ArrayOfInt& arr, int, int, Cosmos::CapContext&)
{
    RuntimeManager &buffMgr(RuntimeManager::get());
    std::vector<int> pinUids(buffMgr.getPinUniqueIds());
    arr.resize(pinUids.size());
    for (int idx(0), len(arr.size()); idx < len; ++idx) {
        arr[idx] = pinUids[idx];
    }
}

void PinIdCmds::getSiteIds(const Cosmos::Token&, Cosmos::ArrayOfInt& arr, int, int, Cosmos::CapContext&)
{
    RuntimeManager &buffMgr(RuntimeManager::get());
    std::vector<int> siteIds(buffMgr.getPinSiteIds(_pinName));
    arr.resize(siteIds.size());
    for (int idx(0), len(arr.size()); idx < len; ++idx) {
        arr[idx] = siteIds[idx];
    }
}

void PinIdCmds::getUtlId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
  if (!_pinId)
    val = PinId::getNullId().getUtlId();
  else
    val = _pinId->getUtlId();
}

void PinIdCmds::setSiteId(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
    _site = val;
    _pinId = RuntimeManager::get().findPinId(_pinName, val);
    if (_pinId)
        _uid = _pinId->getUniqueId(); //pinName is already current if we found non-null pinId
}

void PinIdCmds::getSiteId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
    val = _site;
}

void PinIdCmds::isValidPinId(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
    val = (_pinId ? true : false);
}

void PinIdCmds::doDisplay(Cosmos::Token const &, std::string const &val, Cosmos::CapContext &cxt, bool)
{
    std::ostream& stm(Core::TesterBusCap::getDisplayStream(cxt)); // cout is default, but can capture to a file
    if ("*" == val) {
        RuntimeManager::get().displayPinIds(stm); 
        stm << std::endl;
    }
    else
        stm << *_pinId << std::endl;
}
void PinIdCmds::doDisplay(Cosmos::Token const &, std::string &val, Cosmos::CapContext &)
{
    std::ostringstream stm;
    stm << _pinId;
    val = stm.str();
}
