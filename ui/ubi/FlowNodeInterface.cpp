#include "FlowNodeInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::FlowNodePort::FlowNodePort()
    : Obj()
    , Sites()
{
}

LTXC::UBI::FlowNodePort::FlowNodePort(const FlowNodePort& rhs)
    : Obj(rhs.Obj)
    , Sites(rhs.Sites)
{
}

LTXC::UBI::FlowNodePort::FlowNodePort(const LTXC::UBI::UBIReference &Obj, const std::vector<int32_t> &Sites)
    : Obj(Obj)
    , Sites(Sites)
{
}

LTXC::UBI::FlowNodePort& LTXC::UBI::FlowNodePort::operator=(const FlowNodePort& rhs)
{
    Obj = rhs.Obj;
    Sites = rhs.Sites;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::FlowNodePort &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(2116784780U);
    uipcEncodeStruct(comms, arg.Obj);
    comms->writeUint(2109834599U);
    comms->writeArrayOfInt(arg.Sites);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::FlowNodePort &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 2116784780U:
            uipcDecodeStruct(comms, arg.Obj);
            break;
        case 2109834599U:
            arg.Sites = comms->readArrayOfInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::FlowNodeSpecCategory::FlowNodeSpecCategory()
    : Spec()
    , Category()
{
}

LTXC::UBI::FlowNodeSpecCategory::FlowNodeSpecCategory(const FlowNodeSpecCategory& rhs)
    : Spec(rhs.Spec)
    , Category(rhs.Category)
{
}

LTXC::UBI::FlowNodeSpecCategory::FlowNodeSpecCategory(const LTXC::UBI::UBIReference &Spec, const LTXC::UBI::ExpressionValue &Category)
    : Spec(Spec)
    , Category(Category)
{
}

LTXC::UBI::FlowNodeSpecCategory& LTXC::UBI::FlowNodeSpecCategory::operator=(const FlowNodeSpecCategory& rhs)
{
    Spec = rhs.Spec;
    Category = rhs.Category;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::FlowNodeSpecCategory &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(1614592000U);
    uipcEncodeStruct(comms, arg.Spec);
    comms->writeUint(4282022807U);
    uipcEncodeStruct(comms, arg.Category);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::FlowNodeSpecCategory &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1614592000U:
            uipcDecodeStruct(comms, arg.Spec);
            break;
        case 4282022807U:
            uipcDecodeStruct(comms, arg.Category);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllFlowNodeData::AllFlowNodeData()
    : ExecuteObject()
    , CalibrationObject()
    , Ports()
    , Specs()
    , Enabled()
    , MajorId()
    , LastExecTime()
    , CumulativeTime()
    , IsSyncPoint()
{
}

LTXC::UBI::AllFlowNodeData::AllFlowNodeData(const AllFlowNodeData& rhs)
    : BaseDataType(rhs)
    , ExecuteObject(rhs.ExecuteObject)
    , CalibrationObject(rhs.CalibrationObject)
    , Ports(rhs.Ports)
    , Specs(rhs.Specs)
    , Enabled(rhs.Enabled)
    , MajorId(rhs.MajorId)
    , LastExecTime(rhs.LastExecTime)
    , CumulativeTime(rhs.CumulativeTime)
    , IsSyncPoint(rhs.IsSyncPoint)
{
}

LTXC::UBI::AllFlowNodeData::AllFlowNodeData(const LTXC::UBI::UBIReference &ExecuteObject, const LTXC::UBI::UBIReference &CalibrationObject, const std::vector<LTXC::UBI::FlowNodePort> &Ports, const std::vector<LTXC::UBI::FlowNodeSpecCategory> &Specs, const LTXC::UBI::ExpressionValue &Enabled, const LTXC::UBI::ExpressionValue &MajorId, const LTXC::UBI::ExpressionValue &LastExecTime, const LTXC::UBI::ExpressionValue &CumulativeTime, bool IsSyncPoint)
    : ExecuteObject(ExecuteObject)
    , CalibrationObject(CalibrationObject)
    , Ports(Ports)
    , Specs(Specs)
    , Enabled(Enabled)
    , MajorId(MajorId)
    , LastExecTime(LastExecTime)
    , CumulativeTime(CumulativeTime)
    , IsSyncPoint(IsSyncPoint)
{
}

LTXC::UBI::AllFlowNodeData& LTXC::UBI::AllFlowNodeData::operator=(const AllFlowNodeData& rhs)
{
    BaseDataType::operator=(rhs);
    ExecuteObject = rhs.ExecuteObject;
    CalibrationObject = rhs.CalibrationObject;
    Ports = rhs.Ports;
    Specs = rhs.Specs;
    Enabled = rhs.Enabled;
    MajorId = rhs.MajorId;
    LastExecTime = rhs.LastExecTime;
    CumulativeTime = rhs.CumulativeTime;
    IsSyncPoint = rhs.IsSyncPoint;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllFlowNodeData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(13);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(3282068466U);
    uipcEncodeStruct(comms, arg.ExecuteObject);
    comms->writeUint(2168319736U);
    uipcEncodeStruct(comms, arg.CalibrationObject);
    comms->writeUint(1214185417U);
    comms->writeArrayHeader(arg.Ports.size(), 's');
    for (size_t i1 = 0; i1 != arg.Ports.size(); ++i1)
        uipcEncodeStruct(comms, arg.Ports[i1]);
    comms->writeUint(460256179U);
    comms->writeArrayHeader(arg.Specs.size(), 's');
    for (size_t i1 = 0; i1 != arg.Specs.size(); ++i1)
        uipcEncodeStruct(comms, arg.Specs[i1]);
    comms->writeUint(2672067096U);
    uipcEncodeStruct(comms, arg.Enabled);
    comms->writeUint(4157502130U);
    uipcEncodeStruct(comms, arg.MajorId);
    comms->writeUint(3110400114U);
    uipcEncodeStruct(comms, arg.LastExecTime);
    comms->writeUint(2794254062U);
    uipcEncodeStruct(comms, arg.CumulativeTime);
    comms->writeUint(3331538532U);
    comms->writeBool(arg.IsSyncPoint);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllFlowNodeData &arg)
{
    arg.TransactionId = 0;
    arg.IsSyncPoint = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1904900833U:
            arg.TransactionId = comms->readUlong();
            break;
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 3786665039U:
            arg.DisplayName = comms->readString();
            break;
        case 1539927024U:
            arg.Comment = comms->readString();
            break;
        case 3282068466U:
            uipcDecodeStruct(comms, arg.ExecuteObject);
            break;
        case 2168319736U:
            uipcDecodeStruct(comms, arg.CalibrationObject);
            break;
        case 1214185417U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Ports.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Ports[i4]);
            }
            break;
        case 460256179U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Specs.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Specs[i4]);
            }
            break;
        case 2672067096U:
            uipcDecodeStruct(comms, arg.Enabled);
            break;
        case 4157502130U:
            uipcDecodeStruct(comms, arg.MajorId);
            break;
        case 3110400114U:
            uipcDecodeStruct(comms, arg.LastExecTime);
            break;
        case 2794254062U:
            uipcDecodeStruct(comms, arg.CumulativeTime);
            break;
        case 3331538532U:
            arg.IsSyncPoint = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBIFlowNode(LTXC::UBI::UBIFlowNode::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBIFlowNode::UBIFlowNode() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBIFlowNode::uipcClassId;
}

