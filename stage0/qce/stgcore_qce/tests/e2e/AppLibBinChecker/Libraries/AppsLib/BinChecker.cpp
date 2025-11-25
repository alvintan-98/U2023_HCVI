#include <Unison.h>
#include <iostream>
#include <math.h>
#include <cstdlib>
#include "DLLApplication.hxx"
#include "shmptr_2d_array.hxx"
#include "ShmptrArray.hxx"
#include "/vobs/objects/include/UTL_ApplicationLibrary.h"
#include "/vobs/src/encryption/EncryptionInterface.h"
#include "/vobs/src/include/UTLErrorHandlerSA.hxx"
#include <fstream>
using namespace std;

static string fileName = "/vobs/stage0/qce/stgcore_qce/tests/e2e/tempfiles1/BinChecker/Libraries/AppsLib/NewFile.cpp";
static string content = "// this is just a comment\n";
void AddFileToAppLib()
{
    // write out file using the encryption IOStream
    auto strm = stgcore::Encryption::CreateOStream(fileName, stgcore::Encryption::StreamKey::CPPSource);
    if (!strm || !*strm) // strm is a pointer, check that it's okay and the ostream is okay, too
        return;
        
    *strm << content;

    AppLibList list = UTL_ApplicationLibrary::getAllLibraries();
    UTL_ApplicationLibrary* binCheckerLib = nullptr;
    for (auto lib : list)
    {
        std::string libName = lib->getLibraryName();
        if (libName == "BinCheckerAppLib")
            binCheckerLib = lib;
    }
    if (!binCheckerLib)
        return;

    ApplLibReturnCode retCode = binCheckerLib->addSourceFileFullname("../Libraries/AppsLib/NewFile.cpp", false);
    if (retCode == ApplLibReturnCode::ApplLib_DupFileName)
        std::cout << "File Already Exists" << std::endl;
    else if (retCode == ApplLibReturnCode::ApplLib_Succeeded)
        std::cout << "File Successfully Added" << std::endl;
    else
        std::cout << "Internal Error" << std::endl;
    
}

TMResultM ReturnValue(TMResultM val)
{
    return val;
}

TMResultM ResetBinValue_func(UnsignedM &BinResetValue)
{
    //        Expr = Expr { String = "Site(111111->BinSelected,222222->BinSelected,333333->BinSelected,444444->BinSelected,555555->BinSelected,666666->BinSelected,777777->BinSelected,888888->BinSelected,999999->BinSelected,101010->BinSelected,1111111->BinSelected,121212->BinSelected,131313->BinSelected,141414->BinSelected,151515->BinSelected,161616->BinSelected)"; }

    Sites SavedSites = ActiveSites;
    SiteIter site_iter = SavedSites.Begin();

    for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
            BinResetValue[*site_iter] = (int(*site_iter) * 111111);
    }
 
    return TM_PASS;
}

TMResultM SetBinValue_func(UnsignedS MaxHardwareBin, UnsignedM &BinSetValue)
{
    Sites SavedSites = ActiveSites;
    SiteIter site_iter = SavedSites.Begin();

    UnsignedS calculated_bin;
    static unsigned int s = time(NULL);
    for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
        calculated_bin = rand_r(&s);
        calculated_bin = calculated_bin % MaxHardwareBin;
        BinSetValue[*site_iter] = calculated_bin;
    }
 
    return TM_PASS;
}

TMResultM BinCode_test_func(BoolS RandomBinning, UnsignedM BinSelected, UnsignedM ConstantBin, UnsignedS LowLimit, UnsignedS HighLimit, BoolS DisableDatalog)
{
    // This function is used to test the BinCode
    // for Datalog purposes. The Datalog, if enabled,
    // can be compared to the actual BinTool Result.

    TMResultM local_result = TM_PASS;

    UnsignedM test_bin = RandomBinning ? BinSelected : ConstantBin;

    local_result = DLOG.Value(test_bin, LowLimit, HighLimit, 
                   UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, ER_PASS, !DisableDatalog);

    return local_result;
}

