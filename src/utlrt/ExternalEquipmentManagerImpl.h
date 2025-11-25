#pragma once
#include "uxi/UxiIf.h"

//-----------------------------------------------------------------------------
//
// This class implements the ExternalEquipmentManager servant.
//
//-----------------------------------------------------------------------------

class ExternalEquipmentManagerImpl : public LTXC::Uxi::ExternalEquipmentManagerServant
{
public:
    virtual ~ExternalEquipmentManagerImpl();
    virtual void                         AddEquipment(std::string&& Name) override;
    virtual void                         DeleteEquipment(std::string&& Name) override;

    virtual std::vector<std::string> GetEquipmentNames() override;

    virtual std::string GetActiveEquipment() override;
    virtual void        SetActiveEquipment(std::string&& Name) override;

    virtual void                     SetRobotNames(std::vector<std::string>&& Names) override;
    virtual std::vector<std::string> GetRobotNames() override;

    virtual void        SetRobot(std::string&& EquipmentName, std::string&& Name) override;
    virtual std::string GetRobot(std::string&& EquipmentName) override;
    virtual void        DeleteRobot(std::string&& EquipmentName) override;

    virtual std::vector<LTXC::Uxi::NamedString> GetOptions(std::string&& EquipmentName) override;
    virtual void                                SetOptions(std::string&& EquipmentName, std::vector<LTXC::Uxi::NamedString>&& Options) override;

private:
};
