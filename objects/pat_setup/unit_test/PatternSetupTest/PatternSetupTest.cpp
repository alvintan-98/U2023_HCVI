////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Peter Reiter
// Module:  PatternSetupTest.cpp
// Created: May 21, 2012
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h

#include <unit_test/LtxSutMacros.h>
#include <PatSetup.hxx>
#include "TIPattern.hxx"
#include <utl_PinML.h>
#include <boost/foreach.hpp>
#include <algorithm>
using namespace std;

template <class T>
ostream &operator<< (ostream& out, vector<T> vec)
{
    out << "{";
    for (auto it = vec.begin(); it != vec.end(); it++)
        out << ((it != vec.begin()) ? ", " : "") << *it;
    out << "}";
    return out;
}
const string psetup1 = "MPSA";
const string psetup1b = "MPSB";
const string pattern1 = "MPatA";
const string pattern2 = "MPatB";
const string defaultSourcePath1A = "../Pattern/PatternSources";
const string defaultSourcePath1B = "./Patterns";
const string defaultSourcePath2 = "../Pattern/PatternSources/Blah";
const string defaultBinaryPath1A = "../Pattern/PatternBinary";
const string defaultBinaryPath1B = "./Patterns";
const string defaultBinaryPath2 = "../Pattern/PatternBinary/Blah";
const string sourcePath = ".";
const string binaryPath = ".";
const string myNamespace = "MSDI";
const string myFilename = "patternFileName";
const string burstName1 = "MPSABurst";
const string burstStartLabel = "MPatA.first_vector_label";
const string burstEndLabel = "MPatB.last_vector_label";
const string burstRowName1 = "MPatARow";
char validAliases[] = { '0', '1', 'L', 'H', 'M', 'V', 'X', '-', 'S', 'K', 'W', 'R' };


TEST(NamespaceAPIs)
{    
    const char *pats[] = {"MPatA", "MPatB", "MPatC2", "MPatD2"};
    const char *patsWOLocal[] = {};
    const char *bursts[] = {"MPSABurst", "MPSABurst2", "MPSABurstFail1", "AnotherBurst"};
    const char *burstsWOLocal[] = {"MPSABurstFail1"};
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    char buffer[1024];
    string absolutePath;
    if (getcwd(buffer, 1024) > reinterpret_cast<void*>(0))
        absolutePath = buffer;
    absolutePath += "/dummy";
    string relativePath = psetup_obj->ConvertAbsolutePathToRelativePath(absolutePath);
    CHECK (relativePath == "./dummy");

    std::vector<std::string> patternList(pats, pats+(sizeof(pats)/sizeof(const char *)));
    std::vector<std::string> nsPatternList = psetup_obj->GetNamespacePatternList(false);
    CHECK_EQUAL (patternList, nsPatternList);
    std::vector<std::string> patternList2(patsWOLocal, patsWOLocal+(sizeof(patsWOLocal)/sizeof(const char *)));

    CHECK (patternList2 == psetup_obj->GetNamespacePatternList(true));

    std::vector<std::string> patternBursts(bursts, bursts+(sizeof(bursts)/sizeof(const char *)));
    CHECK_EQUAL (patternBursts, psetup_obj->GetNamespacePatternBursts(false));
    std::vector<std::string> m = psetup_obj->GetNamespacePatternBursts(false);

    std::vector<std::string> patternBursts2(burstsWOLocal, burstsWOLocal+(sizeof(burstsWOLocal)/sizeof(const char *)));
    CHECK (patternBursts2 == psetup_obj->GetNamespacePatternBursts(true));
}

