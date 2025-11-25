////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include "unit_test/LtxSutMacros.h"
#include "PatSetup.hxx"
#include "TIPattern.hxx"
#include "object_load.hxx"

namespace {
  EVO_PatSetup *patSetup = 0;
  const char   *patfile  = "MPatDMisc.uno";
}

//-----------------------------------------------------------------------------
TEST(Misc)
{
  // add a pattern file
  int num = patSetup->GetNumPatternListRows();
  int row = 1;
  //
  // Check to make sure that we can delete an unbound pattern
  CHECK(patSetup->AddPattern(row, GetAIODefaultPath(), patfile));
  CHECK(patSetup->GetPatternListRowStatus (1) & EV_PL_NeedsPatternBind); // verify pattern is not bound
  CHECK(patSetup->DeletePatternListRow(1));
  CHECK_EQUAL(num,                       patSetup->GetNumPatternListRows());
  const BaseSymbol *obj = TR_FindSymbol("MPatDMisc"); CHECK(obj == NULL);

  CHECK(patSetup->AddPattern(row, GetAIODefaultPath(), patfile));
  CHECK(patSetup->SetPatternListRowBinaryPath(row, -1, "."));
  CHECK_EQUAL(++num,                  patSetup->GetNumPatternListRows());
  CHECK_EQUAL("MPatDMisc",            patSetup->GetPatternListRowObjectName(row));
  CHECK_EQUAL("MPatDMisc",            patSetup->GetPatternListRowSourceFile(row));
  CHECK_EQUAL(".",                    patSetup->GetPatternListRowSourcePath(row));
  CHECK_EQUAL(".",                    patSetup->GetPatternListRowBinaryPath(row));
  CHECK_EQUAL(EVP_OverrideDefined,    patSetup->GetPatternListRowReloadFlag(row));
  CHECK(patSetup->GetPatternListRowStatus (1) & EV_PL_NeedsPatternBind); // verify pattern is not bound

  // resync added pattern
  CHECK(patSetup->ResyncPattern(row));
  CHECK_EQUAL(EVP_OverrideNotDefined, patSetup->GetPatternListRowReloadFlag(row));

  // check patBuilder options
  std::string patBuilder = patSetup->GetPatBuilder(true);
  patBuilder.erase(0, patBuilder.find("-patsetup"));
  CHECK_EQUAL("-patsetup MPSA -force", patBuilder);

  // default values for a new pattern
  std::string patType, pins, aliasMap, digitalType;
  CHECK(patSetup->GetNewPatternDefaults(patType, pins, aliasMap, digitalType));
  CHECK_EQUAL("Logic",       patType);
  CHECK_EQUAL("AllPins",     pins);
  CHECK_EQUAL("LTXC_MSDMap", aliasMap);
  CHECK_EQUAL("D96",          digitalType);

  // first alias map
  CHECK_EQUAL("LTXC_DigMap", EVO_PatSetup::GetFirstAliasMap());

}

