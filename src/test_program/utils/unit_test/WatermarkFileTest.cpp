#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>

#include <boost/filesystem.hpp>
namespace bfs = boost::filesystem;

#include <iostream>
#include <fstream>
#include "../WatermarkFile.h"
#include <vector>

using namespace stgcore::TestProgram;
using namespace std;

BOOST_AUTO_TEST_SUITE(WatermarkFileTest)

namespace {
    void tokenize(std::string const &in, const char delim, std::vector<std::string>& out)
    {
        std::stringstream ss(in);
        std::string s;
        while (std::getline(ss, s, delim))
            out.push_back(s);
    }
    // Returns a lambda for the BOOST_*_EXCEPTION predicate
    // to compare the exception string and add context in case it fails
    inline auto expectThrow(const std::string& str)
    {
        return [str](std::exception const& ex) {
            BOOST_TEST_INFO(std::string("Expected: \"") + str + '"');
            BOOST_TEST_INFO(std::string("Actual  : \"") + ex.what() + '"');
            return std::string(ex.what()) == str;
        };
    }
}

BOOST_AUTO_TEST_CASE(NoDirectory)
{
    WatermarkFile wmf;
    string filename("Watermark.txt");
    BOOST_TEST(WatermarkFile::GetFilename() == filename);
    string wpath = wmf.GetFullpath();
    BOOST_TEST(wpath.empty());
}

BOOST_AUTO_TEST_CASE(ExportRealFile)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    // use the global context for this unit test...in reality, though, the watermark ID
    // will use the program key
    WatermarkFile wmf(testDir.c_str());
    string filename("Watermark.txt");
    string id = wmf.GetWatermarkIdText(true);
    BOOST_TEST(!id.empty());
    BOOST_TEST(wmf.WatermarkIdMatches(id));
    vector<string> strVec;
    tokenize(wmf.GetFullpath(), '/', strVec);
    // Check that GetFullpath actually returned a filepath since the file should exist
    BOOST_TEST(strVec[strVec.size()-1] == filename);
    BOOST_TEST(strVec.size() > 1); // there should be a full path
}

BOOST_AUTO_TEST_CASE(ExportDontCareFile)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    // use the global context for this unit test...in reality, though, the watermark ID
    // will use the program key
    WatermarkFile wmf(testDir.c_str());
    string filename("Watermark.txt");
    string id = wmf.GetWatermarkIdText(false);
    BOOST_TEST(!id.empty());
    BOOST_TEST(wmf.WatermarkIdMatches(id));
    BOOST_TEST(wmf.GetFullpath().empty()); // there should be no path because it shouldn't exist (wasn't exported)
}

BOOST_AUTO_TEST_CASE(SetDirPositive)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    // use the global context for this unit test...in reality, though, the watermark ID
    // will use the program key
    WatermarkFile wmf(testDir.c_str());
    string mainId = wmf.GetWatermarkIdText(true);
    // before we do strange stuff, make sure it matches
    BOOST_TEST(wmf.WatermarkIdMatches(mainId));
    bfs::path mainPath = wmf.GetFullpath();
    bfs::path subPath = mainPath.parent_path() / "waterfiles";
    bfs::create_directory(subPath);
    if (bfs::exists(subPath / "Watermark.txt"))
        bfs::remove(subPath / "Watermark.txt");
    bfs::copy_file(mainPath, subPath / "Watermark.txt");
    wmf.SetDirectory(subPath.c_str());
    // Now, fullpath should be empty because we haven't verified that it should exist
    BOOST_TEST(wmf.GetFullpath().empty());
    // haven't modified file, so copy should match
    BOOST_TEST(wmf.WatermarkIdMatches(mainId));
    // now that we verified, it should give us a path
    BOOST_TEST(!wmf.GetFullpath().empty());
}

BOOST_AUTO_TEST_CASE(MessWithFileAndId)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    // use the global context for this unit test...in reality, though, the watermark ID
    // will use the program key
    WatermarkFile wmf(testDir.c_str());
    string goodId = wmf.GetWatermarkIdText(true);
    string badId = goodId;
    BOOST_TEST(badId.length() > 6);
    badId[5] = char(badId[5]+1);
    BOOST_TEST(wmf.WatermarkIdMatches(goodId));
    BOOST_TEST(!wmf.WatermarkIdMatches(badId));  // changed the id
    bfs::path mainPath = wmf.GetFullpath();
    bfs::path subPath = mainPath.parent_path() / "waterfiles" / "Watermark.txt";
    bfs::create_directory(subPath.parent_path());
    if (bfs::exists(subPath))
        bfs::remove(subPath);
    bfs::copy_file(mainPath, subPath);
    bfs::permissions(subPath, bfs::perms::owner_read|bfs::perms::owner_write);
    // alter file
    ofstream fout;
    fout.open(subPath.c_str(), ios::app);
    fout << "change\n";
    fout.close();
    WatermarkFile wmfAlt(subPath.parent_path().c_str());
    BOOST_TEST(!wmfAlt.WatermarkIdMatches(goodId)); // we changed the file
    // what about missing file?
    bfs::remove(subPath);
    WatermarkFile wmfMissing(subPath.parent_path().c_str());
    BOOST_TEST(!wmfAlt.WatermarkIdMatches(goodId)); // we deleted the file
}

BOOST_AUTO_TEST_CASE(WatermarkExceptions)
{
    bfs::path testDir = bfs::read_symlink("/proc/self/exe").parent_path();

    // use the global context for this unit test...in reality, though, the watermark ID
    // will use the program key
    WatermarkFile wmf(testDir.c_str());
    std::string shortId("short"); // not even long enough for IVEC (128/6 = 21.3333)
    // Internal exception caught and only false returned by watermark
    BOOST_TEST(!wmf.WatermarkIdMatches(shortId));
    std::string goodId(wmf.GetWatermarkIdText(true));
    bfs::path mainPath = testDir / "Watermark.txt"; 
    bfs::path subPath = mainPath.parent_path() / "waterfiles" / "Watermark.txt";

    bfs::create_directory(subPath.parent_path());
    if (bfs::exists(subPath))
        bfs::remove(subPath);
    bfs::copy_file(mainPath, subPath);
    bfs::permissions(subPath, bfs::perms::owner_write);
    wmf.SetDirectory(subPath.parent_path().c_str());
    std::string err("File ");
    err += (subPath).c_str();
    err += " cannot be read.";
    BOOST_REQUIRE_EXCEPTION(wmf.GetWatermarkIdText(true), std::runtime_error, expectThrow(err));
    BOOST_REQUIRE_EXCEPTION(wmf.WatermarkIdMatches(goodId), std::runtime_error, expectThrow(err));
}

BOOST_AUTO_TEST_SUITE_END()
