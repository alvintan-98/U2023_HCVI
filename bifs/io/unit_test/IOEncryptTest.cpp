#include <unit_test/LtxSutMacros.h>
#include <fstream>
#include <boost/filesystem.hpp>
#include "Unison.h"
#include "fileapi/CopyFile.h"

namespace fs = boost::filesystem;
using namespace std;

namespace {
    string path      = "encrypt";
    string unfile    = path + "/test.txt";
    string file      = path + "/test_encrypted.txt";
    string intfile   = path + "/int32-ex_encrypted.bin";
    string beintfile = "/vobs/bifs/io/unit_test/conversreadtestbins/beint32-ex.bin";
    string content   = "10 1.2text ffee string end\n20 2.3[mA] temp2";
}

TEST(Encryption)
{
    IntS fd = IO.Open(file.c_str(), "r");
    CHECK(fd != 0);

    IntS iVal;
    IO.Scan(fd, "%d", iVal);
    CHECK_EQUAL(iVal, 10);

    FloatS fVal;
    IO.Scan(fd, "%ftext", fVal);
    CHECK_EQUAL(fVal, 1.2);

    StringS sVal;
    IO.Scan(fd, "%x%s", iVal, sVal);
    CHECK_EQUAL(iVal, 0xffee);
    CHECK_EQUAL(sVal, "string");

    StringS strVal;
    IntS intVal = IO.GetPosition(fd);
    IO.ReadLine(fd, strVal);
    string line1 = content.substr(intVal, content.find('\n') - intVal);
    CHECK_EQUAL(strVal, line1.c_str());

    intVal = IO.GetPosition(fd);
    CHECK_EQUAL(intVal, content.find("20")); // next to read

    IO.ReadLine(fd, strVal);
    string line2 = content.substr(content.find("20"));
    CHECK_EQUAL(strVal, line2.c_str());

    auto pos = content.find("2.3");
    IO.SetPosition(fd, pos);
    IO.Scan(fd, "%f[mA]", fVal);
    CHECK_EQUAL(fVal.GetText(), "2.3mA");

    FILE* file = IO.GetFilePointer(fd);
    char buf[10];
    int cnt = 5;
    CHECK_EQUAL(fread(buf, 1, cnt, file), cnt);
    buf[cnt] = 0;
    CHECK_EQUAL(buf, " temp");

    // negative: read beyond the file size
    IntS1D i1DVal(5);
    IntS stat = IO.Read(fd, i1DVal);
    CHECK_EQUAL(stat, -1);

    IntS status = IO.Close(fd);
    CHECK(status == 0);
}

// partial copy from IOBifs.cpp
TEST(Read_Int_Big_Endian)
{
    IntS stat, stat1;
    IntS fileint, befileint;

    // opening files
    fileint   = IO.Open(intfile.c_str(), "r");
    befileint = IO.Open(beintfile.c_str(), "r");

    IntS Idata_S,Idata1_S;
    IntS1D Idata_1D(4096),Idata1_1D(4096);

    // Checking reading single int variable
    IO.SetPosition(fileint, 4);
    IO.SetPosition(befileint, 4);

    stat  = IO.Read(fileint, Idata_S, NO_CONVERT);
    stat1 = IO.Read(befileint, Idata1_S, BIG_ENDIAN_INT32);
    CHECK_EQUAL(Idata_S, Idata1_S);

    // Checking reading 1D array
    IO.SetPosition(fileint, 0);
    IO.SetPosition(befileint, 0);

    stat  = IO.Read(fileint, Idata_1D, NO_CONVERT);
    stat1 = IO.Read(befileint, Idata1_1D, BIG_ENDIAN_INT32);
    CHECK_ARRAY_EQUAL(Idata_1D, Idata1_1D, 4096);
}

bool preSetup()
{
    UTOverrideDriverLoad();

    fs::remove_all(path);
    fs::create_directories(path);

    // create a file to encrypt
    cout << "Creating " << unfile << endl;
    ofstream strm(unfile, ofstream::out | ofstream::trunc);
    strm << content;
    strm.close();

    // encrypt files

    cout << "Creating encrypted " << file << endl;
    auto flags = stgcore::FileAPI::Flags::Encrypt | stgcore::FileAPI::Flags::Overwrite;
    stgcore::FileAPI::CopyFile(unfile, file, stgcore::Encryption::StreamKey::UserData, flags);

    cout << "Creating encrypted " << intfile << endl;
    const char* intfile_org = "/vobs/bifs/io/unit_test/conversreadtestbins/int32-ex.bin";
    stgcore::FileAPI::CopyFile(intfile_org, intfile, stgcore::Encryption::StreamKey::UserData, flags);

    return true;
}

SIMPLE_RUN_ALL_WITH_SETUP(preSetup);