LTXC::UBI::UBIFlowNode::UBIFlowNode(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBIFlowNode::uipcClassId, name))
{
}

LTXC::UBI::UBIFlowNode::UBIFlowNode(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIFlowNode::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIFlowNode &LTXC::UBI::UBIFlowNode::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIFlowNode::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIFlowNode::~UBIFlowNode()
{
}


LTXC::UBI::AllFlowNodeData LTXC::UBI::UBIFlowNode::GetData(const LTXC::UBI::GetDataContext &context)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1680789294U);
        comms->writeUint(1);
        comms->writeUint(3797779838U); //context
        uipcEncodeStruct(comms, context);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::AllFlowNodeData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::GetData";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::SetMajorId(const std::string &val)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3857032048U);
        comms->writeUint(1);
        comms->writeUint(2548021861U); //val
        comms->writeString(val);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::SetMajorId";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::SetSyncPoint(bool val)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4085172082U);
        comms->writeUint(1);
        comms->writeUint(2548021861U); //val
        comms->writeBool(val);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::SetSyncPoint";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::SetEnabled(const std::string &val)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2372883418U);
        comms->writeUint(1);
        comms->writeUint(2548021861U); //val
        comms->writeString(val);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::SetEnabled";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::ClearCalibrationObject()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 867401835U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::ClearCalibrationObject";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::SetPort(uint32_t port, const LTXC::UBI::UBIFlowNode &node)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 433969500U);
        comms->writeUint(2);
        comms->writeUint(1133600204U); //port
        comms->writeUint(port);
        comms->writeUint(2239752261U); //node
        comms->writeObject(node);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::SetPort";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}


