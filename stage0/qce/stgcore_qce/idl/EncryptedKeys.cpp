#include "EncryptedKeys.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

stgcore::Encryption::UIPC::Notifications::Notifications() : LTXC::Uipc::Client()
{
    oref->classId = stgcore::Encryption::UIPC::Notifications::uipcClassId;
}

stgcore::Encryption::UIPC::Notifications::Notifications(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(stgcore::Encryption::UIPC::Notifications::uipcClassId, name))
{
}

stgcore::Encryption::UIPC::Notifications::Notifications(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::Notifications::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

stgcore::Encryption::UIPC::Notifications &stgcore::Encryption::UIPC::Notifications::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::Notifications::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

stgcore::Encryption::UIPC::Notifications::~Notifications()
{
}


void stgcore::Encryption::UIPC::Notifications::SetKey(const std::string &key)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3284869207U);
        comms->writeUint(1);
        comms->writeUint(2324736937U); //key
        comms->writeString(key);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::SetKey";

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


void stgcore::Encryption::UIPC::Notifications::AllowPid(int32_t pid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3437483788U);
        comms->writeUint(1);
        comms->writeUint(1431356653U); //pid
        comms->writeInt(pid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::AllowPid";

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


void stgcore::Encryption::UIPC::Notifications::DisallowPid(int32_t pid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3112001816U);
        comms->writeUint(1);
        comms->writeUint(1431356653U); //pid
        comms->writeInt(pid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::DisallowPid";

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


void stgcore::Encryption::UIPC::Notifications::AllowPgid(int32_t pgid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 781694583U);
        comms->writeUint(1);
        comms->writeUint(4177778570U); //pgid
        comms->writeInt(pgid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::AllowPgid";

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


void stgcore::Encryption::UIPC::Notifications::DisallowPgid(int32_t pgid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 876149948U);
        comms->writeUint(1);
        comms->writeUint(4177778570U); //pgid
        comms->writeInt(pgid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::DisallowPgid";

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


void stgcore::Encryption::UIPC::Notifications::SetMountPoint(const std::string &mountPoint)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2993432983U);
        comms->writeUint(1);
        comms->writeUint(1535468901U); //mountPoint
        comms->writeString(mountPoint);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::SetMountPoint";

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


void stgcore::Encryption::UIPC::Notifications::SetProtectedProgram(bool protectedProgram)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4044514164U);
        comms->writeUint(1);
        comms->writeUint(957320115U); //protectedProgram
        comms->writeBool(protectedProgram);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::SetProtectedProgram";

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


void stgcore::Encryption::UIPC::Notifications::SetRemoteDebug(bool remoteDebug)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 652398109U);
        comms->writeUint(1);
        comms->writeUint(1975039073U); //remoteDebug
        comms->writeBool(remoteDebug);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Notifications::SetRemoteDebug";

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

stgcore::Encryption::UIPC::NotificationsServant::NotificationsServant() : LTXC::Uipc::Servant()
{
    oref->classId = stgcore::Encryption::UIPC::NotificationsServant::uipcClassId;
}

stgcore::Encryption::UIPC::NotificationsServant::~NotificationsServant()
{
}

std::vector<uint32_t> stgcore::Encryption::UIPC::NotificationsServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool stgcore::Encryption::UIPC::NotificationsServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 3284869207U: // SetKey
        {
            std::string key;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2324736937U:
                    key = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetKey(std::move(key));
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
    case 3437483788U: // AllowPid
        {
            int32_t pid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1431356653U:
                    pid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                AllowPid(pid);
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
    case 3112001816U: // DisallowPid
        {
            int32_t pid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1431356653U:
                    pid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DisallowPid(pid);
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
    case 781694583U: // AllowPgid
        {
            int32_t pgid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4177778570U:
                    pgid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                AllowPgid(pgid);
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
    case 876149948U: // DisallowPgid
        {
            int32_t pgid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4177778570U:
                    pgid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DisallowPgid(pgid);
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
    case 2993432983U: // SetMountPoint
        {
            std::string mountPoint;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1535468901U:
                    mountPoint = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMountPoint(std::move(mountPoint));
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
    case 4044514164U: // SetProtectedProgram
        {
            bool protectedProgram = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 957320115U:
                    protectedProgram = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetProtectedProgram(protectedProgram);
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
    case 652398109U: // SetRemoteDebug
        {
            bool remoteDebug = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1975039073U:
                    remoteDebug = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetRemoteDebug(remoteDebug);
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

void stgcore::Encryption::UIPC::NotificationsServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void SetKey(const std::string &)");
    methods.push_back("void AllowPid(int32_t )");
    methods.push_back("void DisallowPid(int32_t )");
    methods.push_back("void AllowPgid(int32_t )");
    methods.push_back("void DisallowPgid(int32_t )");
    methods.push_back("void SetMountPoint(const std::string &)");
    methods.push_back("void SetProtectedProgram(bool )");
    methods.push_back("void SetRemoteDebug(bool )");
}

stgcore::Encryption::UIPC::MFACallback::MFACallback() : LTXC::Uipc::Client()
{
    oref->classId = stgcore::Encryption::UIPC::MFACallback::uipcClassId;
}

stgcore::Encryption::UIPC::MFACallback::MFACallback(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(stgcore::Encryption::UIPC::MFACallback::uipcClassId, name))
{
}

stgcore::Encryption::UIPC::MFACallback::MFACallback(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::MFACallback::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

stgcore::Encryption::UIPC::MFACallback &stgcore::Encryption::UIPC::MFACallback::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::MFACallback::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

stgcore::Encryption::UIPC::MFACallback::~MFACallback()
{
}


std::string stgcore::Encryption::UIPC::MFACallback::GetMFACode(const std::string &str)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3459244965U);
        comms->writeUint(1);
        comms->writeUint(1554949113U); //str
        comms->writeString(str);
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
        error << ", method stgcore::Encryption::UIPC::MFACallback::GetMFACode";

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

stgcore::Encryption::UIPC::MFACallbackServant::MFACallbackServant() : LTXC::Uipc::Servant()
{
    oref->classId = stgcore::Encryption::UIPC::MFACallbackServant::uipcClassId;
}

stgcore::Encryption::UIPC::MFACallbackServant::~MFACallbackServant()
{
}

std::vector<uint32_t> stgcore::Encryption::UIPC::MFACallbackServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool stgcore::Encryption::UIPC::MFACallbackServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 3459244965U: // GetMFACode
        {
            std::string str;

            std::string uipcResult;
            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1554949113U:
                    str = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                uipcResult = GetMFACode(std::move(str));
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
    default:
        return false;
    }
    return true;
}

void stgcore::Encryption::UIPC::MFACallbackServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("std::string GetMFACode(const std::string &)");
}

stgcore::Encryption::UIPC::Publisher::Publisher() : LTXC::Uipc::Client()
{
    oref->classId = stgcore::Encryption::UIPC::Publisher::uipcClassId;
}

stgcore::Encryption::UIPC::Publisher::Publisher(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(stgcore::Encryption::UIPC::Publisher::uipcClassId, name))
{
}

stgcore::Encryption::UIPC::Publisher::Publisher(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::Publisher::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

stgcore::Encryption::UIPC::Publisher &stgcore::Encryption::UIPC::Publisher::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(stgcore::Encryption::UIPC::Publisher::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

stgcore::Encryption::UIPC::Publisher::~Publisher()
{
}


void stgcore::Encryption::UIPC::Publisher::AllowPid(int32_t pid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3437483788U);
        comms->writeUint(1);
        comms->writeUint(1431356653U); //pid
        comms->writeInt(pid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::AllowPid";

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


void stgcore::Encryption::UIPC::Publisher::DisallowPid(int32_t pid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3112001816U);
        comms->writeUint(1);
        comms->writeUint(1431356653U); //pid
        comms->writeInt(pid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::DisallowPid";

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


void stgcore::Encryption::UIPC::Publisher::AllowPgid(int32_t pgid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 781694583U);
        comms->writeUint(1);
        comms->writeUint(4177778570U); //pgid
        comms->writeInt(pgid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::AllowPgid";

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


void stgcore::Encryption::UIPC::Publisher::DisallowPgid(int32_t pgid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 876149948U);
        comms->writeUint(1);
        comms->writeUint(4177778570U); //pgid
        comms->writeInt(pgid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::DisallowPgid";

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


void stgcore::Encryption::UIPC::Publisher::SetMountPoint(const std::string &mountPoint)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2993432983U);
        comms->writeUint(1);
        comms->writeUint(1535468901U); //mountPoint
        comms->writeString(mountPoint);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::SetMountPoint";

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


void stgcore::Encryption::UIPC::Publisher::SetProtectedProgram(bool protectedProgram)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4044514164U);
        comms->writeUint(1);
        comms->writeUint(957320115U); //protectedProgram
        comms->writeBool(protectedProgram);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::SetProtectedProgram";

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


void stgcore::Encryption::UIPC::Publisher::SetRemoteDebug(bool remoteDebug)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 652398109U);
        comms->writeUint(1);
        comms->writeUint(1975039073U); //remoteDebug
        comms->writeBool(remoteDebug);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::SetRemoteDebug";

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


void stgcore::Encryption::UIPC::Publisher::LoginRemoteDebugSession(const std::string &username, const std::string &password, const stgcore::Encryption::UIPC::MFACallback &mfaCallback)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1043044299U);
        comms->writeUint(3);
        comms->writeUint(4166911607U); //username
        comms->writeString(username);
        comms->writeUint(901924565U); //password
        comms->writeString(password);
        comms->writeUint(2190164506U); //mfaCallback
        comms->writeObject(mfaCallback);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::LoginRemoteDebugSession";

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


void stgcore::Encryption::UIPC::Publisher::Logout()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 845213721U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method stgcore::Encryption::UIPC::Publisher::Logout";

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


void stgcore::Encryption::UIPC::Publisher::Subscribe(const stgcore::Encryption::UIPC::Notifications &cb)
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
        error << ", method stgcore::Encryption::UIPC::Publisher::Subscribe";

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

stgcore::Encryption::UIPC::PublisherServant::PublisherServant() : LTXC::Uipc::Servant()
{
    oref->classId = stgcore::Encryption::UIPC::PublisherServant::uipcClassId;
}

stgcore::Encryption::UIPC::PublisherServant::~PublisherServant()
{
}

std::vector<uint32_t> stgcore::Encryption::UIPC::PublisherServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool stgcore::Encryption::UIPC::PublisherServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 3437483788U: // AllowPid
        {
            int32_t pid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1431356653U:
                    pid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                AllowPid(pid);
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
    case 3112001816U: // DisallowPid
        {
            int32_t pid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1431356653U:
                    pid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DisallowPid(pid);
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
    case 781694583U: // AllowPgid
        {
            int32_t pgid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4177778570U:
                    pgid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                AllowPgid(pgid);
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
    case 876149948U: // DisallowPgid
        {
            int32_t pgid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4177778570U:
                    pgid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                DisallowPgid(pgid);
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
    case 2993432983U: // SetMountPoint
        {
            std::string mountPoint;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1535468901U:
                    mountPoint = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetMountPoint(std::move(mountPoint));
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
    case 4044514164U: // SetProtectedProgram
        {
            bool protectedProgram = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 957320115U:
                    protectedProgram = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetProtectedProgram(protectedProgram);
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
    case 652398109U: // SetRemoteDebug
        {
            bool remoteDebug = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1975039073U:
                    remoteDebug = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                SetRemoteDebug(remoteDebug);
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
    case 1043044299U: // LoginRemoteDebugSession
        {
            std::string username;
            std::string password;
            stgcore::Encryption::UIPC::MFACallback mfaCallback;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4166911607U:
                    username = comms->readString();
                    break;
                case 901924565U:
                    password = comms->readString();
                    break;
                case 2190164506U:
                    mfaCallback = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                LoginRemoteDebugSession(std::move(username), std::move(password), mfaCallback);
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
    case 845213721U: // Logout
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
                Logout();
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
    case 3930643869U: // Subscribe
        {
            stgcore::Encryption::UIPC::Notifications cb;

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

void stgcore::Encryption::UIPC::PublisherServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void AllowPid(int32_t )");
    methods.push_back("void DisallowPid(int32_t )");
    methods.push_back("void AllowPgid(int32_t )");
    methods.push_back("void DisallowPgid(int32_t )");
    methods.push_back("void SetMountPoint(const std::string &)");
    methods.push_back("void SetProtectedProgram(bool )");
    methods.push_back("void SetRemoteDebug(bool )");
    methods.push_back("void LoginRemoteDebugSession(const std::string &, const std::string &, const stgcore::Encryption::UIPC::MFACallback &)");
    methods.push_back("void Logout()");
    methods.push_back("void Subscribe(const stgcore::Encryption::UIPC::Notifications &)");
}

