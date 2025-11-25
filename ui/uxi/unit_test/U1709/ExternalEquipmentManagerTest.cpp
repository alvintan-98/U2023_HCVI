#include <iostream>
#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
// #include "ExternalEquipmentManager.h"
#include "StateCallback.h"
#include "Fixtures.h"

using namespace std;
using namespace LTXC;

// load program and create & register callbacks
class ExternalEquipmentManagerFixture : public LoadProgramFixture
{
public:
    ExternalEquipmentManagerFixture()
        : LoadProgramFixture("test_program/test.una")
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
    {
        manager().setStateCallback(stateCallback);
    }

    shared_ptr<StateCallback> stateCallback;
};

BOOST_FIXTURE_TEST_SUITE(ExternalEquipmentManagerTest, ExternalEquipmentManagerFixture)

BOOST_AUTO_TEST_CASE(EquipmentTest)
{
    auto equipmentManager = manager().equipmentManager();
    stateCallback->clear();

    std::string equipment1 = "Equip1";
    std::string equipment2 = "Equip2";
    equipmentManager.AddEquipment(equipment1);
    equipmentManager.AddEquipment(equipment2);
    vector<string> names  = {equipment1, equipment2};
    BOOST_TEST(equipmentManager.GetEquipmentNames() == names);

    equipmentManager.SetRobot(equipment2, "Robot2"); // needs this to delete equipment
    equipmentManager.DeleteEquipment(equipment2);
    names.pop_back();
    BOOST_TEST(equipmentManager.GetEquipmentNames() == names);

    equipmentManager.SetRobot(equipment1, "Robot1");
    BOOST_TEST(equipmentManager.GetRobot(equipment1) == "Robot1");

    equipmentManager.DeleteRobot(equipment1);
    BOOST_TEST(equipmentManager.GetRobot(equipment1) == "");
    equipmentManager.SetRobot(equipment1, "Robot2");

    vector<Uxi::NamedString> options = {Uxi::NamedString("Opt1", "Val1"), Uxi::NamedString("Opt2", "Val2")};
    equipmentManager.SetOptions(equipment1, options);
    auto opts = equipmentManager.GetOptions(equipment1);
    BOOST_TEST(opts.size() == 2);
    BOOST_TEST(opts[0].name == options[0].name);
    BOOST_TEST(opts[0].value == options[0].value);
    BOOST_TEST(opts[1].name == options[1].name);
    BOOST_TEST(opts[1].value == options[1].value);

    BOOST_TEST(equipmentManager.GetRobot(equipment1) == "Robot2");

    equipmentManager.SetActiveEquipment(equipment1);
    BOOST_TEST(equipmentManager.GetActiveEquipment() == equipment1);

    vector<string> robots = {"Robot1", "Robot2", "Robot3"};
    equipmentManager.SetRobotNames(robots);
    BOOST_TEST(equipmentManager.GetRobotNames() == robots);

    // negative test
    equipmentManager.AddEquipment("Equip1");
    errorCallback->waitMessage();
    BOOST_TEST(errorCallback->getFullLog().find("Advisory: External Interface Object Equip1 already exists. Will not create the same object") != string::npos);
    errorCallback->clearLog();
}

BOOST_AUTO_TEST_SUITE_END()
