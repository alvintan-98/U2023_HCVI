////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2012
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "symtab.hxx"
#include "WFFormats.hxx"
#include <object_load.hxx>

using namespace std;


//-----------------------------------------------------------------------------
TEST(Ascii)
{
  BaseSymbol *formatset = TR_FindSymbol("FormatSet_1", EV_FORMAT_SET);
  CHECK(formatset);
  if (!formatset) return;

  // remove the previous file
  unlink("save.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", formatset);

  // compare the saved file ignoring the first line
  CHECK(system("diff -I Unison: formatsetgold.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  const char *filename = "err.uno";
  ofstream file;

  // Missing EventNames error
  file.open(filename, ios::trunc);
  file << "Unison:SyntaxRevision6.310000;\n"
       << "__FormatSet FormatSet_2 {\n"
       << "  __Format Low {\n"
       << "    __Type = Drive;}}\n";
  file.close();
  ObjectProcess::StandAloneLoading(filename);

  // turn on advisory checking
  SetUnitTestCheckAdvisory(true);

  // has more events than EventNames advisory
  file.open(filename, ios::trunc);
  file << "Unison:SyntaxRevision6.310000;\n"
       << "__FormatSet FormatSet_3 {\n"
       << "  __Format Low {\n"
       << "    __Type = Drive;\n"
       << "    __NumData = 0;\n"
       << "    __EventNames         { Entry, On, Data }\n"
       << "    __IOVariation IOUnidirect { __DriveOn, , __DriveLow, __DriveOff }}}\n";
  file.close();
  ObjectProcess::StandAloneLoading(filename);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("formatset.uno")
