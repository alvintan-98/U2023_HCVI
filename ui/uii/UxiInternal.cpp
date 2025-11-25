#include "UxiInternal.h"
#include "uipc/UipcClassHierarchy.h"
#include "uipc/UipcLocalServer.h"
#include "uipc/UipcObject.h"
#include "uipc/UipcRemoteServer.h"
#include "uipc/UipcServerInputComms.h"
#include <sstream>

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::IOType arg)
{
    switch (arg)
    {
    case LTXC::Uii::IOType::DataViewer:
        comms->writeUint(2401929904U);
        break;
    case LTXC::Uii::IOType::File:
        comms->writeUint(749574446U);
        break;
    case LTXC::Uii::IOType::Socket:
        comms->writeUint(38366605U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::IOType &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 2401929904U:
        result = LTXC::Uii::IOType::DataViewer;
        break;
    case 749574446U:
        result = LTXC::Uii::IOType::File;
        break;
    case 38366605U:
        result = LTXC::Uii::IOType::Socket;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemLinkState arg)
{
    switch (arg)
    {
    case LTXC::Uii::GemLinkState::LinkDisabled:
        comms->writeUint(1821863109U);
        break;
    case LTXC::Uii::GemLinkState::NotCommunicating:
        comms->writeUint(575717469U);
        break;
    case LTXC::Uii::GemLinkState::Communicating:
        comms->writeUint(706115579U);
        break;
    case LTXC::Uii::GemLinkState::LinkNoConnect:
        comms->writeUint(2409107341U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemLinkState &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 1821863109U:
        result = LTXC::Uii::GemLinkState::LinkDisabled;
        break;
    case 575717469U:
        result = LTXC::Uii::GemLinkState::NotCommunicating;
        break;
    case 706115579U:
        result = LTXC::Uii::GemLinkState::Communicating;
        break;
    case 2409107341U:
        result = LTXC::Uii::GemLinkState::LinkNoConnect;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemControlState arg)
{
    switch (arg)
    {
    case LTXC::Uii::GemControlState::ControlDisabled:
        comms->writeUint(555372794U);
        break;
    case LTXC::Uii::GemControlState::EquipmentOffline:
        comms->writeUint(1579301904U);
        break;
    case LTXC::Uii::GemControlState::AttemptOnline:
        comms->writeUint(1131334U);
        break;
    case LTXC::Uii::GemControlState::HostOffLine:
        comms->writeUint(3962231087U);
        break;
    case LTXC::Uii::GemControlState::OnlineLocal:
        comms->writeUint(2607765638U);
        break;
    case LTXC::Uii::GemControlState::OnlineRemote:
        comms->writeUint(4037839421U);
        break;
    case LTXC::Uii::GemControlState::ControlNoConnect:
        comms->writeUint(968077196U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemControlState &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 555372794U:
        result = LTXC::Uii::GemControlState::ControlDisabled;
        break;
    case 1579301904U:
        result = LTXC::Uii::GemControlState::EquipmentOffline;
        break;
    case 1131334U:
        result = LTXC::Uii::GemControlState::AttemptOnline;
        break;
    case 3962231087U:
        result = LTXC::Uii::GemControlState::HostOffLine;
        break;
    case 2607765638U:
        result = LTXC::Uii::GemControlState::OnlineLocal;
        break;
    case 4037839421U:
        result = LTXC::Uii::GemControlState::OnlineRemote;
        break;
    case 968077196U:
        result = LTXC::Uii::GemControlState::ControlNoConnect;
        break;
    }
}

void uipcEncodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemSpoolState arg)
{
    switch (arg)
    {
    case LTXC::Uii::GemSpoolState::Disabled:
        comms->writeUint(2106068149U);
        break;
    case LTXC::Uii::GemSpoolState::Inactive:
        comms->writeUint(1923443894U);
        break;
    case LTXC::Uii::GemSpoolState::Active:
        comms->writeUint(1286797620U);
        break;
    case LTXC::Uii::GemSpoolState::NoConnect:
        comms->writeUint(3750519249U);
        break;
    default:
        throw std::runtime_error("sending unknown enum value");
        break;
    }
}

void uipcDecodeEnum(LTXC::Uipc::Comms *comms, LTXC::Uii::GemSpoolState &result)
{
    uint32_t arg = comms->readUint();
    switch (arg)
    {
    case 2106068149U:
        result = LTXC::Uii::GemSpoolState::Disabled;
        break;
    case 1923443894U:
        result = LTXC::Uii::GemSpoolState::Inactive;
        break;
    case 1286797620U:
        result = LTXC::Uii::GemSpoolState::Active;
        break;
    case 3750519249U:
        result = LTXC::Uii::GemSpoolState::NoConnect;
        break;
    }
}

LTXC::Uii::UtlnicSettings::UtlnicSettings() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uii::UtlnicSettings::uipcClassId;
}

LTXC::Uii::UtlnicSettings::UtlnicSettings(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uii::UtlnicSettings::uipcClassId, name))
{
}

LTXC::Uii::UtlnicSettings::UtlnicSettings(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlnicSettings::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uii::UtlnicSettings &LTXC::Uii::UtlnicSettings::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlnicSettings::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uii::UtlnicSettings::~UtlnicSettings()
{
}


void LTXC::Uii::UtlnicSettings::set_user_name(const std::string &userName)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2096404229U);
        comms->writeUint(1);
        comms->writeUint(1483516233U); //userName
        comms->writeString(userName);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::set_user_name";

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


void LTXC::Uii::UtlnicSettings::set_start_time(const std::string &startTime)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 734300300U);
        comms->writeUint(1);
        comms->writeUint(2393256231U); //startTime
        comms->writeString(startTime);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::set_start_time";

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


void LTXC::Uii::UtlnicSettings::set_display(const std::string &display_str)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2340262980U);
        comms->writeUint(1);
        comms->writeUint(2298153123U); //display_str
        comms->writeString(display_str);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::set_display";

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


