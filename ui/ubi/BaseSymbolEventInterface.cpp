#include "BaseSymbolEventInterface.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::EventType arg)
{
    switch (arg)
    {
    case LTXC::UBI::EventType::EventTypeChanged:
        comms->writeUint(481056032U);
        break;
    case LTXC::UBI::EventType::EventTypeDeleted:
        comms->writeUint(1415849705U);
        break;
    case LTXC::UBI::EventType::EventTypeRenamed:
        comms->writeUint(3057636309U);
        break;
    case LTXC::UBI::EventType::EventExprChanged:
        comms->writeUint(3932691751U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::UBI::EventType &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 481056032U:
        result = LTXC::UBI::EventType::EventTypeChanged;
        break;
    case 1415849705U:
        result = LTXC::UBI::EventType::EventTypeDeleted;
        break;
    case 3057636309U:
        result = LTXC::UBI::EventType::EventTypeRenamed;
        break;
    case 3932691751U:
        result = LTXC::UBI::EventType::EventExprChanged;
        break;
    }
}

LTXC::UBI::UBIBaseSymbolEventSubscriber::UBIBaseSymbolEventSubscriber() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolEventSubscriber::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolEventSubscriber::UBIBaseSymbolEventSubscriber(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbolEventSubscriber::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbolEventSubscriber::UBIBaseSymbolEventSubscriber(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolEventSubscriber::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbolEventSubscriber &LTXC::UBI::UBIBaseSymbolEventSubscriber::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolEventSubscriber::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbolEventSubscriber::~UBIBaseSymbolEventSubscriber()
{
}


void LTXC::UBI::UBIBaseSymbolEventSubscriber::Callback(const LTXC::Uipc::Object &Object, uint64_t TransactionCount, LTXC::UBI::EventType Event /**event type*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2156861040U);
        comms->writeUint(3);
        comms->writeUint(2936123098U); //Object
        comms->writeObject(Object);
        comms->writeUint(3963707041U); //TransactionCount
        comms->writeUlong(TransactionCount);
        comms->writeUint(4201588131U); //Event
        uipcEncodeEnum(comms, Event);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolEventSubscriber::Callback";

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

LTXC::UBI::UBIBaseSymbolEventSubscriberServant::UBIBaseSymbolEventSubscriberServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolEventSubscriberServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolEventSubscriberServant::~UBIBaseSymbolEventSubscriberServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolEventSubscriberServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolEventSubscriberServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 2156861040U: // Callback
        {
            LTXC::Uipc::Object Object;
            uint64_t TransactionCount = 0;
            LTXC::UBI::EventType Event = LTXC::UBI::EventType::EventTypeChanged;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2936123098U:
                    Object = comms->readObject();
                    break;
                case 3963707041U:
                    TransactionCount = comms->readUlong();
                    break;
                case 4201588131U:
                    uipcDecodeEnum(comms, Event);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Callback(Object, TransactionCount, Event);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    default:
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolEventSubscriberServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Callback(const LTXC::Uipc::Object &, uint64_t , LTXC::UBI::EventType )");
}

LTXC::UBI::UBIBaseSymbolEventPublisher::UBIBaseSymbolEventPublisher() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolEventPublisher::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolEventPublisher::UBIBaseSymbolEventPublisher(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbolEventPublisher::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbolEventPublisher::UBIBaseSymbolEventPublisher(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolEventPublisher::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbolEventPublisher &LTXC::UBI::UBIBaseSymbolEventPublisher::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolEventPublisher::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbolEventPublisher::~UBIBaseSymbolEventPublisher()
{
}


void LTXC::UBI::UBIBaseSymbolEventPublisher::Subscribe(const LTXC::Uipc::Object &Object, const LTXC::UBI::UBIBaseSymbolEventSubscriber &Subscriber /**subscriber instance to notify when object changes*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3930643869U);
        comms->writeUint(2);
        comms->writeUint(2936123098U); //Object
        comms->writeObject(Object);
        comms->writeUint(3797768377U); //Subscriber
        comms->writeObject(Subscriber);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolEventPublisher::Subscribe";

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


void LTXC::UBI::UBIBaseSymbolEventPublisher::Unsubscribe(const LTXC::Uipc::Object &Object, const LTXC::UBI::UBIBaseSymbolEventSubscriber &Subscriber /**subscriber instance to be removed from the list*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 602980313U);
        comms->writeUint(2);
        comms->writeUint(2936123098U); //Object
        comms->writeObject(Object);
        comms->writeUint(3797768377U); //Subscriber
        comms->writeObject(Subscriber);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolEventPublisher::Unsubscribe";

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

LTXC::UBI::UBIBaseSymbolEventPublisherServant::UBIBaseSymbolEventPublisherServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolEventPublisherServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolEventPublisherServant::~UBIBaseSymbolEventPublisherServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolEventPublisherServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolEventPublisherServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
            LTXC::Uipc::Object Object;
            LTXC::UBI::UBIBaseSymbolEventSubscriber Subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2936123098U:
                    Object = comms->readObject();
                    break;
                case 3797768377U:
                    Subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Subscribe(Object, Subscriber);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    case 602980313U: // Unsubscribe
        {
            LTXC::Uipc::Object Object;
            LTXC::UBI::UBIBaseSymbolEventSubscriber Subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2936123098U:
                    Object = comms->readObject();
                    break;
                case 3797768377U:
                    Subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Unsubscribe(Object, Subscriber);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    default:
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolEventPublisherServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Subscribe(const LTXC::Uipc::Object &, const LTXC::UBI::UBIBaseSymbolEventSubscriber &)");
    methods.push_back("void Unsubscribe(const LTXC::Uipc::Object &, const LTXC::UBI::UBIBaseSymbolEventSubscriber &)");
}

LTXC::UBI::UBIBaseSymbolListEventSubscriber::UBIBaseSymbolListEventSubscriber() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolListEventSubscriber::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolListEventSubscriber::UBIBaseSymbolListEventSubscriber(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbolListEventSubscriber::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbolListEventSubscriber::UBIBaseSymbolListEventSubscriber(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolListEventSubscriber::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbolListEventSubscriber &LTXC::UBI::UBIBaseSymbolListEventSubscriber::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolListEventSubscriber::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbolListEventSubscriber::~UBIBaseSymbolListEventSubscriber()
{
}


void LTXC::UBI::UBIBaseSymbolListEventSubscriber::Callback(uint32_t ClassId /**uipc classId of the object whose list has changed*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2156861040U);
        comms->writeUint(1);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolListEventSubscriber::Callback";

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

LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::UBIBaseSymbolListEventSubscriberServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::~UBIBaseSymbolListEventSubscriberServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 2156861040U: // Callback
        {
            uint32_t ClassId = 0;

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
                Callback(ClassId);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    default:
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolListEventSubscriberServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Callback(uint32_t )");
}

LTXC::UBI::UBIBaseSymbolListEventPublisher::UBIBaseSymbolListEventPublisher() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolListEventPublisher::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolListEventPublisher::UBIBaseSymbolListEventPublisher(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::UBI::UBIBaseSymbolListEventPublisher::uipcClassId, name))
{
}

LTXC::UBI::UBIBaseSymbolListEventPublisher::UBIBaseSymbolListEventPublisher(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolListEventPublisher::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::UBI::UBIBaseSymbolListEventPublisher &LTXC::UBI::UBIBaseSymbolListEventPublisher::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::UBI::UBIBaseSymbolListEventPublisher::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::UBI::UBIBaseSymbolListEventPublisher::~UBIBaseSymbolListEventPublisher()
{
}


void LTXC::UBI::UBIBaseSymbolListEventPublisher::Publish(uint32_t ClassId /**uipcClassId of the object whose list has changed*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1999238621U);
        comms->writeUint(1);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolListEventPublisher::Publish";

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


void LTXC::UBI::UBIBaseSymbolListEventPublisher::Subscribe(uint32_t ClassId, const LTXC::UBI::UBIBaseSymbolListEventSubscriber &Subscriber /**subscriber instance to notify when object list changes*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3930643869U);
        comms->writeUint(2);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeUint(3797768377U); //Subscriber
        comms->writeObject(Subscriber);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolListEventPublisher::Subscribe";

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


void LTXC::UBI::UBIBaseSymbolListEventPublisher::Unsubscribe(uint32_t ClassId, const LTXC::UBI::UBIBaseSymbolListEventSubscriber &Subscriber /**subscriber instance to be removed from the list*/)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 602980313U);
        comms->writeUint(2);
        comms->writeUint(2008197424U); //ClassId
        comms->writeUint(ClassId);
        comms->writeUint(3797768377U); //Subscriber
        comms->writeObject(Subscriber);
        comms->writeEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::UBI::UBIBaseSymbolListEventPublisher::Unsubscribe";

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

LTXC::UBI::UBIBaseSymbolListEventPublisherServant::UBIBaseSymbolListEventPublisherServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::UBI::UBIBaseSymbolListEventPublisherServant::uipcClassId;
}

LTXC::UBI::UBIBaseSymbolListEventPublisherServant::~UBIBaseSymbolListEventPublisherServant()
{
}

std::vector<uint32_t> LTXC::UBI::UBIBaseSymbolListEventPublisherServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::UBI::UBIBaseSymbolListEventPublisherServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 1999238621U: // Publish
        {
            uint32_t ClassId = 0;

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
                Publish(ClassId);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    case 3930643869U: // Subscribe
        {
            uint32_t ClassId = 0;
            LTXC::UBI::UBIBaseSymbolListEventSubscriber Subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                case 3797768377U:
                    Subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Subscribe(ClassId, Subscriber);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    case 602980313U: // Unsubscribe
        {
            uint32_t ClassId = 0;
            LTXC::UBI::UBIBaseSymbolListEventSubscriber Subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2008197424U:
                    ClassId = comms->readUint();
                    break;
                case 3797768377U:
                    Subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                Unsubscribe(ClassId, Subscriber);
            }
            catch (std::exception &)
            {
            }
        }
    break;
    default:
        return false;
    }
    return true;
}

void LTXC::UBI::UBIBaseSymbolListEventPublisherServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void Publish(uint32_t )");
    methods.push_back("void Subscribe(uint32_t , const LTXC::UBI::UBIBaseSymbolListEventSubscriber &)");
    methods.push_back("void Unsubscribe(uint32_t , const LTXC::UBI::UBIBaseSymbolListEventSubscriber &)");
}