TEST (PinModeAPIs)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    CHECK_EQUAL (psetup_obj->GetNumPinModesRows(), 3);
    CHECK_EQUAL (psetup_obj-> GetNumPinModesSubRows (0), 8);
    CHECK_EQUAL (psetup_obj-> GetNumPinModesSubRows (1), 8);
    CHECK_EQUAL (psetup_obj-> GetNumPinModesSubRows (2), 16);
    int inPin = utl_PinMCast(UTL::PinM("P008")).GetPgid();
    int outPin = utl_PinMCast(UTL::PinM("P000")).GetPgid();
    int bidPin = utl_PinMCast(UTL::PinM("P016")).GetPgid();
    int exceptionPin = utl_PinMCast(UTL::PinM("P031")).GetPgid();
    int inRow = 0, outRow = 0, bidRow = 0, subrow = 0;
    CHECK (psetup_obj-> FindPinModesRow (inPin, inRow));
    CHECK (psetup_obj-> FindPinModesRow (outPin, outRow));
    CHECK (psetup_obj-> FindPinModesRow (bidPin, bidRow, subrow));
    CHECK_EQUAL (inRow, 0);
    CHECK_EQUAL (outRow, 1);
    CHECK_EQUAL (bidRow, 2);
    CHECK_EQUAL (subrow, -1); // sub row has no local definition so we get the parent
    CHECK (psetup_obj-> FindPinModesRow (exceptionPin, bidRow, subrow));
    CHECK_EQUAL (bidRow, 2);
    CHECK (subrow != -1); // sub row has local definitions
    CHECK_EQUAL (psetup_obj-> PinModesContainsPinGroup (0), TRUE);
    CHECK_EQUAL (psetup_obj-> PinModesContainsPinGroup (1), TRUE);
    CHECK_EQUAL (psetup_obj-> PinModesContainsPinGroup (2), TRUE);
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (0, -1, EV_PM_BUSPIN, ev_ShowValue), "AllIns");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (1, -1, EV_PM_BUSPIN, ev_ShowValue), "AllOuts");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, -1, EV_PM_BUSPIN, ev_ShowValue), "AllBids");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 15, EV_PM_BUSPIN, ev_ShowValue), "P031");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 14, EV_PM_BUSPIN, ev_ShowValue), "P030");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 13, EV_PM_BUSPIN, ev_ShowValue), "P029");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (0, -1, EV_PM_TERMINATION, ev_ShowValue), "Term:Off");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (1, -1, EV_PM_TERMINATION, ev_ShowValue), "Term:ActiveLoad");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, -1, EV_PM_TERMINATION, ev_ShowValue), "Term:VTT");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 15, EV_PM_TERMINATION, ev_ShowValue), "Term:ActiveLoad");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 14, EV_PM_TERMINATION, ev_ShowValue), "Term:Off");
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCell (2, 13, EV_PM_TERMINATION, ev_ShowValue), "Term:HVTT");

    psetup_obj-> AppendPinModesRow (2);
    CHECK_EQUAL (TRUE, psetup_obj -> SetPinModesRowCell (3, -1, EV_PM_CLK_SOURCE, "Clk:C3_ASync"));
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCellChar (3, -1, EV_PM_CLK_SOURCE), "Clk:C3_ASync");
    psetup_obj-> InsertPinModesRow (2);
    CHECK_EQUAL (psetup_obj->GetNumPinModesRows(), 5);
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCellChar (4, -1, EV_PM_CLK_SOURCE), "Clk:C3_ASync");
    psetup_obj-> DeletePinModesRow (3);
    CHECK_EQUAL (psetup_obj->GetNumPinModesRows(), 4);
    CHECK_EQUAL (psetup_obj-> GetPinModesRowCellChar (3, -1, EV_PM_CLK_SOURCE), "Clk:C3_ASync");
    
#if 0
    // PAR UDIG TBD - this will depend on WaveformTable
    void GetFormatSelections (evWaveformFormatType format_type, EV_FormatFilter filter, ConstCharPtrArray &formatNames) const; // fills up the list of array of formatNames, ConstCharPtrArray, found format names which usedType matched with selected filter type.
#endif
}

