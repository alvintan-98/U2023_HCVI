#include "BaseSymbolInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::BaseDataType::BaseDataType()
    : TransactionId()
    , Name()
    , DisplayName()
    , Comment()
{
}

LTXC::UBI::BaseDataType::BaseDataType(const BaseDataType& rhs)
    : TransactionId(rhs.TransactionId)
    , Name(rhs.Name)
    , DisplayName(rhs.DisplayName)
    , Comment(rhs.Comment)
{
}

LTXC::UBI::BaseDataType::BaseDataType(uint64_t TransactionId, const std::string &Name, const std::string &DisplayName, const std::string &Comment)
    : TransactionId(TransactionId)
    , Name(Name)
    , DisplayName(DisplayName)
    , Comment(Comment)
{
}

LTXC::UBI::BaseDataType& LTXC::UBI::BaseDataType::operator=(const BaseDataType& rhs)
{
    TransactionId = rhs.TransactionId;
    Name = rhs.Name.c_str();
    DisplayName = rhs.DisplayName.c_str();
    Comment = rhs.Comment.c_str();
    return *this;
}

void uipcEncodeStruct(LTXC::Uipc::Comms *comms, const LTXC::UBI::BaseDataType &arg)
{
    comms->writeFieldId('s');
    comms->writeUint(4);
    comms->writeUint(1904900833U);
    comms->writeUlong(arg.TransactionId);
    comms->writeUint(4262580536U);
    comms->writeString(arg.Name);
    comms->writeUint(3786665039U);
    comms->writeString(arg.DisplayName);
    comms->writeUint(1539927024U);
    comms->writeString(arg.Comment);
}

void uipcDecodeStruct(LTXC::Uipc::Comms *comms, LTXC::UBI::BaseDataType &arg)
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
        default:
            comms->skipField();
            break;
        }
    }
}

LTXC::UBI::UBIBaseSymbol::UBIBaseSymbol() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbol::uipcClassId;
}

LTXC::UBI::UBIBaseSymbol::UBIBaseSymbol(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbol::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbol::UBIBaseSymbol(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbol::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbol &LTXC::UBI::UBIBaseSymbol::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbol::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbol::~UBIBaseSymbol()
{
}


void LTXC::UBI::UBIBaseSymbol::Destruct()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 439027377U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::Destruct";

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


int32_t LTXC::UBI::UBIBaseSymbol::GetType()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1157852004U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        int32_t uipcResult = 0;
        uipcResult = comms->readInt();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::GetType";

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


std::string LTXC::UBI::UBIBaseSymbol::GetName()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2550022731U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::string uipcResult;
        uipcResult = comms->readString();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::GetName";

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


std::string LTXC::UBI::UBIBaseSymbol::GetComment()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1739037600U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::string uipcResult;
        uipcResult = comms->readString();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::GetComment";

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


void LTXC::UBI::UBIBaseSymbol::SetComment(const std::string &comment)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1239595570U);
        comms->writeUint(1);
        comms->writeUint(2490651244U); //comment
        comms->writeString(comment);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::SetComment";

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


void LTXC::UBI::UBIBaseSymbol::Rename(const std::string &name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3727774072U);
        comms->writeUint(1);
        comms->writeUint(1579384326U); //name
        comms->writeString(name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbol::Rename";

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

LTXC::UBI::UBIBaseSymbolServant::UBIBaseSymbolServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolServant::~UBIBaseSymbolServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 439027377U: // Destruct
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
                Destruct();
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
    case 1157852004U: // GetType
        {

            int32_t uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetType();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeInt(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 2550022731U: // GetName
        {

            std::string uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetName();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeString(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 1739037600U: // GetComment
        {

            std::string uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetComment();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeString(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 1239595570U: // SetComment
        {
            std::string comment;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2490651244U:
                    comment = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetComment(std::move(comment));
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
    case 3727774072U: // Rename
        {
            std::string name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1579384326U:
                    name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Rename(std::move(name));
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
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Destruct()");
    methods.push_back("int32_t GetType()");
    methods.push_back("std::string GetName()");
    methods.push_back("std::string GetComment()");
    methods.push_back("void SetComment(const std::string &)");
    methods.push_back("void Rename(const std::string &)");
}

