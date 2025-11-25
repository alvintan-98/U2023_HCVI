#include "SubFlowInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::AllSubFlowData::AllSubFlowData()
    : Nodes()
    , StartNode()
{
}

LTXC::UBI::AllSubFlowData::AllSubFlowData(const AllSubFlowData& rhs)
    : BaseDataType(rhs)
    , Nodes(rhs.Nodes)
    , StartNode(rhs.StartNode)
{
}

LTXC::UBI::AllSubFlowData::AllSubFlowData(const std::vector<LTXC::UBI::UBIReference> &Nodes, const LTXC::UBI::UBIReference &StartNode)
    : Nodes(Nodes)
    , StartNode(StartNode)
{
}

LTXC::UBI::AllSubFlowData& LTXC::UBI::AllSubFlowData::operator=(const AllSubFlowData& rhs)
{
    BaseDataType::operator=(rhs);
    Nodes = rhs.Nodes;
    StartNode = rhs.StartNode;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllSubFlowData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(6);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(3707513592U);
    comms->writeArrayHeader(arg.Nodes.size(), 's');
    for (size_t i1 = 0; i1 != arg.Nodes.size(); ++i1)
        uipcEncodeStruct(comms, arg.Nodes[i1]);
    comms->writeUint(3871130500U);
    uipcEncodeStruct(comms, arg.StartNode);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllSubFlowData &arg)
{
    arg.TransactionId = 0;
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
        case 3707513592U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Nodes.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Nodes[i4]);
            }
            break;
        case 3871130500U:
            uipcDecodeStruct(comms, arg.StartNode);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBISubFlow(LTXC::UBI::UBISubFlow::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBISubFlow::UBISubFlow() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBISubFlow::uipcClassId;
}

LTXC::UBI::UBISubFlow::UBISubFlow(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBISubFlow::uipcClassId, name))
{
}

LTXC::UBI::UBISubFlow::UBISubFlow(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBISubFlow::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBISubFlow &LTXC::UBI::UBISubFlow::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBISubFlow::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBISubFlow::~UBISubFlow()
{
}


LTXC::UBI::AllSubFlowData LTXC::UBI::UBISubFlow::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllSubFlowData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBISubFlow::GetData";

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

LTXC::UBI::UBISubFlowServant::UBISubFlowServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBISubFlowServant::uipcClassId;
}

LTXC::UBI::UBISubFlowServant::~UBISubFlowServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBISubFlowServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBISubFlowServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllSubFlowData uipcResult;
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
    default:
        return UBIBaseSymbolServant::uipcDecodeMethodCall(comms, methodId);
    }
    return true;
}

void LTXC::UBI::UBISubFlowServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllSubFlowData GetData(const LTXC::UBI::GetDataContext &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