TEST(PatternListAPIs)
{
    EVO_PatSetup* psetupa_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK_ABORT_FAIL (psetupa_obj != NULL);
    EVO_PatSetup* psetupb_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1b.c_str(), EV_PAT_SETUP );
    CHECK_ABORT_FAIL (psetupb_obj != NULL);

    CHECK_EQUAL (defaultSourcePath1A.c_str(), psetupa_obj->GetDefaultSourcePath());
    CHECK_EQUAL (defaultSourcePath1B.c_str(), psetupb_obj->GetDefaultSourcePath());
    psetupa_obj->SetDefaultSourcePath (defaultSourcePath2.c_str());
    CHECK_EQUAL (psetupa_obj->GetDefaultSourcePath(), defaultSourcePath2.c_str());

    CHECK_EQUAL (defaultBinaryPath1A.c_str(), psetupa_obj->GetDefaultBinaryPath());
    CHECK_EQUAL (defaultBinaryPath1B.c_str(), psetupb_obj->GetDefaultBinaryPath());
    psetupa_obj->SetDefaultBinaryPath (defaultBinaryPath2.c_str());
    CHECK_EQUAL (psetupa_obj->GetDefaultBinaryPath(), defaultBinaryPath2.c_str());
    //
    CHECK_EQUAL (psetupa_obj->GetNamespace(), myNamespace.c_str());
    // PAR UDIG - it is illegal to set the namespace once it contains patterns
    //    psetup_obj->SetNamespace(myNamespace.c_str());
    //    CHECK_EQUAL (psetup_obj->GetNamespace(), myNamespace.c_str());

    CHECK_EQUAL (psetupa_obj -> GetNumPatternListRows (), 4);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowTag (0), "0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowTag (1), "1");

    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (0), "MPatA");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0), "MPatA_UD"); // patterns need to be bound for these to work
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, -1, ev_ShowExpr), "select(1, 'MPatA_UD', 'MPatA_UD', 'MPatA_UD', 'MPatA_UD')");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0), ".");
    CHECK_EQUAL (psetupa_obj -> GetNumPatternListSubRows(0), 1);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 0), "MPatA_UD");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 0), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 0), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (1), "MPatB");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(1), "MPatB_UD");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(1), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(1), ".");
    CHECK_EQUAL (psetupa_obj -> GetNumPatternListSubRows(1), 1);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(1, 0), "MPatB_UD");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(1, 0), defaultSourcePath2); // default
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(1, 0), defaultBinaryPath2); // default
    CHECK (psetupa_obj -> GetPatternListRowSourcePath(1, 0, false) ==  (const char *)NULL); // don't default
    CHECK (psetupa_obj -> GetPatternListRowBinaryPath(1, 0, false) ==  (const char *)NULL); // don't default
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (2), "MPatC2");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(2), "MPatC_UD");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (3), "MPatD2");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(3), "MPatD_UD");

    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBurstUsage (0), 1);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBurstUsage (1), 2);
    CHECK_EQUAL (psetupa_obj -> GetHardwareMultisiteFlag (0), false);
    psetupa_obj -> SetHardwareMultisiteFlag (0, true);
    CHECK_EQUAL (psetupa_obj -> GetHardwareMultisiteFlag (0), true);
    CHECK_EQUAL (psetupa_obj -> GetHardwareMultisiteFlag (1), false);
    CHECK_EQUAL (psetupa_obj -> GetHardwareMultisiteFlag (2), true);

    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (0), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (1), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> SetPatternListRowReloadFlag (), TRUE);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (), EVP_OverrideDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (0), EVP_OverrideDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (1), EVP_OverrideDefined);
    CHECK_EQUAL (psetupa_obj -> ResetPatternListRowReloadFlag(), TRUE);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (0), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (1), EVP_OverrideNotDefined);
    CHECK_EQUAL (psetupa_obj -> SetPatternListRowReloadFlag (0), TRUE);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (), EVP_AmbigousOverride);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (0), EVP_OverrideDefined);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowReloadFlag (1), EVP_OverrideNotDefined);

    CHECK_EQUAL (psetupa_obj -> InsertPatternListRow (0), TRUE);
    CHECK_EQUAL (psetupa_obj -> DeletePatternListRow (0), TRUE); // delete an empty pattern list row
    CHECK_EQUAL (psetupa_obj -> InsertPatternListRow (0), TRUE);
    CHECK_EQUAL (psetupa_obj -> SetPatternListRow (0, "MPatE"), FALSE);// inherited pattern not in namespace->Fail
    CHECK_EQUAL (psetupa_obj -> DeletePatternListRow (0), TRUE);

    CHECK_EQUAL (psetupa_obj -> CreatePattern (0, "MPatG", "Logic", "MPatA"), TRUE);// need a real pattern here
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (0), "MPatG"); // patterns need to be bound for these to work
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0), "MPatG");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (1), "MPatA");

    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, -1), "MPatG");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, -1), ".");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, -1), ".");
    CHECK_EQUAL (psetupa_obj -> GetNumPatternListSubRows(0), 0);
    CHECK_EQUAL (psetupa_obj -> SetPatternListSubRow( 0, 0, "DummyFile0", "DummySrc0", "DummyBin0"), true);
    CHECK_EQUAL (psetupa_obj -> GetNumPatternListSubRows(0), 1);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 0), "DummyFile0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 0), "DummySrc0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 0), "DummyBin0");
    psetupa_obj -> InsertPatternListSubRow ( 0, 0 );
//    CHECK_EQUAL (psetupa_obj -> GetNumPatternListSubRows(0), 2);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 1), "DummyFile0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 1), "DummySrc0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 1), "DummyBin0");

    CHECK_EQUAL (psetupa_obj -> SetPatternListSubRow( 0, 0, "DummyFile1", "DummySrc1", "DummyBin1"), true);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 0), "DummyFile1");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 0), "DummySrc1");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 0), "DummyBin1");

    CHECK_EQUAL (psetupa_obj -> SetPatternListSubRow( 0, 2, "DummyFile2", "DummySrc2", "DummyBin2"), true);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 2), "DummyFile2");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 2), "DummySrc2");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 2), "DummyBin2");
    CHECK_EQUAL (psetupa_obj -> SetPatternListSubRow( 0, 3, "DummyFile3", "DummySrc3", "DummyBin3"), true);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 3), "DummyFile3");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourcePath(0, 3), "DummySrc3");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowBinaryPath(0, 3), "DummyBin3");

    psetupa_obj -> DeletePatternListSubRow ( 0, 0 );
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 0), "DummyFile0");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 1), "DummyFile2");
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowSourceFile(0, 2), "DummyFile3");

    CHECK_EQUAL (psetupa_obj -> DeletePatternListRow (0), TRUE);
    CHECK_EQUAL (psetupa_obj -> GetPatternListRowObjectName (0), "MPatA");
}

