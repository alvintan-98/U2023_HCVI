/*
 * Merger STDF test
 */

#include "Test.h"
#include <boost/filesystem.hpp>
#include <fstream>
#include <algorithm>
namespace fs = boost::filesystem;

BOOST_AUTO_TEST_SUITE(Merger)

BOOST_AUTO_TEST_CASE(Scan2007)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path ustdfv4 = fs::path(CUSTOMER_DIR) / "bin/ustdfv4";
    BOOST_REQUIRE(fs::exists(ustdfv4));

    std::string cmd = ustdfv4.string() + " -m -o Scan2007.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/Scan2007.ima0.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/Scan2007.ima1.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/Scan2007.ima2.std";
    fs::path merged = fs::absolute("Scan2007.std");
    if (fs::exists(merged))
        fs::remove(merged);
    std::cout << "Running: " << cmd << "\n";
    BOOST_REQUIRE_EQUAL(system(cmd.c_str()),0);

    fs::path gold = "/vobs/lc-comp/cosmos/stdf/unit_test/Scan2007.gold.std";
    BOOST_REQUIRE(fs::exists(merged));

    namespace stdf = LTXC::STDFv4;
    try
    {
    stdf::Reader reader { merged.string() };
    stdf::Reader goldReader { gold.string() };

    bool sawErrors = false;

    while(!reader.eof() && !goldReader.eof())
    {
        auto recPtr = reader.NextRecord();
        auto & record = *recPtr;
        auto goldRecPtr = goldReader.NextRecord();
        auto & goldRecord = *goldRecPtr;

        // LTXC::STDFv4 records have a Diff method that will print out what fields are different in a record (if any are):
        if (!record.Diff(goldRecord, std::cerr))
        {
            if (!sawErrors) {
                std::cerr << "STDF file: " << merged << "\n";
                std::cerr << "GOLD file: " << gold << "\n";
            }
            BOOST_CHECK(false);
            sawErrors = true;
        }
    }
    BOOST_CHECK_EQUAL(reader.eof(), goldReader.eof());
    } catch(std::exception & ex) {
        std::cout << ex.what() << "\n";
    }

    
    std::ifstream goldStrm(gold.string(), std::ios::binary | std::ios::ate);
    std::ifstream mergedStrm(merged.string(), std::ios::binary | std::ios::ate);
    BOOST_REQUIRE_EQUAL(goldStrm.tellg(), mergedStrm.tellg());
    goldStrm.seekg(0);
    mergedStrm.seekg(0);

    std::istreambuf_iterator<char> goldIt(goldStrm);
    std::istreambuf_iterator<char> mergedIt(mergedStrm);
    std::istreambuf_iterator<char> end;

    BOOST_REQUIRE(std::equal(goldIt, end, mergedIt));
}

BOOST_AUTO_TEST_CASE(Site1024)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path ustdfv4 = fs::path(CUSTOMER_DIR) / "bin/ustdfv4";
    BOOST_REQUIRE(fs::exists(ustdfv4));

    std::string cmd = ustdfv4.string() + " -m -o 1024Site.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/1024Site.ima0.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/1024Site.ima1.std";
    cmd += " /vobs/lc-comp/cosmos/stdf/unit_test/1024Site.ima2.std";
    fs::path merged = fs::absolute("1024Site.std");
    if (fs::exists(merged))
        fs::remove(merged);
    std::cout << "Running: " << cmd << "\n";
    BOOST_REQUIRE_EQUAL(system(cmd.c_str()),0);

    fs::path gold = "/vobs/lc-comp/cosmos/stdf/unit_test/1024Site.gold.std";
    BOOST_REQUIRE(fs::exists(merged));
    
    std::ifstream goldStrm(gold.string(), std::ios::binary | std::ios::ate);
    std::ifstream mergedStrm(merged.string(), std::ios::binary | std::ios::ate);

    BOOST_REQUIRE_EQUAL(goldStrm.tellg(), mergedStrm.tellg());
    goldStrm.seekg(0);
    mergedStrm.seekg(0);

    std::istreambuf_iterator<char> goldIt(goldStrm);
    std::istreambuf_iterator<char> mergedIt(mergedStrm);
    std::istreambuf_iterator<char> end;

    BOOST_REQUIRE(std::equal(goldIt, end, mergedIt));
}

BOOST_AUTO_TEST_SUITE_END()