void LTXC::Uii::UtlnicSettings::set_program_running(bool pgm_running)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 548828153U);
        comms->writeUint(1);
        comms->writeUint(905522590U); //pgm_running
        comms->writeBool(pgm_running);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::set_program_running";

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


void LTXC::Uii::UtlnicSettings::set_envif_pid(int32_t envifPid)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3800366179U);
        comms->writeUint(1);
        comms->writeUint(3823652398U); //envifPid
        comms->writeInt(envifPid);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::set_envif_pid";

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


void LTXC::Uii::UtlnicSettings::testerMessage(int32_t messageType, const std::string &textMessage)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1095228931U);
        comms->writeUint(2);
        comms->writeUint(1219652353U); //messageType
        comms->writeInt(messageType);
        comms->writeUint(2512353171U); //textMessage
        comms->writeString(textMessage);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::testerMessage";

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


void LTXC::Uii::UtlnicSettings::datalogChange(int32_t state, const std::string &datalogType, const std::string &identifier, const std::string &interim)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 161706091U);
        comms->writeUint(4);
        comms->writeUint(2744374011U); //state
        comms->writeInt(state);
        comms->writeUint(2544836268U); //datalogType
        comms->writeString(datalogType);
        comms->writeUint(1999537002U); //identifier
        comms->writeString(identifier);
        comms->writeUint(1633650793U); //interim
        comms->writeString(interim);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::datalogChange";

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


void LTXC::Uii::UtlnicSettings::alarmChange(int32_t alarmState, int32_t alarmType, int32_t timeOccurred, const std::string &description)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2285070448U);
        comms->writeUint(4);
        comms->writeUint(273941193U); //alarmState
        comms->writeInt(alarmState);
        comms->writeUint(762596305U); //alarmType
        comms->writeInt(alarmType);
        comms->writeUint(1951065482U); //timeOccurred
        comms->writeInt(timeOccurred);
        comms->writeUint(1843675174U); //description
        comms->writeString(description);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::alarmChange";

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


void LTXC::Uii::UtlnicSettings::generateNotification_waferChange(int32_t waferState, const std::string &waferId)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2465489650U);
        comms->writeUint(2);
        comms->writeUint(2442596134U); //waferState
        comms->writeInt(waferState);
        comms->writeUint(1368425931U); //waferId
        comms->writeString(waferId);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlnicSettings::generateNotification_waferChange";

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