TEST (PatternBurstAPIs)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;
    //
    // Check the values read in from the una
    CHECK_EQUAL (psetup_obj->GetNumPatternBursts (), 3);
    CHECK_EQUAL (psetup_obj->GetPatternBurstName(0), burstName1.c_str());
    CHECK_EQUAL (psetup_obj->GetPatternBurstSingleRowExecution(0, ev_ShowValue), "0");
    CHECK_EQUAL (psetup_obj->GetPatternBurstStopCount(0, ev_ShowValue), "100");
    CHECK_EQUAL (psetup_obj->GetPatternBurstIgnoreCount(0, ev_ShowValue), "99");
    CHECK_EQUAL (psetup_obj->GetPatternBurstHardwareMultisiteFlag(0), true);
    CHECK_EQUAL (psetup_obj->GetPatternBurstHardwareMultisiteFlag(2), true);

    // Change the HardwareMultisiteFlag of the pattern and check if pattern burst flag changes accordingly
    CHECK_EQUAL (psetup_obj -> GetHardwareMultisiteFlag (1), false);
    psetup_obj -> SetHardwareMultisiteFlag (1, true);
    psetup_obj -> SetHWMSFlag ();
    CHECK_EQUAL (psetup_obj->GetPatternBurstHardwareMultisiteFlag(1), true);
    // Put it back
    psetup_obj -> SetHardwareMultisiteFlag (1, false);
    psetup_obj -> SetHWMSFlag ();
    CHECK_EQUAL (psetup_obj->GetPatternBurstHardwareMultisiteFlag(1), false);

    CHECK_EQUAL (psetup_obj->GetPatternBurstNumRows(0), 3);
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumExecutableRows(0), 2);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowName(0, 0), burstRowName1.c_str());
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 0, ev_ShowValue), "Burst:Execute");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 0), UTL::ACTION_ENTER); // first execute action is changed to enter
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowPatternName(0, 0), pattern1.c_str());
    CHECK_EQUAL ("MPatA", psetup_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowValue));
    CHECK_EQUAL ("MPatA.first_vector_label", psetup_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExpr));
    CHECK_EQUAL ("MPSA.MPSABurst.MPatARow.StartLabel" , psetup_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExprName));
    CHECK (psetup_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowValue) ==NULL);

    CHECK (psetup_obj->GetPatternBurstRowName(0, 1) == NULL);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 1, ev_ShowValue), "Burst:Execute"); // the loader changed this from End to Execute
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 1), UTL::ACTION_EXIT); // Last exeutable row action changed to exit
    CHECK_EQUAL (pattern2.c_str(), psetup_obj->GetPatternBurstRowPatternName(0, 1));
    CHECK (psetup_obj->GetPatternBurstRowStartLabel(0, 1, ev_ShowValue) == NULL);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowEndLabel(0, 1, ev_ShowValue), "MPatB+39");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowEndLabel(0, 1, ev_ShowExpr), "MPatB.last_vector_label");

    CHECK_EQUAL (psetup_obj->InsertPatternBurst (0), true);
    CHECK_EQUAL (psetup_obj->GetNumPatternBursts (), 4);
    CHECK_EQUAL (psetup_obj->SetPatternBurstName (0, "DummyBurst"), true);
    CHECK_EQUAL (psetup_obj->GetPatternBurstName(0), "DummyBurst");
    psetup_obj->SetPatternBurstStopCount (0, "5");
    CHECK_EQUAL (psetup_obj->GetPatternBurstStopCount (0, ev_ShowValue), "5");
    psetup_obj->SetPatternBurstIgnoreCount (0, "6");
    CHECK_EQUAL (psetup_obj->GetPatternBurstIgnoreCount (0, ev_ShowValue), "6");
    psetup_obj->SetPatternBurstSingleRowExecution (0, "1");
    CHECK_EQUAL (psetup_obj->GetPatternBurstSingleRowExecution (0, ev_ShowValue), "1");
    CHECK_EQUAL (psetup_obj->GetPatternBurstName(1), burstName1.c_str());
    CHECK_EQUAL (psetup_obj->InsertPatternBurstRow (0, 0), true);
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumRows(0), 1);
    psetup_obj->SetPatternBurstRowName (0, 0, "DummyRowName");
    psetup_obj->SetPatternBurstRowPatternName (0, 0, pattern2.c_str());
    // make sure number of executable rows updates when we change the action
    psetup_obj->SetPatternBurstRowAction (0, 0, "Burst:Ref");
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumExecutableRows(0), 0);
    psetup_obj->SetPatternBurstRowAction (0, 0, "Burst:Execute");
    psetup_obj->SetPatternBurstRowStartLabel (0, 0, "MPatB.MPatB_Lab1");
    psetup_obj->SetPatternBurstRowEndLabel (0, 0, "MPatB.MPatB_Lab2");
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumRows(0), 1);
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumExecutableRows(0), 1);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowName(0, 0), "DummyRowName");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 0, ev_ShowValue), "Burst:Execute");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(0, 0), UTL::ACTION_ENTER_EXIT);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowPatternName(0, 0), pattern2.c_str());

    CHECK_EQUAL ("MPatB+12", psetup_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowValue));
    CHECK_EQUAL ("MPatB.MPatB_Lab1", psetup_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExpr));
    CHECK_EQUAL ("MPatB+30", psetup_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowValue));
    CHECK_EQUAL ("MPatB.MPatB_Lab2", psetup_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowExpr));
    CHECK_EQUAL (psetup_obj->RemovePatternBurstRow (0, 0), true);
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumRows(0), 0);
    CHECK_EQUAL (psetup_obj->RemovePatternBurst (0), true);
    CHECK_EQUAL (psetup_obj->GetNumPatternBursts (), 3);
    // check name duplication check
    CHECK_EQUAL (psetup_obj->InsertPatternBurst (3), true);
    CHECK_EQUAL (psetup_obj->SetPatternBurstName (3, "MPatA"), false); // duplicates pattern name
    CHECK_EQUAL (psetup_obj->SetPatternBurstName (3, "MPSABurst"), false); // duplicates burst name

    // add a new burst to the MTD pattern setup
    EVO_PatSetup* psetup2_obj = (EVO_PatSetup*)TR_FindSymbol( "VPSA_MTD", EV_PAT_SETUP );
    CHECK (psetup2_obj != NULL);
    if (!psetup2_obj) return;

    // checking to be sure that setting a non-global label as the start label for the burst is 
    // properly flagged as an error
    CHECK_EQUAL (psetup2_obj->GetNumPatternBursts (), 0);
    CHECK_EQUAL (psetup2_obj->InsertPatternBurst (0), true);
    CHECK_EQUAL (psetup2_obj->SetPatternBurstName (0, "VPSA_MTD_Burst"), true);
    psetup2_obj->SetPatternBurstRowName (0, 0, "VPSA_MTD_Burst_Row1");
    psetup2_obj->SetPatternBurstRowPatternName (0, 0, "VPatA_MTD");
    psetup2_obj->SetPatternBurstRowAction (0, 0, "Burst:Execute");
    psetup2_obj->SetPatternBurstRowStartLabel (0, 0, "VPatA_MTD.LabelA"); // error, not global
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusFlags(0, 0), (EV_PBR_StartLabelErr | EV_PBR_ExecuteRowReadOnly));
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusMessage(0, 0), "Start label must be a global label.");
    psetup2_obj->SetPatternBurstRowStartLabel (0, 0, "VPatA_MTD.GlobalL1"); // global label, should work
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusFlags(0, 0), (EV_PBR_ExecuteRowReadOnly));
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusMessage(0, 0), "");

    psetup2_obj->SetPatternBurstRowName (0, 1, "VPSA_MTD_Burst_Row2");
    psetup2_obj->SetPatternBurstRowPatternName (0, 1, "VPatA_MTD");
    psetup2_obj->SetPatternBurstRowAction (0, 1, "Burst:Execute");
    psetup2_obj->SetPatternBurstRowEndLabel (0, 1, "VPatA_MTD.LabelA2"); // error, not global
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusFlags(0, 1), (EV_PBR_EndLabelErr | EV_PBR_ExecuteRowReadOnly));
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusMessage(0, 1), "End label must be a global label.");
    psetup2_obj->SetPatternBurstRowEndLabel (0, 1, "VPatA_MTD.GlobalL2"); // global label, should work
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusFlags(0, 1), (EV_PBR_ExecuteRowReadOnly));
    CHECK_EQUAL (psetup2_obj->GetPatternBurstRowStatusMessage(0, 1), "");
    //
    // Checking to make sure that expression names are being updated properly
    CHECK_EQUAL (psetup2_obj->InsertPatternBurst (0), true);
    CHECK_EQUAL (psetup2_obj->SetPatternBurstName (0, "VPSA_MTD_Burst3"), true);
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.StopCount" , psetup2_obj->GetPatternBurstStopCount(0,  ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.IgnoreCount" , psetup2_obj->GetPatternBurstIgnoreCount(0,  ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.SingleRowExecution" , psetup2_obj->GetPatternBurstSingleRowExecution(0,  ev_ShowExprName));
    // Create a row with a default name
    psetup2_obj->SetPatternBurstRowPatternName (0, 0, "VPatA_MTD");
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.Row_0.StartLabel" , psetup2_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.Row_0.EndLabel" , psetup2_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.Row_0.Action" , psetup2_obj->GetPatternBurstRowAction(0, 0, ev_ShowExprName));
    // update the row name
    psetup2_obj->SetPatternBurstRowName (0, 0, "NewRowName");
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.NewRowName.StartLabel" , psetup2_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.NewRowName.EndLabel" , psetup2_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst3.NewRowName.Action" , psetup2_obj->GetPatternBurstRowAction(0, 0, ev_ShowExprName));
    // update the burst name
    CHECK_EQUAL (psetup2_obj->SetPatternBurstName (0, "VPSA_MTD_Burst4"), true);
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.StopCount" , psetup2_obj->GetPatternBurstStopCount(0,  ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.IgnoreCount" , psetup2_obj->GetPatternBurstIgnoreCount(0,  ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.SingleRowExecution" , psetup2_obj->GetPatternBurstSingleRowExecution(0,  ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.NewRowName.StartLabel" , psetup2_obj->GetPatternBurstRowStartLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.NewRowName.EndLabel" , psetup2_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowExprName));
    CHECK_EQUAL ("VPSA_MTD.VPSA_MTD_Burst4.NewRowName.Action" , psetup2_obj->GetPatternBurstRowAction(0, 0, ev_ShowExprName));


#if 0
     // burst fields
     bool GetPatternBurstReloadFlag(int burst_idx) const; // true if the burst is dirty
#endif
}

TEST(PatternBurstAPIsNegative)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSA_FailBursts", EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 0), EV_PBR_ExecuteRowReadOnly); // no longer fails
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 1), EV_PBR_PatErr | EV_PBR_ExecuteRowReadOnly);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 2), EV_PBR_ExecuteRowReadOnly); // no longer fails
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 3), EV_PBR_ExecuteRowReadOnly | EV_PBR_StartLabelReadOnly | EV_PBR_EndLabelReadOnly); 
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 4), EV_PBR_ActionErr | EV_PBR_ExecuteRowReadOnly);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusFlags(0, 5), EV_PBR_ActionErr | EV_PBR_ExecuteRowReadOnly);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusMessage(0, 1), "Action resolves to Execute but Pattern is not valid.");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusMessage(0, 4), "An Execute action cannot follow a reference action.");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowStatusMessage(0, 5), "An Execute action cannot follow a reference action.");
}

