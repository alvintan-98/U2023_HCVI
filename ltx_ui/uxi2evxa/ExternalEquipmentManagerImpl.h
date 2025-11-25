#pragma once

#include "uxi/idl/UxiIf.h"


//-----------------------------------------------------------------------------
//
// This class implements the ExternalEquipmentManager servant.
//
//-----------------------------------------------------------------------------

class ExternalEquipmentManagerImpl : public LTXC::Uxi::ExternalEquipmentManagerServant
{
public:
    virtual ~ExternalEquipmentManagerImpl();
    virtual void                         AddEquipment(std::string&& Name) CLASS_MEMBER_OVERRIDE;
    virtual void                         DeleteEquipment(std::string&& Name) CLASS_MEMBER_OVERRIDE;

    virtual std::vector<std::string> GetEquipmentNames() CLASS_MEMBER_OVERRIDE;

    virtual std::string GetActiveEquipment() CLASS_MEMBER_OVERRIDE;
    virtual void        SetActiveEquipment(std::string&& Name) CLASS_MEMBER_OVERRIDE;

    virtual void                     SetRobotNames(std::vector<std::string>&& Names) CLASS_MEMBER_OVERRIDE;
    virtual std::vector<std::string> GetRobotNames() CLASS_MEMBER_OVERRIDE;

    virtual void        SetRobot(std::string&& EquipmentName, std::string&& Name) CLASS_MEMBER_OVERRIDE;
    virtual std::string GetRobot(std::string&& EquipmentName) CLASS_MEMBER_OVERRIDE;
    virtual void        DeleteRobot(std::string&& EquipmentName) CLASS_MEMBER_OVERRIDE;

    virtual std::vector<LTXC::Uxi::NamedString> GetOptions(std::string&& EquipmentName) CLASS_MEMBER_OVERRIDE;
    virtual void                                SetOptions(std::string&& EquipmentName, std::vector<LTXC::Uxi::NamedString>&& Options) CLASS_MEMBER_OVERRIDE;

private:
};
