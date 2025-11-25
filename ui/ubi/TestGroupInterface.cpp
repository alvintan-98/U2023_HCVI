#include "TestGroupInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::TestGroupPort::TestGroupPort()
    : Expr()
    , Action()
{
}

LTXC::UBI::TestGroupPort::TestGroupPort(const TestGroupPort& rhs)
    : Expr(rhs.Expr)
    , Action(rhs.Action)
{
}

LTXC::UBI::TestGroupPort::TestGroupPort(const LTXC::UBI::ExpressionValue &Expr, const LTXC::UBI::ExpressionValue &Action)
    : Expr(Expr)
    , Action(Action)
{
}

LTXC::UBI::TestGroupPort& LTXC::UBI::TestGroupPort::operator=(const TestGroupPort& rhs)
{
    Expr = rhs.Expr;
    Action = rhs.Action;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupPort &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(1180182301U);
    uipcEncodeStruct(comms, arg.Expr);
    comms->writeUint(1080068516U);
    uipcEncodeStruct(comms, arg.Action);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupPort &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 1180182301U:
            uipcDecodeStruct(comms, arg.Expr);
            break;
        case 1080068516U:
            uipcDecodeStruct(comms, arg.Action);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::TestGroupBlock::TestGroupBlock()
    : Title()
    , Enabled()
    , ExecObjectName()
    , Value()
    , Result()
    , ContinueOnFail()
{
}

LTXC::UBI::TestGroupBlock::TestGroupBlock(const TestGroupBlock& rhs)
    : Title(rhs.Title)
    , Enabled(rhs.Enabled)
    , ExecObjectName(rhs.ExecObjectName)
    , Value(rhs.Value)
    , Result(rhs.Result)
    , ContinueOnFail(rhs.ContinueOnFail)
{
}

LTXC::UBI::TestGroupBlock::TestGroupBlock(const std::string &Title, const LTXC::UBI::ExpressionValue &Enabled, const std::string &ExecObjectName, const LTXC::UBI::ExpressionValue &Value, const LTXC::UBI::ExpressionValue &Result, const LTXC::UBI::ExpressionValue &ContinueOnFail)
    : Title(Title)
    , Enabled(Enabled)
    , ExecObjectName(ExecObjectName)
    , Value(Value)
    , Result(Result)
    , ContinueOnFail(ContinueOnFail)
{
}

LTXC::UBI::TestGroupBlock& LTXC::UBI::TestGroupBlock::operator=(const TestGroupBlock& rhs)
{
    Title = rhs.Title.c_str();
    Enabled = rhs.Enabled;
    ExecObjectName = rhs.ExecObjectName.c_str();
    Value = rhs.Value;
    Result = rhs.Result;
    ContinueOnFail = rhs.ContinueOnFail;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupBlock &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(6);
    comms->writeUint(3942078319U);
    comms->writeString(arg.Title);
    comms->writeUint(2672067096U);
    uipcEncodeStruct(comms, arg.Enabled);
    comms->writeUint(1433910130U);
    comms->writeString(arg.ExecObjectName);
    comms->writeUint(3702945584U);
    uipcEncodeStruct(comms, arg.Value);
    comms->writeUint(348570661U);
    uipcEncodeStruct(comms, arg.Result);
    comms->writeUint(289970469U);
    uipcEncodeStruct(comms, arg.ContinueOnFail);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupBlock &arg)
{
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 3942078319U:
            arg.Title = comms->readString();
            break;
        case 2672067096U:
            uipcDecodeStruct(comms, arg.Enabled);
            break;
        case 1433910130U:
            arg.ExecObjectName = comms->readString();
            break;
        case 3702945584U:
            uipcDecodeStruct(comms, arg.Value);
            break;
        case 348570661U:
            uipcDecodeStruct(comms, arg.Result);
            break;
        case 289970469U:
            uipcDecodeStruct(comms, arg.ContinueOnFail);
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::TestGroupResult::TestGroupResult()
    : Name()
    , Enabled()
{
}

LTXC::UBI::TestGroupResult::TestGroupResult(const TestGroupResult& rhs)
    : Name(rhs.Name)
    , Enabled(rhs.Enabled)
{
}

LTXC::UBI::TestGroupResult::TestGroupResult(const std::string &Name, bool Enabled)
    : Name(Name)
    , Enabled(Enabled)
{
}

LTXC::UBI::TestGroupResult& LTXC::UBI::TestGroupResult::operator=(const TestGroupResult& rhs)
{
    Name = rhs.Name.c_str();
    Enabled = rhs.Enabled;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::TestGroupResult &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(2);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(2672067096U);
    comms->writeBool(arg.Enabled);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::TestGroupResult &arg)
{
    arg.Enabled = false;
    comms->checkFieldId('s');
    uint32_t length = comms->readUint();
    for (uint32_t i = 0; i != length; ++i)
    {
        uint32_t member = comms->readUint();
        switch (member)
        {
        case 4262580536U:
            arg.Name = comms->readString();
            break;
        case 2672067096U:
            arg.Enabled = comms->readBool();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::AllTestGroupData::AllTestGroupData()
    : EntryObjects()
    , ExitObjects()
    , SpecMasks()
    , ResultExpr()
    , TestResult()
    , InheritGroup()
    , Specs()
    , Enabled()
    , MajorId()
    , Ports()
    , Blocks()
    , BlockNames()
    , Results()
{
}

LTXC::UBI::AllTestGroupData::AllTestGroupData(const AllTestGroupData& rhs)
    : BaseDataType(rhs)
    , EntryObjects(rhs.EntryObjects)
    , ExitObjects(rhs.ExitObjects)
    , SpecMasks(rhs.SpecMasks)
    , ResultExpr(rhs.ResultExpr)
    , TestResult(rhs.TestResult)
    , InheritGroup(rhs.InheritGroup)
    , Specs(rhs.Specs)
    , Enabled(rhs.Enabled)
    , MajorId(rhs.MajorId)
    , Ports(rhs.Ports)
    , Blocks(rhs.Blocks)
    , BlockNames(rhs.BlockNames)
    , Results(rhs.Results)
{
}

LTXC::UBI::AllTestGroupData::AllTestGroupData(const std::vector<LTXC::UBI::UBIReference> &EntryObjects, const std::vector<LTXC::UBI::UBIReference> &ExitObjects, const std::vector<LTXC::UBI::UBIReference> &SpecMasks, const LTXC::UBI::ExpressionValue &ResultExpr, const LTXC::UBI::ExpressionValue &TestResult, const LTXC::UBI::UBIReference &InheritGroup, const std::vector<LTXC::UBI::FlowNodeSpecCategory> &Specs, const LTXC::UBI::ExpressionValue &Enabled, const LTXC::UBI::ExpressionValue &MajorId, const std::vector<LTXC::UBI::TestGroupPort> &Ports, const std::vector<LTXC::UBI::TestGroupBlock> &Blocks, const std::vector<std::string> &BlockNames, const std::vector<LTXC::UBI::TestGroupResult> &Results)
    : EntryObjects(EntryObjects)
    , ExitObjects(ExitObjects)
    , SpecMasks(SpecMasks)
    , ResultExpr(ResultExpr)
    , TestResult(TestResult)
    , InheritGroup(InheritGroup)
    , Specs(Specs)
    , Enabled(Enabled)
    , MajorId(MajorId)
    , Ports(Ports)
    , Blocks(Blocks)
    , BlockNames(BlockNames)
    , Results(Results)
{
}

LTXC::UBI::AllTestGroupData& LTXC::UBI::AllTestGroupData::operator=(const AllTestGroupData& rhs)
{
    BaseDataType::operator=(rhs);
    EntryObjects = rhs.EntryObjects;
    ExitObjects = rhs.ExitObjects;
    SpecMasks = rhs.SpecMasks;
    ResultExpr = rhs.ResultExpr;
    TestResult = rhs.TestResult;
    InheritGroup = rhs.InheritGroup;
    Specs = rhs.Specs;
    Enabled = rhs.Enabled;
    MajorId = rhs.MajorId;
    Ports = rhs.Ports;
    Blocks = rhs.Blocks;
    BlockNames = rhs.BlockNames;
    Results = rhs.Results;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllTestGroupData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(17);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(2744440234U);
    comms->writeArrayHeader(arg.EntryObjects.size(), 's');
    for (size_t i1 = 0; i1 != arg.EntryObjects.size(); ++i1)
        uipcEncodeStruct(comms, arg.EntryObjects[i1]);
    comms->writeUint(286737321U);
    comms->writeArrayHeader(arg.ExitObjects.size(), 's');
    for (size_t i1 = 0; i1 != arg.ExitObjects.size(); ++i1)
        uipcEncodeStruct(comms, arg.ExitObjects[i1]);
    comms->writeUint(1814277702U);
    comms->writeArrayHeader(arg.SpecMasks.size(), 's');
    for (size_t i1 = 0; i1 != arg.SpecMasks.size(); ++i1)
        uipcEncodeStruct(comms, arg.SpecMasks[i1]);
    comms->writeUint(3228099128U);
    uipcEncodeStruct(comms, arg.ResultExpr);
    comms->writeUint(3665661282U);
    uipcEncodeStruct(comms, arg.TestResult);
    comms->writeUint(179452559U);
    uipcEncodeStruct(comms, arg.InheritGroup);
    comms->writeUint(460256179U);
    comms->writeArrayHeader(arg.Specs.size(), 's');
    for (size_t i1 = 0; i1 != arg.Specs.size(); ++i1)
        uipcEncodeStruct(comms, arg.Specs[i1]);
    comms->writeUint(2672067096U);
    uipcEncodeStruct(comms, arg.Enabled);
    comms->writeUint(4157502130U);
    uipcEncodeStruct(comms, arg.MajorId);
    comms->writeUint(1214185417U);
    comms->writeArrayHeader(arg.Ports.size(), 's');
    for (size_t i1 = 0; i1 != arg.Ports.size(); ++i1)
        uipcEncodeStruct(comms, arg.Ports[i1]);
    comms->writeUint(3376517198U);
    comms->writeArrayHeader(arg.Blocks.size(), 's');
    for (size_t i1 = 0; i1 != arg.Blocks.size(); ++i1)
        uipcEncodeStruct(comms, arg.Blocks[i1]);
    comms->writeUint(3890497524U);
    comms->writeArrayOfString(arg.BlockNames);
    comms->writeUint(1344200072U);
    comms->writeArrayHeader(arg.Results.size(), 's');
    for (size_t i1 = 0; i1 != arg.Results.size(); ++i1)
        uipcEncodeStruct(comms, arg.Results[i1]);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllTestGroupData &arg)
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
        case 2744440234U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.EntryObjects.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.EntryObjects[i4]);
            }
            break;
        case 286737321U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.ExitObjects.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.ExitObjects[i4]);
            }
            break;
        case 1814277702U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.SpecMasks.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.SpecMasks[i4]);
            }
            break;
        case 3228099128U:
            uipcDecodeStruct(comms, arg.ResultExpr);
            break;
        case 3665661282U:
            uipcDecodeStruct(comms, arg.TestResult);
            break;
        case 179452559U:
            uipcDecodeStruct(comms, arg.InheritGroup);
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
        case 1214185417U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Ports.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Ports[i4]);
            }
            break;
        case 3376517198U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Blocks.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Blocks[i4]);
            }
            break;
        case 3890497524U:
            arg.BlockNames = comms->readArrayOfString();
            break;
        case 1344200072U:
            {
                size_t uipcLength4 = comms->readArrayHeader('s');
                arg.Results.resize(uipcLength4);
                for (size_t i4 = 0; i4 != uipcLength4; ++i4)
                    uipcDecodeStruct(comms, arg.Results[i4]);
            }
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBITestGroup(LTXC::UBI::UBITestGroup::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBITestGroup::UBITestGroup() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBITestGroup::uipcClassId;
}

LTXC::UBI::UBITestGroup::UBITestGroup(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBITestGroup::uipcClassId, name))
{
}

LTXC::UBI::UBITestGroup::UBITestGroup(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBITestGroup::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBITestGroup &LTXC::UBI::UBITestGroup::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBITestGroup::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBITestGroup::~UBITestGroup()
{
}


LTXC::UBI::AllTestGroupData LTXC::UBI::UBITestGroup::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllTestGroupData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBITestGroup::GetData";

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

LTXC::UBI::UBITestGroupServant::UBITestGroupServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBITestGroupServant::uipcClassId;
}

LTXC::UBI::UBITestGroupServant::~UBITestGroupServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBITestGroupServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBITestGroupServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllTestGroupData uipcResult;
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

void LTXC::UBI::UBITestGroupServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllTestGroupData GetData(const LTXC::UBI::GetDataContext &)");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