TEST(MixedDigitalAPIs)
{
//     //
//     // API for Multi-Time Domain
//     int GetNumDigitalSlices() const;
//     int GetNumDomains() const;
//     int GetDomainId(int domain_index) const;
//     const char* GetDomainName(int domain_index) const;
//     const char* GetDomainGroupName(int domain_index) const;
//     int GetPeriodRatio(int domain_index) const;
//     int GetDomainRatio(int domain_index) const;
//     int GetNumDataRatio(int domain_index) const;
//     int GetDataRatio(int domain_index, int domain_data_ratio_index) const;
//     int GetPinDataRatio (int pgid);

    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;
    //
    // These are all stubs for now, so this unit test is really just a placeholder
    int domain_index = 0;
    int domain_data_ratio_index = 0;
    int pgid = 0;
    CHECK_EQUAL (1, psetup_obj->GetNumDigitalSlices());
    CHECK_EQUAL (psetup_obj->GetNumDomains(), 1);
    CHECK_EQUAL (psetup_obj->GetDomainId(domain_index), 0);
    CHECK (psetup_obj->GetDomainName(domain_index) != NULL);
    CHECK (strlen(psetup_obj->GetDomainName(domain_index)) == 0);
    CHECK (psetup_obj->GetDomainGroupName(domain_index) != NULL);
    CHECK (strlen(psetup_obj->GetDomainGroupName(domain_index)) == 0);
    CHECK_EQUAL (psetup_obj->GetPeriodRatio(domain_index), 1);
    CHECK_EQUAL (psetup_obj->GetDomainRatio(domain_index), 1);
    CHECK_EQUAL (psetup_obj->GetNumDataRatio(domain_index), 1);
    CHECK_EQUAL (psetup_obj->GetDataRatio(domain_index, domain_data_ratio_index), 1);
    CHECK_EQUAL (psetup_obj->GetPinDataRatio (pgid), 1);
}


