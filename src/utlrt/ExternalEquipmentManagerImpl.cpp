#include "ExternalEquipmentManagerImpl.h"
#include "rtm.hxx"
#include "mtplib/enVaccessLib_Client.hxx"
#include <unistd.h>

using namespace std;
using namespace LTXC;

ExternalEquipmentManagerImpl::~ExternalEquipmentManagerImpl()
{
}

void ExternalEquipmentManagerImpl::AddEquipment(string&& Name)
{
    STS sts;
    EAL_InsertEquipObject(Name, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}


void ExternalEquipmentManagerImpl::DeleteEquipment(string&& Name)
{
    STS sts;
    EAL_DeleteEquipObject(Name, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

vector<string> ExternalEquipmentManagerImpl::GetEquipmentNames()
{
    STS            sts;
    vector<string> equipmentNames;
    EAL_GetExtInterfaceNames(equipmentNames, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return equipmentNames;
}

void ExternalEquipmentManagerImpl::SetActiveEquipment(string&& Name)
{
    STS sts;
    EAL_SetActiveExtInterfaceObject(Name, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

string ExternalEquipmentManagerImpl::GetActiveEquipment()
{
    STS    sts;
    string name = "";
    EAL_GetActiveExtInterfaceObject(name, sts);
    return name;
}

void ExternalEquipmentManagerImpl::SetRobotNames(vector<string>&& Names)
{
    STS sts;
    EAL_SetCuriEquipList(Names, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

vector<string> ExternalEquipmentManagerImpl::GetRobotNames()
{
    STS            sts;
    vector<string> robotNames;
    EAL_GetRobotNames(robotNames, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    return robotNames;
}

void ExternalEquipmentManagerImpl::SetRobot(string&& EquipmentName, string&& robotName)
{
    STS sts;
    EAL_InsertCuriEquip(EquipmentName, robotName, sts);
}

string ExternalEquipmentManagerImpl::GetRobot(string&& EquipmentName)
{
    STS    sts;
    string tmp = "";
    EAL_GetRobotEquipFromObject(EquipmentName, tmp, sts);
    return tmp;
}

void ExternalEquipmentManagerImpl::DeleteRobot(string&& EquipmentName)
{
    STS sts;
    EAL_DeleteCuriEquip(EquipmentName, "", sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}

vector<LTXC::Uxi::NamedString> ExternalEquipmentManagerImpl::GetOptions(string&& EquipmentName)
{
    STS                            sts;
    vector<LTXC::Uxi::NamedString> robotOptions;
    vector<string>                 optionNames;
    vector<string>                 optionValues;
    EAL_GetRobotOptionsFromObject(EquipmentName, optionNames, optionValues, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
    for (int i = 0; i < optionNames.size(); i++)
    {
        robotOptions.push_back(LTXC::Uxi::NamedString());
        robotOptions[i].name  = optionNames[i];
        robotOptions[i].value = optionValues[i];
    }
    return robotOptions;
}

void ExternalEquipmentManagerImpl::SetOptions(string&& EquipmentName, vector<Uxi::NamedString>&& Options)
{
    vector<string> optionNames;
    vector<string> optionValues;

    for (auto option : Options)
    {
        optionNames.push_back(option.name);
        optionValues.push_back(option.value);
    }

    STS sts;
    EAL_SetRobotOptions(EquipmentName, optionNames, optionValues, sts);
    if (!sts.ok())
        throw runtime_error(string(sts.msg()));
}