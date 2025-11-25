/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "support_lib/gx_digital/diag/pattern_loader/GX1DiagPatternLoader.h" // 1st include to assure can compile standalone.
#include "core/testerbus/eventbus/EventFolder.h"
#include "cosmos/cap/worker/server/CapServer.h"
#include "cosmos/cosmlib/exception/BaseAbort.h"
#include "unit_test_plus_plus/Test.h"
#include "unit_test_plus_plus/TestList.h"
#include "unit_test_plus_plus/TestSuite.h"
#include "unit_test_plus_plus/TestMacros.h"
#include "unit_test_plus_plus/CheckMacros.h"
#include "unit_test/UTL_UnitTestSutMacros.h"
#include <vector>
#include <string>
#include "cosmlib/string_util/EnvAccess.h"
//#include "support_lib/gx_digital/diag/pattern_parser/GX1DiagPatternParser.h"
//#include "support_lib/gx_digital/diag/pattern_parser/GX1DiagPatternRec.h"

using namespace LTXC;
using namespace GX1DiagPatPsr;
using GX1DiagPatPsr::GX1DiagPatLoader;

namespace {
	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------


  const std::string _expPatternNames[4] = {"sample_kap","sample_pat1","sample_pat2","sample_pat5"};
  const std::string _expSequenceNames[2] = {"SEQ1","SEQ2"};
  int _expVecData[] = {
    0x8040201,static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,0x8040201,static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff), 0x101,0x200028,0x101,0x2100100,0x101,0x700020,0x101,0x800010,0x101,0x4700080,0x101,0x8900004,
    0x101,0xa00000,0x101,0xb00000, 0x0,0x0,0x8040201,static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,0x8040201,static_cast<int>(0x80402010),
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff), 0x101,0xc004d2,0x101,0xd004d2,0x101,0x6d004d2,0x101,0x7100000,0x101,0xb200000,0x101,0x5400000,
    0x101,0x150b456,0x101,static_cast<int>(0x80000000), 0x0,0x0,0x0,0x0,0x8040201,static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,0x8040201,
    static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff),0x400101,0x0,0x10101,0x0,0x4000101,0x0,0x8000101,0x0,0x10000101,0x0,0x101,0x0,0x101,0x0,0x20101,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x8040201,static_cast<int>(0x80402010),0x0,0x0,0x0,0x0,0x0,0x0,0x8040201,static_cast<int>(0x80402010),
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,
    0x0,0x0,0x0,0x0,0x0,0x0,0x0,0x0,static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),static_cast<int>(0xffffffff),
    static_cast<int>(0xffffffff), 0x20101,0x0,0x101,0x0,0xc00101,0x0,0x800101,0x0,0x101,0x0,0x101,0x0,0x101,0x0,0x101,0x500000};

  int _expTimingData[] = {
    0xcd, 0x133, 0x133, 0x133, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000,
    0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000, 0x40000000};
  //  const Cosmos::ArrayOfString expPatternNames(_expPatternNames, 4, false);
  Cosmos::ArrayOfInt expVecData(_expVecData,sizeof(_expVecData)/sizeof(int),false);
  Cosmos::ArrayOfInt expTimingData(_expTimingData,sizeof(_expTimingData)/sizeof(int),false);
  bool PresetupCap()
  {
    Cosmos::CapServer::Startup();
    std::cout << "Cap server waiting, port = " << Cosmos::CapServer::getListenPort() << "..." << std::endl;
    return true;
  }
}


TEST(LOAD) {
	  std::string srvStr(Cosmos::EnvAccess::getStr("STG_DPL_SRV", "0"));
	  if (srvStr == "1") {
	    Cosmos::BaseException::defineProductName("UNISON");
	    Cosmos::BaseAbort::SetActive();
	    try {
	      Cosmos::CapServer::waitForAbort();
	    }
	    catch (...) {
	      exit(0);
	    }
	  }
	  Core::HWContext hwc;
	  Core::Resource rsrc("GX1");
	  Core::HWContext::ResourcePusher push(hwc, rsrc);
	  Cosmos::EnvAccess::putStr("1","STG_DPL_DBG"); // Exercise print methods in pattern parser
	  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());
	  CHECK(loader != 0);
	  loader -> load("gx1testapi.xml", hwc);

	  loader -> start("SEQ1", hwc, 2.0);
	  try {
	    loader -> start("SEQ3", hwc, 2.0);
	    CHECK(false); // Negative test, should throw exception, Fail if we get here
	  }
	  catch (...) {
	    std::cout << "Caught exception trying to start sequence SEQ3." << std::endl;
	  }
	  loader -> setFlag(GX1DiagPatternLoader::PF_CPU, hwc);
	  loader -> clearFlag(GX1DiagPatternLoader::PF_CPU, hwc);
}