LTXC::Uii::UtlnicSettingsServant::UtlnicSettingsServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uii::UtlnicSettingsServant::uipcClassId;
}

LTXC::Uii::UtlnicSettingsServant::~UtlnicSettingsServant()
{
}

std::vector<uint32_t> LTXC::Uii::UtlnicSettingsServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uii::UtlnicSettingsServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 2096404229U: // set_user_name
        {
            std::string userName;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1483516233U:
                    userName = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                set_user_name(std::move(userName));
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
    case 734300300U: // set_start_time
        {
            std::string startTime;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2393256231U:
                    startTime = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                set_start_time(std::move(startTime));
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
    case 2340262980U: // set_display
        {
            std::string display_str;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2298153123U:
                    display_str = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                set_display(std::move(display_str));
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
    case 548828153U: // set_program_running
        {
            bool pgm_running = false;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 905522590U:
                    pgm_running = comms->readBool();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                set_program_running(pgm_running);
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
    case 3800366179U: // set_envif_pid
        {
            int32_t envifPid = 0;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3823652398U:
                    envifPid = comms->readInt();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                set_envif_pid(envifPid);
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
    case 1095228931U: // testerMessage
        {
            int32_t messageType = 0;
            std::string textMessage;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 1219652353U:
                    messageType = comms->readInt();
                    break;
                case 2512353171U:
                    textMessage = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                testerMessage(messageType, std::move(textMessage));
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
    case 161706091U: // datalogChange
        {
            int32_t state = 0;
            std::string datalogType;
            std::string identifier;
            std::string interim;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2744374011U:
                    state = comms->readInt();
                    break;
                case 2544836268U:
                    datalogType = comms->readString();
                    break;
                case 1999537002U:
                    identifier = comms->readString();
                    break;
                case 1633650793U:
                    interim = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                datalogChange(state, std::move(datalogType), std::move(identifier), std::move(interim));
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
    case 2285070448U: // alarmChange
        {
            int32_t alarmState = 0;
            int32_t alarmType = 0;
            int32_t timeOccurred = 0;
            std::string description;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 273941193U:
                    alarmState = comms->readInt();
                    break;
                case 762596305U:
                    alarmType = comms->readInt();
                    break;
                case 1951065482U:
                    timeOccurred = comms->readInt();
                    break;
                case 1843675174U:
                    description = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                alarmChange(alarmState, alarmType, timeOccurred, std::move(description));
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
    case 2465489650U: // generateNotification_waferChange
        {
            int32_t waferState = 0;
            std::string waferId;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2442596134U:
                    waferState = comms->readInt();
                    break;
                case 1368425931U:
                    waferId = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                generateNotification_waferChange(waferState, std::move(waferId));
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

void LTXC::Uii::UtlnicSettingsServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void set_user_name(const std::string &)");
    methods.push_back("void set_start_time(const std::string &)");
    methods.push_back("void set_display(const std::string &)");
    methods.push_back("void set_program_running(bool )");
    methods.push_back("void set_envif_pid(int32_t )");
    methods.push_back("void testerMessage(int32_t , const std::string &)");
    methods.push_back("void datalogChange(int32_t , const std::string &, const std::string &, const std::string &)");
    methods.push_back("void alarmChange(int32_t , int32_t , int32_t , const std::string &)");
    methods.push_back("void generateNotification_waferChange(int32_t , const std::string &)");
}

LTXC::Uii::GemInternal::GemInternal() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uii::GemInternal::uipcClassId;
}

LTXC::Uii::GemInternal::GemInternal(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uii::GemInternal::uipcClassId, name))
{
}

LTXC::Uii::GemInternal::GemInternal(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::GemInternal::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uii::GemInternal &LTXC::Uii::GemInternal::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::GemInternal::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uii::GemInternal::~GemInternal()
{
}


void LTXC::Uii::GemInternal::NotifyGemRunning()
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2430109401U);
        comms->writeUint(0);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::GemInternal::NotifyGemRunning";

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


void LTXC::Uii::GemInternal::NotifyGemLinkState(LTXC::Uii::GemLinkState LinkState, const std::string &Message)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 2886775835U);
        comms->writeUint(2);
        comms->writeUint(214015470U); //LinkState
        uipcEncodeEnum(comms, LinkState);
        comms->writeUint(2030045667U); //Message
        comms->writeString(Message);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::GemInternal::NotifyGemLinkState";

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


void LTXC::Uii::GemInternal::NotifyGemControlState(LTXC::Uii::GemControlState ControlState, const std::string &Message)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3543516315U);
        comms->writeUint(2);
        comms->writeUint(3584559273U); //ControlState
        uipcEncodeEnum(comms, ControlState);
        comms->writeUint(2030045667U); //Message
        comms->writeString(Message);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::GemInternal::NotifyGemControlState";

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


void LTXC::Uii::GemInternal::NotifyGemSpoolState(LTXC::Uii::GemSpoolState SpoolState, const std::string &Message)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 588122762U);
        comms->writeUint(2);
        comms->writeUint(4000963888U); //SpoolState
        uipcEncodeEnum(comms, SpoolState);
        comms->writeUint(2030045667U); //Message
        comms->writeString(Message);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::GemInternal::NotifyGemSpoolState";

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


void LTXC::Uii::GemInternal::NotifyGemTerminalMessage(const std::string &Message)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 3045387112U);
        comms->writeUint(1);
        comms->writeUint(2030045667U); //Message
        comms->writeString(Message);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::GemInternal::NotifyGemTerminalMessage";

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

LTXC::Uii::GemInternalServant::GemInternalServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uii::GemInternalServant::uipcClassId;
}

LTXC::Uii::GemInternalServant::~GemInternalServant()
{
}

std::vector<uint32_t> LTXC::Uii::GemInternalServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uii::GemInternalServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 2430109401U: // NotifyGemRunning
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
                NotifyGemRunning();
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
    case 2886775835U: // NotifyGemLinkState
        {
            LTXC::Uii::GemLinkState LinkState = LTXC::Uii::GemLinkState::LinkDisabled;
            std::string Message;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 214015470U:
                    uipcDecodeEnum(comms, LinkState);
                    break;
                case 2030045667U:
                    Message = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                NotifyGemLinkState(LinkState, std::move(Message));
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
    case 3543516315U: // NotifyGemControlState
        {
            LTXC::Uii::GemControlState ControlState = LTXC::Uii::GemControlState::ControlDisabled;
            std::string Message;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 3584559273U:
                    uipcDecodeEnum(comms, ControlState);
                    break;
                case 2030045667U:
                    Message = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                NotifyGemControlState(ControlState, std::move(Message));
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
    case 588122762U: // NotifyGemSpoolState
        {
            LTXC::Uii::GemSpoolState SpoolState = LTXC::Uii::GemSpoolState::Disabled;
            std::string Message;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 4000963888U:
                    uipcDecodeEnum(comms, SpoolState);
                    break;
                case 2030045667U:
                    Message = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                NotifyGemSpoolState(SpoolState, std::move(Message));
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
    case 3045387112U: // NotifyGemTerminalMessage
        {
            std::string Message;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2030045667U:
                    Message = comms->readString();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                NotifyGemTerminalMessage(std::move(Message));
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

void LTXC::Uii::GemInternalServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void NotifyGemRunning()");
    methods.push_back("void NotifyGemLinkState(LTXC::Uii::GemLinkState , const std::string &)");
    methods.push_back("void NotifyGemControlState(LTXC::Uii::GemControlState , const std::string &)");
    methods.push_back("void NotifyGemSpoolState(LTXC::Uii::GemSpoolState , const std::string &)");
    methods.push_back("void NotifyGemTerminalMessage(const std::string &)");
}

LTXC::Uii::UtlioSubscriber::UtlioSubscriber() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uii::UtlioSubscriber::uipcClassId;
}

LTXC::Uii::UtlioSubscriber::UtlioSubscriber(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uii::UtlioSubscriber::uipcClassId, name))
{
}

LTXC::Uii::UtlioSubscriber::UtlioSubscriber(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlioSubscriber::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uii::UtlioSubscriber &LTXC::Uii::UtlioSubscriber::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlioSubscriber::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uii::UtlioSubscriber::~UtlioSubscriber()
{
}


void LTXC::Uii::UtlioSubscriber::errorResponse(int32_t mtype, int32_t buttonType, int8_t mtext)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 771873276U);
        comms->writeUint(3);
        comms->writeUint(169528532U); //mtype
        comms->writeInt(mtype);
        comms->writeUint(1855521371U); //buttonType
        comms->writeInt(buttonType);
        comms->writeUint(3176086586U); //mtext
        comms->writeChar(mtext);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlioSubscriber::errorResponse";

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

LTXC::Uii::UtlioSubscriberServant::UtlioSubscriberServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uii::UtlioSubscriberServant::uipcClassId;
}

LTXC::Uii::UtlioSubscriberServant::~UtlioSubscriberServant()
{
}

std::vector<uint32_t> LTXC::Uii::UtlioSubscriberServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uii::UtlioSubscriberServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 771873276U: // errorResponse
        {
            int32_t mtype = 0;
            int32_t buttonType = 0;
            int8_t mtext = '\0';

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 169528532U:
                    mtype = comms->readInt();
                    break;
                case 1855521371U:
                    buttonType = comms->readInt();
                    break;
                case 3176086586U:
                    mtext = comms->readChar();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                errorResponse(mtype, buttonType, mtext);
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

void LTXC::Uii::UtlioSubscriberServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void errorResponse(int32_t , int32_t , int8_t )");
}

LTXC::Uii::UtlioPublisher::UtlioPublisher() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uii::UtlioPublisher::uipcClassId;
}

