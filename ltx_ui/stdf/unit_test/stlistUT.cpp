#define BOOST_TEST_DYN_LINK        
#define BOOST_TEST_MAIN
#include <boost/filesystem.hpp>
#include <boost/test/unit_test.hpp>

#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <sys/types.h>
#include <unistd.h>

using namespace std;
namespace fs = boost::filesystem;

namespace
{
    static fs::path OUTPUT_DIR = fs::temp_directory_path() / fs::unique_path();

    struct F
    {
        F()
        {
            setenv("LTXC_STLIST_UT", "1", 1);   // Sets up PATH environment variable
            boost::system::error_code ec;
            fs::create_directory(OUTPUT_DIR, ec);
        }
        ~F()
        {
            boost::system::error_code ec;
            fs::remove_all(OUTPUT_DIR, ec);
        }
    };
}

BOOST_FIXTURE_TEST_SUITE(STLIST_TEST, F)


BOOST_AUTO_TEST_CASE(U1703_AMS50347FX)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/U1703_AMS50347FX.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -m /vobs/ltx_ui/stdf/unit_test/U1703_AMS50347FX.stdf >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/U1703_AMS50347FX.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(U1709_AMS10001EX)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/U1709_AMS10001EX.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -m /vobs/ltx_ui/stdf/unit_test/U1709_AMS10001EX.stdf >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/U1709_AMS10001EX.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(slot1_MIXED_Wafer_Mix_tsr_2_7_tttttf)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/slot1_MIXED_Wafer_Mix_tsr_2_7_tttttf.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -m /vobs/ltx_ui/stdf/unit_test/slot1_MIXED_Wafer_Mix_tsr_2_7_tttttf.std >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/slot1_MIXED_Wafer_Mix_tsr_2_7_tttttf.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2200)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2200.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -d -r STR /vobs/ltx_ui/stdf/unit_test/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2200.std >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2200.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2201)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2201.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -d -r STR /vobs/ltx_ui/stdf/unit_test/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2201.std >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/Hi3556AV100_CPA_CDX0_D10____Bin4201_FC2201.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(gdr_iExtremes)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/gdr_iExtremes.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist -r GDR /vobs/ltx_ui/stdf/unit_test/gdr_iExtremes.std >& " + outputFile).c_str());

    ifstream ifs1("/vobs/ltx_ui/stdf/unit_test/gdr_iExtremes.txt");
    ifstream ifs2(outputFile);

    istream_iterator<char> b1(ifs1), e1;
    istream_iterator<char> b2(ifs2), e2;

    BOOST_CHECK_EQUAL_COLLECTIONS(b1, e1, b2, e2);
}

BOOST_AUTO_TEST_CASE(NO_FAR_SPR190216)
{
    ostringstream strm;
    strm << OUTPUT_DIR.string() << "/NO_FAR.txt";
    string outputFile = strm.str();
    system(string("$CUSTOMER_DIR/com/stlist /vobs/ltx_ui/stdf/unit_test/NO_FAR.std >& " + outputFile).c_str());

    ifstream ifs(outputFile);
    std::stringstream buffer;
    buffer << ifs.rdbuf();

    std::string str = buffer.str();
    BOOST_REQUIRE(str.find("FAR or MIR record is missing, assuming little endian STDFv4") != std::string::npos);
    BOOST_REQUIRE(str.find("Using Scan:2007.1") != std::string::npos);
}

BOOST_AUTO_TEST_SUITE_END()