TEST(Inheritance)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;
    //
    // Check that inherited pattern list entry got here successfully
    CHECK_EQUAL (psetup_obj -> GetPatternListRowObjectName (2), "MPatC2"); // patterns need to be bound for these to work
    CHECK_EQUAL (psetup_obj -> GetPatternListRowSourceFile(2), "MPatC_UD");
    CHECK_EQUAL (psetup_obj -> GetPatternListRowSourcePath(2), "./Patterns");
    CHECK_EQUAL (psetup_obj -> GetPatternListRowBinaryPath(2), "./Patterns");
    //
    // This pattern was inherited because of the burst that was inherited
    CHECK_EQUAL (psetup_obj -> GetPatternListRowObjectName (3), "MPatD2"); // patterns need to be bound for these to work
    CHECK_EQUAL (psetup_obj -> GetPatternListRowSourceFile(3), "MPatD_UD");
    CHECK_EQUAL (psetup_obj -> GetPatternListRowSourcePath(3), "./Patterns");
    CHECK_EQUAL (psetup_obj -> GetPatternListRowBinaryPath(3), "./Patterns");
    //
    // Check that inherited burst was added successfully
    CHECK_EQUAL (psetup_obj->GetPatternBurstName(0), burstName1.c_str());
    CHECK_EQUAL (psetup_obj->GetPatternBurstSingleRowExecution(0, ev_ShowValue), "0");
    CHECK_EQUAL (psetup_obj->GetPatternBurstStopCount(0, ev_ShowValue), "100");
    CHECK_EQUAL (psetup_obj->GetPatternBurstIgnoreCount(0, ev_ShowValue), "99");
    //
    // Check on contents of inherited burst
    CHECK_EQUAL (psetup_obj->GetPatternBurstNumRows(2), 2);
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowName(2, 0), "MPatCRow");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(2, 0, ev_ShowValue), "Burst:Execute");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowAction(2, 0), UTL::ACTION_ENTER); // first execute action changed to Enter
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowPatternName(2, 0), "MPatC2");
    CHECK_EQUAL (psetup_obj->GetPatternBurstRowPatternName(2, 1), "MPatD2");
    CHECK_EQUAL ("MPatC2", psetup_obj->GetPatternBurstRowStartLabel(2, 0, ev_ShowValue));
    CHECK_EQUAL ("MPatC2.first_vector_label", psetup_obj->GetPatternBurstRowStartLabel(2, 0, ev_ShowExpr));
    CHECK_EQUAL ("MPSB.AnotherBurst.MPatCRow.StartLabel" , psetup_obj->GetPatternBurstRowStartLabel(2, 0, ev_ShowExprName));
    CHECK (psetup_obj->GetPatternBurstRowEndLabel(0, 0, ev_ShowValue) ==NULL);

    EVO_PatSetup* ancestor_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSB", EV_PAT_SETUP );
    CHECK_EQUAL (psetup_obj->PatternListRowGetInheritedParent(2), "MPSB");
    CHECK_EQUAL (psetup_obj->PatternBurstGetInheritedParent(2), "MPSB");
    // delete inherited entries
    CHECK_EQUAL (psetup_obj->DeletePatternListRow(2), TRUE);
    CHECK_EQUAL (psetup_obj->RemovePatternBurst(1), TRUE);
