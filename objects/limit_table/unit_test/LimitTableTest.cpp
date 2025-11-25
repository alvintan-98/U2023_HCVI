////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2010
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "UTL_LimitTable.h"
#include "object_load.hxx"
#include "dlfcn.h"
#include "fileapi/CopyFile.h"
#include "include/PrivacyEnum.h"
#include "UTL_OA_LimitTable.h"

using namespace std;

namespace {
  UTL_LimitTable *limitTable  = 0;
  UTL_LimitTable *limitTable4 = 0;
  UTL_LimitTable *limitTable5 = 0;
  UTL_LimitTable *LT2 = 0;
  UTL_LimitTable *LT3 = 0;

  inline int getNumGB(const FloatArray *gb) { return (gb ? gb->LargestDefined() + 1 : 0); }
}

//-----------------------------------------------------------------------------
TEST(AsciiLoad)
{
  CHECK_EQUAL("limit.csv",         limitTable->GetCSVFileName());
  CHECK_EQUAL(UTL_LimitTable::Off, limitTable->GetGuardBandOption());
  CHECK_EQUAL(5,                   limitTable->GetNumLimits());
  CHECK_EQUAL(3,                   limitTable->GetNumGroups());
  CHECK(                           limitTable->GetFileHeader());
  CHECK(                           limitTable->GetLimitDefault());

  LimitTableFileHeader *header = limitTable->GetFileHeader();
  if (header) {
    CHECK_EQUAL("FileHeader Name",      header->GetName());
    CHECK_EQUAL("FileHeader LimitType", header->GetLimitType());
    CHECK_EQUAL("Revision 1.0",         header->GetRevision());
    CHECK_EQUAL("Sep 1, 2010",          header->GetDate());
    CHECK_EQUAL("FileHeader Comment",   header->GetComment());
  }

  UTL_LimitStruct *limit = limitTable->GetLimitDefault(); CHECK(limit);
  CHECK_EQUAL(UTL_LimitStruct::NoInc, limit->GetIncrement());

  if (limitTable->GetNumLimits() != 5 || limitTable->GetNumGroups() != 3)
    return;

  // check all limits by group

  int grp = 0;
  CHECK(         !limitTable->GetGroupName(grp));
  CHECK_EQUAL(2, limitTable->GetNumLimits(grp));
  limit = limitTable->GetLimit(grp, 0);
  CHECK(limit);
  CHECK_EQUAL(10,                            limit->GetTestNumber());
  CHECK_EQUAL(-1.0,                          limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(2.0,                           limit->GetHighLimit(0)->GetValue());
  CHECK_EQUAL(1.0,                           limit->GetSimValue()->GetValue());
  CHECK_EQUAL("mA",                          limit->GetUnits());
  CHECK_EQUAL("DlogText 10",                 limit->GetDlogText());
  CHECK_EQUAL("Name_10",                     limit->GetName());
  CHECK_EQUAL("BadDUT",                      limit->GetFailBin(0)->GetName());
  CHECK_EQUAL(UTL_LimitStruct::NoInc,        limit->GetIncrement());
  CHECK_EQUAL(true,                          limit->GetArrayEnd());

  limit = limitTable->GetLimit(grp, 1);
  CHECK(limit);
  CHECK_EQUAL(20,                            limit->GetTestNumber());
  CHECK_EQUAL(0.0,                           limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(3.0,                           limit->GetHighLimit(0)->GetValue());
  CHECK_EQUAL(1.5,                           limit->GetSimValue()->GetValue());
  CHECK(                                     !limit->GetUnits());
  CHECK(                                     !limit->GetDlogText());
  CHECK_EQUAL("Name_20",                     limit->GetName());
  CHECK(                                     !limit->GetFailBin(0));
  CHECK_EQUAL(UTL_LimitStruct::IncByTestNum, limit->GetIncrement());
  CHECK_EQUAL(false,                         limit->GetArrayEnd());

  grp = 1;
  CHECK_EQUAL("LimitGrp_1", limitTable->GetGroupName(grp));
  CHECK_EQUAL(2,            limitTable->GetNumLimits(grp));
  limit = limitTable->GetLimit(grp, 0);
  CHECK(limit);
  CHECK_EQUAL(100,                           limit->GetTestNumber());
  CHECK_EQUAL(-1.0,                          limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(2.0,                           limit->GetHighLimit(0)->GetValue());
  CHECK_EQUAL(1.0,                           limit->GetSimValue()->GetValue());
  CHECK_EQUAL("uA",                          limit->GetUnits());
  CHECK_EQUAL("DlogText 100",                limit->GetDlogText());
  CHECK_EQUAL("Name_100",                    limit->GetName());
  CHECK_EQUAL("BadDUT",                      limit->GetFailBin(0)->GetName());
  CHECK_EQUAL(UTL_LimitStruct::NoInc,        limit->GetIncrement());
  CHECK_EQUAL(false,                         limit->GetArrayEnd());

  limit = limitTable->GetLimit(grp, 1);
  CHECK(limit);
  CHECK_EQUAL(101,                           limit->GetTestNumber());
  CHECK(                                     !limit->GetLowLimit(0));
  CHECK_EQUAL(2.1,                           limit->GetHighLimit(0)->GetValue());
  CHECK(                                     !limit->GetSimValue());
  CHECK(                                     !limit->GetUnits());
  CHECK(                                     !limit->GetDlogText());
  CHECK(                                     !limit->GetName());
  CHECK_EQUAL("BadDUT",                      limit->GetFailBin(0)->GetName());
  CHECK_EQUAL(UTL_LimitStruct::NoInc,        limit->GetIncrement());
  CHECK_EQUAL(false,                         limit->GetArrayEnd());

  grp = 2;
  CHECK_EQUAL("LimitGrp_2", limitTable->GetGroupName(grp));
  CHECK_EQUAL(1,            limitTable->GetNumLimits(grp));
  limit = limitTable->GetLimit(grp, 0);
  CHECK(limit);
  CHECK_EQUAL(200,                               limit->GetTestNumber());
  CHECK_EQUAL(-0.1,                              limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(0.2,                               limit->GetHighLimit(0)->GetValue());
  CHECK_EQUAL(0.1,                               limit->GetSimValue()->GetValue());
  CHECK_EQUAL("mA",                              limit->GetUnits());
  CHECK_EQUAL("DlogText 200",                    limit->GetDlogText());
  CHECK_EQUAL("Name_200",                        limit->GetName());
  CHECK(                                         !limit->GetFailBin(0));
  CHECK_EQUAL(UTL_LimitStruct::IncByLimitStruct, limit->GetIncrement());
  CHECK_EQUAL(false,                             limit->GetArrayEnd());
}

//-----------------------------------------------------------------------------
TEST(AsciiTranslate)
{
  unlink("SaveTr.uno"); // remove previous file

  // save to a una file to check
  unsigned int tc = limitTable->GetTransactionCount();
  limitTable->SetCSVFile(0); // clear csv file
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());
  ObjectProcess::StandAloneSaving("SaveTr.uno", limitTable, true);

  // compare the ascii files ignoring the first line
  CHECK(system("diff -I Unison: TranslateSave.uno SaveTr.uno") == 0);

  limitTable->SetCSVFile("limit.csv"); // restore csv file
}

//-----------------------------------------------------------------------------
TEST(SPR146790_LimitStructExprNames)
{
  // Refer to the expressions for high/low/sim values by name and make sure that works
  Expr *lowLimit = new(BASE_SHMINFO) Expr;
  lowLimit->Change("LimitTable_1.Name_10.LowLimit");
  CHECK_EQUAL("-1", lowLimit->GetValue(NATURAL_FORMAT));

  Expr *highLimit = new(BASE_SHMINFO) Expr;
  highLimit->Change("LimitTable_1.Name_10.HighLimit");
  CHECK_EQUAL("2", highLimit->GetValue(NATURAL_FORMAT));

  Expr *simValue = new(BASE_SHMINFO) Expr;
  simValue->Change("LimitTable_1.Name_10.SimValue");
  CHECK_EQUAL("1", simValue->GetValue(NATURAL_FORMAT));

  // Change the name
  UTL_LimitStruct *limit = limitTable->GetLimit(0, 0);
  unsigned int tc = limitTable->GetTransactionCount();
  limit->SetName("NewName");
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());
  lowLimit->Change("LimitTable_1.NewName.LowLimit");
  CHECK_EQUAL("-1", lowLimit->GetValue(NATURAL_FORMAT));
  highLimit->Change("LimitTable_1.NewName.HighLimit");
  CHECK_EQUAL("2", highLimit->GetValue(NATURAL_FORMAT));
  simValue->Change("LimitTable_1.NewName.SimValue");
  CHECK_EQUAL("1", simValue->GetValue(NATURAL_FORMAT));
}


//-----------------------------------------------------------------------------
TEST(CSVFileLoad)
{
  unsigned int tc = limitTable->GetTransactionCount();
  CHECK(limitTable->LoadCSVFile()); // load limit.csv
  CHECK(limitTable->GetTransactionCount() > tc);

  CHECK_EQUAL(UTL_LimitTable::Applied, limitTable->GetGuardBandOption());
  CHECK_EQUAL(4,                       limitTable->GetNumLimits());
  CHECK_EQUAL(3,                       limitTable->GetNumGroups());

  LimitTableFileHeader *header = limitTable->GetFileHeader();
  CHECK(header);
  if (header) {
    CHECK_EQUAL("MyDUT Limit File", header->GetName());
    CHECK_EQUAL("QA",               header->GetLimitType());
    CHECK_EQUAL("R1.3",             header->GetRevision());
    CHECK_EQUAL("24-Aug-2010",      header->GetDate());
    CHECK_EQUAL("This file contains the \"limits\" for the....\nMutiple line comments 1\nMutiple line comments 2", header->GetComment());

    CHECK_EQUAL(true,                                 header->GetDowngradingEnable());
    CHECK_EQUAL(true,                                 header->GetSkippingEnable());
    CHECK_EQUAL(LimitTableFileHeader::ExecutionOrder, header->GetBinPriority());
    CHECK_EQUAL(true,                                 header->GetQAEnable());
    CHECK_EQUAL("QAFlow",                             header->GetQASubFlow()->GetDisplayName());
    CHECK_EQUAL("GoodDUT",                            header->GetQABin()->GetName());
    CHECK_EQUAL(100,                                  header->GetQAStartAfter());
    CHECK_EQUAL(1000,                                 header->GetQAInterval());
    CHECK_EQUAL(100,                                  header->GetQAStopAfter());
    CHECK_EQUAL(false,                                header->GetImprovedScaling());
  }

  CHECK_EQUAL(0, limitTable->GetNumLimits(0)); // no-name group

  int grp = 1;
  CHECK_EQUAL("DC Tests", limitTable->GetGroupName(grp));
  CHECK_EQUAL(2,          limitTable->GetNumLimits(grp));
  UTL_LimitStruct *limit = limitTable->GetLimit(grp, 0);
  CHECK(limit);
  CHECK_EQUAL(20,                            limit->GetTestNumber());
  CHECK_EQUAL("Array(-3.0,-4.0,-5.0)",       limit->GetLowLimit(0)->GetString());
  CHECK_EQUAL("Array(8.5,8.6,8.7)",          limit->GetHighLimit(0)->GetString());
  CHECK_EQUAL("Array(1.0,2.0,3.0)",          limit->GetSimValue()->GetString());
  CHECK_EQUAL("uA",                          limit->GetUnits());
  CHECK_EQUAL("IccLeak",                     limit->GetDlogText());
  CHECK_EQUAL("NAME20",                      limit->GetName());
  CHECK_EQUAL(4,                             limit->GetFailBin(0)->GetSoftBinNumber());
  CHECK_EQUAL(UTL_LimitStruct::IncByTestNum, limit->GetIncrement());
  const FloatArray *lgb = limit->GetLowGuardBand();  CHECK(lgb);
  CHECK_EQUAL(3,                             getNumGB(lgb));
  CHECK_EQUAL(0.01,                          lgb->GetData(0));
  CHECK_EQUAL(0.02,                          lgb->GetData(1));
  CHECK_EQUAL(0.03,                          lgb->GetData(2));
  const FloatArray *hgb = limit->GetHighGuardBand(); CHECK(hgb);
  CHECK_EQUAL(3,                             getNumGB(lgb));
  CHECK_EQUAL(0.02,                          hgb->GetData(0));
  CHECK_EQUAL(0.03,                          hgb->GetData(1));
  CHECK_EQUAL(0.04,                          hgb->GetData(2));

  limit = limitTable->GetLimit(grp, 1);
  CHECK(limit);
  CHECK_EQUAL(21,                            limit->GetTestNumber());
  CHECK_EQUAL("0.1",                         limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("799.8",                       limit->GetHighLimitStr(ev_ShowValue));
  CHECK_EQUAL("100",                         limit->GetSimValueStr(ev_ShowValue));
  CHECK_EQUAL("mA",                          limit->GetUnits());
  CHECK_EQUAL("IccNom",                      limit->GetDlogText());
  CHECK(                                     !limit->GetName());
  CHECK_EQUAL(4,                             limit->GetFailBin(0)->GetSoftBinNumber());
  CHECK_EQUAL(UTL_LimitStruct::IncByTestNum, limit->GetIncrement());
  lgb = limit->GetLowGuardBand();            CHECK(lgb);
  CHECK_EQUAL(1,                             getNumGB(lgb));
  CHECK_EQUAL(0.1,                           lgb->GetData(0));
  hgb = limit->GetHighGuardBand();           CHECK(hgb);
  CHECK_EQUAL(1,                             getNumGB(hgb));
  CHECK_EQUAL(0.2,                           hgb->GetData(0));

  grp = 2;
  CHECK_EQUAL("IF Cal",  limitTable->GetGroupName(grp));
  CHECK_EQUAL(2,         limitTable->GetNumLimits(grp));

  limit = limitTable->GetLimit(grp, 0);
  CHECK(limit);
  CHECK_EQUAL(20001,                         limit->GetTestNumber());
  CHECK_EQUAL("-4",                          limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("4",                           limit->GetHighLimitStr(ev_ShowValue));
  CHECK(                                     !limit->GetUnits());
  CHECK_EQUAL("IF_1M_low_min",               limit->GetDlogText());
  CHECK(                                     !limit->GetName());
  CHECK_EQUAL(101,                           limit->GetFailBin(0)->GetSoftBinNumber());
  CHECK_EQUAL(UTL_LimitStruct::NoInc,        limit->GetIncrement());
  CHECK(                                     !limit->GetLowGuardBand());
  CHECK(                                     !limit->GetHighGuardBand());
  CHECK_EQUAL(false,                         limit->GetArrayEnd());

  limit = limitTable->GetLimit(grp, 1);
  CHECK(limit);
  CHECK_EQUAL(20002,                             limit->GetTestNumber());
  CHECK_EQUAL(-4.0,                              limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(4.0,                               limit->GetHighLimit(0)->GetValue());
  CHECK(                                         !limit->GetUnits());
  CHECK_EQUAL("IF_1M_low_max",                   limit->GetDlogText());
  CHECK(                                         !limit->GetName());
  CHECK_EQUAL(101,                               limit->GetFailBin(0)->GetSoftBinNumber());
  CHECK_EQUAL(UTL_LimitStruct::IncByLimitStruct, limit->GetIncrement());
  CHECK(                                         !limit->GetLowGuardBand());
  CHECK(                                         !limit->GetHighGuardBand());
  CHECK_EQUAL(true,                              limit->GetArrayEnd());
}

//-----------------------------------------------------------------------------
TEST(SaveAndCopy)
{
  // remove previous files
  unlink("limit_save.csv");
  unlink("Save.uno");
  unlink("SaveCopy.uno");

  // save to a file
  limitTable->SetCSVFile("limit_save.csv");

  ObjectProcess::StandAloneSaving("Save.uno", limitTable, true);

  // compare the ascii files ignoring the first line
  CHECK(system("diff -I Unison: LimitTableSave.uno Save.uno") == 0);

  // copy constructor
  UTL_LimitTable *copy = new(BASE_SHMINFO) UTL_LimitTable(*limitTable);
  CHECK(copy);

  // rename for compare
  limitTable->Rename("LimitTable_tmp");
  copy->Rename("LimitTable_1");
  unlink("limit_save.csv");
  ObjectProcess::StandAloneSaving("SaveCopy.uno", copy, true);

  // compare the copied object ignoring the first line
  CHECK(system("diff -I Unison: LimitTableSave.uno SaveCopy.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(CSVFileSave)
{
  UTL_LimitTable *limitTable2 = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_2");
  CHECK(limitTable2);
  if (!limitTable2)
    return;

  // load the file into a new limit table
  limitTable2->SetCSVFile("./limit.csv");
  CHECK(limitTable2->LoadCSVFile());

  // add a limit via object access to make sure it doesn't get saved
  UTL::LimitTable LT("LimitTable_2");
  UTL::LimitStruct Limit( 123, UTL::FloatM(0), UTL::FloatM(1), UTL::StringS("V"), UTL::Bin() ) ;
  Limit.SetDlogText( "test" );
  Limit.SetSimulateValue( UTL::FloatM(0.5) );
  LT.AddLimit( Limit );

  // save to a different file
  unlink("limit_save.csv"); // remove the file if exists
  limitTable2->SetCSVFile("limit_save.csv");
  CHECK(limitTable2->SaveCSVFile());

  // compare two files
  CHECK(system("diff -w limit.csv limit_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(Encrypt)
{
  auto ltable = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_Encrypt");
  CHECK(ltable);

  // copy to an encypted file
  stgcore::FileAPI::CopyFile("limit.csv", "limit_enc.csv", stgcore::Encryption::StreamKey::UserData, stgcore::FileAPI::Flags::Encrypt | stgcore::FileAPI::Flags::Overwrite);

  // load limit_env.csv
  ltable->SetCSVFile("./limit_enc.csv");
  CHECK(ltable->LoadCSVFile());

  // save csv as unencrypted
  unlink("limit_unenc.csv"); // remove the file if exists
  CHECK(ltable->SaveCSVFile("limit_unenc.csv"));

  // compare to the file saved before
  CHECK(system("diff -w limit_unenc.csv limit_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(CsvPrivacyColumn)
{
  auto ltable = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_Encrypt", EV_LIMIT_TABLE));
  CHECK(ltable);

  // load privacy.csv
  ltable->SetCSVFile("./privacy.csv");
  CHECK(ltable->LoadCSVFile());

  unlink("privacy_save.csv"); // remove the file if exists
  CHECK(ltable->SaveCSVFile("privacy_save.csv"));

  // compare the saved file
  CHECK(system("diff -w privacy.csv privacy_save.csv") == 0);

  // load privacy2.csv with no privacy column
  ltable->SetCSVFile("./privacy2.csv");
  CHECK(ltable->LoadCSVFile());

  // change user privacy to match privacy.csv
  UTL_LimitStruct* limit = ltable->GetLimit(3001); CHECK(limit);
  limit->SetUserPrivacy(stgcore::Privacy::Public);
  limit = ltable->GetLimit(3002); CHECK(limit);
  limit->SetUserPrivacy(stgcore::Privacy::Private);

  unlink("privacy2_save.csv"); // remove the file if exists
  CHECK(ltable->SaveCSVFile("privacy2_save.csv"));

  // compare the saved file which has privacy column
  CHECK(system("diff -w privacy.csv privacy2_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(AddLimit)
{
  UTL_LimitStruct *dflt = limitTable->GetLimitDefault();
  if (!dflt)
    return;

  // setup default
  unsigned int tc = limitTable->GetTransactionCount();
  dflt->SetLowLimit("0.5", 0);
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());
  dflt->SetHighLimit("0.6", 0);
  CHECK_EQUAL(tc+2, limitTable->GetTransactionCount());
  dflt->SetSimValue("0.7");
  CHECK_EQUAL(tc+3, limitTable->GetTransactionCount());
  dflt->SetUnits("A");
  CHECK_EQUAL(tc+4, limitTable->GetTransactionCount());
  dflt->SetDlogText("Dflt Dlog");
  CHECK_EQUAL(tc+5, limitTable->GetTransactionCount());
  dflt->SetIncrement(UTL_LimitStruct::NoInc);
  CHECK_EQUAL(tc+6, limitTable->GetTransactionCount());
  dflt->SetArrayEnd(false);
  CHECK_EQUAL(tc+7, limitTable->GetTransactionCount());

  EVO_Bin *bin = static_cast<EVO_Bin *>(TR_FindSymbol("GoodDUT", EV_BIN));
  CHECK(bin);
  dflt->SetFailBin(bin, 0);
  CHECK_EQUAL(tc+8, limitTable->GetTransactionCount());

  // check if added to the right position
  UTL_LimitStruct *limit = limitTable->AddLimit(2, 0);
  CHECK_EQUAL(tc+9, limitTable->GetTransactionCount());
  CHECK_EQUAL(3,     limitTable->GetNumLimits(2));
  CHECK_EQUAL(limit, limitTable->GetLimit(2, 0));

  CHECK      (!limit->GetName());                              // no name
  CHECK_EQUAL(0,                      limit->GetTestNumber()); // no test num
  CHECK_EQUAL(0.5,                    limit->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(0.6,                    limit->GetHighLimit(0)->GetValue());
  CHECK_EQUAL(0.7,                    limit->GetSimValue()->GetValue());
  CHECK_EQUAL("A",                    limit->GetUnits());
  CHECK_EQUAL("Dflt Dlog",            limit->GetDlogText());
  CHECK_EQUAL("GoodDUT",              limit->GetFailBin(0)->GetName());
  CHECK_EQUAL(UTL_LimitStruct::NoInc, limit->GetIncrement());
  CHECK_EQUAL(false,                  limit->GetArrayEnd());

  // negative
  dflt->SetTestNumber(110);     // TestNumber is not allowed in the LimitDefault
  dflt->SetName("DefaultName"); // Name is not allowed in the LimitDefault
}

//-----------------------------------------------------------------------------
TEST(Delete)
{
  unsigned int tc = limitTable->GetTransactionCount();
  limitTable->DeleteLimit(2, 0); // delete added one above
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());
  CHECK_EQUAL(4,     limitTable->GetNumLimits());
  CHECK_EQUAL(2,     limitTable->GetNumLimits(2));
  CHECK_EQUAL(20001, limitTable->GetLimit(2, 0)->GetTestNumber());
  CHECK_EQUAL(20002, limitTable->GetLimit(2, 1)->GetTestNumber());

  limitTable->DeleteLimitDefault();
  CHECK(!limitTable->GetLimitDefault());

  limitTable->DeleteFileHeader();
  CHECK_EQUAL(tc+4, limitTable->GetTransactionCount());
  CHECK(!limitTable->GetFileHeader());
  CHECK(limitTable->GetLimitScaleLevel() == 0);
}

//-----------------------------------------------------------------------------
TEST(Array)
{
  UTL_LimitTable *limitTableArr = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_Arr");
  CHECK(limitTableArr);
  if (!limitTableArr)
    return;

  unsigned int tc = limitTableArr->GetTransactionCount();

  // create file header to see if it's cleared after csv load
  LimitTableFileHeader *header = limitTableArr->AddFileHeader();
  CHECK(header);
  header->SetName("TestName");
  CHECK_EQUAL(tc+1, limitTableArr->GetTransactionCount());
  header->SetRevision("1.0");
  CHECK_EQUAL(tc+2, limitTableArr->GetTransactionCount());

  const char *filename = "arr.csv";
  limitTableArr->SetCSVFile(filename);

  ofstream tmpFile;
  tmpFile.open(filename, ios::trunc);
  tmpFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   HLIMA," << endl;
  tmpFile.close();
  tc = limitTableArr->GetTransactionCount();
  limitTableArr->LoadCSVFile();
  CHECK(limitTableArr->GetTransactionCount() > tc);

  // check file header is deleted after csv load
  CHECK(!limitTableArr->GetFileHeader());

  // add low and high limit only cases
  tmpFile.open(filename, ios::trunc);
  tmpFile << "DOWNGRADING_ENABLE:,          T" << endl
          << "BIN_PRIORITY:,                EXECUTION_ORDER" << endl
          << "QA_KEEP_PRODUCTION_PASS_BIN:, T" << endl
          << "QA_LIMITS_REQUIRED:, F" << endl
          << "QA_SAMPLE_ALL_SITES:, F" << endl
          << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   HLIMA,   LLIMB,   HLIMB," << endl
          << "     130,    -1.0,        ,    -1.1,        ," << endl
          << "       @,    -2.0,        ,    -2.1,        ," << endl
          << "     140,        ,     8.0,        ,     8.1," << endl
          << "       @,        ,     9.0,        ,     9.1," << endl
          << "     150,    -5.0,        ,    -5.1,        ," << endl
          << "     160,        ,    10.0,        ,    10.1," << endl;
  tmpFile.close();
  tc = limitTableArr->GetTransactionCount();
  limitTableArr->LoadCSVFile();
  CHECK(limitTableArr->GetTransactionCount() > tc);

  // save csv file
  unlink("arr_save.csv");
  limitTableArr->SaveCSVFile("arr_save.csv");

  // compare with the saved file
  CHECK(system("diff -w arr.csv arr_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(GuardBand)
{
  UTL_LimitStruct *limit = limitTable->GetLimit(20);
  CHECK(limit);
  CHECK_EQUAL("Array(-3.0,-4.0,-5.0)",    limit->GetLowLimitStr(ev_ShowExpr));
  CHECK_EQUAL("Array(8.5,8.6,8.7)", limit->GetHighLimitStr(ev_ShowExpr));

  // values guardband is applied
  CHECK_EQUAL("-4.97 .. -2.99[3]",  limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("8.48 .. 8.66[3]",    limit->GetHighLimitStr(ev_ShowValue));

  // test guardband option NotApplied

  UTL_LimitTable::GuardBandOption gbOption = limitTable->GetGuardBandOption();
  unsigned int tc = limitTable->GetTransactionCount();
  limitTable->SetGuardBandOption(UTL_LimitTable::NotApplied);
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());

  // check no guardband value is applied
  CHECK_EQUAL("-5 .. -3[3]",   limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("8.5 .. 8.7[3]", limit->GetHighLimitStr(ev_ShowValue));

  // check no guardband value is applied
  limit = limitTable->GetLimit(21);
  CHECK(limit);
  CHECK_EQUAL("0",    limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("800",  limit->GetHighLimitStr(ev_ShowValue));
}

//-----------------------------------------------------------------------------
TEST(ExprValue)
{
  UTL_LimitTable *limitTableExp = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_Exp");
  CHECK(limitTableExp);
  if (!limitTableExp)
    return;

  // setup loaded sites for multi-site tests
  ev_SiteInfo &loadedSites = EV_CURTP->GetOverallLoadedSites();
  loadedSites.AddSite(1);
  loadedSites.AddSite(2);
  loadedSites.AddSite(3);
  loadedSites.AddSite(4);

  // add a limit
  UTL_LimitStruct *limit = limitTableExp->AddLimit();
  CHECK(limit);
  limit->SetTestNumber(50);

  // multi-site value
  const char *str = "Site(-1,-4,-3,-2)";
  limit->SetLowLimit(str, 0);
  CHECK_EQUAL(str,           limit->GetLowLimitStr(ev_ShowExpr));
  CHECK_EQUAL("-1",          limit->GetLowLimitStr(ev_ShowValue));
  CHECK_EQUAL("-1,-4,-3,-2", limit->GetLowLimitStr(ev_ShowMultiValue));
  CHECK_EQUAL("-4..-1",      limit->GetLowLimitStr(ev_ShowMultiRange));

  // multi-site array
  str = "Site(Array(0.2,0.3,0.1),Array(1.1,1.2,1.3),Array(2.1,2.2,2.3),Array(3.1,3.2,3.3))";
  limit->SetHighLimit(str, 0);
  CHECK_EQUAL(str,                            limit->GetHighLimitStr(ev_ShowExpr));
  CHECK_EQUAL("0.1 .. 0.3[3]",                limit->GetHighLimitStr(ev_ShowValue));
  CHECK_EQUAL("0.1 .. 0.3[3],1.1 .. 1.3[3],2.1 .. 2.3[3],3.1 .. 3.3[3]",
                                              limit->GetHighLimitStr(ev_ShowMultiValue));
  CHECK_EQUAL("0.1 .. 0.3[3]..3.1 .. 3.3[3]", limit->GetHighLimitStr(ev_ShowMultiRange));

  // save multi-site value to check for warnings
  unlink("multisite_save.csv");
  limitTableExp->SetCSVFile("multisite_save.csv");
  limitTableExp->SaveCSVFile();
        // Warning: TestNumber '50': Low Limit has multi-site values and 
        //                           only the first valid site value is saved
        // Warning: TestNumber '50': High Limit has multi-site values and
        //                           only the first valid site value is saved

  // mismatching number of low/high limits
  limit->SetLowLimit("Array(1,2)", 0);
  limit->SetHighLimit("Array(3,4,5)", 0);
  unlink("multisite_save.csv");
  limitTableExp->SaveCSVFile();
        // Warning: TestNumber '50': Number of Low limits(2) and High limits(3)
        //                           are not same. Only the first value is saved.

  // mismatching number of low/sim values
  limit->SetLowLimit(0, 0); // clear
  limit->SetSimValue("Array(4,5)");
  unlink("multisite_save.csv");
  limitTableExp->SaveCSVFile();
        // Warning: TestNumber '50': Number of High limits(3) and Sim values(2)
        //                           are not same. Only the first value is saved.
}

//-----------------------------------------------------------------------------
TEST(CSVFileErrors)
{
  // test expected errors for csv file

  limitTable4 = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_4");
  CHECK(limitTable4);
  if (!limitTable4)
    return;

  limitTable4->SetCSVFile("notexist.csv");
  limitTable4->LoadCSVFile(); // Error: Cannot open the CSV file

  // file used to generate different errors
  const char *filename = "error.csv";
  ofstream errFile;
  limitTable4->SetCSVFile(filename);

  errFile.open(filename, ios::trunc);
  errFile << "FILE_TYPE:, QA" << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Cannot find the LIMIT_FORMAT: keyword in the CSV file

  errFile.open(filename, ios::trunc);
  errFile << "E_FILE_TYPE:, QA" << endl;
  errFile << "LIMIT_FORMAT:" << endl;
  errFile.close();
  limitTable4->LoadCSVFile();
          // Line 1: Invalid keyword 'E_FILE_TYPE:' in the Header section.
          // Valid header keywords are NAME: FILE_TYPE: REVISION: DATE: COMMENT:.

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 1: Missing limit format parameter headline

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "LOWLIM," << endl;
  errFile.close();
  limitTable4->LoadCSVFile();
          // Line 2: Invalid limit format parameter keyword 'LOWLIM'.
          // Valid keywords are TNUM LLIM HLIM LGB HGB UNITS DLOG_STR SW_BIN SIM NAME INC END.

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "LLIM,HLIM," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 2: Missing mandatory TNUM keyword

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "@, 1.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Invalid TNUM '@': no TestNumber to continue

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "^, 1.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: '^' is obsolete

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "+, 1.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: '+' is obsolete

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM," << endl << "10, 1.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Number of values(2) does not match with
                              // the number of parameters(3) defined in LIMIT_FORMAT

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << ", 1.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Missing the mandatory TestNumber value

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,SW_BIN," << endl << "20, 1234," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Invalid SW Bin number '1234'

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,SW_BIN," << endl << "30, MYBIN," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Invalid SW Bin name 'MYBIN'

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "TN100, ," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Invalid TestNumber 'TN100': Should be a decimal or @

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "20, A5.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 3: Invalid Low Limit value 'A5.0'
}

//-----------------------------------------------------------------------------
TEST(CSVFileContinueErrors)
{
  // test expected errors for csv file with the continue lines

  // file used to generate different errors
  const char *filename = "error.csv";
  ofstream errFile;

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM," << endl
          << "10, 1.0, 2.0," << endl << "@, , 1.1," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 5: Missing Low Limit. Required in the '@' line
                              // if the initial test number line has a value.

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM," << endl
          << "10, 1.0, 2.0," << endl << "@, 1.1, ," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 5: Missing High Limit. Required in the '@' line
                              // if the initial test number line has a value.

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM,UNITS," << endl
          << "10, 1.0, 2.0, A," << endl << "@, 1.1, 2.1, mA" << endl;
  errFile.close();
  limitTable4->LoadCSVFile();
               // Line 4: Warning: UNITS/DLOG_STR/SW_BIN/NAME/INC/END values are ignored
               // in the continue line '@'. This applies to all '@' lines.

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM," << endl
          << "10, 1.0, ," << endl << "@, 1.1, 2.1," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 4: Cannot define High Limit in the '@' line
                              // if the initial test number line has no value

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,HLIM," << endl
          << "10, , 2.0," << endl << "@, 1.1, 2.1," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 4: Cannot define Low Limit in the '@' line
                              // if the initial test number line has no value
}

//-----------------------------------------------------------------------------
TEST(DuplicateErrors)
{
  // file used to generate different errors
  const char *filename = "error.csv";
  ofstream errFile;

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM," << endl << "10, 1.0," << endl
          << "10, 2.0," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 4: Duplicate TestNumber '10'

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,NAME," << endl << "10, Name10," << endl
          << "20, Name10," << endl;
  errFile.close();
  limitTable4->LoadCSVFile(); // Line 4: Duplicate Name 'Name10'

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "TNUM,LLIM,NAME," << endl
          << "100, 1, Name100," << endl;
  errFile.close();
  limitTable4->LoadCSVFile();

  UTL_LimitStruct *limit = limitTable4->AddLimit();
  CHECK(limit);
  limit->SetTestNumber(100); // Duplicate TestNumber 100 is not allowed
  limit->SetName("Name100"); // Duplicate Name Name100 is not allowed
}

//-----------------------------------------------------------------------------
TEST(SmallerGuardbandArraySize)
{
  // when (numGuardbands > 1) and (numGuardbands < numValues):
  // guardbands from numGB to numLimits - 1 are saved as 0.0

  // load csv with a guardband
  ostringstream strm;
  strm << "LIMIT_FORMAT:" << endl
       << "    TNUM,   LLIMA,   HLIMA,    LGB,    HGB," << endl
       << "     100,     1.0,    10.0,    0.1,    0.2," << endl
       << "       @,     2.0,    11.0,    0.3,    0.4," << endl;
  const char *filename = "error.csv";
  ofstream errFile;
  errFile.open(filename, ios::trunc);
  errFile << strm.str();
  errFile.close();
  limitTable4->LoadCSVFile();

  // change value array size and save to a file
  UTL_LimitStruct *limit = limitTable4->GetLimit(100);
  limit->SetLowLimit("Array(1,2,3)", 0);
  limit->SetHighLimit("Array(10,11,12)", 0);
  const char *savefile = "errsave.csv";
  unlink(savefile);
  limitTable4->SaveCSVFile(savefile);

  // build an expected file and compare with the saved file
  errFile.open(filename, ios::trunc);
  errFile << strm.str()
          << "       @,     3.0,    12.0,    0.0,    0.0," << endl; // guardbands are 0.0
  errFile.close();
  CHECK(system("diff -w error.csv errsave.csv") == 0);

  // when (numGuardbands == 1) and (numGuardbands < numValues):
  // the same guardband is saved for all lines

  // load csv with a guardband
  ostringstream strm2;
  strm2 << "LIMIT_FORMAT:" << endl
        << "    TNUM,   LLIMA,   HLIMA,    LGB,    HGB," << endl
        << "     100,     1.0,    10.0,    0.1,    0.2," << endl;
  errFile.open(filename, ios::trunc);
  errFile << strm2.str();
  errFile.close();
  limitTable4->LoadCSVFile();

  // change value array size and save to a file
  limit = limitTable4->GetLimit(100);
  limit->SetLowLimit("Array(1,2,3)", 0);
  limit->SetHighLimit("Array(10,11,12)", 0);
  unlink(savefile);
  limitTable4->SaveCSVFile(savefile);

  // build an expected file and compare with the saved file
  errFile.open(filename, ios::trunc);
  errFile << strm2.str()
          << "       @,     2.0,    11.0,    0.1,    0.2," << endl  // same guardbands
          << "       @,     3.0,    12.0,    0.1,    0.2," << endl; // same guardbands
  errFile.close();
  CHECK(system("diff -w error.csv errsave.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(InitTestResult)
{
  // set active limit table for initializeTestLimitResults()
  CHECK(EV_CURTP->SetActiveLimitTable(limitTable));

  // init test results to TM_NOTEST
  void initializeTestLimitResults();
  initializeTestLimitResults();

  // verify results are set to TM_NOTEST
  int numGroups = limitTable->GetNumGroups();
  for (int grp = 0; grp < numGroups; ++grp) {
    int numLimits = limitTable->GetNumLimits(grp);
    for (int idx = 0; idx < numLimits; ++idx) {
      UTL_LimitStruct *limit = limitTable->GetLimit(grp, idx);
      CHECK_EQUAL("TM_RESULT:TM_NOTEST", limit->GetTestResult()->GetValue(NATURAL_FORMAT));
    }
  }
}

//-----------------------------------------------------------------------------
TEST(ImprovedScaling)
{
    CHECK_EQUAL(limitTable->GetLimitScaleLevel(), 0);	// LimitTable_1 is in original form, not improved not set
    CHECK_EQUAL(EV_CURTP->get_limit_scale_level(), 0);   // LimitTable_1 should also be active
    LimitTableFileHeader *header = limitTable->GetFileHeader();
    CHECK(header != NULL);
    if (header != NULL) {
        BaseSymbol *active = EV_CURTP->GetActiveLimitTable();
        unsigned int tc = limitTable->GetTransactionCount();
        header->SetImprovedScaling(true);
        CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());
        CHECK_EQUAL(limitTable->GetLimitScaleLevel(), 1);
        CHECK_EQUAL(EV_CURTP->get_limit_scale_level(), 1); 
        header->SetImprovedScaling(false);
        CHECK_EQUAL(limitTable->GetLimitScaleLevel(), 0);
        CHECK_EQUAL(EV_CURTP->get_limit_scale_level(), 0); 
        LT2 = static_cast<UTL_LimitTable *>(TR_FindSymbol("LT2", EV_LIMIT_TABLE));  // improved set
        CHECK(LT2 != NULL);
        if (LT2 != NULL) {
            CHECK_EQUAL(LT2->GetLimitScaleLevel(), 1);
            EV_CURTP->SetActiveLimitTable(LT2);
            CHECK_EQUAL(EV_CURTP->get_limit_scale_level(), 1); 
        }
        LT3 = static_cast<UTL_LimitTable *>(TR_FindSymbol("LT3", EV_LIMIT_TABLE));  // improved not set
        CHECK(LT3 != NULL);
        if (LT3 != NULL) {
            CHECK_EQUAL(LT3->GetLimitScaleLevel(), 0);
            EV_CURTP->SetActiveLimitTable(LT3);
            CHECK_EQUAL(EV_CURTP->get_limit_scale_level(), 0); 
        }
        EV_CURTP->SetActiveLimitTable(active);
    }
}

//-----------------------------------------------------------------------------
TEST(UnsupportedType)
{
  UTL_LimitTable *limitTableExp = 
       static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_Exp", EV_LIMIT_TABLE));
  CHECK(limitTableExp);
  if (!limitTableExp)
    return;

  UTL_LimitStruct *limit = limitTableExp->GetLimit(50);
  CHECK(limit);

  // unsupported types in CSV

  limit->SetLowLimit("FALSE", 0);
        // expect Warning: Unsupported Expression type BOOLEAN when CSV file is defined

  limit->SetLowLimit("TM_RESULT:TM_PASS", 0);
        // expect Warning: Unsupported Expression type TM_RESULT when CSV file is defined

  // clear to set BOOLEAN value
  limitTableExp->SetCSVFile(0);
  limit->SetUnits(0);

  limit->SetLowLimit("FALSE", 0);
  unlink("multisite_save.csv");
  limitTableExp->SaveCSVFile("multisite_save.csv");
        // expect Warning: TestNumber '50': Not saved because
        //        the value type of Low Limit is not supported in CSV
}

//-----------------------------------------------------------------------------
TEST(DeleteBin)
{
  UTL_LimitStruct *limit1 = limitTable->GetLimit(20001); CHECK(limit1);
  UTL_LimitStruct *limit2 = limitTable->GetLimit(20002); CHECK(limit2);

  // have the same fail bin
  EVO_Bin *bin = limit1->GetFailBin(0); CHECK(bin);
  CHECK_EQUAL(bin, limit2->GetFailBin(0));

  // delete bin
  unsigned int tc = limitTable->GetTransactionCount();
  bin->Destruct();
  CHECK_EQUAL(tc+1, limitTable->GetTransactionCount());

  // check limit structs are updated
  CHECK(!limit1->GetFailBin(0));
  CHECK(!limit2->GetFailBin(0));
}

//-----------------------------------------------------------------------------
TEST(LimitSet)
{
  limitTable5 = new(BASE_SHMINFO) UTL_LimitTable("LimitTable_5"); CHECK(limitTable5);
  unsigned int tc = limitTable5->GetTransactionCount();
  LimitTableFileHeader *fileHdr = limitTable5->AddFileHeader(); CHECK(fileHdr);
  CHECK_EQUAL(tc, limitTable5->GetTransactionCount());
  fileHdr->SetDowngradingEnable(true); // enable downgrading

  UTL_LimitStruct *limit1 = limitTable5->AddLimit(); CHECK(limit1);
  CHECK_EQUAL(tc+2, limitTable5->GetTransactionCount());
  limit1->SetTestNumber(50);
  CHECK_EQUAL(tc+3, limitTable5->GetTransactionCount());
  limit1->SetLowLimit("1.0", 0);
  CHECK_EQUAL(tc+4, limitTable5->GetTransactionCount());
  limit1->SetHighLimit("2.0", 0);
  CHECK_EQUAL(tc+5, limitTable5->GetTransactionCount());
  limit1->SetHighLimit("3.0", 1);
  CHECK_EQUAL(tc+7, limitTable5->GetTransactionCount());
  limit1->SetFailBin("GoodDUT", 2);
  CHECK_EQUAL(tc+9, limitTable5->GetTransactionCount());

  UTL_LimitStruct *limit2 = limitTable5->AddLimit(); CHECK(limit2);
  CHECK_EQUAL(tc+10, limitTable5->GetTransactionCount());
  limit2->SetTestNumber(51);
  CHECK_EQUAL(tc+11, limitTable5->GetTransactionCount());
  limit2->SetHighLimit("4.0", 1);
  CHECK_EQUAL(tc+12, limitTable5->GetTransactionCount());
  limit2->SetFailBin("BadDUT", 1);
  CHECK_EQUAL(tc+13, limitTable5->GetTransactionCount());

  CHECK_EQUAL(3,         limitTable5->GetMaxNumLimitSets());
  CHECK_EQUAL(3,         limit1->GetNumberOfLimitSets());
  CHECK_EQUAL(2,         limit2->GetNumberOfLimitSets());

  CHECK_EQUAL(1.0,       limit1->GetLowLimit(0)->GetValue());
  CHECK_EQUAL(2.0,       limit1->GetHighLimit(0)->GetValue());
  CHECK      (!limit1->GetFailBin(0));
  CHECK_EQUAL(3.0,       limit1->GetHighLimit(1)->GetValue());
  CHECK      (!limit1->GetLowLimit(1));
  CHECK      (!limit1->GetFailBin(1));
  CHECK_EQUAL("GoodDUT", limit1->GetFailBin(2)->GetName());
  CHECK      (!limit1->GetLowLimit(2));
  CHECK      (!limit1->GetHighLimit(2));

  CHECK      (!limit2->GetLowLimit(0));
  CHECK      (!limit2->GetHighLimit(0));
  CHECK      (!limit2->GetFailBin(0));
  CHECK_EQUAL(4.0,       limit2->GetHighLimit(1)->GetValue());
  CHECK_EQUAL("BadDUT",  limit2->GetFailBin(1)->GetName());
  CHECK      (!limit2->GetLowLimit(1));
  CHECK      (!limit2->GetLowLimit(2));
  CHECK      (!limit2->GetHighLimit(2));
  CHECK      (!limit2->GetFailBin(2));

  limit1->SetQABin("Bin_4");
  CHECK_EQUAL(tc+15, limitTable5->GetTransactionCount());
  CHECK_EQUAL("Bin_4", limit1->GetQABin()->GetName());
  limit1->SetQALowLimit("0.0");
  CHECK_EQUAL(tc+16, limitTable5->GetTransactionCount());
  limit1->SetQAHighLimit("2.0");
  CHECK_EQUAL(tc+17, limitTable5->GetTransactionCount());
  CHECK_EQUAL(0.0,     limit1->GetQALowLimit()->GetValue());
  CHECK_EQUAL(2.0,     limit1->GetQAHighLimit()->GetValue());

  // negative
  limit1->SetLowLimit("1.0", 5);       // Cannot add noncontiguous limit set index 5
  CHECK_EQUAL(tc+17, limitTable5->GetTransactionCount());
  
  // sampling and skipping
  limit1->SetSamplingStartAfter(100);
  CHECK_EQUAL(tc+19, limitTable5->GetTransactionCount());
  limit1->SetSamplingInterval(10);
  CHECK_EQUAL(tc+20, limitTable5->GetTransactionCount());
  limit1->SetSamplingEnable(true);
  CHECK_EQUAL(tc+21, limitTable5->GetTransactionCount());
  limit1->SetSkippingEnable(true);
  CHECK_EQUAL(tc+23, limitTable5->GetTransactionCount());
  CHECK_EQUAL(true, limit1->GetSkippingEnable());
  CHECK_EQUAL(true, limit1->GetSamplingEnable());
  CHECK_EQUAL(100,  limit1->GetSamplingStartAfter());
  CHECK_EQUAL(10,   limit1->GetSamplingInterval());

  // save to csv file
  const char *filename = "limitset_save.csv";
  unlink(filename);
  limitTable5->SaveCSVFile(filename);

  // create expected file
  ofstream tmpFile("limitset.csv", ios::trunc);
  tmpFile << "DOWNGRADING_ENABLE:, T" << endl
     << "BIN_PRIORITY:,       SOFT_BIN" << endl
     << "QA_KEEP_PRODUCTION_PASS_BIN:, T" << endl
     << "QA_LIMITS_REQUIRED:, T" << endl
     << "QA_SAMPLE_ALL_SITES:, F" << endl
     << "IMPROVED_UNIT_SCALING:, T" << endl
     << "LIMIT_FORMAT:" << endl
     << "TNUM, NAME, SKIP, SAMP, SAMP_START, SAMP_INT, LLIMA, HLIMA, SW_BINA, LLIMB, HLIMB, SW_BINB, LLIMC, HLIMC, SW_BINC, QA_LLIM, QA_HLIM, QA_SW_BIN, UNITS, DLOG_STR, SIM, INC, END," << endl
     << "  50,     ,    T,    T,        100,       10,   1.0,   2.0,        ,      ,   3.0,        ,      ,      , GoodDUT,     0.0,     2.0,     Bin_4,      ,         ,    ,   N,   F," << endl
     << "  51,     ,    F,    F,           ,         ,      ,      ,        ,      ,   4.0,  BadDUT,      ,      ,        ,        ,        ,          ,      ,         ,    ,   N,   F," << endl;
  tmpFile.close();

  // compare the saved file with the expected
  CHECK(system("diff -w limitset.csv limitset_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(CSVFileLimitSetOptionalCols)
{
  const char *filename = "lm.csv";
  limitTable5->SetCSVFile(filename);

  ofstream tmpFile;
  tmpFile.open(filename, ios::trunc);
  tmpFile << "DOWNGRADING_ENABLE:, T" << endl
          << "LIMIT_FORMAT:" << endl
          << "    TNUM,  QA_SW_BIN, QA_LLIM, SW_BINA, HLIMB, LLIMC, SAMP_START, SKIP," << endl;
  tmpFile.close();
  limitTable5->LoadCSVFile();

  // DebugDump
  FILE *file = fopen("dump2.out", "w"); CHECK(file);
  limitTable5->DebugDump(file, 0, 0);
  fclose(file);

  // read the dump file and check columns
  std::ifstream dump("dump2.out");
  if (dump) {
    // get length of file
    dump.seekg(0, dump.end);
    int len = dump.tellg();
    dump.seekg(0, dump.beg);

    // read data as a block
    char buf[len];
    dump.read(buf, len);
    dump.close();

    // check columns
    const char *start = strstr(buf, "Number of Columns"); CHECK(start);
    if (start) {
      const char *expected = "Number of Columns = 26\n"
                      "        ColumnType[ 0] = 0xffff0000  : TestNum\n"
                      "        ColumnType[ 1] = 0xffff000c  : QABin\n"
                      "        ColumnType[ 2] = 0xffff000a  : QALowLimit\n"
                      "        ColumnType[ 3] = 0xffff000b  : QAHighLimit\n"
                      "        ColumnType[ 4] = 0x00000002  : LowLimit  0\n"
                      "        ColumnType[ 5] = 0x00000003  : HighLimit 0\n"
                      "        ColumnType[ 6] = 0x00000004  : Bin       0\n"
                      "        ColumnType[ 7] = 0x00010002  : LowLimit  1\n"
                      "        ColumnType[ 8] = 0x00010003  : HighLimit 1\n"
                      "        ColumnType[ 9] = 0x00010004  : Bin       1\n"
                      "        ColumnType[10] = 0x00020002  : LowLimit  2\n"
                      "        ColumnType[11] = 0x00020003  : HighLimit 2\n"
                      "        ColumnType[12] = 0x00020004  : Bin       2\n"
                      "        ColumnType[13] = 0xffff000e  : SampleEnable\n"
                      "        ColumnType[14] = 0xffff000f  : SampleStartAfter\n"
                      "        ColumnType[15] = 0xffff0010  : SampleInterval\n"
                      "        ColumnType[16] = 0xffff000d  : SkipEnable\n"
                      "        ColumnType[17] = 0xffff0001  : Name\n"
                      "        ColumnType[18] = 0xffff0005  : Units\n"
                      "        ColumnType[19] = 0xffff0006  : DlogText\n"
                      "        ColumnType[20] = 0xffff0007  : SimValue\n"
                      "        ColumnType[21] = 0xffff0008  : IncrementBy\n"
                      "        ColumnType[22] = 0xffff0009  : ArrayEnd\n"
                      "        ColumnType[23] = 0xffff0011  : LowGuardBand\n"
                      "        ColumnType[24] = 0xffff0012  : HighGuardBand\n"
                      "        ColumnType[25] = 0xffff0013  : Privacy\n"
                      "    Enable by ColType[26] = 10001000001011010000 010100";
       CHECK(strncmp(expected, start, strlen(expected)) == 0);
    }
  }
}

//-----------------------------------------------------------------------------
TEST(CSVFileKeyChange)
{
  const char *filename = "lm.csv";
  ofstream tmpFile;

  // create file with format keys without index
  tmpFile.open(filename, ios::trunc);
  tmpFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIM,   HLIM,  SW_BIN," << endl;
  tmpFile.close();
  limitTable5->LoadCSVFile();

  // save csv file
  unlink("lm_save.csv");
  limitTable5->SaveCSVFile("lm_save.csv");

  // change file with format keys with index
  tmpFile.open(filename, ios::trunc);
  tmpFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   HLIMA,  SW_BINA," << endl;
  tmpFile.close();

  // check saved with index
  CHECK(system("diff -w lm.csv lm_save.csv") == 0);
}

//-----------------------------------------------------------------------------
TEST(CSVFileLimitSetErrors)
{
  // file used to generate different errors
  const char *filename = "lm_error.csv";
  ofstream errFile;
  limitTable5->SetCSVFile(filename);

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIM,   LLIMA," << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // LLIMA defined multiple times

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMB,," << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // The first LLIM should be LLIMA

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   LLIMB,   HLIMA," << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // HLIMA cannot be defined after LLIMB, ...

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   LLIMD," << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // LLIMD is not indexed contiguously

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl
          << "    TNUM,   LLIMA,   LLIMB," << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // DOWNGRADING_ENABLE should be set to T

  errFile.open(filename, ios::trunc);
  errFile << "LIMIT_FORMAT:" << endl << "    TNUM,";
  for (char ch = 'A'; ch <= 'Z'; ++ch)
    errFile << " LLIM" << ch << ",";
  errFile << "LLIMa" << endl;
  errFile.close();
  limitTable5->LoadCSVFile(); // invalid keyword 'LLIMa'
}

//-----------------------------------------------------------------------------
TEST(LimitSetAscii)
{
  unlink("Save2.uno"); // remove previous file

  // load the file
  ObjectProcess::StandAloneLoading("LimitTable2.uno");

  // find the loaded symbol
  BaseSymbol *tbl = TR_FindSymbol("LimitTable_Multi", EV_LIMIT_TABLE); CHECK(tbl);

  // save
  ObjectProcess::StandAloneSaving("Save2.uno", tbl);

  // compare the ascii files ignoring the first line
  CHECK(system("diff -I Unison: LimitTable2.uno Save2.uno") == 0);
}

//-----------------------------------------------------------------------------
TEST(LimitExprNames)
{
  UTL_LimitTable *tbl = 
    static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_Multi", EV_LIMIT_TABLE));
  CHECK(tbl);
  UTL_LimitStruct *limit = tbl->GetLimit(10); CHECK(limit);

  const Expr *low0   = limit->GetLowLimit(0);   CHECK(low0);
  const Expr *low1   = limit->GetLowLimit(1);   CHECK(low1);
  const Expr *low2   = limit->GetLowLimit(2);   CHECK(low2);
  const Expr *high0  = limit->GetHighLimit(0);  CHECK(high0);
  const Expr *high1  = limit->GetHighLimit(1);  CHECK(high1);
  const Expr *high2  = limit->GetHighLimit(2);  CHECK(high2);
  const Expr *sim    = limit->GetSimValue();    CHECK(sim);
  const Expr *qaLow  = limit->GetQALowLimit();  CHECK(qaLow);
  const Expr *qaHigh = limit->GetQAHighLimit(); CHECK(qaHigh);

  // NumNames() returns (# names + 1) if any alias is defined and it looks like an expr bug
  CHECK_EQUAL(4, low0->NumNames() - 1);
  CHECK_EQUAL(2, low1->NumNames() - 1);
  CHECK_EQUAL(2, low2->NumNames() - 1);
  CHECK_EQUAL(4, high0->NumNames() - 1);
  CHECK_EQUAL(2, high1->NumNames() - 1);
  CHECK_EQUAL(2, high2->NumNames() - 1);
  CHECK_EQUAL(2, sim->NumNames() - 1);
  CHECK_EQUAL(2, qaLow->NumNames() - 1);
  CHECK_EQUAL(2, qaHigh->NumNames() - 1);

  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit",      low0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit0",     low0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.LowLimit0",   low0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.Name_10.LowLimit",    low0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.Name_10.LowLimit1",   low1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit1",     low1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.LowLimit2",   low2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit2",     low2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit",     high0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit0",    high0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.HighLimit0",  high0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.Name_10.HighLimit",   high0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.Name_10.HighLimit1",  high1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit1",    high1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.HighLimit2",  high2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit2",    high2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.Name_10.SimValue",    sim->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.SimValue",      sim->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.QALowLimit",  qaLow->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.QALowLimit",    qaLow->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.Name_10.QAHighLimit", qaHigh->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.QAHighLimit",   qaHigh->GetName(1));

  limit->SetName("NewName"); // change name
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit",      low0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit0",     low0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit0",   low0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit",    low0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit1",   low1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit1",     low1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit2",   low2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.LowLimit2",     low2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit",     high0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit0",    high0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit0",  high0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit",   high0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit1",  high1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit1",    high1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit2",  high2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.HighLimit2",    high2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.NewName.SimValue",    sim->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.SimValue",      sim->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.QALowLimit",  qaLow->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.QALowLimit",    qaLow->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.QAHighLimit", qaHigh->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T10.QAHighLimit",   qaHigh->GetName(1));

  limit->SetTestNumber(50); // change test number
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit",      low0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit0",     low0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit0",   low0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit",    low0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit1",   low1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit1",     low1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.LowLimit2",   low2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit2",     low2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit",     high0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit0",    high0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit0",  high0->GetName(2));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit",   high0->GetName(3));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit1",  high1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit1",    high1->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.HighLimit2",  high2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit2",    high2->GetName(1));

  CHECK_EQUAL("LimitTable_Multi.NewName.SimValue",    sim->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.SimValue",      sim->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.QALowLimit",  qaLow->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.QALowLimit",    qaLow->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.NewName.QAHighLimit", qaHigh->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.QAHighLimit",   qaHigh->GetName(1));

  limit->SetName(0); // clear name
  CHECK_EQUAL(2, low0->NumNames() - 1);
  CHECK_EQUAL(1, low1->NumNames());
  CHECK_EQUAL(1, low2->NumNames());
  CHECK_EQUAL(2, high0->NumNames() - 1);
  CHECK_EQUAL(1, high1->NumNames());
  CHECK_EQUAL(1, high2->NumNames());
  CHECK_EQUAL(1, sim->NumNames());
  CHECK_EQUAL(1, qaLow->NumNames());
  CHECK_EQUAL(1, qaHigh->NumNames());

  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit",      low0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit0",     low0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit1",     low1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.LowLimit2",     low2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit",     high0->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit0",    high0->GetName(1));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit1",    high1->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.HighLimit2",    high2->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.SimValue",      sim->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.QALowLimit",    qaLow->GetName(0));
  CHECK_EQUAL("LimitTable_Multi.__T50.QAHighLimit",   qaHigh->GetName(0));
}

//-----------------------------------------------------------------------------
TEST(QAFileHeader)
{
  UTL_LimitTable *tbl =
        static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_Multi", EV_LIMIT_TABLE));
  CHECK(tbl);
  LimitTableFileHeader *fileHdr = tbl->GetFileHeader(); CHECK(fileHdr);

  CHECK_EQUAL(true,        tbl->GetDowngradingEnable());
  CHECK_EQUAL(true,        tbl->IsBinPrioritySoftBin());
  CHECK_EQUAL(true,        tbl->GetQAEnable());
  CHECK_EQUAL("QAFlow",    tbl->GetQASubFlow()->GetDisplayName());
  CHECK_EQUAL("GoodDUT",   tbl->GetQADefaultBin()->GetName());
  CHECK_EQUAL("BadDUT",    tbl->GetQASampleBin()->GetName());
  CHECK_EQUAL(100,         tbl->GetQAStartAfter());
  CHECK_EQUAL(1000,        tbl->GetQAInterval());
  CHECK_EQUAL(100,         tbl->GetQAStopAfter());
  CHECK_EQUAL(10,          tbl->GetQARetestCount());
  CHECK_EQUAL(false,       tbl->GetQAKeepProductionPassBin());
  CHECK_EQUAL(true,        tbl->IsSkippingEnabled());
  CHECK_EQUAL(true,        tbl->IsSamplingEnabled());
  CHECK_EQUAL(false,       fileHdr->GetImprovedScaling());
  CHECK_EQUAL(0,           tbl->GetLimitScaleLevel());

  EVO_Bin *bin   = static_cast<EVO_Bin *>(TR_FindSymbol("Bin_4", EV_BIN)); CHECK(bin);
  EVO_Bin *bin10 = static_cast<EVO_Bin *>(TR_FindSymbol("Bin_10", EV_BIN)); CHECK(bin10);

  unsigned int tc = tbl->GetTransactionCount();
  fileHdr->SetSkippingEnable(false);
  CHECK_EQUAL(tc+1, tbl->GetTransactionCount());
  fileHdr->SetSamplingEnable(false);
  CHECK_EQUAL(tc+2, tbl->GetTransactionCount());
  fileHdr->SetBinPriority(LimitTableFileHeader::ExecutionOrder);
  CHECK_EQUAL(tc+3, tbl->GetTransactionCount());
  fileHdr->SetQAEnable(false);
  CHECK_EQUAL(tc+4, tbl->GetTransactionCount());
  fileHdr->SetQASubFlow(0);
  CHECK_EQUAL(tc+5, tbl->GetTransactionCount());
  fileHdr->SetQABin(bin);
  CHECK_EQUAL(tc+6, tbl->GetTransactionCount());
  fileHdr->SetQASampleBin(bin10);
  CHECK_EQUAL(tc+7, tbl->GetTransactionCount());
  fileHdr->SetQAStartAfter(200);
  CHECK_EQUAL(tc+8, tbl->GetTransactionCount());
  fileHdr->SetQAInterval(1200);
  CHECK_EQUAL(tc+9, tbl->GetTransactionCount());
  fileHdr->SetQAStopAfter(120);
  CHECK_EQUAL(tc+10, tbl->GetTransactionCount());
  fileHdr->SetQAKeepProductionPassBin(true);
  CHECK_EQUAL(tc+11, tbl->GetTransactionCount());
  fileHdr->SetImprovedScaling(true);
  CHECK_EQUAL(tc+12, tbl->GetTransactionCount());
  tbl->SetQARetestCount(12);
  CHECK_EQUAL(tc+13, tbl->GetTransactionCount());

  EV_CURTP->SetActiveNewFlow(TR_FindSymbol("MainFlow"));

  CHECK_EQUAL(false,       tbl->IsBinPrioritySoftBin());
  CHECK_EQUAL(false,       tbl->GetQAEnable());
  CHECK_EQUAL("StartFlow", tbl->GetQASubFlow()->GetDisplayName());
  CHECK_EQUAL(bin,         tbl->GetQADefaultBin());
  CHECK_EQUAL(bin10,       tbl->GetQASampleBin());
  CHECK_EQUAL(200,         tbl->GetQAStartAfter());
  CHECK_EQUAL(1200,        tbl->GetQAInterval());
  CHECK_EQUAL(120,         tbl->GetQAStopAfter());
  CHECK_EQUAL(12,          tbl->GetQARetestCount());
  CHECK_EQUAL(true,        tbl->GetQAKeepProductionPassBin());
  CHECK_EQUAL(false,       fileHdr->GetSkippingEnable());
  CHECK_EQUAL(false,       fileHdr->GetSamplingEnable());
  CHECK_EQUAL(true,        fileHdr->GetImprovedScaling());
  CHECK_EQUAL(1,           tbl->GetLimitScaleLevel());

  UTL_LimitTable::BinPriorities list = tbl->GetBinPriorities();
  CHECK_EQUAL(2,                 list.size());
  CHECK_EQUAL("Soft Bin",        list[0]);
  CHECK_EQUAL("Execution Order", list[1]);

  UTL_LimitTable::Bins passbins = tbl->GetBins(true);
  CHECK_EQUAL(2,         passbins.size());
  CHECK_EQUAL("Bin_4",   passbins[0]);
  CHECK_EQUAL("GoodDUT", passbins[1]);

  UTL_LimitTable::Bins failbins = tbl->GetBins(false);
  CHECK_EQUAL(3, failbins.size());
  CHECK_EQUAL("BadDUT",  failbins[0]);
  CHECK_EQUAL("Bin_10",  failbins[1]);
  CHECK_EQUAL("NullBin", failbins[2]);

  // DebugDump
  FILE *file = fopen("dump.out", "w"); CHECK(file);
  tbl->DebugDump(file, 0, 0);
  fclose(file);

  // negative

  fileHdr->SetDowngradingEnable(false); // cannot disable Downgrading

  UTL_LimitTable *tbl2 = new(BASE_SHMINFO) UTL_LimitTable("LimitTableTmp");
  unsigned int tc2 = tbl2->GetTransactionCount();
  tbl2->AddLimitSet(); // cannot add multiple limit set because downgrading is disabled
  CHECK_EQUAL(tc2, tbl2->GetTransactionCount());

  CHECK_EQUAL(1, tbl2->GetMaxNumLimitSets());
  LimitTableFileHeader *hdr = tbl2->AddFileHeader(); CHECK(hdr);
  CHECK_EQUAL(tc2, tbl2->GetTransactionCount());
  hdr->SetDowngradingEnable(true);
  CHECK_EQUAL(tc2+1, tbl2->GetTransactionCount());
  for (int idx = 'B'; idx <= 'Z'; ++idx)
    tbl2->AddLimitSet();
  CHECK_EQUAL(tc2+26, tbl2->GetTransactionCount());
  tbl2->AddLimitSet(); // max # of supported limits and bins is 26
  CHECK_EQUAL(tc2+26, tbl2->GetTransactionCount());
  tc2 = tbl2->GetTransactionCount();

  CHECK_EQUAL(tc+13, tbl->GetTransactionCount());
  fileHdr->SetQAEnable(true);
  CHECK_EQUAL(tc+14, tbl->GetTransactionCount());
  fileHdr->SetQAStartAfter(-1);
  CHECK_EQUAL(tc+15, tbl->GetTransactionCount());
  CHECK_EQUAL(false, tbl->GetQAEnable()); // QAEnable considered false (not all values defined)
  fileHdr->SetQAStartAfter(0);
  CHECK_EQUAL(tc+16, tbl->GetTransactionCount());
  fileHdr->SetQAInterval(0);
  CHECK_EQUAL(tc+17, tbl->GetTransactionCount());
  CHECK_EQUAL(false, tbl->GetQAEnable()); // QAEnable considered false (QAInterval is zero)

  UTL_LimitTable::FileHeaderValues values;
  values.push_back(std::make_pair("QAFlow",       "QAFlow1"));
  values.push_back(std::make_pair("QADefaultBin", "QABin1"));
  values.push_back(std::make_pair("QASampleBin",  "QABin2"));
  values.push_back(std::make_pair("QAStartAfter", "-1"));
  values.push_back(std::make_pair("QAInterval",   "-2"));
  values.push_back(std::make_pair("QAStopAfter",  "-3"));
  tbl->SetFileHeader(values); // Cannot update some file header fields

  // to test SetAncChange__vtl

  const UTL_LimitStruct *limit = tbl->GetLimit(50); CHECK(limit);
  CHECK_EQUAL(bin, limit->GetFailBin(1));
  bin->Destruct();
  CHECK(!limit->GetFailBin(1));
  CHECK(!tbl->GetQADefaultBin());

  TR_FindSymbol("StartFlow")->Destruct();
  CHECK(!tbl->GetQASubFlow());
}

TEST(Negative_Mock_Instancing_QAFileHeader)
{
    CHECK(tr_sp);
    class InstanceCountResetScope {
        int instanceCount;
        public:
            explicit InstanceCountResetScope()
            {
                instanceCount = tr_sp->instanceCount;
                tr_sp->instanceCount = 2; // Just needs to be greater than 0
            }
            ~InstanceCountResetScope()
            {
                tr_sp->instanceCount = instanceCount; // revert back to original value
            }
    };
    InstanceCountResetScope scope;

    UTL_LimitTable *tbl = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_MIU_Testing", EV_LIMIT_TABLE));
    CHECK(tbl);
    LimitTableFileHeader *fileHdr = tbl->GetFileHeader(); CHECK(fileHdr);
    CHECK(fileHdr);

    // start with a clean MIU LimitTable object
    // where changing the values to be unsupported/invalid throw errors
    CHECK_EQUAL(true,         tbl->GetQAEnable());
    CHECK_EQUAL("GoodDUT",    tbl->GetQADefaultBin()->GetName());
    CHECK_EQUAL(nullptr,      tbl->GetQASampleBin());
    CHECK_EQUAL(0,            tbl->GetQARetestCount());

    CHECK(EV_CURTP->SetActiveLimitTable(tbl)); // Should not throw any errors

    // retest count error message
    tbl->SetQARetestCount(10);
    tbl->CheckAndThrowUnsupportedMIUFeatures(); // Should throw error
    tbl->SetQARetestCount(0);

    // QASampleBin error message
    EVO_Bin *bin10 = static_cast<EVO_Bin *>(TR_FindSymbol("Bin_10", EV_BIN)); CHECK(bin10);
    fileHdr->SetQASampleBin(bin10);
    tbl->CheckAndThrowUnsupportedMIUFeatures(); // Should throw error
    fileHdr->SetQASampleBin(nullptr);

    // QASampleAllSites error message
    fileHdr->SetQASampleAllSites(false);
    tbl->CheckAndThrowUnsupportedMIUFeatures(); // Should throw error
    fileHdr->SetQASampleAllSites(true);
}

//-----------------------------------------------------------------------------
bool findLimitTable()
{
  SetUnitTestCheckAdvisory(true); // to check advisory

  limitTable = static_cast<UTL_LimitTable *>(TR_FindSymbol("LimitTable_1", EV_LIMIT_TABLE));
  if (!limitTable)
    std::cout << "Cannot find 'LimitTable_1'" << std::endl;
  return (limitTable != 0);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("LimitTable.uno", findLimitTable);