TEST(CapTest) {
	Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea("localonly.hw.GX1DiagPattern.Parser"));
	CHECK(cap != NULL);
	Cosmos::ArrayOfString patternNames;
	cap->getSarray("Pattern.Name",patternNames,0,0);  // Get all known pattern names
	int numPatterns(patternNames.size());
	std::cout << "Number of patterns = " << numPatterns << std::endl;
	CHECK(numPatterns == sizeof(_expPatternNames)/sizeof(std::string));
	for (int i(0);i < numPatterns;i++)
	  CHECK(patternNames[i] == _expPatternNames[i]);
	std::string patName;
	cap -> getS("Pattern.Name", patName);
	CHECK(patName == "sample_pat1");
	try {
	  cap -> setS("Pattern.Name", "sample_pat6");
	  CHECK(false);
	}
	catch(...) {
	  CHECK(true);
	}
	cap -> setS("Pattern.Name", "sample_pat2");
	cap -> getS("Pattern.Name", patName);
	CHECK(patName == "sample_pat2");
	Cosmos::ArrayOfInt patVecs;
	int numVecs, patVecSize, patLoadAddr;
	cap -> getI("Pattern.LoadAddr", patLoadAddr);
	cap -> getI("Pattern.Vectors", numVecs);
	cap -> getIarray("Pattern.Vectors",patVecs,0,0);
	patVecSize = patVecs.size();
	CHECK(numVecs == expVecData.size()/sizeof(long long));
	CHECK(patVecSize == expVecData.size());
	for (int j(0);j < patVecSize;j++) {
	  CHECK(patVecs[j] == expVecData[j]);
	  if (patVecs[j] != expVecData[j])
	    std::cout << "Vector data mismatch at index " << j << std::hex << ", actual value = " << patVecs[j] << ", expected value = " << expVecData[j] << std::dec << std::endl;
	}
	Cosmos::ArrayOfString patLabels;
	Cosmos::ArrayOfInt patAddresses;
	cap -> getSarray("Pattern.Labels",patLabels,0,0);
	cap -> getIarray("Pattern.Addresses",patAddresses,0,0);
	for (int j(0);j < patLabels.size();j++)
	  std::cout << patLabels[j] << "=" << patAddresses[j] << std::endl;
}

TEST(CapParse) {
  Cosmos::EnvAccess::putStr("0","STG_DPL_DBG"); // Stop print methods in pattern parser
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea("localonly.hw.GX1DiagPattern.Parser"));
  std::string helpStr;
  CHECK(cap != NULL);
  helpStr = cap -> help("");
  cap -> help("File");
  cap -> help("Pattern");
  cap -> help("Timing");
  cap -> setS("File.Name","gx1testslot3.xml");
  std::string fileName;
  cap -> getS("File.Name",fileName);
  CHECK(fileName == "gx1testslot3.xml");
  cap -> invoke("File.Parse");
  Cosmos::ArrayOfString patLabels;
  Cosmos::ArrayOfInt patAddresses;
  cap -> getSarray("Pattern.Labels",patLabels,0,0);
  cap -> getIarray("Pattern.Addresses",patAddresses,0,0);
  CHECK(patLabels.size() == patAddresses.size());
  patLabels.clear();
  patAddresses.clear();
  cap -> setS("File.Name","gx1testapi.xml");
  cap -> invoke("File.Parse");
  cap -> getIarray("Pattern.Addresses",patAddresses,0,0);
  cap -> getSarray("Pattern.Labels",patLabels,0,0);
  CHECK(patLabels.size() == patAddresses.size());
  cap -> setS("File.Name","gx1testslot3.xml");
  cap -> invoke("File.Parse");
  int num;
  cap -> getI("Pattern.Vectors", num);
  cap -> setS("File.Name","gx1testapi.xml");
  cap -> invoke("File.Parse");
  cap -> setS("Pattern.Name", "sample_pat2");
  cap -> getI("Pattern.Vectors", num);
  Cosmos::ArrayOfInt patVecs;
  cap -> getIarray("Pattern.Vectors",patVecs,0,0);
  CHECK(patVecs.size() == num * sizeof(long long));
  Cosmos::ArrayOfString sequenceNames;
  cap->getSarray("Pattern.SeqName",sequenceNames,0,0);  // Get all known pattern names
  int numSequences(sequenceNames.size());
  std::cout << "Number of sequences = " << numSequences << std::endl;
  CHECK(numSequences == sizeof(_expSequenceNames)/sizeof(std::string));
  for (int i(0);i < numSequences;i++)
	  CHECK(sequenceNames[i] == _expSequenceNames[i]);
  std::string seqName;
  cap -> getS("Pattern.SeqName", seqName);
  CHECK(seqName == "");
  cap -> setS("Pattern.SeqName", _expSequenceNames[0]);
  cap -> setS("Pattern.SeqName", _expSequenceNames[0]);
  cap -> getS("Pattern.SeqName", seqName);
  CHECK(seqName == _expSequenceNames[0]);
  std::string seqStart;
  std::string seqEnd;
  cap -> getS("Pattern.SeqStart", seqStart);
  cap -> getS("Pattern.SeqEnd", seqEnd);
  std::cout << "Sequence start = " << seqStart << ", end = " << seqEnd << std::endl;
  CHECK(seqStart == "pat_begin1");
  CHECK(seqEnd == "pat_end1");
  try {
    cap -> setS("Pattern.SeqName", "SEQ3");
    CHECK(false);
  }
  catch(...) {
    CHECK(true);
  }
  int chan;
  Cosmos::ArrayOfInt timingImage;
  cap -> getIarray("Timing.Array", timingImage, 0, 0);
  std::cout << std::hex;
  for (int j(0);j < timingImage.size();j++) {
    CHECK(timingImage[j] == expTimingData[j]);
    if (timingImage[j] != expTimingData[j])
      std::cout << "Timing data mismatch at index " << j << std::hex << ", actual value = " << timingImage[j] << ", expected value = " << expTimingData[j] << std::dec << std::endl;
  }
  cap -> getI("Timing.Channel", chan);
  CHECK(chan == 0);
  cap -> setI("Timing.Channel", 31);
  cap -> getI("Timing.Channel", chan);
  CHECK(chan == 31);
  int mrkr;
  cap -> getI("Timing.Marker", mrkr);
  CHECK(mrkr == 0);
  cap -> setI("Timing.Marker", 15);
  cap -> getI("Timing.Marker", mrkr);
  CHECK(mrkr == 15);
  cap -> invoke("File.Abort");
}

