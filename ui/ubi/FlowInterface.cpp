#include "FlowInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::flow_entry_point arg)
{
    switch (arg)
    {
    case LTXC::UBI::flow_entry_point::ON_START:
        comms->writeUint(3531397900U);
        break;
    case LTXC::UBI::flow_entry_point::ON_RESTART:
        comms->writeUint(1404899015U);
        break;
    case LTXC::UBI::flow_entry_point::ON_LOAD:
        comms->writeUint(2464759645U);
        break;
    case LTXC::UBI::flow_entry_point::ON_UNLOAD:
        comms->writeUint(2281650208U);
        break;
    case LTXC::UBI::flow_entry_point::ON_RESET:
        comms->writeUint(496513486U);
        break;
    case LTXC::UBI::flow_entry_point::ON_RUNTIME_ERROR:
        comms->writeUint(2753459787U);
        break;
    case LTXC::UBI::flow_entry_point::ON_HALT:
        comms->writeUint(3205294889U);
        break;
    case LTXC::UBI::flow_entry_point::ON_FAULT:
        comms->writeUint(3537195040U);
        break;
    case LTXC::UBI::flow_entry_point::ON_POWERDOWN:
        comms->writeUint(2281103915U);
        break;
    case LTXC::UBI::flow_entry_point::ON_BEGIN_LOT:
        comms->writeUint(3677076934U);
        break;
    case LTXC::UBI::flow_entry_point::ON_END_LOT:
        comms->writeUint(1769369496U);
        break;
    case LTXC::UBI::flow_entry_point::ON_DEBUG:
        comms->writeUint(564185380U);
        break;
    case LTXC::UBI::flow_entry_point::ON_GPIB_SRQ:
        comms->writeUint(1613973014U);
        break;
    case LTXC::UBI::flow_entry_point::ON_INIT_FLOW:
        comms->writeUint(50045640U);
        break;
    case LTXC::UBI::flow_entry_point::ON_AFTER_BIN:
        comms->writeUint(1231800765U);
        break;
    case LTXC::UBI::flow_entry_point::START_OF_WAFER:
        comms->writeUint(716931520U);
        break;
    case LTXC::UBI::flow_entry_point::END_OF_WAFER:
        comms->writeUint(2462605650U);
        break;
    case LTXC::UBI::flow_entry_point::BIN_OVERFLOW:
        comms->writeUint(3489636030U);
        break;
    case LTXC::UBI::flow_entry_point::SUSPEND:
        comms->writeUint(246851456U);
        break;
    case LTXC::UBI::flow_entry_point::RESUME:
        comms->writeUint(2419660582U);
        break;
    case LTXC::UBI::flow_entry_point::USR_CAL:
        comms->writeUint(1408409614U);
        break;
    case LTXC::UBI::flow_entry_point::ON_END_OF_SITE:
        comms->writeUint(1217780942U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_0:
        comms->writeUint(581136589U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_1:
        comms->writeUint(1436827739U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_2:
        comms->writeUint(3433894369U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_3:
        comms->writeUint(3148489079U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_4:
        comms->writeUint(634303700U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_5:
        comms->writeUint(1388938306U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_6:
        comms->writeUint(3418412536U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_7:
        comms->writeUint(3167217006U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_8:
        comms->writeUint(746125567U);
        break;
    case LTXC::UBI::flow_entry_point::USR_DEF_9:
        comms->writeUint(1535101033U);
        break;
    case LTXC::UBI::flow_entry_point::LAST_EVENT:
        comms->writeUint(1440097461U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::flow_entry_point &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 3531397900U:
        result = LTXC::UBI::flow_entry_point::ON_START;
        break;
    case 1404899015U:
        result = LTXC::UBI::flow_entry_point::ON_RESTART;
        break;
    case 2464759645U:
        result = LTXC::UBI::flow_entry_point::ON_LOAD;
        break;
    case 2281650208U:
        result = LTXC::UBI::flow_entry_point::ON_UNLOAD;
        break;
    case 496513486U:
        result = LTXC::UBI::flow_entry_point::ON_RESET;
        break;
    case 2753459787U:
        result = LTXC::UBI::flow_entry_point::ON_RUNTIME_ERROR;
        break;
    case 3205294889U:
        result = LTXC::UBI::flow_entry_point::ON_HALT;
        break;
    case 3537195040U:
        result = LTXC::UBI::flow_entry_point::ON_FAULT;
        break;
    case 2281103915U:
        result = LTXC::UBI::flow_entry_point::ON_POWERDOWN;
        break;
    case 3677076934U:
        result = LTXC::UBI::flow_entry_point::ON_BEGIN_LOT;
        break;
    case 1769369496U:
        result = LTXC::UBI::flow_entry_point::ON_END_LOT;
        break;
    case 564185380U:
        result = LTXC::UBI::flow_entry_point::ON_DEBUG;
        break;
    case 1613973014U:
        result = LTXC::UBI::flow_entry_point::ON_GPIB_SRQ;
        break;
    case 50045640U:
        result = LTXC::UBI::flow_entry_point::ON_INIT_FLOW;
        break;
    case 1231800765U:
        result = LTXC::UBI::flow_entry_point::ON_AFTER_BIN;
        break;
    case 716931520U:
        result = LTXC::UBI::flow_entry_point::START_OF_WAFER;
        break;
    case 2462605650U:
        result = LTXC::UBI::flow_entry_point::END_OF_WAFER;
        break;
    case 3489636030U:
        result = LTXC::UBI::flow_entry_point::BIN_OVERFLOW;
        break;
    case 246851456U:
        result = LTXC::UBI::flow_entry_point::SUSPEND;
        break;
    case 2419660582U:
        result = LTXC::UBI::flow_entry_point::RESUME;
        break;
    case 1408409614U:
        result = LTXC::UBI::flow_entry_point::USR_CAL;
        break;
    case 1217780942U:
        result = LTXC::UBI::flow_entry_point::ON_END_OF_SITE;
        break;
    case 581136589U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_0;
        break;
    case 1436827739U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_1;
        break;
    case 3433894369U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_2;
        break;
    case 3148489079U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_3;
        break;
    case 634303700U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_4;
        break;
    case 1388938306U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_5;
        break;
    case 3418412536U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_6;
        break;
    case 3167217006U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_7;
        break;
    case 746125567U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_8;
        break;
    case 1535101033U:
        result = LTXC::UBI::flow_entry_point::USR_DEF_9;
        break;
    case 1440097461U:
        result = LTXC::UBI::flow_entry_point::LAST_EVENT;
        break;
    }
}

LTXC::UBI::AllFlowData::AllFlowData()
    : EntrySubFlows()
    , ProgramConfig()
{
}

LTXC::UBI::AllFlowData::AllFlowData(const AllFlowData& rhs)
    : BaseDataType(rhs)
    , EntrySubFlows(rhs.EntrySubFlows)
    , ProgramConfig(rhs.ProgramConfig)
{
}

LTXC::UBI::AllFlowData::AllFlowData(const std::vector<LTXC::UBI::UBIReference> &EntrySubFlows, const LTXC::UBI::UBIReference &ProgramConfig)
    : EntrySubFlows(EntrySubFlows)
    , ProgramConfig(ProgramConfig)
{
}

LTXC::UBI::AllFlowData& LTXC::UBI::AllFlowData::operator=(const AllFlowData& rhs)
{
    BaseDataType::operator=(rhs);
    EntrySubFlows = rhs.EntrySubFlows;
    ProgramConfig = rhs.ProgramConfig;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllFlowData &arg)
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
    comms->writeUint(3800947062U);
    comms->writeArrayHeader(arg.EntrySubFlows.size(), 's');
    for (size_t i1 = 0; i1 != arg.EntrySubFlows.size(); ++i1)
        uipcEncodeStruct(comms, arg.EntrySubFlows[i1]);
    comms->writeUint(1946812117U);
    uipcEncodeStruct(comms, arg.ProgramConfig);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllFlowData &arg)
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
        case 3800947062U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.EntrySubFlows.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.EntrySubFlows[i4]);
            }
            break;
        case 1946812117U:
            uipcDecodeStruct(comms, arg.ProgramConfig);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBIFlow(LTXC::UBI::UBIFlow::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBIFlow::UBIFlow() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBIFlow::uipcClassId;
}

LTXC::UBI::UBIFlow::UBIFlow(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBIFlow::uipcClassId, name))
{
}

LTXC::UBI::UBIFlow::UBIFlow(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIFlow::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIFlow &LTXC::UBI::UBIFlow::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIFlow::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIFlow::~UBIFlow()
{
}


LTXC::UBI::AllFlowData LTXC::UBI::UBIFlow::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllFlowData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlow::GetData";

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


void LTXC::UBI::UBIFlow::PutStringEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const std::string &subflow)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3397576058U);
        comms->writeUint(2);
        comms->writeUint(2405684264U); //entryPoint
        uipcEncodeEnum(comms, entryPoint);
        comms->writeUint(2339742971U); //subflow
        comms->writeString(subflow);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlow::PutStringEntryPoint";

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


void LTXC::UBI::UBIFlow::PutObjectEntryPoint(LTXC::UBI::flow_entry_point entryPoint, const LTXC::Uipc::Object &subflow)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2348120852U);
        comms->writeUint(2);
        comms->writeUint(2405684264U); //entryPoint
        uipcEncodeEnum(comms, entryPoint);
        comms->writeUint(2339742971U); //subflow
        comms->writeObject(subflow);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlow::PutObjectEntryPoint";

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


void LTXC::UBI::UBIFlow::SetProgramConfig(const std::string &funcCall)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4096608418U);
        comms->writeUint(1);
        comms->writeUint(1818408306U); //funcCall
        comms->writeString(funcCall);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIFlow::SetProgramConfig";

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

LTXC::UBI::UBIFlowServant::UBIFlowServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBIFlowServant::uipcClassId;
}

LTXC::UBI::UBIFlowServant::~UBIFlowServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIFlowServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBIFlowServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllFlowData uipcResult;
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
    case 3397576058U: // PutStringEntryPoint
        {
            LTXC::UBI::flow_entry_point entryPoint = LTXC::UBI::flow_entry_point::ON_START;
            std::string subflow;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2405684264U:
                    uipcDecodeEnum(comms, entryPoint);
                    break;
                case 2339742971U:
                    subflow = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                PutStringEntryPoint(entryPoint, std::move(subflow));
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
    case 2348120852U: // PutObjectEntryPoint
        {
            LTXC::UBI::flow_entry_point entryPoint = LTXC::UBI::flow_entry_point::ON_START;
            LTXC::Uipc::Object subflow;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2405684264U:
                    uipcDecodeEnum(comms, entryPoint);
                    break;
                case 2339742971U:
                    subflow = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                PutObjectEntryPoint(entryPoint, subflow);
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
    case 4096608418U: // SetProgramConfig
        {
            std::string funcCall;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1818408306U:
                    funcCall = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetProgramConfig(std::move(funcCall));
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

void LTXC::UBI::UBIFlowServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllFlowData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("void PutStringEntryPoint(LTXC::UBI::flow_entry_point , const std::string &)");
    methods.push_back("void PutObjectEntryPoint(LTXC::UBI::flow_entry_point , const LTXC::Uipc::Object &)");
    methods.push_back("void SetProgramConfig(const std::string &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

