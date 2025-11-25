////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTXC Corporation  2007-2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  GaryTellgren 
// Module:  PatCompileNeg.cpp
// Created: Friday Dec 8, 2015
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2015/12/08  GLT  Initial implementation
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// IMPORT -- MORE ENVISION LIBRARIES *******************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <RunTimeData.hxx>

#include <unit_test/LtxSutMacros.h>

// TESTINT IMPLEMENTATION ******************************************************

// ***************************************************************************** 

// *****************************************************************************
bool SetupForTests()
{
    return true;
}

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
    cout << "--------------------------------------------" << endl;
    cout << "-----------End------------------------------" << endl;
    CHECK( status == true);
    if ( status == true ) {
	    system( "rm -rf CompileOutput.txt");
    }
}


bool PresetupPattern()
{
    // true -> force pattern compile.
    CompilePatterns("tcPatternListErr.una", NULL, "-ipct", true, "CompileOutput.txt");
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tcPatternListErr.una", PresetupPattern, SetupForTests);

