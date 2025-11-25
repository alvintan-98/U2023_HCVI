#include "BaseSymbolLookupInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::UBI::UBIBaseSymbolLookup::UBIBaseSymbolLookup() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolLookup::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolLookup::UBIBaseSymbolLookup(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbolLookup::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbolLookup::UBIBaseSymbolLookup(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolLookup::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbolLookup &LTXC::UBI::UBIBaseSymbolLookup::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolLookup::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbolLookup::~UBIBaseSymbolLookup()
{
}


std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolTypes()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4231866610U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::vector<uint32_t> uipcResult;
        uipcResult = comms->readArrayOfUint();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolTypes";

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


std::string LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolTypeName(uint32_t ClassId)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3941309885U);
        comms->writeUint(1);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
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
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolTypeName";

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


std::vector<LTXC::UBI::UBIReference> LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolList(uint32_t ClassId)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1138512191U);
        comms->writeUint(1);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        std::vector<LTXC::UBI::UBIReference> uipcResult;
        {
            size_t uipcLength3 = comms->readArrayHeader('s');
            uipcResult.resize(uipcLength3);
            for (size_t i3 = 0; i3 != uipcLength3; ++i3)
                uipcDecodeStruct(comms, uipcResult[i3]);
        }
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbolList";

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


LTXC::UBI::UBIBaseSymbol LTXC::UBI::UBIBaseSymbolLookup::LookupBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1917400843U);
        comms->writeUint(2);
        comms->writeUint(4262580536U); //Name
        comms->writeString(Name);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::UBIBaseSymbol uipcResult;
        uipcResult = comms->readObject();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::LookupBaseSymbol";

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


LTXC::UBI::UBIBaseSymbol LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1092668991U);
        comms->writeUint(2);
        comms->writeUint(4262580536U); //Name
        comms->writeString(Name);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::UBIBaseSymbol uipcResult;
        uipcResult = comms->readObject();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::GetBaseSymbol";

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


LTXC::UBI::UBIBaseSymbol LTXC::UBI::UBIBaseSymbolLookup::CreateBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3903005993U);
        comms->writeUint(2);
        comms->writeUint(4262580536U); //Name
        comms->writeString(Name);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::UBIBaseSymbol uipcResult;
        uipcResult = comms->readObject();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::CreateBaseSymbol";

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


LTXC::UBI::UBIBaseSymbol LTXC::UBI::UBIBaseSymbolLookup::CreateTemporaryBaseSymbol(const std::string &Name, uint32_t ClassId /**uipc classId of the object*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 391434634U);
        comms->writeUint(2);
        comms->writeUint(4262580536U); //Name
        comms->writeString(Name);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::UBIBaseSymbol uipcResult;
        uipcResult = comms->readObject();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::CreateTemporaryBaseSymbol";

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


LTXC::UBI::UBIBaseSymbol LTXC::UBI::UBIBaseSymbolLookup::CreateDuplicateBaseSymbol(const std::string &Name, const std::string &ExistingName, uint32_t ClassId /**uipc classId of the object */)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4241071013U);
        comms->writeUint(3);
        comms->writeUint(4262580536U); //Name
        comms->writeString(Name);
        comms->writeUint(2208643228U); //ExistingName
        comms->writeString(ExistingName);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
        comms->checkExceptions();
        LTXC::UBI::UBIBaseSymbol uipcResult;
        uipcResult = comms->readObject();
        comms->readEndOfData();
        return uipcResult;
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolLookup::CreateDuplicateBaseSymbol";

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

LTXC::UBI::UBIBaseSymbolLookupServant::UBIBaseSymbolLookupServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolLookupServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolLookupServant::~UBIBaseSymbolLookupServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolLookupServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolLookupServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 4231866610U: // GetBaseSymbolTypes
        {

            std::vector<uint32_t> uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                comms->readUint();
                comms->skipField();
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetBaseSymbolTypes();
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeArrayOfUint(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 3941309885U: // GetBaseSymbolTypeName
        {
            uint32_t ClassId = 0;

            std::string uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetBaseSymbolTypeName(ClassId);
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
    case 1138512191U: // GetBaseSymbolList
        {
            uint32_t ClassId = 0;

            std::vector<LTXC::UBI::UBIReference> uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetBaseSymbolList(ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeArrayHeader(uipcResult.size(), 's');
            for (size_t i3 = 0; i3 != uipcResult.size(); ++i3)
                uipcEncodeStruct(comms, uipcResult[i3]);
            comms->writeEndOfData();
        }
    break;
    case 1917400843U: // LookupBaseSymbol
        {
            std::string Name;
            uint32_t ClassId = 0;

            LTXC::UBI::UBIBaseSymbol uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4262580536U:
                    Name = comms->readString();
                    break;
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = LookupBaseSymbol(std::move(Name), ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeObject(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 1092668991U: // GetBaseSymbol
        {
            std::string Name;
            uint32_t ClassId = 0;

            LTXC::UBI::UBIBaseSymbol uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4262580536U:
                    Name = comms->readString();
                    break;
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetBaseSymbol(std::move(Name), ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeObject(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 3903005993U: // CreateBaseSymbol
        {
            std::string Name;
            uint32_t ClassId = 0;

            LTXC::UBI::UBIBaseSymbol uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4262580536U:
                    Name = comms->readString();
                    break;
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = CreateBaseSymbol(std::move(Name), ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeObject(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 391434634U: // CreateTemporaryBaseSymbol
        {
            std::string Name;
            uint32_t ClassId = 0;

            LTXC::UBI::UBIBaseSymbol uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4262580536U:
                    Name = comms->readString();
                    break;
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = CreateTemporaryBaseSymbol(std::move(Name), ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeObject(uipcResult);
            comms->writeEndOfData();
        }
    break;
    case 4241071013U: // CreateDuplicateBaseSymbol
        {
            std::string Name;
            std::string ExistingName;
            uint32_t ClassId = 0;

            LTXC::UBI::UBIBaseSymbol uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4262580536U:
                    Name = comms->readString();
                    break;
                case 2208643228U:
                    ExistingName = comms->readString();
                    break;
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = CreateDuplicateBaseSymbol(std::move(Name), std::move(ExistingName), ClassId);
            }
            catch (std::exception &exp)
            {
                comms->writeException(1998736919U, exp);
                break;
            }
            comms->writeNoException();
            comms->writeObject(uipcResult);
            comms->writeEndOfData();
        }
    break;
    default:
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolLookupServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("std::vector<uint32_t> GetBaseSymbolTypes()");
    methods.push_back("std::string GetBaseSymbolTypeName(uint32_t )");
    methods.push_back("std::vector<LTXC::UBI::UBIReference> GetBaseSymbolList(uint32_t )");
    methods.push_back("LTXC::UBI::UBIBaseSymbol LookupBaseSymbol(const std::string &, uint32_t )");
    methods.push_back("LTXC::UBI::UBIBaseSymbol GetBaseSymbol(const std::string &, uint32_t )");
    methods.push_back("LTXC::UBI::UBIBaseSymbol CreateBaseSymbol(const std::string &, uint32_t )");
    methods.push_back("LTXC::UBI::UBIBaseSymbol CreateTemporaryBaseSymbol(const std::string &, uint32_t )");
    methods.push_back("LTXC::UBI::UBIBaseSymbol CreateDuplicateBaseSymbol(const std::string &, const std::string &, uint32_t )");
}

