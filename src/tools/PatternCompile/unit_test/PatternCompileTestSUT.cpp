////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Gary Tellgren
// Module:      PatternCompileTestSUT.cpp
//
// Description:
//  Software unit test for testing upc auto compile. The auto compile feature
//  will compile a upf if the upf file rev number is less than the current rev number
//   
//  1/15/2018 - Changed name to PatternCompileTestSUT.
//  1/15/2018 - Added tests for Generic pattern compile
////////////////////////////////////////////////////////////////////////////////

#include <unit_test/LtxSutMacros.h>


#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>

#endif

//#include <dev/UTLDigitalSupport.h>
#include <UnisonDriver.h>





TEST (CheckPatternCompileErrors)

{

    bool status = true;

    cout << "---------------------------------------------" << endl;
    cout << " Start of Micro Instruction Compile Error Test " << endl;
    cout << "---------------------------------------------" << endl;
    char buff[256];
    
    sprintf(buff, "diff -q CompileOutput.txt.gold CompileOutput.txt");
    if (system(buff) != 0 )
	    status = false;

    CHECK( status == true);
    if ( status == true ) {
	    system( "rm -rf CompileOutput.txt");
    }

    sprintf(buff, "diff -q DashRCompileOutput.txt.gold DashRCompileOutput.txt");
    if (system(buff) != 0 )
        status = false;

    CHECK(status == true);
    if (status == true ) {
        system( "rm -rf DashRCompileOutput.txt");
    }

    // force compile, not using -f because we are checking to make sure Pat0.upf is compiled
    // because of a revision change.
    system("rm -f *.upf");
    cout << "-----------End------------------------------" << endl;
}

TEST (TestGenerateFunction)

{
    bool status = true;

    cout << "---------------------------------------------" << endl;
    cout << " Start of Generate Test                      " << endl;
    cout << "---------------------------------------------" << endl;
    if (system("upc -ipct -g PatternCompileTest.una") != 0)
        status = false;
    CHECK(status == true);

    system("CompilePatterns >CompileOutput.txt.gen");
    system("sed -i '1d' CompileOutput.txt.gen");
    system("sed -i '$d' CompileOutput.txt.gen");
    if (system("diff -q CompileOutput.txt.gold CompileOutput.txt.gen") != 0)
        status = false;

    CHECK(status == true);
    if ( status == true ) {
        system("rm -f CompileOutput.txt.gen");
        system("rm -f CompilePatterns");
        system("rm -f MSDSetup1_CompilePats");
        system("rm -f VPSA_MTD_CompilePats");
    }

    system("rm -f *.upf");
    cout << "-----------End GenerateTest-------------------" << endl;
}

bool PreSetupPattern()
{
    // copy the saved upf that has a lower FileRevNumber into Pat0.upf
    system("cp SavedPat0.upf.old Pat0.upf");
    system("chmod 664 Pat0.upf");
    // compile the patterns with out force compile, should compile because the rev number
    // is less than current rev number.
    CompilePatterns("PatternCompileTest.una", NULL, "-ipct", false, "CompileOutput.txt");
    CompilePatterns("PatternCompileTest.una", NULL, "-r U1909", false, "DashRCompileOutput.txt");
    return true;
}

bool PostSetup(void)
{
    return true;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatternCompileTest.una", PreSetupPattern, PostSetup);