LTXC::Uii::UtlioPublisher::UtlioPublisher(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uii::UtlioPublisher::uipcClassId, name))
{
}

LTXC::Uii::UtlioPublisher::UtlioPublisher(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlioPublisher::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uii::UtlioPublisher &LTXC::Uii::UtlioPublisher::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UtlioPublisher::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uii::UtlioPublisher::~UtlioPublisher()
{
}


void LTXC::Uii::UtlioPublisher::subscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &subscriber)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 737356299U);
        comms->writeUint(1);
        comms->writeUint(2902481769U); //subscriber
        comms->writeObject(subscriber);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlioPublisher::subscribeErrorRespnse";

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


void LTXC::Uii::UtlioPublisher::unsubscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &subscriber)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 205971171U);
        comms->writeUint(1);
        comms->writeUint(2902481769U); //subscriber
        comms->writeObject(subscriber);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UtlioPublisher::unsubscribeErrorRespnse";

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

LTXC::Uii::UtlioPublisherServant::UtlioPublisherServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uii::UtlioPublisherServant::uipcClassId;
}

LTXC::Uii::UtlioPublisherServant::~UtlioPublisherServant()
{
}

std::vector<uint32_t> LTXC::Uii::UtlioPublisherServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uii::UtlioPublisherServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 737356299U: // subscribeErrorRespnse
        {
            LTXC::Uii::UtlioSubscriber subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2902481769U:
                    subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                subscribeErrorRespnse(subscriber);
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
    case 205971171U: // unsubscribeErrorRespnse
        {
            LTXC::Uii::UtlioSubscriber subscriber;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2902481769U:
                    subscriber = comms->readObject();
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                unsubscribeErrorRespnse(subscriber);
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

void LTXC::Uii::UtlioPublisherServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void subscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &)");
    methods.push_back("void unsubscribeErrorRespnse(const LTXC::Uii::UtlioSubscriber &)");
}