//-----------------------------------------------------------------------------
TEST(CreatePattern)
{
  int num = patSetup->GetNumPatternListRows();
  int row = 1;

  // create a new pattern using a template pattern
  CHECK(patSetup->CreatePattern(row, "NewPat", "Logic", "MPatC"));
  CHECK_EQUAL(++num,                       patSetup->GetNumPatternListRows());
  CHECK_EQUAL("NewPat",                    patSetup->GetPatternListRowObjectName(row));
  CHECK_EQUAL("NewPat",                    patSetup->GetPatternListRowSourceFile(row));
  CHECK_EQUAL(".",                         patSetup->GetPatternListRowSourcePath(row));
  CHECK_EQUAL(".",                         patSetup->GetPatternListRowBinaryPath(row));
  CHECK_EQUAL(EVP_OverrideDefined,         patSetup->GetPatternListRowReloadFlag(row));

  // create a new pattern using provided values
  const char *name = "NewPat2";
  row = 2;
  CHECK(patSetup->CreatePattern(row, name, "Kap", "AllPins", "LTXC_MSDMap", "D96"));
  CHECK_EQUAL(++num,                       patSetup->GetNumPatternListRows());
  CHECK_EQUAL(name,                        patSetup->GetPatternListRowObjectName(row));
  CHECK_EQUAL(name,                        patSetup->GetPatternListRowSourceFile(row));
  CHECK_EQUAL("../Pattern/PatternSources", patSetup->GetPatternListRowSourcePath(row));
  CHECK_EQUAL("../Pattern/PatternBinary",  patSetup->GetPatternListRowBinaryPath(row));
  CHECK_EQUAL(EVP_OverrideDefined,         patSetup->GetPatternListRowReloadFlag(row));

  const BaseSymbol *obj = TR_FindSymbol(name, EV_TI_PATTERN); CHECK(obj);
  const PatternLV  *pat = static_cast<const EVO_TIPattern *>(obj)->GetGenericPatternLVI();
  CHECK(pat);
  CHECK_EQUAL("Kap",   pat->GetUserPatternTypeName());
  CHECK_EQUAL("LTXC_MSDMap", pat->GetDefaultAliasMapName());
  CHECK_EQUAL("D96",          pat->GetDefaultPinUsageDigitalType());

  const EVP_PinSupportData *pinData = pat->GetPinSupportData(); CHECK(pinData);
  const char               *pinlist = (pinData ? pinData->GetDefaultPinList() : 0);
  CHECK(pinlist);
  CHECK_EQUAL("AllPins", pinlist);

 // create a new pattern using provided values but leave out the alias map, make sure
  // the correct alias map was picked up from the namespace
  const char *name2 = "NewPat3";
  row = 3;
  CHECK(patSetup->CreatePattern(row, name2, "Kap", "AllPins", NULL, "D96"));
  CHECK_EQUAL(++num,                       patSetup->GetNumPatternListRows());
  const BaseSymbol *obj2 = TR_FindSymbol(name2, EV_TI_PATTERN); CHECK(obj);
  const PatternLV  *pat2 = static_cast<const EVO_TIPattern *>(obj2)->GetGenericPatternLVI();
  CHECK(pat);
  CHECK_EQUAL("LTXC_MSDMap", pat2->GetDefaultAliasMapName());
}

//-----------------------------------------------------------------------------
TEST(SupportedTypes)
{
  // supported pattern types
  std::vector<std::string> patTypes = EVO_TIPattern::GetSupportedCreatePatternTypes();
  CHECK_EQUAL(4,           patTypes.size()); // sbadalya 151747 01-29-2014  //SPR160444
  CHECK_EQUAL("Logic",     patTypes[0]);
  CHECK_EQUAL("Kap", patTypes[1]);
  CHECK_EQUAL("Scan",      patTypes[2]); // sbadalya 151747 01-29-2014
  CHECK_EQUAL("USeq",      patTypes[3]); //SPR160444

  // supported digital types
  std::set<std::string> expected_types;
  expected_types.insert(std::string("FX"));
  expected_types.insert(std::string("D96"));
  expected_types.insert(std::string("MP"));
  expected_types.insert(std::string("GX"));
  expected_types.insert(std::string("HSI"));
  std::vector<std::string> digTypes = EVO_TIPattern::GetSupportedDigitalTypes();
  CHECK_EQUAL(5, digTypes.size());
  std::vector<std::string>::iterator digtype_iter;
  std::set<std::string>::iterator exp_iter;
  for (digtype_iter = digTypes.begin(); digtype_iter != digTypes.end(); digtype_iter++) {
      std::string digtype = *digtype_iter;
      // check to see if the digtype is one of the expected types.
      exp_iter = expected_types.find(digtype);
      CHECK(exp_iter != expected_types.end());
  }
}

//-----------------------------------------------------------------------------
TEST(ResyncPattern)
{
  EVO_PatSetup *extra =
      static_cast<EVO_PatSetup *>(TR_FindSymbol("MPSA_ExtraPatterns", EV_PAT_SETUP));
  CHECK(extra);

  std::string msg;

  CHECK(extra->ResyncAllPatterns(false, msg)); // resync as needed
  std::ostringstream expected;
  expected << std::endl
            // SPR 158743
           //<< "Marking patterns for reload:" << std::endl
           << "Marking patterns for revert:" << std::endl
           << "Nothing to mark" << std::endl;
  CHECK_EQUAL(expected.str(), msg);

  CHECK(extra->ResyncAllPatterns(true, msg)); // force resync
  std::ostringstream expected2;
  expected2 << std::endl
            // SPR 158743
            // "reload" is changed to "revert"
            << "Marking patterns for revert:" << std::endl
            << "  Marked MPatE" << std::endl
            << "  Marked MPatF" << std::endl
            << "Done marking" << std::endl;
  CHECK_EQUAL(expected2.str(), msg);

  CHECK(extra->ResyncPattern(0, msg));
  std::ostringstream expected3;
  expected3 << std::endl
            // SPR 158743
            // "reload" is changed to "revert"
            << "Marked MPatE for revert successfully" << std::endl;
  CHECK_EQUAL(expected3.str(), msg);
}