void LTXC::UBI::UBIFlowNode::ClearPort(uint32_t port)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3716267876U);
        comms->writeUint(1);
        comms->writeUint(1133600204U); //port
        comms->writeUint(port);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlowNode::ClearPort";

        if (oref)
        {
            error << ", object " << oref->objectId;
            error << ", class " << oref->classId;
            error << ", server host " << oref->ipAddress.host;
            error << ", server port " << oref->ipAddress.port;
            error << ", server pid " << oref->pid;
        }
        else
            error << ", object reference is null";

        exp.addContext(error.str());
        throw;
    }
}

LTXC::UBI::UBIFlowNodeServant::UBIFlowNodeServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBIFlowNodeServant::uipcClassId;
}

LTXC::UBI::UBIFlowNodeServant::~UBIFlowNodeServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIFlowNodeServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBIFlowNodeServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
{
    switch (methodId)
    {
    case 3003593107U:
        {
        comms->readEndOfData();
        std::vector<std::string> methods;
        uipcGetInterfaceMethods(methods);
        comms->writeNoException();
        comms->writeArrayOfString(methods);
        comms->writeEndOfData();
        }
        break;
    case 4004447272U: // uipcPing()
        {
        comms->readEndOfData();
        comms->writeNoException();
        comms->writeEndOfData();
        }
        break;
    case 1680789294U: // GetData
        {
            LTXC::UBI::GetDataContext context;

            LTXC::UBI::AllFlowNodeData uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3797779838U:
                    uipcDecodeStruct(comms, context);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetData(std::move(context));
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            uipcEncodeStruct(comms, uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 3857032048U: // SetMajorId
        {
            std::string val;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2548021861U:
                    val = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMajorId(std::move(val));
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    case 4085172082U: // SetSyncPoint
        {
            bool val = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2548021861U:
                    val = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSyncPoint(val);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    case 2372883418U: // SetEnabled
        {
            std::string val;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2548021861U:
                    val = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetEnabled(std::move(val));
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    case 867401835U: // ClearCalibrationObject
        {

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                ClearCalibrationObject();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    case 433969500U: // SetPort
        {
            uint32_t port = 0;
            LTXC::UBI::UBIFlowNode node;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1133600204U:
                    port = comms->readUint();
                    break;
                case 2239752261U:
                    node = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetPort(port, node);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    case 3716267876U: // ClearPort
        {
            uint32_t port = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1133600204U:
                    port = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                ClearPort(port);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeEndOfData();
        }
    break;
    default:
        return UBIBaseSymbolServant::uipcDecodeMethodCall(comms, methodId);
    }
    return true;
}

void LTXC::UBI::UBIFlowNodeServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllFlowNodeData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("void SetMajorId(const std::string &)");
    methods.push_back("void SetSyncPoint(bool )");
    methods.push_back("void SetEnabled(const std::string &)");
    methods.push_back("void ClearCalibrationObject()");
    methods.push_back("void SetPort(uint32_t , const LTXC::UBI::UBIFlowNode &)");
    methods.push_back("void ClearPort(uint32_t )");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