LTXC::Uii::UnisonifIoStream::UnisonifIoStream() : LTXC::Uipc::Client()
{
    oref->classId = LTXC::Uii::UnisonifIoStream::uipcClassId;
}

LTXC::Uii::UnisonifIoStream::UnisonifIoStream(LTXC::Uipc::RemoteServer &server, const std::string &name) : LTXC::Uipc::Client(server.getNamedObject(LTXC::Uii::UnisonifIoStream::uipcClassId, name))
{
}

LTXC::Uii::UnisonifIoStream::UnisonifIoStream(const LTXC::Uipc::Object &obj) : LTXC::Uipc::Client(obj)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UnisonifIoStream::uipcClassId, obj.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");
}

LTXC::Uii::UnisonifIoStream &LTXC::Uii::UnisonifIoStream::operator=(const LTXC::Uipc::Object &rhs)
{
    if (!LTXC::Uipc::ClassHierarchy::isParentOf(LTXC::Uii::UnisonifIoStream::uipcClassId, rhs.uipcGetClassId()))
        throw LTXC::Uipc::CommsException("incompatible object");

    LTXC::Uipc::Client::operator=(rhs);
    return *this;
}

LTXC::Uii::UnisonifIoStream::~UnisonifIoStream()
{
}


void LTXC::Uii::UnisonifIoStream::addClient(const std::string &clientName, LTXC::Uii::IOType ioType)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 4150519614U);
        comms->writeUint(2);
        comms->writeUint(2497600358U); //clientName
        comms->writeString(clientName);
        comms->writeUint(2297641126U); //ioType
        uipcEncodeEnum(comms, ioType);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UnisonifIoStream::addClient";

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


