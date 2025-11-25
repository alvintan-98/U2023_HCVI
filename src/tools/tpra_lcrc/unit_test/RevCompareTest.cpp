#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE TpraRevCompare
#include <boost/test/unit_test.hpp>
#include <boost/filesystem.hpp>
#include <fstream>
#include <string>
#include <set>
#include "rapidjson/document.h"
#include <iostream>
#include "uxi/RevisionCompare.h"

namespace fs = boost::filesystem;

const std::string calRevFile = "/vobs/diags/instruments/calibration_revisions.gold";

std::set<std::string> getAllCalRevInst()
{
    std::set<std::string> retSet;
    // autocheck ensures gold file is up to date in current OS
    std::ifstream ifile(calRevFile);
    std::string jsonData, line;
    BOOST_REQUIRE(ifile.is_open());
    if (ifile.is_open())
    {
        while (std::getline(ifile, line))
            jsonData += line;
    }
    rapidjson::Document doc;
    doc.Parse(jsonData.c_str());
    for (rapidjson::Value::ConstMemberIterator itr = doc.MemberBegin(); itr != doc.MemberEnd(); ++itr)
        retSet.insert(itr->name.GetString());
    return retSet;
}


BOOST_AUTO_TEST_CASE(CheckInstrBoardLookup)
{
    auto instrMap = LTXC::Uxi::TpraRevisionCompare::getInstrToBoardMap();
    auto goldInstr = getAllCalRevInst();

#if 0 // TODO: Test temporarily disabled pending fix of SPR194459
    for (auto &gold: goldInstr)
    {
        BOOST_CHECK_MESSAGE(instrMap.find(gold) != instrMap.end(), 
            std::string("TpraRevisionCompare.cpp boardToInstrMap needs updates to reference instrument ") + gold);
    }
#endif
    for (auto &instr: instrMap)
    {
        BOOST_CHECK_MESSAGE(goldInstr.find(instr.first) != goldInstr.end(), 
            std::string("TpraRevisionCompare.cpp boardToInstrMap has instrument '") + instr.first + std::string("' not in ") + calRevFile);
    }
}
