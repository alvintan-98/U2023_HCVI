#include "ExternalEquipmentManagerImpl.h"
#include "evxa/ProgramControl.hxx"
#include "common.h"
#include "evxa/MutexSupport.hxx"


extern ProgramControl* programControl;


using namespace std;
using namespace LTXC;

ExternalEquipmentManagerImpl::~ExternalEquipmentManagerImpl()
{
}

void ExternalEquipmentManagerImpl::AddEquipment(string&& Name)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->insertEquipObject(Name);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::DeleteEquipment(string&& Name)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->deleteEquipObject(Name);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

vector<string> ExternalEquipmentManagerImpl::GetEquipmentNames()
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<string> equipmentNames;
    programControl->getExtInterfaceNames(equipmentNames);
    throwIfStatusNotOk(programControl);

    return equipmentNames;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::SetActiveEquipment(string&& Name)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setActiveExtInterfaceObject(Name);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

string ExternalEquipmentManagerImpl::GetActiveEquipment()
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string name = programControl->getActiveExtInterfaceObject();

    throwIfStatusNotOk(programControl);
    return name;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::SetRobotNames(vector<string>&& Names)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->setCuriEquipList(Names);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

vector<string> ExternalEquipmentManagerImpl::GetRobotNames()
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<string> robotNames;
    programControl->getRobotNames(robotNames);
    throwIfStatusNotOk(programControl);

    return robotNames;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::SetRobot(std::string&& EquipmentName, string&& Name)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->insertRobotEquip(EquipmentName, Name);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

string ExternalEquipmentManagerImpl::GetRobot(std::string&& EquipmentName)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    string name = programControl->getRobotEquipFromObject(EquipmentName);

    throwIfStatusNotOk(programControl);
    return name;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::DeleteRobot(std::string&& EquipmentName)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    programControl->deleteRobotEquip(EquipmentName, "");
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

vector<LTXC::Uxi::NamedString> ExternalEquipmentManagerImpl::GetOptions(std::string&& EquipmentName)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<LTXC::Uxi::NamedString> Options;
    vector<string>                 optionNames;
    vector<string>                 optionValues;

    programControl->getRobotOptionsFromObject(EquipmentName, optionNames, optionValues);
    throwIfStatusNotOk(programControl);

    for (size_t i = 0; i < optionNames.size(); i++)
    {
        Options.push_back(LTXC::Uxi::NamedString());
        Options[i].name  = optionNames[i];
        Options[i].value = optionValues[i];
    }
    return Options;
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}

void ExternalEquipmentManagerImpl::SetOptions(std::string&& EquipmentName, vector<Uxi::NamedString>&& Options)
{
#if UNISON_RELEASE >= 420
    EvxaMutex mutexLock(evxaMutex);
    programControl->clearStatus();

    vector<string> optionNames;
    vector<string> optionValues;

    for (size_t i = 0; i < Options.size(); i++)
    {
        optionNames.push_back(Options[i].name);
        optionValues.push_back(Options[i].value);
    }

    programControl->setRobotOptions(EquipmentName, optionNames, optionValues);
    throwIfStatusNotOk(programControl);
#else
    throwUnsupportedError(__PRETTY_FUNCTION__);
#endif
}