void LTXC::Uii::UnisonifIoStream::delClient(const std::string &clientName, LTXC::Uii::IOType ioType)
{
    try
    {
        if (!commsMgr) throw std::runtime_error("method call on disconnected object");
        std::shared_ptr<LTXC::Uipc::Comms> ptr = commsMgr->getComms();
        LTXC::Uipc::Comms *comms = ptr.get();
        comms->writeMethodCall(oref->objectId, 1118956680U);
        comms->writeUint(2);
        comms->writeUint(2497600358U); //clientName
        comms->writeString(clientName);
        comms->writeUint(2297641126U); //ioType
        uipcEncodeEnum(comms, ioType);
        comms->writeEndOfData();
        comms->checkExceptions();
        comms->readEndOfData();
    }
    catch (LTXC::Uipc::CommsException &exp)
    {
        std::stringstream error;
        error << ", method LTXC::Uii::UnisonifIoStream::delClient";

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

LTXC::Uii::UnisonifIoStreamServant::UnisonifIoStreamServant() : LTXC::Uipc::Servant()
{
    oref->classId = LTXC::Uii::UnisonifIoStreamServant::uipcClassId;
}

LTXC::Uii::UnisonifIoStreamServant::~UnisonifIoStreamServant()
{
}

std::vector<uint32_t> LTXC::Uii::UnisonifIoStreamServant::uipcGetParentClassIds() const
{
    std::vector<uint32_t> result;
    return result;
}

bool LTXC::Uii::UnisonifIoStreamServant::uipcDecodeMethodCall(LTXC::Uipc::ServerInputComms *comms, uint32_t methodId)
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
    case 4150519614U: // addClient
        {
            std::string clientName;
            LTXC::Uii::IOType ioType = LTXC::Uii::IOType::DataViewer;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2497600358U:
                    clientName = comms->readString();
                    break;
                case 2297641126U:
                    uipcDecodeEnum(comms, ioType);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                addClient(std::move(clientName), ioType);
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
    case 1118956680U: // delClient
        {
            std::string clientName;
            LTXC::Uii::IOType ioType = LTXC::Uii::IOType::DataViewer;

            uint32_t length = comms->readUint();
            for (uint32_t i = 0; i != length; ++i)
            {
                uint32_t member = comms->readUint();
                switch (member)
                {
                case 2497600358U:
                    clientName = comms->readString();
                    break;
                case 2297641126U:
                    uipcDecodeEnum(comms, ioType);
                    break;
                default:
                    comms->skipField();
                    break;
                }
            }
            comms->readEndOfData();
            try
            {
                delClient(std::move(clientName), ioType);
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

void LTXC::Uii::UnisonifIoStreamServant::uipcGetInterfaceMethods(std::vector<std::string> &methods)
{
    methods.push_back("void addClient(const std::string &, LTXC::Uii::IOType )");
    methods.push_back("void delClient(const std::string &, LTXC::Uii::IOType )");
}