#if 0
// Test disabled because it is failing in latest U5.1.DEV.  See task notes for
// SPR156828.  CAP clients cannot use the UTLDigitalDefault event folder.
TEST(CapLoad)
{
  //  Cosmos::CapServer::Startup();
  Cosmos::CapArea::Pointer cap(Cosmos::CapArea::rootArea("localonly.hw.GX1DiagPattern.Loader")); // Check pattern loader CAP
  std::string helpStr;
  CHECK(cap != NULL);
  helpStr = cap -> help("");
  cap -> setS("File","gx1testapi.xml");
  std::string fileName;
  cap -> getS("File",fileName);
  CHECK(fileName == "gx1testapi.xml");
  cap -> invoke("Load");
  cap -> setS("Resource", "Slot11");
  std::string rsrcName;
  cap -> getS("Resource", rsrcName);
  CHECK(rsrcName == "Slot11");
  cap -> invoke("Load");
  cap -> invoke("Start");
  cap -> setS("Sequence", "SEQ1");
  std::string seqName;
  cap -> getS("Sequence", seqName);
  CHECK(seqName == "SEQ1");
  cap -> invoke("Start");
  cap -> setI("Set",0x10);
  cap -> setI("Clear",0x10);
  cap -> invoke("Resume");
  cap -> invoke("Wait");
  cap -> invoke("Stop");
  cap -> invoke("Unload");
  cap -> setS("File","gx1testapinofmt.xml");
  cap -> invoke("Load");
  double timeOut;
  cap -> getD("Timeout", timeOut);
  CHECK(timeOut == 0.5);
  cap -> setD("Timeout", 1.0);
  cap -> getD("Timeout", timeOut);
  CHECK(timeOut == 1.0);
  cap -> invoke("Unload");
  cap -> setS("Resource","");
  cap -> invoke("Unload");
  cap -> setS("File","");
  cap -> invoke("Load");
  cap -> setS("Resource", "Slot11");
  cap -> setS("Sequence", "SEQ1");
  try {
    cap -> invoke("Start");
    CHECK(false);
  }
  catch (...) {
    CHECK(true);
  }
}
#endif
#if 0
// Future replacement for the CapLoad test.  Uses the C++ direct API for diag
// pattern loader, and attempts to test the same things.
TEST(DirectLoad)
{
  Core::HWContext hwc;
  Core::Resource rsrc("GX1");
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  GX1DiagPatternLoader *loader(GX1DiagPatternLoader::instance());
  std::string helpStr;
  CHECK(loader != NULL);

  std::string fileName("gx1testapi.xml");
  std::string resource("Slot11");
  loader->load(fileName, resource);
  loader->start("SEQ1", resource);
  loader->setFlag(0x10, resource);
  loader->clearFlag(0x10, resource);
  loader->resume(resource);
  loader->waitDone(resource, 0.0 /*timeout*/);
  loader->stop(resource);
  loader->unloadPatterns(resource);

  fileName = "gx1testapinofmt.xml";
  loader->load(fileName, resource);
  double timeOut = 1.0;
  loader->unloadPatterns(resource);
  resource = "";
  loader->unloadPatterns(resource);
  fileName = "";
  try {
    loader->load(fileName, resource);
    CHECK(false); // Negative test, should throw exception, Fail if we get here
  }
  catch (...) {
    CHECK(true);
  }
  resource = "Slot11";
  try {
    loader->start("SEQ1", resource);
    std::cout << "ran sequence SEQ1" << std::endl;
    CHECK(false); // Negative test, should throw exception, Fail if we get here
  }
  catch (...) {
    std::cout << "caught exception" << std::endl;
    CHECK(true);
  }
}
#endif


SIMPLE_RUN_ALL_WITH_PRE_SETUP(PresetupCap);
//-----------------------------------------------------------------------------