// UDIG - I used these lines to test the deletion of inherited parents, but the unit test
// infrastructure can't handle a yes/no dialog, so I have left them commented out
//    CHECK_EQUAL (psetup_obj->RemovePatternBurst(0), TRUE);
//    ancestor_obj->DeletePatternListRow(0); // should trigger a yes/no dialog
//    CHECK_EQUAL (psetup_obj -> GetNumPatternListRows (), 2); // Inherited pattern was deleted
//    ancestor_obj->RemovePatternBurst(0); // should trigger a yes/no dialog
//    CHECK_EQUAL (psetup_obj->GetNumPatternBursts(), 1);// Inherited burst was deleted

}

TEST(PinGroup)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    UTL::PinML expectPatternPins("AllIns+AllOuts+AllBids"); // these are the pins from the patterns
    UTL::PinML expectPatSetupPins("AllIns+AllOuts+AllBids+Extra"); // this includes an extra pin we are going to add
    // at this point, the pattern setup has only the pins from the patterns
    UTL::PinML patSetupPins = UTL_GetPinMLFromPgid(psetup_obj->GetPatSetupPgid());
    CHECK_EQUAL (expectPatternPins, patSetupPins);
    // Now we are going to add another pin to the pin modes panel that does not exist in the patterns
    int extraPgid = utl_PinMCast(UTL::PinM("Extra")).GetPgid();
    int pinModesRow = psetup_obj->GetNumPinModesRows ();
    psetup_obj->InsertPinModesRow(pinModesRow);
    psetup_obj->SetPinModesRowCell(pinModesRow, -1, EV_PM_BUSPIN, "Extra");
    // Now the pattern setup pin list should reflect the extra pins
    UTL::PinML patSetupPins2 = UTL_GetPinMLFromPgid(psetup_obj->GetPatSetupPgid());
    CHECK_EQUAL (expectPatSetupPins, patSetupPins2);
    // The pattern setup pattern-only pin list should not have the extra pin
    UTL::PinML patternPins = UTL_GetPinMLFromPgid(psetup_obj->GetPatSetupPatternPgid());
    CHECK_EQUAL (expectPatternPins, patternPins);
}