//-----------------------------------------------------------------------------
TEST(Namespace)
{
  std::vector<std::string> names = EVO_PatSetup::GetNamespaceList();
  CHECK_EQUAL(4,                    names.size());
  CHECK_EQUAL("MPSetup",            names[0]);
  CHECK_EQUAL("MSDI",               names[1]);
  CHECK_EQUAL("UDIG_FUT_Rev1",      names[2]);
  CHECK_EQUAL("VLSI_MTD",           names[3]);

  std::string msdi = "MSDI";
  names = EVO_PatSetup::GetNamespacePatternList(msdi);
  CHECK_EQUAL(8,                    names.size());
  CHECK_EQUAL("MPatA",              names[0]);
  CHECK_EQUAL("MPatB",              names[1]);
  CHECK_EQUAL("MPatC2",              names[2]);
  CHECK_EQUAL("MPatD2",              names[3]);
  CHECK_EQUAL("MPatDMisc",          names[4]);
  CHECK_EQUAL("NewPat",             names[5]);
  CHECK_EQUAL("NewPat2",            names[6]);
  CHECK_EQUAL("NewPat3",            names[7]);

  names = EVO_PatSetup::GetNamespacePatternBursts(msdi);
  CHECK_EQUAL(3,                    names.size());
  CHECK_EQUAL("MPSABurst",          names[0]);
  CHECK_EQUAL("MPSABurstFail1",     names[1]);
  CHECK_EQUAL("AnotherBurst",       names[2]);

  EVO_PatSetup *newPatSetup = new (BASE_SHARED_SHMINFO) EVO_PatSetup("newPatSetup");
  CHECK (newPatSetup != NULL);
  // check default namespace name
  CHECK_EQUAL (newPatSetup->GetNamespace(), "UDIG_FUT_Rev1");
  // namespace on virgin patsetup is editable
  CHECK_EQUAL (newPatSetup->IsNamespaceEditable(), true);
  // add a burst
  CHECK_EQUAL (newPatSetup->InsertPatternBurst(0), true);
  CHECK_EQUAL (newPatSetup->SetPatternBurstName (0, "myPatternBurst"), true);
  // namespace is not editable on a patsetup with a burst
  CHECK_EQUAL (newPatSetup->IsNamespaceEditable(), false);
  CHECK_EQUAL (newPatSetup->RemovePatternBurst(0), true);
  // namespace is now editable again
  CHECK_EQUAL (newPatSetup->IsNamespaceEditable(), true);
  // add patsetup to new namespace
  newPatSetup->SetNamespace("myNewNamespace");
  // verify new namespace is created
  names = EVO_PatSetup::GetNamespaceList();
  CHECK_EQUAL (5,                   names.size());
  CHECK_EQUAL ("myNewNamespace",    names[4]);
  // set patsetup back to the default global namespace
  newPatSetup->SetNamespace("UDIG_FUT_Rev1");
  // verify that the new namespace was deleted
  names = EVO_PatSetup::GetNamespaceList();
  CHECK_EQUAL (4,                   names.size());
}

