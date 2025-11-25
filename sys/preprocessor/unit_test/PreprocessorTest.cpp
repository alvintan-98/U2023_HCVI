#include "unit_test/LtxSutMacros.h"
#include <boost/filesystem.hpp>
#include <boost/filesystem/fstream.hpp>
#include <iostream>
#include <fstream>
#include <functional>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <boost/foreach.hpp>
#include "pstream.h"
#include <regex>

namespace fs = boost::filesystem;

fs::path tempPath;
fs::path goldPath;
std::string cutomerDir;

#define GCC_VERSION (__GNUC__ * 10000 \
                    + __GNUC_MINOR__ * 100 \
                    + __GNUC_PATCHLEVEL__)

#if GCC_VERSION > 40600
std::string gpp =  "-std=c++1y";
#else
std::string gpp =  "-std=c++0x";
#endif

std::string runOnFile(fs::path testFile)
{
    std::string fileName = testFile.stem().string();
    std::string file     = testFile.filename().string();
    tempPath = testFile.parent_path().parent_path() / "/temp";
    
    if(!fs::exists(tempPath))
        fs::create_directory(tempPath);
    // -std=c++1y
    // -std=c++0x
    // -std=c++11
    std::string cmdgpp = "/usr/bin/g++ "+gpp+"  -E -g -DDEBUG -m64 -I"+cutomerDir+"/unison/ltx/include -fPIC -Wwrite-strings -fnon-call-exceptions -fcheck-new -Werror -Wreturn-type "+testFile.string()+" -o "+tempPath.string()+"/"+file+".pre";
    std::cout << cmdgpp << std::endl;
    system(cmdgpp.c_str());
    std::string cmdpre = cutomerDir + "/bin/preprocessor "+tempPath.string()+"/"+file+".pre "+tempPath.string()+"/"+file+".ii.cpp "+tempPath.string()+"/"+file+".mid";
    std::cout << cmdpre << std::endl;
    system(cmdpre.c_str());
    return file;
}

void save(std::string str, std::string name)
{
    std::ofstream out((tempPath / (name +".stripped")).string());
    out << str;
    out.close();
}

bool test(std::string name)
{
    std::string cmd = "/usr/bin/g++ "+ gpp +" -fsyntax-only -I"+cutomerDir+"/unison/ltx/include -c "+(tempPath / name).string()+".ii.cpp";
    int ret_val = system(cmd.c_str());
    if(ret_val != 0) return false;
    std::ifstream strm1((tempPath / (name+".mid")).string()), strm2((goldPath / (name+".mid.gold")).string()), strm3((tempPath / (name+".ii.cpp")).string());

    std::string file((std::istreambuf_iterator<char>(strm1)),
                      std::istreambuf_iterator<char>());

    std::string gold((std::istreambuf_iterator<char>(strm2)),
                      std::istreambuf_iterator<char>());
    
    std::string    ii((std::istreambuf_iterator<char>(strm3)),
                      std::istreambuf_iterator<char>());

    file.erase(std::remove_if(file.begin(),file.end(),isdigit),file.end());
    save(file, name+".mid");
    gold.erase(std::remove_if(gold.begin(),gold.end(),isdigit),gold.end());
    save(gold, name+".mid.gold");
    if(file != gold)
    {
        std::cerr <<"ERROR: " << name+".mid" << " did not match gold file." << std::endl;
        return false;
    }

    if(ii.find("MID_UFP_") == std::string::npos)
    {
        std::cerr <<"ERROR: " << name+".ii.cpp" << " does not contain MID_UFP_." << std::endl;
        return false;
    };
    return true;
}


TEST(TestBifNamespace)
{
    fs::path programPath = boost::filesystem::current_path();
    cutomerDir = std::getenv("CUSTOMER_DIR");
    std::string archName = std::getenv("ARCH_NAME");
    std::string MethodCompiler = cutomerDir + "/bin/MethodCompiler";

    goldPath = programPath / "gold/";
    fs::path p(programPath /"BIFTest/");
    
    fs::directory_iterator end_itr;
    for (fs::directory_iterator itr(p); itr != end_itr; ++itr)
    {
         if (fs::is_regular_file(itr->path()))      
            CHECK(test(runOnFile(itr->path())));
    }
}