TMResultM DisplayCell_And_PrivateContext_test()
{
    std::ofstream myfile;
    myfile.open ("/vobs/stage0/qce/stgcore_qce/tests/e2e/tempfiles1/BinChecker.log");
    {
        Expr expr("PublicLevels.ExecSeq._Row0");
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiValue)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiRange)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExprName)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowUnits)<< std::endl;
    }
    {
        Expr expr("PublicLevels.Delay._Row0");
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiValue)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiRange)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExprName)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowUnits)<< std::endl;
    }
    {
        Expr expr("PrivateLevels.ExecSeq._Row0");
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiValue)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiRange)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExprName)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowUnits)<< std::endl;
    }
    {
        Expr expr("PrivateLevels.Delay._Row0");
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExpr) << std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiValue)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowMultiRange)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowExprName)<< std::endl;
        myfile << expr.DisplayCell(ev_ExprDisplayMode::ev_ShowUnits)<< std::endl;
    }
    myfile.close();

    if (!RunTimeCache::IsPrivateContext())
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "The TestBlock (Block2) is set to Private.  This statement should not hit.");
    return TM_PASS;
}

static StringS path = "/vobs/stage0/qce/stgcore_qce/tests/e2e/tempfiles1/";
static StringS BifFile = path +"BIF_IO_test.bif";
static StringS logFile = path + "BIF_IO_test.log";

TMResultM BIF_IO_test()
{
    IntS number = 9999;
    IntS result;
    std::ofstream myfile;
    myfile.open (logFile);
    
    // Write to new file
    IntS fileWrite = IO.Open(BifFile, "w");
    myfile  << "write: " << IO.Write(fileWrite, number) << " "  << number << std::endl;
    myfile  << "write: " << IO.Write(fileWrite, ++number) << " " << number << std::endl;
    IO.Close(fileWrite);
    IntS fileRead = IO.Open(BifFile, "r");
    myfile  << "read: " << IO.Read(fileRead, result,NO_CONVERT) << " "<<  result << std::endl;
    myfile  << "read: " << IO.Read(fileRead, result,NO_CONVERT) << " " << result << std::endl;
    IO.Close(fileRead);
    
    //Overwrite file
    number = 1111;
    fileWrite = IO.Open(BifFile, "w");
    myfile  << "write: " << IO.Write(fileWrite, number) << " "  << number << std::endl;
    myfile  << "write: " << IO.Write(fileWrite, ++number) << " " << number << std::endl;
    IO.Close(fileWrite);
    fileRead = IO.Open(BifFile, "r");
    myfile  << "read: " << IO.Read(fileRead, result,NO_CONVERT) << " "<<  result << std::endl;
    myfile  << "read: " << IO.Read(fileRead, result,NO_CONVERT) << " " << result << std::endl;
    
    StringS resultS;
    fileWrite = IO.Open(BifFile, "w");
    myfile  << "write: " << IO.Print(fileWrite, StringS("10 This is a test")) << " " << "10 This is a test 10" << std::endl;
    IO.Close(fileWrite);
    fileRead = IO.Open(BifFile, "r");
    myfile  << "read: " << IO.ReadLine(fileRead, resultS) << " " << resultS << std::endl;
    IO.Close(fileRead);
    
    // Scan
    fileRead = IO.Open(BifFile, "r");
    IntS iVal;
    myfile << "scan: " <<  IO.Scan(fileRead, "%d", iVal) << " " << iVal << std::endl;
    IO.Close(fileRead);
    
    //fileRead = IO.Open(BifFile, "r+");
    //fileWrite = IO.Open(BifFile, "a");
    //fileWrite = IO.Open(BifFile, "w+");
     
    myfile.close();
    return TM_PASS;
}


