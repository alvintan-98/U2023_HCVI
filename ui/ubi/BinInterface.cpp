#include "BinInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::AllBinData::AllBinData()
    : HwBin()
    , SwBin()
    , Count()
    , MaxCount()
    , BinType()
    , OverFlow()
    , ColorMapIndex()
{
}

LTXC::UBI::AllBinData::AllBinData(const AllBinData& rhs)
    : BaseDataType(rhs)
    , HwBin(rhs.HwBin)
    , SwBin(rhs.SwBin)
    , Count(rhs.Count)
    , MaxCount(rhs.MaxCount)
    , BinType(rhs.BinType)
    , OverFlow(rhs.OverFlow)
    , ColorMapIndex(rhs.ColorMapIndex)
{
}

LTXC::UBI::AllBinData::AllBinData(int32_t HwBin, int32_t SwBin, int32_t Count, int32_t MaxCount, bool BinType, bool OverFlow, int32_t ColorMapIndex)
    : HwBin(HwBin)
    , SwBin(SwBin)
    , Count(Count)
    , MaxCount(MaxCount)
    , BinType(BinType)
    , OverFlow(OverFlow)
    , ColorMapIndex(ColorMapIndex)
{
}

LTXC::UBI::AllBinData& LTXC::UBI::AllBinData::operator=(const AllBinData& rhs)
{
    BaseDataType::operator=(rhs);
    HwBin = rhs.HwBin;
    SwBin = rhs.SwBin;
    Count = rhs.Count;
    MaxCount = rhs.MaxCount;
    BinType = rhs.BinType;
    OverFlow = rhs.OverFlow;
    ColorMapIndex = rhs.ColorMapIndex;
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::AllBinData &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(11);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
    comms->writeUint(895662511U);
    comms->writeInt(arg.HwBin);
    comms->writeUint(575807292U);
    comms->writeInt(arg.SwBin);
    comms->writeUint(1142451046U);
    comms->writeInt(arg.Count);
    comms->writeUint(2670746835U);
    comms->writeInt(arg.MaxCount);
    comms->writeUint(1252592539U);
    comms->writeBool(arg.BinType);
    comms->writeUint(314204461U);
    comms->writeBool(arg.OverFlow);
    comms->writeUint(3798588027U);
    comms->writeInt(arg.ColorMapIndex);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::AllBinData &arg)
{
    arg.TransactionId = 0;
    arg.HwBin = 0;
    arg.SwBin = 0;
    arg.Count = 0;
    arg.MaxCount = 0;
    arg.BinType = false;
    arg.OverFlow = false;
    arg.ColorMapIndex = 0;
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
        case 895662511U:
            arg.HwBin = comms->readInt();
            break;
        case 575807292U:
            arg.SwBin = comms->readInt();
            break;
        case 1142451046U:
            arg.Count = comms->readInt();
            break;
        case 2670746835U:
            arg.MaxCount = comms->readInt();
            break;
        case 1252592539U:
            arg.BinType = comms->readBool();
            break;
        case 314204461U:
            arg.OverFlow = comms->readBool();
            break;
        case 3798588027U:
            arg.ColorMapIndex = comms->readInt();
            break;
        default:
            comms->skipField();
            break;
        }
    }
}

static LTXC::Uipc::ClassHierarchy uipcUBIBin(LTXC::UBI::UBIBin::uipcClassId, {LTXC::UBI::UBIBaseSymbol::uipcClassId});

LTXC::UBI::UBIBin::UBIBin() : LTXC::UBI::UBIBaseSymbol()
{
    oref->classId = LTXC::UBI::UBIBin::uipcClassId;
}

