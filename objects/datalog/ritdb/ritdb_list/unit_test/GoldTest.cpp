#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace fs = boost::filesystem;

#include <iostream>
#include <sstream>
#include "pstream.h"

namespace
{
    std::string run(std::string const & cmd)
    {
        redi::ipstream proc(cmd + " 2>&1", redi::pstreams::pstdout);

        std::stringstream strm;
        std::streamsize n;
        while (1)
        {
            char buf[1024];
            while ((n = proc.out().readsome(buf, sizeof(buf))) > 0) {
                strm.write(buf, n);
            }
            if (proc.eof())
                break;
        }
        strm.flush();
        return strm.str();
    }
}

BOOST_AUTO_TEST_SUITE(Gold)

BOOST_AUTO_TEST_CASE(Default)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    auto output = run(executeablePath.string());

    BOOST_REQUIRE_EQUAL(output, R"(ritdb_list - lists rows from a ritdb file
Usage:
  ritdb_list <options> file

Available options:
  -h [ --help ]         produce help message
  --csv                 output as rows of comma separated values
  --remove arg          list of columns not to display (sequence, entityid, 
                        indexid, name, value, value2), can be specified 
                        multiple times, as well as comma separated arguments
  --entityid arg        only shows rows for the provided entity ids, can be 
                        specified multiple times, as well as comma separated 
                        arguments
  --name arg            only shows rows with the provided name, can be 
                        specified multiple times, as well as comma separated 
                        arguments
  --entitytype arg      filters entities by the ENTITY_TYPE value, can be 
                        specified multiple times, as well as comma separated 
                        arguments

Examples:
  ritdb_list --remove sequence,value2 file.ritdb
  ritdb_list --name ENTITY_TYPE --entityid 1,2 file.ritdb
  ritdb_list --remove sequence --remove value2 file.ritdb
  ritdb_list --name ENTITY_TYPE --entityid 1 --entityid 2 file.ritdb

Error: No input file specified

)");
}

BOOST_AUTO_TEST_CASE(ValidDefault)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 6820200380434555527ull);
}

BOOST_AUTO_TEST_CASE(ValidCSV)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --csv /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 17448482115441834953ull);
}

BOOST_AUTO_TEST_CASE(FilterEntityId)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --entityid 1 --entityid 2 /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 11074548258152257941ull);
}

BOOST_AUTO_TEST_CASE(FilterEntityType)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --entitytype RUN_INFO /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 16290818634445211502ull);
}

BOOST_AUTO_TEST_CASE(FilterName)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --name ENTITY_TYPE --name COMMENT --name NUM_TESTS /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 2541794935188955336ull);
}

BOOST_AUTO_TEST_CASE(RemoveColumns)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --remove sequence --remove entityid --remove indexid /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 8262068177639641582ull);
}

BOOST_AUTO_TEST_CASE(MixedSingle)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --remove sequence --name ENTITY_TYPE,COMMENT --entityid 1,12437 --entitytype PART_INSTANCE_OUT,RUN_INFO /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 6300666803939249380ull);
}


BOOST_AUTO_TEST_CASE(Mixed)
{
    const char * CUSTOMER_DIR = getenv("CUSTOMER_DIR");
    BOOST_REQUIRE(CUSTOMER_DIR != NULL);

    fs::path executeablePath = fs::path(CUSTOMER_DIR) / "bin/ritdb_list";
    BOOST_REQUIRE(fs::exists(executeablePath));

    std::string cmd = executeablePath.string();
    cmd += " --remove sequence --name ENTITY_TYPE --name COMMENT --entityid 1 --entityid 12437 --entitytype PART_INSTANCE_OUT --entitytype RUN_INFO /vobs/objects/datalog/ritdb/ritdb_list/unit_test/slot3_FailO_Lot_Mix_tsr_2_7_tttttf.ritdb";
    auto output = run(cmd);

    BOOST_TEST_CONTEXT("\n" << output << "\n")
        BOOST_REQUIRE_EQUAL(std::hash<std::string>{}(output), 6300666803939249380ull);
}

BOOST_AUTO_TEST_SUITE_END()