TEST(TypoAbort)
{
    std::string dir      = "testFiles/";
    std::string file     = "typo.cpp";
    CHECK(fs::exists(dir + file));

    std::string tempfile = (tempPath / file).string();
    std::string pre      = tempfile + ".pre";
    std::string iicpp    = tempfile + ".ii.cpp";
    std::string mid      = tempfile + ".mid";

    // generate .pre file
    std::string cmdgpp  = "/usr/bin/g++ -o " + pre + " -E " + dir + file;
    std::cout << std::endl << cmdgpp << std::endl;
    system(cmdgpp.c_str());
    CHECK(fs::exists(pre));

    // verify preprocessor generates files without abort
    std::string cmdpre  = cutomerDir + "/bin/preprocessor " + pre + " " + iicpp + " " + mid;
    std::cout << cmdpre << std::endl;
    system(cmdpre.c_str());
    CHECK(fs::exists(iicpp));
    CHECK(fs::exists(mid));

    // run a cmd and create a streambuf that reads its stderr
    std::string cmd = "/usr/bin/g++ -c -fpreprocessed -m64 " + gpp + " -o " + iicpp + ".o " + iicpp;
    std::cout << cmd << std::endl;
    redi::ipstream pstrm(cmd, redi::pstreams::pstderr);

    // check typo error message
    bool found = false;
    std::string line;
    while (std::getline(pstrm, line)) {
        std::cout << line << std::endl;
        if (line.find("testFiles/typo.cpp:10:3: error:") != std::string::npos)
            found = true;
    }
    CHECK(found);
}


TEST(SymbolCollision)
{
    std::vector<std::string> files = {"symbolCollision1.cpp","symbolCollision2.cpp"};
    std::string dir      = "testFiles/";

    std::string libFiles;
    for(int i = 0; i < files.size(); ++i)
    {
        std::string file     = files[i];
        CHECK(fs::exists(dir + file));

        std::string tempfile = (tempPath / file).string();
        std::string pre      = tempfile + ".pre";
        std::string iicpp    = tempfile + ".ii.cpp";
        std::string mid      = tempfile + ".mid";
        libFiles +=  iicpp+ ".o ";

        // generate .pre file
        std::string cmdgpp  = "/usr/bin/g++ -I"+cutomerDir+"/unison/ltx/include -o " + pre + " -E " + dir + file;
        std::cout << std::endl << cmdgpp << std::endl;
        system(cmdgpp.c_str());
        CHECK(fs::exists(pre));

        // verify preprocessor generates files without abort
        std::string cmdpre  = cutomerDir + "/bin/preprocessor " + pre + " " + iicpp + " " + mid;
        std::cout << cmdpre << std::endl;
        system(cmdpre.c_str());
        CHECK(fs::exists(iicpp));
        CHECK(fs::exists(mid));

        // run a cmd and create a streambuf that reads its stderr
        std::string cmd = "/usr/bin/g++ -c -fpreprocessed -m64 " + gpp + " -o " + iicpp + ".o " + iicpp;
        std::cout << cmd << std::endl;
        redi::ipstream pstrm(cmd, redi::pstreams::pstderr);

        // check for errro
        bool error = false;
        std::string line;
        while (std::getline(pstrm, line)) {
            std::cout << line << std::endl;
            if (line.find("error:") != std::string::npos)
                error = true;           
        }
        CHECK(!error);
    }
    std::string cmd = "/usr/bin/ld -relocatable " +  libFiles + " -o  "+dir+"symbolCollision.cpp.ii.cpp.o";
    std::cout << cmd << std::endl;
    redi::ipstream pstrm(cmd, redi::pstreams::pstderr);
    
    bool error = false;
    std::string line;
    while (std::getline(pstrm, line)) {
        std::cout << line << std::endl;
        if (!line.empty())
            error = true;
    }
    CHECK(!error);
}

TEST(Literal)
{
    std::vector<std::string> files = {"units.cpp"};
    std::string dir      = "testFiles/";

    for(int i = 0; i < files.size(); ++i)
    {
        std::string file     = files[i];
        CHECK(fs::exists(dir + file));

        std::string tempfile = (tempPath / file).string();
        std::string pre      = tempfile + ".pre";
        std::string iicpp    = tempfile + ".ii.cpp";
        std::string mid      = tempfile + ".mid";

        //generate .pre file
        std::string cmdgpp  = "/usr/bin/g++ -I"+cutomerDir+"/unison/ltx/include -o " + pre + " -E " + dir + file;
        std::cout << std::endl << cmdgpp << std::endl;
        system(cmdgpp.c_str());
        CHECK(fs::exists(pre));
       
        // verify preprocessor generates files without abort
        std::string cmdpre  = cutomerDir + "/bin/preprocessor " + pre + " " + iicpp + " " + mid;
        std::cout << cmdpre << std::endl;
        system(cmdpre.c_str());
        CHECK(fs::exists(iicpp));
        CHECK(fs::exists(mid));

        std::regex pattern1(R"(0ms)");
        std::regex pattern2(R"(10aA)");
        std::regex pattern3(R"(!0A)");

        std::string line;
        bool foundPattern = false;

        std::ifstream inputFile(iicpp); // Replace with your file path
        while (std::getline(inputFile, line)) 
        {
            if (std::regex_search(line, pattern1) || std::regex_search(line, pattern2) || std::regex_search(line, pattern3)) 
            {
                foundPattern = true;
                break;
            }
        }
        CHECK(!foundPattern);
        inputFile.close();
     }
}

bool MyPreSetup()
{
    UTOverrideDriverLoad();
    return true;
}

SIMPLE_RUN_ALL_WITH_PRE_SETUP(MyPreSetup);