LTXC::UBI::UBIBin::UBIBin(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::UBI::UBIBaseSymbol(server.getNamedObject(LTXC::UBI::UBIBin::uipcClassId, name))
{
}

LTXC::UBI::UBIBin::UBIBin(const LTXC::Uipc::Object &obj) : LTXC::UBI::UBIBaseSymbol(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBin::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBin &LTXC::UBI::UBIBin::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBin::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::UBI::UBIBaseSymbol::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBin::~UBIBin()
{
}


LTXC::UBI::AllBinData LTXC::UBI::UBIBin::GetData(const LTXC::UBI::GetDataContext &context)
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
        LTXC::UBI::AllBinData uipcResult;
        uipcDecodeStruct(comms, uipcResult);
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::GetData";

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


void LTXC::UBI::UBIBin::SetComment(const std::string &Comment)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1239595570U);
        comms->writeUint(1);
        comms->writeUint(1539927024U); //Comment
        comms->writeString(Comment);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetComment";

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


void LTXC::UBI::UBIBin::SetHwBin(int32_t BinNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 83249515U);
        comms->writeUint(1);
        comms->writeUint(2814816084U); //BinNum
        comms->writeInt(BinNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetHwBin";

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


void LTXC::UBI::UBIBin::SetSwBin(int32_t BinNum)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 331804664U);
        comms->writeUint(1);
        comms->writeUint(2814816084U); //BinNum
        comms->writeInt(BinNum);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetSwBin";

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


void LTXC::UBI::UBIBin::SetMaxCount(int32_t Count)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3930641566U);
        comms->writeUint(1);
        comms->writeUint(1142451046U); //Count
        comms->writeInt(Count);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetMaxCount";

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


void LTXC::UBI::UBIBin::SetBinType(bool IsPass)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1484970585U);
        comms->writeUint(1);
        comms->writeUint(1759626270U); //IsPass
        comms->writeBool(IsPass);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetBinType";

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


void LTXC::UBI::UBIBin::SetOverFlow(bool IsByPass)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1740826976U);
        comms->writeUint(1);
        comms->writeUint(1998864838U); //IsByPass
        comms->writeBool(IsByPass);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetOverFlow";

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


void LTXC::UBI::UBIBin::SetColorMapIndex(int32_t Index)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1649241100U);
        comms->writeUint(1);
        comms->writeUint(1102202885U); //Index
        comms->writeInt(Index);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBin::SetColorMapIndex";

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

LTXC::UBI::UBIBinServant::UBIBinServant() : UBIBaseSymbolServant()
{
    oref->classId = LTXC::UBI::UBIBinServant::uipcClassId;
}

LTXC::UBI::UBIBinServant::~UBIBinServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBinServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    result.push_back(1202818133U);
    return result;
}

bool LTXC::UBI::UBIBinServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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

            LTXC::UBI::AllBinData uipcResult;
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
    case 1239595570U: // SetComment
        {
            std::string Comment;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1539927024U:
                    Comment = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetComment(std::move(Comment));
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
    case 83249515U: // SetHwBin
        {
            int32_t BinNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2814816084U:
                    BinNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetHwBin(BinNum);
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
    case 331804664U: // SetSwBin
        {
            int32_t BinNum = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2814816084U:
                    BinNum = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetSwBin(BinNum);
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
    case 3930641566U: // SetMaxCount
        {
            int32_t Count = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1142451046U:
                    Count = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMaxCount(Count);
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
    case 1484970585U: // SetBinType
        {
            bool IsPass = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1759626270U:
                    IsPass = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetBinType(IsPass);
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
    case 1740826976U: // SetOverFlow
        {
            bool IsByPass = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1998864838U:
                    IsByPass = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetOverFlow(IsByPass);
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
    case 1649241100U: // SetColorMapIndex
        {
            int32_t Index = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1102202885U:
                    Index = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetColorMapIndex(Index);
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

void LTXC::UBI::UBIBinServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("LTXC::UBI::AllBinData GetData(const LTXC::UBI::GetDataContext &)");
    methods.push_back("void SetComment(const std::string &)");
    methods.push_back("void SetHwBin(int32_t )");
    methods.push_back("void SetSwBin(int32_t )");
    methods.push_back("void SetMaxCount(int32_t )");
    methods.push_back("void SetBinType(bool )");
    methods.push_back("void SetOverFlow(bool )");
    methods.push_back("void SetColorMapIndex(int32_t )");
UBIBaseSymbolServant::uipcGetInterfaceMethods(methods);
}

