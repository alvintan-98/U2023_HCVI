#define BOOST_TEST_DYN_LINK
#define BOOST_TEST_MODULE TpraTest
#include <boost/test/unit_test.hpp>
#include <iostream>
#include <vector>
#include <iterator>
#include <string>
#include <algorithm>

const std::string archName = getenv("ARCH_NAME");
const std::string target = getenv("TARGET_NAME")?:"";
const std::string launcher = std::string(getenv("CUSTOMER_DIR")?:"") + "/com/launcher -unit_test -nodisplay -f ";

std::vector<std::string> split_string(const std::string& str,
                                      const std::string& delimiter)
{
    std::vector<std::string> strings;

    std::string::size_type pos = 0;
    std::string::size_type prev = 0;
    while ((pos = str.find(delimiter, prev)) != std::string::npos)
    {
        strings.push_back(str.substr(prev, pos - prev));
        prev = pos + 1;
    }

    // To get the last substring (or only, if delimiter is not found)
    strings.push_back(str.substr(prev));
    
    return strings;
}

std::vector<std::string> exec(const std::string cmd)
{
    std::array<char, 128> buffer;
    std::string result;
    std::shared_ptr<FILE> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) throw std::runtime_error("popen() failed!");
    while (!feof(pipe.get())) {
        if (fgets(buffer.data(), 128, pipe.get()) != NULL)
            result += buffer.data();
    }
    return split_string(result, "\n");
}

std::vector<std::string> GetArgs(std::vector<std::string> output)
{
    std::vector<std::string> ret;
    for (unsigned i = 0; i < output.size(); ++i)
    {
        if (output[i].find("ARG:") == 0)
            ret.push_back(output[i].substr(4));
    }
    return ret;
}

std::vector<std::string> GetEnv(std::vector<std::string> output)
{
    std::vector<std::string> ret;
    for (unsigned i = 0; i < output.size(); ++i)
    {
        if (output[i].find("ENV:") == 0)
            ret.push_back(output[i].substr(4));
    }
    return ret;
}
using namespace std;
BOOST_AUTO_TEST_CASE(launcherTest)
{
    auto result = exec(launcher);
    auto args = GetArgs(result);
    BOOST_TEST(args.size() == 5);
    BOOST_TEST(args[0] == "developer");
    BOOST_TEST(args[1] == "-sim");
    BOOST_TEST(args[2] == "-target");
    BOOST_TEST(args[3] == target);
    BOOST_TEST(args[4] == "-nodisplay");

    result = exec(launcher + " -load test.una");
    args = GetArgs(result);
    BOOST_TEST(args.size() == 7);
    BOOST_TEST(args[0] == "developer");
    BOOST_TEST(args[1] == "-sim");
    BOOST_TEST(args[2] == "-target");
    BOOST_TEST(args[3] == target);
    BOOST_TEST(args[4] == "-load");
    BOOST_TEST(args[5] == "test.una");
    BOOST_TEST(args[6] == "-nodisplay");

    result = exec(launcher + "-tpra noFilel.tpra");
    args = GetArgs(result);
    BOOST_TEST(args.size() == 5);
    BOOST_TEST(args[0] == "developer");
    BOOST_TEST(args[1] == "-sim");
    BOOST_TEST(args[2] == "-target");
    BOOST_TEST(args[3] == target);
    BOOST_TEST(args[4] == "-nodisplay");

    result = exec(launcher + "-tpra U1909Old.tpra");
    args = GetArgs(result);
    BOOST_TEST(args.size() == 5);
    BOOST_TEST(args[0] == "developer");
    BOOST_TEST(args[1] == "-sim");
    BOOST_TEST(args[2] == "-target");
    BOOST_TEST(args[3] == target);
    BOOST_TEST(args[4] == "-nodisplay");

    result = exec(launcher + "-tpra U1709.tpra");
    args = GetArgs(result);
    BOOST_TEST(args.size() == 2);
    BOOST_TEST(args[0] == "optool");
    BOOST_TEST(args[1] == "-sim");
    auto env = GetEnv(result);
    for( unsigned i = 0; i < env.size(); ++i)
    {
        if (env[i].find("PATH=") == 0)
            BOOST_TEST(env[i].find("U1709") != std::string::npos);
    }

    result = exec(launcher + "-tpra U5.2.2.tpra");
    args = GetArgs(result);
    BOOST_TEST(args.size() == 2);
    BOOST_TEST(args[0] == "optool");
    BOOST_TEST(args[1] == "-sim");
    env = GetEnv(result);
    for( unsigned i = 0; i < env.size(); ++i)
        if (env[i].find("PATH=") == 0)
            BOOST_TEST(env[i].find("U5.2.2") != std::string::npos);
}
