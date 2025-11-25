#define BOOST_TEST_MODULE DiagBridgeUnitTest
#include <boost/test/included/unit_test.hpp>
#include <boost/program_options.hpp>
#include <boost/filesystem.hpp>
#include <iostream>
#include "ascii_io/AsciiIO.h"
#include "AsciiIOUnitTestUtils.h"

using namespace std;
using namespace stgcore;

namespace bpo = boost::program_options;
//-----------------------------------------------------------------------------
//
// Parses and validates the command-line options
//
//-----------------------------------------------------------------------------
bpo::variables_map parseOptions(int argc, char* argv[])
{
    bpo::variables_map                  args;
    bpo::options_description            desc("Allowed options");
    bpo::positional_options_description pd;
    pd.add("input", 1);
    pd.add("output", 2);
    desc.add_options()("help,h", "help message")("input,i", bpo::value<string>(), "input file")("output,o", bpo::value<string>(), "output file");

    try
    {
        bpo::store(bpo::command_line_parser(argc, argv).options(desc).positional(pd).run(), args);
        bpo::notify(args);
    }
    catch (exception& exp)
    {
        cerr << "Error: " << exp.what() << endl
             << desc;
        exit(1);
    }
    return args;
}

class GlobalFixture
{
public:
    GlobalFixture()
    {
        bpo::options_description desc("Allowed options");
        desc.add_options()("help,h", "help message")("tester", bpo::value<string>(), "tester")("release,r", bpo::value<string>(), "release");

        bpo::variables_map args;
        try
        {
            auto               argc = boost::unit_test::framework::master_test_suite().argc;
            auto               argv = boost::unit_test::framework::master_test_suite().argv;
            bpo::variables_map args = parseOptions(argc, argv);
            // if (!args.count("input"))
            //     throw runtime_error("error: no input file specified.");
            // if (!args.count("output"))
            //     throw runtime_error("error: no output file specified.");
            // inputFile       = args["output"].as<string>();
            // outputDirectory = args["input"].as<string>();
        }
        catch (exception& e)
        {
            cerr << e.what() << endl;
            exit(1);
        }
    }

    ~GlobalFixture()
    {
    }

    GlobalFixture(const GlobalFixture&) = delete;
    GlobalFixture& operator=(const GlobalFixture&) = delete;

    std::string inputFile;
    std::string outputDirectory;
};

BOOST_GLOBAL_FIXTURE(GlobalFixture);


pair<int, string> DiffFile(const std::string& fileA, const std::string& fileB, bool ignoreSpace)
{
    std::string diff = "/bin/diff";
    if (ignoreSpace)
        diff += " -b";
    std::string           command(diff + " -I Unison:SyntaxRevision " + fileA + " " + fileB);
    std::array<char, 128> buffer;
    std::string           result;

    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe)
        throw runtime_error("Could not execute " + command);
    while (fgets(buffer.data(), 128, pipe) != NULL)
    {
        result += buffer.data();
    }
    auto returnCode = pclose(pipe);

    return make_pair(returnCode, result);
}

void CheckProgram(const std::string& program, const std::string& error_file, const std::string& gold_file)
{
    // Read the input file
    AsciiIO::UnisonProgramData programData = AsciiIO::ParseUnisonSyntax(program);
    BOOST_TEST(programData.successful == false);
    BOOST_TEST(programData.errors.empty() == false);

    ofstream errorFile(error_file);
    for (auto&& error : programData.errors)
        errorFile << "Error: " << error.location << "- " << error.message << endl;
    errorFile.close();
    pair<int, string> diff = DiffFile(error_file, gold_file);
    BOOST_TEST(diff.second.empty(), "Errors don't match gold file \n" << diff.second);
    BOOST_TEST(diff.first == 0);
}

namespace fs = boost::filesystem;

std::vector<std::pair<std::string, std::string>> CompareProgram(const std::string& loaddir, const std::string& savedir)
{
    std::vector<std::pair<std::string, std::string>> rval;
    std::string                                      unaFile;
    fs::recursive_directory_iterator                 unaIt(loaddir);
    fs::recursive_directory_iterator                 end;
    while (unaIt != end)
    {
        if (!fs::is_directory(*unaIt) && (unaIt->path().extension() == ".una" || unaIt->path().extension() == ".uno"))
        {
            const std::string filename = unaIt->path().filename().string();
            auto              diff     = DiffFile(unaIt->path().string(), savedir + "/" + filename);
            BOOST_TEST(diff.second.empty(), "diffs for file: " << filename << "\n"
                                                               << diff.second);
            rval.push_back(make_pair(filename, diff.second));
        }
        ++unaIt;
    }
    return rval;
}

// std::vector<std::pair<std::string, std::string>> CompareProgram(const std::string& loaddir, const std::string& savedir)
// {
    // std::vector<std::pair<std::string, std::string>> rval;
    // std::string                                      unaFile;
    // fs::recursive_directory_iterator                 unaIt(loaddir);
    // fs::recursive_directory_iterator                 end;
    // while (unaIt != end)
    // {
        // if (!fs::is_directory(*unaIt) && (unaIt->path().extension() == ".una" || unaIt->path().extension() == ".uno"))
        // {
            // const std::string filename = unaIt->path().filename().string();
            // auto              diff     = DiffFile(unaIt->path().string(), savedir + "/" + filename);
            // BOOST_TEST(diff.second.empty(), "diffs for file: " << filename << "\n"
                                                               // << diff.second);
            // rval.push_back(make_pair(filename, diff.second));
        // }
        // ++unaIt;
    // }
    // return rval;
// }