//-----------------------------------------------------------------------------
TEST(GetWaveformRefClocks)
{
  int idx = 0;
  CHECK_EQUAL(1, patSetup->GetNumWaveformTables(idx));

  std::vector<Clocking::Clock> clocks = patSetup->GetWaveformRefClocks(idx);
  CHECK_EQUAL(2,            clocks.size());
  CHECK_EQUAL(Clocking::T0, clocks[0]);
  CHECK_EQUAL(Clocking::C0, clocks[1]);

  // add a WaveformTable
  patSetup->SetWaveformTable(idx, 1, "VLSI_TS01_Extra");
  CHECK_EQUAL(2, patSetup->GetNumWaveformTables(idx));

  clocks = patSetup->GetWaveformRefClocks(idx);
  CHECK_EQUAL(3,            clocks.size());
  CHECK_EQUAL(Clocking::T0, clocks[0]);
  CHECK_EQUAL(Clocking::C0, clocks[1]);
  CHECK_EQUAL(Clocking::C1, clocks[2]);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  // invalid file extension
  CHECK(!patSetup->AddPattern(1, ".", "MPatDMisc.uuu"));

  // namespace already contains pattern
  CHECK(!patSetup->AddPattern(1, ".", "MPatDMisc.uno"));

  // duplicate object name
  CHECK(!patSetup->AddPattern(1, ".", "MPatF.uno"));

  // invalid pattern name
  CHECK(!patSetup->AddPattern(1, ".", "Pa t.uno"));

  // missing template pattern name
  CHECK(!patSetup->CreatePattern(1, "NewPat10", "", ""));

  // invalid template pattern
  CHECK(!patSetup->CreatePattern(1, "NewPat10", "Logic", "MPatZ"));

  // missing digital type
  CHECK(!patSetup->CreatePattern(1, "NewPat11", "Logic", "AllPins", "LTXC_MSDMap", 0));

  // missing default bin path
  EVO_PatSetup *empty = new (BASE_SHMINFO) EVO_PatSetup("Empty");
  empty->SetNamespace("Empty");
  CHECK(!empty->CreatePattern(0, "NewPat11", "Logic", "AllPins", "LTXC_MSDMap", "D96"));
}

//-----------------------------------------------------------------------------
TEST(Clone)
{
  EVO_PatSetup *mpsetup = static_cast<EVO_PatSetup *>(TR_FindSymbol("MPSetup", EV_PAT_SETUP));
  CHECK(mpsetup);

  // clone
  EVO_PatSetup *clone = mpsetup->ClonePatSetup("MPSetupClone"); CHECK(clone);

  // check some exprs to see Rename properly updated the PatSetup name in expr strings

  // WaveformRef exprs
  const Expr *per, *freq;
  per  = clone->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ACTUAL, false); CHECK(per);
  freq = clone->GetWaveformRefExpr(0, Clocking::T0, EV_TS_ACTUAL, true);  CHECK(freq);
  CHECK_EQUAL("ActualPeriod(MPSetupClone.ResolvedBasePeriod,VLSI_TS01.T0Per,0)",
              per->GetString());
  CHECK_EQUAL("evConvertToFrequency(MPSetupClone.TS01.ActualT0Period)",
              freq->GetString());

  // InstrumentRow exprs
  per  = clone->GetInstrumentRowExpr(0, EV_IR_T0_PERIOD); CHECK(per);
  freq = clone->GetInstrumentRowExpr(0, EV_IR_T0_FREQ);   CHECK(freq);
  CHECK_EQUAL("evConvertToPeriod(MPSetupClone.Instrument.Row0.InstUserValue)",
              per->GetString());
  CHECK_EQUAL("evConvertToFrequency(MPSetupClone.Instrument.Row0.InstUserValue)",
              freq->GetString());

  // SyncRef exprs
  per  = clone->GetSyncTimeSetExpr(0, EV_TS_ERROR, false); CHECK(per);
  freq = clone->GetSyncTimeSetExpr(0, EV_TS_ERROR, true);  CHECK(freq);
  CHECK_EQUAL("MPSetupClone.SyncRow1.ActualA0Period-MPSetupClone.SyncRow1.A0Period",
              per->GetString());
  CHECK_EQUAL("MPSetupClone.SyncRow1.ActualA0Frequency-MPSetupClone.SyncRow1.A0Frequency",
              freq->GetString());

  // remove the previous file
  unlink("save.uno");

  // save to a file
  ObjectProcess::StandAloneSaving("save.uno", clone);

  // compare the saved file ignoring the first line
//  CHECK(system("diff -I Unison: savegold.uno save.uno") == 0);
}

//-----------------------------------------------------------------------------
bool compilePats()
{
  CompilePatterns("tc.una", "D96");

  char buf[1024];
  snprintf(buf, 1024, "$CUSTOMER_DIR/bin/upc -I tc.una %s", patfile);
  return (system(buf) == 0);
}

//-----------------------------------------------------------------------------
bool findSymbols()
{
  patSetup = static_cast<EVO_PatSetup *>(TR_FindSymbol("MPSA", EV_PAT_SETUP));
  if (!patSetup)
    std::cout << "Cannot find MPSA" << std::endl;
  return (patSetup != 0);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("tc.una", compilePats, findSymbols);
