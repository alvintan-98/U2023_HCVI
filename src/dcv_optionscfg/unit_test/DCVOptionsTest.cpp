#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <iostream>
#include <tuple>

#include "dcv_optionscfg/DCVOptions.h"

using namespace stgcore::DCVConfigOptions;

BOOST_AUTO_TEST_SUITE(DCVOptionsTest)

BOOST_AUTO_TEST_CASE(Basic)
{
    {
        std::vector<std::string> default_paths = GetPaths();
        std::vector<std::string> expected_default_paths {
            "/opt/ltx/site/dcv_options.cfg",
            "/opt/ltx_nic/settings/dcv_options.cfg"};
        BOOST_TEST(default_paths == expected_default_paths);
    }

    AddPath("/vobs/src/dcv_optionscfg/unit_test/dcv_options.cfg");

    {
        std::vector<std::string> default_paths = GetPaths();
        std::vector<std::string> expected_default_paths {
            "/opt/ltx/site/dcv_options.cfg",
            "/opt/ltx_nic/settings/dcv_options.cfg",
            "/vobs/src/dcv_optionscfg/unit_test/dcv_options.cfg"};
        BOOST_TEST(default_paths == expected_default_paths);
    }

    {
        auto cfg1 = Parse();
        auto cfg2 = Parse("/vobs/src/dcv_optionscfg/unit_test/dcv_options.cfg");

        BOOST_TEST(cfg1.instruments.hsi2x.enable_cphy_calibration == false);
        BOOST_TEST(cfg2.instruments.hsi2x.enable_cphy_calibration == false);

        BOOST_TEST(cfg1.instruments.dpin96.enable_high_voltage_leakage_chk == false);
        BOOST_TEST(cfg2.instruments.dpin96.enable_high_voltage_leakage_chk == false);

    }

    AddPath("/vobs/src/dcv_optionscfg/unit_test/dcv_options2.cfg");

    {
        auto cfg1 = Parse();
        auto cfg2 = Parse("/vobs/src/dcv_optionscfg/unit_test/dcv_options2.cfg");

        BOOST_TEST(cfg1.instruments.hsi2x.enable_cphy_calibration == true);
        BOOST_TEST(cfg2.instruments.hsi2x.enable_cphy_calibration == true);

        BOOST_TEST(cfg1.instruments.dpin96.enable_high_voltage_leakage_chk == true);
        BOOST_TEST(cfg2.instruments.dpin96.enable_high_voltage_leakage_chk == true);
    }

    AddPath("/vobs/src/dcv_optionscfg/unit_test/dcv_options3.cfg");

    {
        auto cfg1 = Parse();
        auto cfg2 = Parse("/vobs/src/dcv_optionscfg/unit_test/dcv_options3.cfg");

        BOOST_TEST(cfg1.instruments.hsi2x.enable_cphy_calibration == false);
        BOOST_TEST(cfg2.instruments.hsi2x.enable_cphy_calibration == false);

        BOOST_TEST(cfg1.instruments.dpin96.enable_high_voltage_leakage_chk == true);
        BOOST_TEST(cfg2.instruments.dpin96.enable_high_voltage_leakage_chk == true);
        
        BOOST_TEST((cfg1.instruments.enabled_tasks.find("enable_example_task") != cfg1.instruments.enabled_tasks.end()));
        BOOST_TEST((cfg2.instruments.enabled_tasks.find("enable_example_task") != cfg2.instruments.enabled_tasks.end()));

        BOOST_TEST((cfg1.instruments.enabled_tasks.find("enable_example_task_2") != cfg1.instruments.enabled_tasks.end()));
        BOOST_TEST((cfg2.instruments.enabled_tasks.find("enable_example_task_2") != cfg2.instruments.enabled_tasks.end()));

        BOOST_TEST((cfg1.instruments.enabled_tasks.find("enable_cphy_calibration") != cfg1.instruments.enabled_tasks.end()));
        BOOST_TEST((cfg2.instruments.enabled_tasks.find("enable_cphy_calibration") != cfg2.instruments.enabled_tasks.end()));

        BOOST_TEST((cfg1.instruments.enabled_tasks.find("enable_high_voltage_leakage_chk") != cfg1.instruments.enabled_tasks.end()));
        BOOST_TEST((cfg2.instruments.enabled_tasks.find("enable_high_voltage_leakage_chk") != cfg2.instruments.enabled_tasks.end()));

        BOOST_TEST(cfg1.instruments.enabled_tasks["enable_example_task"] == false);
        BOOST_TEST(cfg2.instruments.enabled_tasks["enable_example_task"] == false);

        BOOST_TEST(cfg1.instruments.enabled_tasks["enable_example_task_2"] == true);
        BOOST_TEST(cfg2.instruments.enabled_tasks["enable_example_task_2"] == true);

        BOOST_TEST(cfg1.instruments.enabled_tasks["enable_cphy_calibration"] == false);
        BOOST_TEST(cfg2.instruments.enabled_tasks["enable_cphy_calibration"] == false);

        BOOST_TEST(cfg1.instruments.enabled_tasks["enable_high_voltage_leakage_chk"] == true);
        BOOST_TEST(cfg2.instruments.enabled_tasks["enable_high_voltage_leakage_chk"] == true);
    }

    Parse("/vobs/src/stgcore_optionscfg/unit_test/dcv_options.err.cfg"); // We expect no errors with bad or missing entries.
}

BOOST_AUTO_TEST_SUITE_END()
