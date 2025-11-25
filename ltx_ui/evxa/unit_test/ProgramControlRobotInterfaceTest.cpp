#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>

using namespace std;

void ProgramControlRobotInterfaceTest()
{
    ProgramControl*         Program           = StartUnisonFixture::Program.get();
    Program->clearStatus();

    BOOST_TEST(Program->insertEquipObject("Equip1") == EVXA::OK);
    BOOST_TEST(Program->insertRobotEquip("Equip2", "Robot2") == EVXA::OK);
    BOOST_TEST(Program->getNumExtInterfaceObjects() == 2);
    BOOST_TEST(Program->getExtInterfaceName(0) == "Equip1");
    BOOST_TEST(Program->getExtInterfaceName(1) == "Equip2");

    BOOST_TEST(Program->deleteEquipObject("Equip2") == EVXA::OK);
    BOOST_TEST(Program->getNumExtInterfaceObjects() == 1);
    vector<string> names;
    BOOST_TEST(Program->getExtInterfaceNames(names) == EVXA::OK);
    BOOST_TEST(names.size() == 1);
    BOOST_TEST(names[0] == "Equip1");

    BOOST_TEST(Program->insertRobotEquip("Equip1", "Robot1") == EVXA::OK);
    BOOST_TEST(Program->getRobotEquipFromObject("Equip1") == "Robot1");

    vector<string> optionNames  = {"Opt1", "Opt2"};
    vector<string> optionValues = {"Val1", "Val2"};
    BOOST_TEST(Program->setRobotOptions("Equip1", optionNames, optionValues) == EVXA::OK);
    vector<string> values;
    BOOST_TEST(Program->getRobotOptionsFromObject("Equip1", names, values) == EVXA::OK);
    BOOST_TEST(names == optionNames);
    BOOST_TEST(values == optionValues);
    BOOST_TEST(Program->deleteRobotOptions("Equip1", {"Opt1"}) == EVXA::OK);
    BOOST_TEST(Program->getRobotOptionsFromObject("Equip1", names, values) == EVXA::OK);
    BOOST_TEST(names.size() == 1);
    BOOST_TEST(names[0] == optionNames[1]);
    BOOST_TEST(values[0] == optionValues[1]);

    BOOST_TEST(Program->deleteRobotEquip("Equip1", "Robot1") == EVXA::OK);
    BOOST_TEST(Program->getRobotEquipFromObject("Equip1") == "");

    BOOST_TEST(Program->setActiveExtInterfaceObject("Equip1") == EVXA::OK);
    BOOST_TEST(Program->getActiveExtInterfaceObject() == "Equip1");

    // BOOST_TEST(Program->getNumberOfRobotNames() == 0);
    vector<string> robots = {"Robot1", "Robot2", "Robot3"};
    BOOST_TEST(Program->setCuriEquipList(robots) == EVXA::OK);
    BOOST_TEST(Program->getNumberOfRobotNames() == robots.size());
    BOOST_TEST(Program->getRobotNames(names) == EVXA::OK);
    BOOST_CHECK_EQUAL_COLLECTIONS(names.begin(), names.end(), robots.begin(), robots.end());
    BOOST_TEST(Program->getRobotName(2) == robots[2]);

    BOOST_TEST(Program->setDmdActiveRobotEquipment("Equip1") == EVXA::BAD_STATUS);
    BOOST_TEST(Program->getDmdActiveRobotEquipment() == "");
    BOOST_TEST(Program->getStatus() == EVXA::BAD_STATUS);
    Program->clearStatus();
}

//     // Robot interface APIs
//     EVXAStatus setCuriEquipList (const std::vector<std::string> &equipList);
//     int getNumberOfRobotNames ();
//     EVXAStatus getRobotNames (std::vector<std::string> &robotList);
//     std::string getRobotName (int index);
//     EVXAStatus deleteRobotEquip (const std::string &equipObjectName, const std::string &equipName);
//     EVXAStatus insertRobotEquip (const std::string &equipObjectName, const std::string &equipName);
//     EVXAStatus deleteRobotOptions (const std::string &equipObjectName, const std::vector<std::string> &optionNames);
//     EVXAStatus setRobotOptions (const std::string &equipObjectName, const std::vector<std::string> &optionNames, const std::vector<std::string> &optionValues);
//     std::string getRobotEquipFromObject (const std::string &equipObjectName);
//     EVXAStatus getRobotOptionsFromObject (const std::string &equipObjectName, std::vector<std::string> &optionNames, std::vector<std::string> &optionValues);
//     EVXAStatus setActiveExtInterfaceObject(const std::string &equipObjectName);
//     std::string getActiveExtInterfaceObject();
//     EVXAStatus deleteEquipObject(const std::string &equipObjectName);
//     EVXAStatus insertEquipObject(const std::string &equipObjectName);
//     int getNumExtInterfaceObjects();
//     std::string getExtInterfaceName(int number);
//     EVXAStatus getExtInterfaceNames(std::vector<std::string> &objectList);
// 	EVXAStatus setDmdActiveRobotEquipment(const std::string& equipObjectName);
// 	std::string getDmdActiveRobotEquipment() const;