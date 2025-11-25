/***************************************************************************
 *  Description: Unit test for the MP1DiagPatternLoader class
 *  Created: dlam, 03/8/2013
 *
 ***************************************************************************/

#include "unit_test/LtxSutMacros.h"
//#include "boost/lexical_cast.hpp"
#include "support_lib/mp_digital/diag/patternLoader/MP1DiagPatternLoader.h"
//#include "cosmlib/bitmask/BitMask.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "vector"

using namespace LTXC;

namespace {
//  int slot(3);
//  int channel(1);
//  int port(2);

  bool isDebug() {
    static bool debug = !!::getenv("MP1_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }
}

//TODO add neg test

TEST(MP1DiagPatternParserTest)
{
  DumpDebug0("MP1DiagPatternParserTest");
}

TEST(MP1DiagPatternLoaderWithoutIOSetTest)
{
  DumpDebug0("MP1DiagPatternLoaderWithoutIOSetTest");

  DumpDebug1("instance");
  MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrc("Slot3");
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  DumpDebug1("load");
  loader->load("mp1testSlot3.pat", hwc, true);

  DumpDebug1("setPeriod");
  loader->setPeriod(hwc, 1.875e-9, 2);
  loader->setPeriod(hwc, 1.0e-9);

  DumpDebug1("start");
  loader->start("", hwc, 1.0);
  loader->start("mySeq1", hwc, 1.0);
  loader->start("mySeq2", hwc, 1.0);
  loader->start("mySeqSdr", hwc, 1.0);

	// TODO:  add a test for pattern start with 'isSendTrigger'
#if 0
  loader->start("mySeqSdr", hwc, 1.0, false);
	loader->registerEventFolder();
	PhxStartResumeBurst(isKAP);
	loader->unregisterEventFolder();
#endif

	// TODO:  add a test for 'waitForPatternDone'
#if 0
  loader->start("mySeqSdr", hwc, 0.0);
	loader->waitForPatternDone(hwc, 1.0 /*timeout*/);
#endif

  DumpDebug1("setFlag"); // valid only when pattern is running
  loader->setFlag(hwc, 0);
  loader->setFlag(hwc, 1);
  loader->setFlag(hwc, 2);

  DumpDebug1("clearFlag"); // valid only when pattern is running
  loader->clearFlag(hwc, 0);
  loader->clearFlag(hwc, 1);
  loader->clearFlag(hwc, 2);

  DumpDebug1("abort");
  loader->abort(hwc);

  DumpDebug1("setKAP");
  loader->setKAP(hwc, "myKAP");

  DumpDebug1("start with KAP");
  loader->start("", hwc, 1.0);
  loader->start("mySeq1", hwc, 1.0);

  DumpDebug1("clearKAP");
  loader->clearKAP(hwc);
  loader->start("mySeq2", hwc, 1.0);

  DumpDebug1("abort");
  loader->abort(hwc);

  DumpDebug1("unload");
  loader->unload(hwc);
}

TEST(MP1DiagPatternParserExtrasTest)
{
  DumpDebug0("MP1DiagPatternParserExtrasTest");

  DumpDebug1("instance");
  MP1DiagPatternParser *parser(MP1DiagPatternParser::currentParser());

  DumpDebug1("isStoreVecDatum");
  CHECK_EQUAL(false, parser->isStoreVecDatum());
  DumpDebug1("setStoreVecDatum");
  parser->setStoreVecDatum(true);
  CHECK_EQUAL(true, parser->isStoreVecDatum());

  DumpDebug1("parse");
  parser->parse("mp1testSlot3.pat", true);
  std::cout << (*parser);
  parser->setStoreVecDatum(false);
  CHECK_EQUAL(false, parser->isStoreVecDatum());

  DumpDebug1("sequences.attributesFlags");
  MP1DiagPatPsr::Sequence const *const seq(parser->sequences.find("mySeq1"));
  CHECK_EQUAL((1 << MP1DiagPatPsr::Sequence::SRoffset) | (1 << MP1DiagPatPsr::Sequence::IFoffset) | (1 << MP1DiagPatPsr::Sequence::DCoffset) | (1 << MP1DiagPatPsr::Sequence::FCoffset), seq->getPlaylist(seq->mainPlaylistName).attributesFlags);

  DumpDebug1("patterns.vecdatums");
  MP1DiagPatPsr::Pattern::VecDatumList const &vecdatums(parser->patterns.find(84)->vecDatums);
  CHECK_EQUAL("00000000000000000000010L.L.H.L.HLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLH", vecdatums[8]);
  MP1DiagPatPsr::Pattern::VecDatumList const &vecdatums40(parser->patterns.find(0x18fc)->vecDatums);
  CHECK_EQUAL("1010011001LLHHLLLHLH1001010101H111110110", vecdatums40[1]);
}

TEST(MP1DiagPatternLoaderWithoutIOSetTest40Channels)
{
  DumpDebug0("MP1DiagPatternLoaderWithoutIOSetTest40Channels");

  MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrc("Slot3");
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  DumpDebug1("load");
  loader->load("mp1testSlot3.pat", hwc, true, true);
  MP1DiagPatternParser *parser(MP1DiagPatternParser::currentParser());
  std::cout << (*parser);

  DumpDebug1("start");
  loader->start("mySeq40", hwc, 1.0);
  loader->start("mySeq40Sdr", hwc, 1.0);

  DumpDebug1("abort");
  loader->abort(hwc);

  DumpDebug1("setKAP");
  loader->setKAP(hwc, "myKAP");

  DumpDebug1("start with KAP");
  loader->start("mySeq40", hwc, 1.0);

  DumpDebug1("clearKAP");
  loader->clearKAP(hwc);
  loader->start("mySeq40Sdr", hwc, 1.0);

  DumpDebug1("abort");
  loader->abort(hwc);

  DumpDebug1("unload");
  loader->unload(hwc);
}

TEST(MP1DiagPatternLoaderWithIOSetTest)
{
  DumpDebug0("MP1DiagPatternLoaderWithIOSetTest");

  DumpDebug1("instance");
  MP1DiagPatternLoader *loader(MP1DiagPatternLoader::instance());

  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Resource rsrc("Slot33");
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);

  DumpDebug1("load");
  loader->load("mp1testSlot33.pat", hwc, true);
  MP1DiagPatternParser *parser(MP1DiagPatternParser::currentParser());
  std::cout << (*parser);
  loader->start("mySeq1", hwc, 1.0);
  loader->unload(hwc);
}

SIMPLE_RUN_ALL();