//
// Create a large burst, make sure things don't get ugly.
TEST(BigBurst)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSetup", EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    const char* patternName = "MPatA2";
    const int burstIdx = 0;
    const int numRows = 2048;
    const char *burstName = "DummyBurst";
    CHECK_EQUAL (psetup_obj->InsertPatternBurst (burstIdx), true);
    CHECK_EQUAL (psetup_obj->SetPatternBurstName (burstIdx, burstName), true);
    for (int rowIdx = 0; rowIdx < numRows; rowIdx++)
    {
#ifdef EXPR_TABLE_CRASH
        psetup_obj->InsertPatternBurstRow (burstIdx, 0);
        psetup_obj->SetPatternBurstRowPatternName (burstIdx, 0, patternName);
        psetup_obj->SetPatternBurstRowAction (burstIdx, 0, "Burst:Execute");
#else
        psetup_obj->SetPatternBurstRowPatternName (burstIdx, rowIdx, patternName);
        psetup_obj->SetPatternBurstRowAction (burstIdx, rowIdx, "Burst:Execute");
#endif
    }
    CHECK_EQUAL (numRows, psetup_obj->GetPatternBurstNumRows(burstIdx));
    psetup_obj->RemovePatternBurst(0);
}

//
// Note, this test deletes MPSetup, make sure you don't try to use MPSetup after this test
TEST(DeletePatSetup)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSetup", EV_PAT_SETUP );
    EVO_PatSetup* psetup1_obj = (EVO_PatSetup*)TR_FindSymbol( "MPSetup1", EV_PAT_SETUP );
    CHECK_ABORT_FAIL(psetup_obj);
    CHECK_ABORT_FAIL(psetup1_obj);
    
    // MPSetup1 is another pattern setup in the same namespace, we are using it to get the 
    // pattern and burst lists for the namespace

    // Only MPSetup and MPSetup1 are in this namespace, if we use MPSetup1 to get the list of patterns/bursts and use the
    // exlude local flag, only the patterns/bursts from MPSetup are left
    const char *MPSetupPatterns[] = { "MPatA2", "MPatB2" };
    vector<string> expect_patterns(MPSetupPatterns, MPSetupPatterns+(sizeof(MPSetupPatterns)/sizeof(const char *)));
    const char *MPSetupBursts[] = { "Burst" };
    vector<string> expect_bursts(MPSetupBursts, MPSetupBursts+(sizeof(MPSetupBursts)/sizeof(const char *)));
    CHECK (expect_patterns == psetup1_obj->GetNamespacePatternList(true));
    CHECK (expect_bursts == psetup1_obj->GetNamespacePatternBursts(true));

    CHECK_EQUAL(psetup_obj->GetPatternBurstHardwareMultisiteFlag(0), false);
    CHECK_EQUAL(psetup_obj->GetPatternBurstHardwareMultisiteFlag(1), false);

    // Delete the pattern setup object
    psetup_obj->Destruct();
 
    // Now that the MPSetup patterns/bursts are removed from the namespace, only the patterns/bursts from MPSetup1 are left.
    // If we use the exclude local flag, the resulting lists should be empty
    CHECK(psetup1_obj->GetNamespacePatternList(true).empty());
    CHECK(psetup1_obj->GetNamespacePatternBursts(true).empty());
}

//
// Testing for various features of SyncPatSetup
TEST(SyncPatSetup)
{
    EVO_PatSetup* psetup_obj = (EVO_PatSetup*)TR_FindSymbol( psetup1.c_str(), EV_PAT_SETUP );
    CHECK (psetup_obj != NULL);
    if (!psetup_obj) return;

    EVO_TIPattern *pat = (EVO_TIPattern*) TR_FindSymbol ( "MPatA", EV_TI_PATTERN);
    CHECK(pat);
    PatternLV* generic_patlv = pat->GetGenericPatternLVI(0);
    CHECK(generic_patlv);
    // 
    // Check to see that a new wftref in a pattern is automatically added to the clocking panel
    bool found = false;
    int numWaveformRefs = psetup_obj->GetNumWaveformRefs ();
    for (int ii = 0; ii < numWaveformRefs; ii++)
        if (!strcmp(psetup_obj->GetWaveformRef (ii), "newref"))
            found = true;

    CHECK (!found);                                      // make sure newref is not in the list
    generic_patlv->SetWFTRef(0, "newref");               // set newref as the wftref of the first vector of the pattern

    found = false;
    numWaveformRefs = psetup_obj->GetNumWaveformRefs ();
    for (int ii = 0; ii < numWaveformRefs; ii++)
        if (!strcmp(psetup_obj->GetWaveformRef (ii), "newref"))
            found = true;
    CHECK (found);                                       // make sure newref is in the list
}

// Tests for using different default source and destination paths in different
// PatternSetup objects within the same namespace.
TEST(DefaultPatternPaths)
{

}

// *****************************************************************************
bool SetupForTests()
{
    EVO_PatSetup::CheckAndBindPatterns(true);
    SetUnitTestCheckAdvisory(true); // turn on advisory checking
    return true;
}

bool PresetupPattern()
{
  CompilePatterns("PatternSetupTest.una", "D96");
  return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("PatternSetupTest.una", PresetupPattern, SetupForTests);

