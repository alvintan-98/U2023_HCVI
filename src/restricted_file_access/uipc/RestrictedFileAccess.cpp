#include "RestrictedFileAccess.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

stgcore::RestrictedFileAccess::Notifications::Notifications() : LTXC::Uipc::Client()
{
    oref->classId = stgcore::RestrictedFileAccess::Notifications::uipcClassId;
}

stgcore::RestrictedFileAccess::Notifications::Notifications(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(stgcore::RestrictedFileAccess::Notifications::uipcClassId, name))
{
}

stgcore::RestrictedFileAccess::Notifications::Notifications(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::RestrictedFileAccess::Notifications::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

stgcore::RestrictedFileAccess::Notifications &stgcore::RestrictedFileAccess::Notifications::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::RestrictedFileAccess::Notifications::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

stgcore::RestrictedFileAccess::Notifications::~Notifications()
{
}


void stgcore::RestrictedFileAccess::Notifications::AddFile(const std::string &filename)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2368633664U);
        comms->writeUint(1);
        comms->writeUint(1007413605U); //filename
        comms->writeString(filename);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::RestrictedFileAccess::Notifications::AddFile";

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


void stgcore::RestrictedFileAccess::Notifications::RemoveFile(const std::string &filename)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4291765085U);
        comms->writeUint(1);
        comms->writeUint(1007413605U); //filename
        comms->writeString(filename);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::RestrictedFileAccess::Notifications::RemoveFile";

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

stgcore::RestrictedFileAccess::NotificationsServant::NotificationsServant() : LTXC::Uipc::Servant()
{
    oref->classId = stgcore::RestrictedFileAccess::NotificationsServant::uipcClassId;
}

stgcore::RestrictedFileAccess::NotificationsServant::~NotificationsServant()
{
}

std::vector<uint32_t> stgcore::RestrictedFileAccess::NotificationsServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool stgcore::RestrictedFileAccess::NotificationsServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 2368633664U: // AddFile
        {
            std::string filename;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1007413605U:
                    filename = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                AddFile(std::move(filename));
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
    case 4291765085U: // RemoveFile
        {
            std::string filename;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1007413605U:
                    filename = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                RemoveFile(std::move(filename));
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

void stgcore::RestrictedFileAccess::NotificationsServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void AddFile(const std::string &)");
    methods.push_back("void RemoveFile(const std::string &)");
}

stgcore::RestrictedFileAccess::Publisher::Publisher() : LTXC::Uipc::Client()
{
    oref->classId = stgcore::RestrictedFileAccess::Publisher::uipcClassId;
}

stgcore::RestrictedFileAccess::Publisher::Publisher(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(stgcore::RestrictedFileAccess::Publisher::uipcClassId, name))
{
}

stgcore::RestrictedFileAccess::Publisher::Publisher(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::RestrictedFileAccess::Publisher::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

stgcore::RestrictedFileAccess::Publisher &stgcore::RestrictedFileAccess::Publisher::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::RestrictedFileAccess::Publisher::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

stgcore::RestrictedFileAccess::Publisher::~Publisher()
{
}


void stgcore::RestrictedFileAccess::Publisher::Subscribe(const stgcore::RestrictedFileAccess::Notifications &cb)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3930643869U);
        comms->writeUint(1);
        comms->writeUint(2897554159U); //cb
        comms->writeObject(cb);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::RestrictedFileAccess::Publisher::Subscribe";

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

stgcore::RestrictedFileAccess::PublisherServant::PublisherServant() : LTXC::Uipc::Servant()
{
    oref->classId = stgcore::RestrictedFileAccess::PublisherServant::uipcClassId;
}

stgcore::RestrictedFileAccess::PublisherServant::~PublisherServant()
{
}

std::vector<uint32_t> stgcore::RestrictedFileAccess::PublisherServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool stgcore::RestrictedFileAccess::PublisherServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 3930643869U: // Subscribe
        {
            stgcore::RestrictedFileAccess::Notifications cb;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2897554159U:
                    cb = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Subscribe(cb);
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

void stgcore::RestrictedFileAccess::PublisherServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Subscribe(const stgcore::RestrictedFileAccess::Notifications &)");
}

