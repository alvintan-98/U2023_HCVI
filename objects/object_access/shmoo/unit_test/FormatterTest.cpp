////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include <sys/stat.h>
#include <iostream>
#include <vector>
#include <string>
#include "unit_test/LtxSutMacros.h"
#include "RunTimeData.hxx"
#include "Axis.hxx"
#include "UTL_ShmooFormatter.h"
#include "UTL_UTest.h"

using namespace UTL;

namespace {
  const char     *path            = "./tmp/log";
  ShmooFormatter *stdoutFormatter = 0;
  ShmooFormatter *fileFormatter   = 0;

  ShmooData &setupShmooData(Shmoo &shmoo) {
    ShmooData &data = const_cast<ShmooData &>(shmoo.GetData());
    data.Setup(shmoo);
    return data;
  }
}

//-----------------------------------------------------------------------------
TEST(Scan1D)
{
  // build ShmooData for testing
  Shmoo      shmoo = Shmoo::Find("Shmoo1"); CHECK(shmoo.Valid());
  ShmooData &data  = setupShmooData(shmoo);
  int        maxX  = data.GetMaxAxisCoordinate(0); CHECK_EQUAL(15, maxX);
  for (int x = 0; x <= maxX; ++x) {
    data.SetAxisCoordinate(0, x);
    if      (x == maxX)              data.SetValue(0, TMResultM(TM_NOTEST));
    else if (x == maxX - 1)          data.SetValue(0, TMResultM(TM_PARAM_FAIL));
    else if (x > 4 && x < maxX - 3)  data.SetValue(0, TMResultM(TM_FAIL));
    else                             data.SetValue(0, TMResultM(TM_PASS));
  }

  // redirect std output to a file
  FILE *file = freopen("stdout.txt", "w", stderr);

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file

  // to test the default path
  ShmooFormatter::SetOutputPath("");   // clear
  fileFormatter->Execute(shmoo);       // output to file at the default path
  ShmooFormatter::SetOutputPath(path); // put back the path

  // compare two files ignoring the Time lines
  CHECK(system("diff -I Time tmp/log/*_Shmoo1_*.txt *_Shmoo1_*.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(Scan1DByPin)
{
  Shmoo shmoo = Shmoo::Find("Shmoo1"); CHECK(shmoo.Valid());
  shmoo.SetShmooByPin(true); // enable bypin
  ShmooData &data = setupShmooData(shmoo);

  // build per pin ShmooData
  int maxPinIdx = data.GetMaxPinIndex();
  int maxX      = data.GetMaxAxisCoordinate(0);
  for (int pin = -1; pin <= maxPinIdx; ++pin) {
    data.SetPinIndex(pin);
    int offset = (pin <= 0 ? 0 : pin);

    for (int x = 0; x <= maxX; ++x) {
      data.SetAxisCoordinate(0, x);
      if      (x == maxX)                       data.SetValue(0, TMResultM(TM_NOTEST));
      else if (x == maxX - 1)                   data.SetValue(0, TMResultM(TM_PARAM_FAIL));
      else if (x > 4 + offset && x < maxX - 3)  data.SetValue(0, TMResultM(TM_FAIL));
      else                                      data.SetValue(0, TMResultM(TM_PASS));
    }
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Scan2D)
{
  Shmoo shmoo = Shmoo::Find("Shmoo2"); CHECK(shmoo.Valid());
  ShmooData &data = setupShmooData(shmoo);

  // build 2D ShmooData
  int maxX = data.GetMaxAxisCoordinate(0);
  int maxY = data.GetMaxAxisCoordinate(1);
  for (int y = 0; y <= maxY; ++y) {
    data.SetAxisCoordinate(1, y);
    for (int x = 0; x <= maxX; ++x) {
      data.SetAxisCoordinate(0, x);
      if (x < 4 + y) data.SetValue(0, TMResultM(TM_FAIL));
      else           data.SetValue(0, TMResultM(TM_PASS));
    }
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Scan2DByPin)
{
  Shmoo shmoo = Shmoo::Find("Shmoo2"); CHECK(shmoo.Valid());
  shmoo.SetShmooByPin(true); // enable bypin
  ShmooData &data = setupShmooData(shmoo);

  // build 2D per pin ShmooData
  int maxPinIdx = data.GetMaxPinIndex();
  int maxX      = data.GetMaxAxisCoordinate(0);
  int maxY      = data.GetMaxAxisCoordinate(1);
  for (int pin = -1; pin <= maxPinIdx; ++pin) {
    data.SetPinIndex(pin);
    int offset = (pin <= 0 ? 0 : pin * 2);

    for (int y = 0; y <= maxY; ++y) {
      data.SetAxisCoordinate(1, y);
      for (int x = 0; x <= maxX; ++x) {
        data.SetAxisCoordinate(0, x);
        if (x < 4 + y + offset) data.SetValue(0, TMResultM(TM_FAIL));
        else                    data.SetValue(0, TMResultM(TM_PASS));
      }
    }
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Search1D)
{
  Shmoo shmoo = Shmoo::Find("Shmoo3"); CHECK(shmoo.Valid());
  ShmooData &data = setupShmooData(shmoo);

  // add 1D transition values
  data.AddTransition(SITE_1, 5);
  data.AddTransition(SITE_2, 5);

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Search1DByPin)
{
  Shmoo shmoo = Shmoo::Find("Shmoo3"); CHECK(shmoo.Valid());
  shmoo.SetShmooByPin(true); // enable bypin
  ShmooData &data = setupShmooData(shmoo);

  // add 1D per pin transition values
  int maxPinIdx = data.GetMaxPinIndex();
  int maxX      = data.GetMaxAxisCoordinate(0);
  for (int pin = -1; pin <= maxPinIdx; ++pin) {
    int offset = (pin < 2 ? 0 : 1);
    data.AddTransition(SITE_1, 5 + offset, 0, 0, pin);
    data.AddTransition(SITE_2, 5 + offset, 0, 0, pin);
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Search2D)
{
  ev_RunTime.UnRegisterTestBlock(); // to remove the block from the file names

  Shmoo shmoo = Shmoo::Find("Shmoo4"); CHECK(shmoo.Valid());
  ShmooData &data = setupShmooData(shmoo);

  // add 2D transition values
  int maxY = data.GetMaxAxisCoordinate(1);
  for (int y = 0; y <= maxY; ++y) {
    data.AddTransition(SITE_1, 4 + y, y);
    data.AddTransition(SITE_2, 4 + y, y);
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(Search2DByPin)
{
  Shmoo shmoo = Shmoo::Find("Shmoo4"); CHECK(shmoo.Valid());
  shmoo.SetShmooByPin(true); // enable bypin
  ShmooData &data = setupShmooData(shmoo);

  // add 2D per pin transition values
  int maxPinIdx = data.GetMaxPinIndex();
  int maxY      = data.GetMaxAxisCoordinate(1);
  for (int pin = -1; pin <= maxPinIdx; ++pin) {
    for (int y = 0; y <= maxY; ++y) {
      if (pin == 3 && y > 0) { // last pin is used to test no transition cases
        data.SetPinIndex(pin);
        data.SetAxisCoordinate(0, 1);
        data.SetAxisCoordinate(1, y);
        TM_RESULT res[] = { TM_PASS, TM_PASS, TM_FAIL, TM_PARAM_FAIL, TM_NOTEST };
        data.SetValue(0, TMResultM(res[y]));
      }
      else {
        data.AddTransition(SITE_1, 4 + y, y, 0, pin);
        data.AddTransition(SITE_2, 4 + y, y, 0, pin);
      }
    }
  }

  stdoutFormatter->Execute(shmoo); // output to stdout
  fileFormatter->Execute(shmoo);   // output to file
}

//-----------------------------------------------------------------------------
TEST(OutputFiles)
{
  fclose(stderr); // close redirection

  // compare the std output ignoring the Time lines
  CHECK(system("diff -I Time formatter.gold stdout.txt") == 0);

  // get the file output list
  CHECK(system("/bin/ls tmp/log | sort > logfiles") == 0);
  std::ifstream file("logfiles");
  std::vector<std::string> files;
  while (file.good()) {
    char buf[1024];
    file.getline(buf, 1024);
    if (buf[0] != 0)
      files.push_back(buf);
  }
  file.close();

  // check file names
  int len = strlen("TestGroup1_Block0_Shmoo1_20140805163527320.txt");
  CHECK_EQUAL(8,   files.size());
  CHECK_EQUAL(len, strlen(files[0].c_str()));
  CHECK_EQUAL(0,   files[0].find("TestGroup1_Block0_Shmoo1_"));
  CHECK_EQUAL(0,   files[1].find("TestGroup1_Block0_Shmoo1_"));
  CHECK_EQUAL(0,   files[2].find("TestGroup1_Block0_Shmoo2_"));
  CHECK_EQUAL(0,   files[3].find("TestGroup1_Block0_Shmoo2_"));
  CHECK_EQUAL(0,   files[4].find("TestGroup1_Block0_Shmoo3_"));
  CHECK_EQUAL(0,   files[5].find("TestGroup1_Block0_Shmoo3_"));
  CHECK_EQUAL(0,   files[6].find("TestGroup1_Shmoo4_"));
  CHECK_EQUAL(0,   files[7].find("TestGroup1_Shmoo4_"));

  // merge all file contents to a file
  ostringstream strm;
  strm << "cat ";
  for (int idx = 0; idx < 8; ++idx)
    strm << "tmp/log/" << files[idx] << " ";
  strm << "> file.txt";
  CHECK(system(strm.str().c_str()) == 0);

  // compare the merged file ignoring the Time lines
  CHECK(system("diff -I Time formatter.gold file.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(Misc)
{
  RunTime.SetActiveSites(SITE_2); // reduce # sites
  FILE *file = freopen("formattermisc.txt", "w", stderr); // redirect output to a file

  { // long param names
    Shmoo      shmoo = Shmoo::Find("ShmooLong1"); CHECK(shmoo.Valid());
    ShmooData &data  = setupShmooData(shmoo);
    int        maxY  = data.GetMaxAxisCoordinate(1);
    for (int y = 0; y <= maxY; ++y)
      data.AddTransition(SITE_2, 6, y);
    stdoutFormatter->Execute(shmoo); // output to stdout
  }

  { // long pin names & values(e.g. -500.000uA) and also MultiValues for present value
    Shmoo      shmoo = Shmoo::Find("ShmooLong2"); CHECK(shmoo.Valid());
    ShmooData &data  = setupShmooData(shmoo);
    int        maxX  = data.GetMaxAxisCoordinate(0); CHECK_EQUAL(10, maxX);
    for (int x = 0; x <= maxX; ++x) {
      data.SetAxisCoordinate(0, x);
      data.SetValue(0, (x < 6 ? TMResultM(TM_PASS) : TMResultM(TM_FAIL)));
    }
    stdoutFormatter->Execute(shmoo); // output to stdout
  }

  { // numSteps 11 ~ 20 and also invalid pin name
    Shmoo shmoo = Shmoo::Find("ShmooLong3"); CHECK(shmoo.Valid());
    Axis  axis  = shmoo.GetAxis(0);          CHECK(axis.Valid());
    for (int steps = 11; steps <= 20; ++steps) {
      char buf[32];
      sprintf(buf, "<< NumSteps %d >>", steps);
      axis.SetTitle(buf);
      axis.SetNumberOfSteps(steps);

      ShmooData &data = setupShmooData(shmoo);
      int        maxX = data.GetMaxAxisCoordinate(0);
      for (int x = 0; x <= maxX; ++x) {
        data.SetAxisCoordinate(0, x);
        data.SetValue(0, (x < steps / 2 ? TMResultM(TM_PASS) : TMResultM(TM_FAIL)));
      }
      stdoutFormatter->Execute(shmoo); // output to stdout
    }
  }

  fclose(stderr); // close redirection

  // compare to the gold file ignoring the Time lines
  CHECK(system("diff -I Time formattermisc.gold formattermisc.txt") == 0);
}

//-----------------------------------------------------------------------------
TEST(Negative)
{
  fileFormatter->Execute(UTL_VOID);   // invalid shmoo

  Shmoo shmoo = Shmoo::Find("Shmoo5");
  stdoutFormatter->Execute(shmoo);    // has no axes

  shmoo.SetAxis(0, Axis::Find("Axis1"));
  stdoutFormatter->Execute(shmoo);    // no result data

  shmoo.SetAxis(1, Axis::Find("Axis2"));
  shmoo.SetAxis(2, Axis::Find("Axis3"));
  stdoutFormatter->Execute(shmoo);    // has more than 2 axes

  // axis is invalid

  shmoo = Shmoo::Find("Shmoo6");
  setupShmooData(shmoo);
  stdoutFormatter->Execute(shmoo);    // stop value not valid

  EVO_Axis     *axis = static_cast<EVO_Axis *>(TR_FindSymbol("Axis3", EV_AXIS)); CHECK(axis);
  EVO_Variance *var  = axis->GetVariance(0); CHECK(var);

  var->ChangeStart(0);
  stdoutFormatter->Execute(shmoo);    // start value not valid

  axis->DeleteVariance(0);
  stdoutFormatter->Execute(shmoo);    // no variance defined

  axis->ChangeNumberOfSteps(0);
  stdoutFormatter->Execute(shmoo);    // NumSteps is zero

  // failed to create output path
  shmoo = Shmoo::Find("Shmoo1");
  ShmooFormatter::SetOutputPath("formatter.gold");
  fileFormatter->Execute(shmoo);

  // failed to open file
  chmod("tmp", 0444); // make read only
  ShmooFormatter::SetOutputPath("tmp");
  fileFormatter->Execute(shmoo);
  chmod("tmp", 0777);

  // to prevent valgrind memory leakage
  BaseSymbol *objects[20];
  int num = EV_GetObjectPtrList(objects, 20, EV_SHMOO);
  for (int idx = 0; idx < num; ++idx)
    objects[idx]->Destruct();
}

//-----------------------------------------------------------------------------
bool prepare()
{
  // remove previous directory & file
  system("/bin/rm -rf tmp");
  system("/bin/rm -f *_Shmoo1_*.txt");

  // register flow node for file names
  EVO_FlowNode *node = static_cast<EVO_FlowNode *>(TR_FindDisplaySymbol("TestGroup1", EV_UTEST));
  ev_RunTime.RegisterFlowNode(node);
  
  // register the first block for file names
  UTL_UTest *utest = (node ? node->GetTestGroupExecObj() : 0);
  UUT_Block *block = (utest ? utest->GetBlock(0) : 0);
  ev_RunTime.RegisterTestBlock(block);

  // set shmoo file output path
  ShmooFormatter::SetOutputPath(path);

  // get formatters
  stdoutFormatter = ShmooFormatterManager::GetFormatter("ASCII_STDOUT");
  fileFormatter   = ShmooFormatterManager::GetFormatter("ASCII_FILE");

  return (node && block && stdoutFormatter && fileFormatter &&
          strcmp(path, ShmooFormatter::GetOutputPath()) == 0);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_POST_SETUP("formatter.uno", prepare)
