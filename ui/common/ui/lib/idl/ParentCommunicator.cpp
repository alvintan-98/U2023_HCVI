#include "ParentCommunicator.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

LTXC::GUI::ParentCommunicatorServer::ParentCommunicatorServer() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::GUI::ParentCommunicatorServer::uipcClassId;
}

LTXC::GUI::ParentCommunicatorServer::ParentCommunicatorServer(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::GUI::ParentCommunicatorServer::uipcClassId, name))
{
}

LTXC::GUI::ParentCommunicatorServer::ParentCommunicatorServer(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::GUI::ParentCommunicatorServer::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::GUI::ParentCommunicatorServer &LTXC::GUI::ParentCommunicatorServer::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::GUI::ParentCommunicatorServer::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::GUI::ParentCommunicatorServer::~ParentCommunicatorServer()
{
}


void LTXC::GUI::ParentCommunicatorServer::Activate()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1326475003U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::GUI::ParentCommunicatorServer::Activate";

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


void LTXC::GUI::ParentCommunicatorServer::ActivateObject(const std::string &object_type, const std::string &object_name)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3992541327U);
        comms->writeUint(2);
        comms->writeUint(298543930U); //object_type
        comms->writeString(object_type);
        comms->writeUint(3275112981U); //object_name
        comms->writeString(object_name);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::GUI::ParentCommunicatorServer::ActivateObject";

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

LTXC::GUI::ParentCommunicatorServerServant::ParentCommunicatorServerServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::GUI::ParentCommunicatorServerServant::uipcClassId;
}

LTXC::GUI::ParentCommunicatorServerServant::~ParentCommunicatorServerServant()
{
}

std::vector<uint32_t> LTXC::GUI::ParentCommunicatorServerServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::GUI::ParentCommunicatorServerServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 1326475003U: // Activate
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
                Activate();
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
    case 3992541327U: // ActivateObject
        {
            std::string object_type;
            std::string object_name;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 298543930U:
                    object_type = comms->readString();
                    break;
                case 3275112981U:
                    object_name = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                ActivateObject(std::move(object_type), std::move(object_name));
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

void LTXC::GUI::ParentCommunicatorServerServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Activate()");
    methods.push_back("void ActivateObject(const std::string &, const std::string &)");
}

