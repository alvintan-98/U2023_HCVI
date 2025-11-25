/*************************************************************************\
* (c) Copyright 2012-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// MP1 Diagnostic Pattern Loader

#include "MP1DiagPatternLoader.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "support_lib/mp_digital/diag/patternLoader/MP1SetPeriod.h"
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/eventbus/EventFolder.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "support_lib/phx_digital/phx_global_digital.h"

#include <iomanip>

//#define MP1_DEBUG
//#define SHOW_SET_PERIOD_TIME 1


using namespace LTXC;
using namespace LTXC::MP1DiagPatPsr;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
  int const SEQ_STAT_FLG_VAL_TCI = 0x04;
  enum {FLAG1 = 0, FLAG2, FLAG3, FLAGMAX};
  int const SEQ_STAT_FLG_VAL_VAL[] = {0x20, 0x40, 0x80};
  //Cosmos::PooledString psTStart("TestStart");
  Cosmos::PooledString psTResm("TestResume");
  bool isKAP(false), isKAPNext(false);
	// TODO:  Change this to 2 seconds, to match the timeout used in
	// MP_PatSeqHwAccess.
  int const usPatRunEnTimeout(1000000); // 1s
	double const T0_OFFSET_LSB = 1.220703125e-12;
}

MP1DiagPatternLoader *MP1DiagPatternLoader::instance()
{
  static MP1DiagPatternLoader *instance = new MP1DiagPatternLoader;

  return instance;
}

MP1DiagPatternLoader::MP1DiagPatternLoader() :
  eventFolder(0)
{
}

MP1DiagPatternLoader::~MP1DiagPatternLoader()
{
  PhxEventFolderMgr *eventFolderMgr = PhxEventFolderMgr::Instance();
  eventFolderMgr->ClearDiagEvtFolderStacks();
  eventFolder = 0;
}

// Parse the diag pattern file and load its setup to hw for the specified MP1 boards.
// It delegates the parsing to MP1DiagPatternParser.
void MP1DiagPatternLoader::load(char const *filename, Core::HWContext &hwc,
  bool clear, bool isParallel40)
{
  // parse
  parser.parse(filename, clear, isParallel40);
	
  if (!clear) {
    // Insert the special Pipe Alignment IOset (# 511) into the map.
    static IOSet pipeAlignIoSet;
    parser.iosCurrent->insert(&pipeAlignIoSet, IOS::PipeAlignIndex, 0);
    if (pipeAlignIoSet.data[IOSet::ChannelMask15_00[iof]] == 0) {
      // Insert the pipe align Ioset into the map only once.
      pipeAlignIoSet.data[IOSet::ChannelMask15_00[iof]] = 0x00003FFF;
      pipeAlignIoSet.data[IOSet::ChannelMask47_16[iof]] = 0x00000000;
      pipeAlignIoSet.data[IOSet::ChannelMask71_48[iof]] = 0x00000000;
    }
  }

  Timing const *timing(0);
  if (clear) {
    // If this is an "overlay" pattern, do not load timing again.
    for (TimingList::const_iterator str(parser.timings.begin()), sEnd(parser.timings.end()); !timing && str != sEnd; ++str)
      if ((*str)->name.empty())
        timing = *str;
    if (timing) {  // active timing block is unamed timing block
      // User timing values must be applied before running pipe alignment.
      Core::Register &reg(hwc.getRegister());
      Core::Resource allClocksRsrcs("MP1_CLOCK");
      for (Core::SlotRsrcIter sItr(hwc.getResource()); !sItr.atEnd(); ++sItr) {
        for (PortRsrcIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
          int idx(rItr.getInstrRelativeId());
          double dval(timing->rx[idx]);
          if (dval >= 0.0) {
            // Okay to apply this to all pins; only those pins configured to
            // receive will use this timing.
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            reg.setResource(hwc.getResource());
            reg.write(RX_T0_OFFSET_PE, RX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(dval / T0_OFFSET_LSB + 0.5)) << RX_T0_OFFSET_PE_VAL_OFFSET));
          }
          dval = timing->tx[idx];
          if (dval >= 0.0) {
            Core::Resource dataRsrcs(*rItr);
            dataRsrcs -= allClocksRsrcs;
            Core::HWContext::ResourcePusher pushit(hwc, dataRsrcs);
            reg.setResource(hwc.getResource());
            reg.write(TX_T0_OFFSET_PE, TX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(dval / T0_OFFSET_LSB + 0.5)) << TX_T0_OFFSET_PE_VAL_OFFSET));
          }
          dval = timing->atx[idx];
          if (dval >= 0.0) {
            Core::Resource clockRsrcs(*rItr);
            clockRsrcs &= allClocksRsrcs;
            Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
            reg.setResource(hwc.getResource());
            reg.write(TX_T0_OFFSET_PE, TX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(dval / T0_OFFSET_LSB + 0.5)) << TX_T0_OFFSET_PE_VAL_OFFSET));
          }
        }  // for rItr
      }  // for sItr
        setPeriod(hwc, timing->period, timing->repDecRate);
    }  // if timing
	}
#ifdef MP1_DEBUG
  std::cout << parser << std::endl;
#endif

  // write to hw
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);

    for (SequenceMap::const_iterator str(parser.sequences.begin()), sEnd(parser.sequences.end()); str != sEnd; ++str) {
      Sequence const *const seq(str->second);

      // Main Parallel Segment order tables
      Playlist const &mainPlaylist(seq->getPlaylist(seq->mainPlaylistName));
      Cosmos::ArrayOfInt data;
      mainPlaylist.getIArray(data);

      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              reg.setResource(hwc.getResource());
              reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (mainPlaylist.loadAddress << TXR_DIR_ADR_ADDR_OFFSET));
              reg.dmaWrite(TXR_DIR_DAT, data);
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }


      // Scan Segment order tables
      if (!seq->scanPlaylistName.empty()) {
        Playlist const &scanPlaylist(seq->getPlaylist(seq->scanPlaylistName));
        Cosmos::ArrayOfInt data;
        scanPlaylist.getIArray(data);

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setResource(hwc.getResource());
                reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (scanPlaylist.loadAddress << TXR_DIR_ADR_ADDR_OFFSET));
                reg.dmaWrite(TXR_DIR_DAT, data);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt& err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
      }
    }

    Cosmos::ArrayOfInt data;
    parser.iosCurrent->getIArray(data);
    
    // loop to recover from dma interrupt
    long long TryLimit = 3;
    for (int tryCount(TryLimit); tryCount > 0; ) {
        try {
            reg.setResource(hwc.getResource());
            reg.write(IOS_MAP_P, IOS_MAP_P_INC_WE | (IOS_MAP_P_INC_RESET << IOS_MAP_P_INC_OFFSET) |
                      IOS_MAP_P_PTR_WE);// | (IOS_MAP_P_PTR & (0 << IOS_MAP_P_PTR_OFFSET)));
            reg.dmaWrite(IOS_MAP_DAT0, data);
            tryCount = 0; // Good dma, terminate try loop.
        }
        catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
        }
        Cosmos::BaseException::clearException();
    }


    for (PatternMap::const_iterator str(parser.patterns.begin()), sEnd(parser.patterns.end()); str != sEnd; ++str) {
      Pattern const *const pat(str->second);
      Cosmos::ArrayOfInt data;
      pat->getIArray(data);

      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              reg.setResource(hwc.getResource());
              reg.write(TXR_DIR_ADR, TXR_DIR_ADR_ADDR & (pat->loadAddress << TXR_DIR_ADR_ADDR_OFFSET));
              reg.dmaWrite(TXR_DIR_DAT, data);
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }
    }


    // JMP per load, not per burst because in a burst, can't know how many of the opcode are used
    for (MP1DiagPatternParser::LabelAddressMap::const_iterator ltr(parser.labels.begin()), lEnd(parser.labels.end()); ltr != lEnd; ++ltr) {
      MP1DiagPatternParser::LabelAddress const &label(ltr->second);
      int const jmpCacheIdx(label.getJmpCacheIndex());
      if (jmpCacheIdx != MP1DiagPatternParser::LabelAddress::JmpCacheIndexDef) {
        reg.write(SEQ_GOTO_PTR_P, SEQ_GOTO_PTR_P_CNUM & (jmpCacheIdx << SEQ_GOTO_PTR_P_CNUM_OFFSET));
        reg.write(SEQ_GOTO_PTR, SEQ_GOTO_PTR_EN | (SEQ_GOTO_PTR_ADR & (label.address << SEQ_GOTO_PTR_ADR_OFFSET)));
      }
    }

    // RPTi and SCANi per load, not per burst because in a burst, can't know how many of the opcode are used
    if (!parser.indirectCounts.empty()) {
      Cosmos::ArrayOfInt countData(&parser.indirectCounts.front(), parser.indirectCounts.size(), false);
      //parser.getIndirectCountIArray(countData);

      // loop to recover from dma interrupt
      long long TryLimit = 3;
      for (int tryCount(TryLimit); tryCount > 0; ) {
          try {
              reg.setResource(hwc.getResource());
              reg.write(RPTI_MEM_P, 0);
              reg.dmaWrite(RPTI_MEM, countData);
              tryCount = 0; // Good dma, terminate try loop.
          }
          catch (LTXC::Cosmos::DmaInterrupt& err) {
              if (--tryCount <= 0) {
                  err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                  throw err;
              }
          }
          Cosmos::BaseException::clearException();
      }
    }
  }
  isKAP = isKAPNext = false;
}

void MP1DiagPatternLoader::unload(Core::HWContext &hwc)
{
  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());

    for (SequenceMap::const_iterator str(parser.sequences.begin()), sEnd(parser.sequences.end()); str != sEnd; ++str) {
      Sequence const *const seq(str->second);

      reg.write(VGEN_CSR, VGEN_CSR_CLR_PAT); // clear all pattern pointers to init values
      // at this time SEG_ORDER_PTR points to address 0
      // write parallel end: ok to modify mem at unload, not between load and unload.
      reg.write(TXR_DIR_ADR, 0x0);
      reg.write(TXR_DIR_DAT, 0x0);
      reg.write(TXR_DIR_DAT, Segment::TypePAR << Segment::Type[off]);
      reg.write(TXR_DIR_DAT, 0x0);
      reg.write(TXR_DIR_DAT, Segment::LastEND << Segment::Last[off]);
    }
  }
  // do not delete parsed patterns as it may still be used by other still loaded resources
  isKAP = isKAPNext = false;

  PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
  eventFolder = 0;
}

// A debug utility.  Display the resume counter, i.e. how many resume events
// have been received by MPAT.
void getResumeCounter(Core::HWContext &hwc)
{
  Core::Resource const &rsrcs(hwc.getResource());
  if (rsrcs.empty())
    return;

  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(rsrcs); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    unsigned data = (reg.read(RESUME_CSR) & RESUME_CSR_RESCTR) >> RESUME_CSR_RESCTR_OFFSET;
    std::cout << "RESUME counter for slot " << rtr.getSlotId() <<
      " = " << data << std::endl;
  }
}

// Args:
//   seqName    - name of sequence block to be executed.
//   hwc        - testerBus hardware context
//   timeout    - timeout for a single pattern execution (not a pattern burst)
//   isSendTrigger - flag that can be used to suppress pattern start/resume
//                   trigger event.  In this case, it is the caller's
//                   responsibility to register the event folder, generate the
//                   trigger, and unregister the event folder.
void MP1DiagPatternLoader::start(char const *seqName, Core::HWContext &hwc, double timeout, bool isSendTrigger)
{
  Sequence const *seq(parser.sequences.find(seqName));
  if (!seq)
    COSMOS_THROW(Cosmos::ValueSyntax, "MP1 Sequencer Sequence name not found.", std::string("Cannot find Sequence ") + seqName);

  Core::Resource const &rsrcs(hwc.getResource());
  if (rsrcs.empty())
    return;


  // Check for a slip (change) in the MPAT I/O phasers.  This is a logical
  // place to check, because timing may be changed (by the software) between
  // SetPeriod and pattern start.
  // The call to check4UiSlip can be done once, after any number of timing changes.
  MP1SetPeriod *mp1per = MP1SetPeriod::instance();
  mp1per->check4UiSlip(hwc);

  bool const isSim(Core::TesterBusIf().isSimMode());
  typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;
  HwStatusItems patRunens, patKaps;

  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(rsrcs); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    unsigned int xhs_rc1 = reg.read(XPAT_STATUS); // dummy read for a workaround for SPR174725
    Cosmos::MicroSecDelay::wait(5);// Workaround for  SPR174725
    unsigned hs_rc = reg.read(MPAT_CSR) & MPAT_CSR_HS_RC;
    if (hs_rc) {
      COSMOS_THROW(Cosmos::RuntimeError,
        "MP1 running in 4-port mode; not compatible with diag pattern loader.", "");
    }

    //setup resource registers first followed by per board registers to minimize resource switching
    Cosmos::BitMask channelsSdrPin(seq->channelsSdrPin);
    if (channelsSdrPin.any()) {
      // SDR pins: create SDR pins resource per sequencer: extend to all passed in slots
      channelsSdrPin.shift(hwc.getResource().getInstrInfo().getBaseRsrc());
      Core::ResourceManager::Reference().createResourceGroup("ALL_SDR_PINS", channelsSdrPin);
    }
    else
      Core::ResourceManager::Reference().createResourceGroup("ALL_SDR_PINS", Cosmos::BitMask::emptyMask());

    Core::Resource const rsrcSdrAll("ALL_SDR_PINS");
    Core::Resource rsrcSlot(rtr->getFirstResourceItem().getRegisterBus().getRsrcId()); // all resources of current slot
    Core::Resource rsrcSdr(rsrcSlot), rsrcDdr(rsrcSlot);
    rsrcSdr &= rsrcSdrAll;
    rsrcDdr -= rsrcSdr;
#ifdef MP1_DEBUG
    std::cout<<"seqChannelsSdrPin="<<seq->channelsSdrPin<<", channelsSdrPin="<<channelsSdrPin<<", rsrcSdrAll="<<rsrcSdrAll<<", slotrsrc="<<hwc.getResource()<<std::endl;
    std::cout<<"rsrcSlot="<<rsrcSlot<<", rsrcSdr="<<rsrcSdr<<", rsrcDdr="<<rsrcDdr<<std::endl;
#endif
    reg.setResource(rsrcSdr);
    reg.write(DUT_PIN_MODE, DUT_PIN_MODE_MODE/* & (1 << DUT_PIN_MODE_MODE_OFFSET)*/);
    reg.setResource(rsrcDdr);
    reg.write(DUT_PIN_MODE, /*DUT_PIN_MODE_MODE & */(DUT_PIN_MODE_MODE_RESET << DUT_PIN_MODE_MODE_OFFSET));

    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    Playlist const &mainPlaylist(seq->getPlaylist(seq->mainPlaylistName));

    // Pattern burst Attributes
    reg.write((mainPlaylist.tciPar) ? SEQ_STAT_FLG_SET : SEQ_STAT_FLG_CLR, SEQ_STAT_FLG_VAL_TCI);
    // TODO What is FCC_SOC/FCC_CSR_TRIG_ON_CNT?
    int fccRegValue(FCC_CSR_IF_WE | FCC_CSR_ST_WE);
    if (mainPlaylist.stopOnfailPar)
      fccRegValue |= FCC_CSR_ST_FL;
    if (mainPlaylist.stopOnCountPar) {
      fccRegValue |= FCC_CSR_ST_ON_CNT;
      reg.write(FCC_SOC, FCC_SOC_CNT & (mainPlaylist.stopOnCountPar << FCC_SOC_CNT_OFFSET));
    }
    if (mainPlaylist.ignoreFailCountPar) {
      fccRegValue |= FCC_CSR_IF_ON_CNT;
      reg.write(FCC_IFC, FCC_IFC_CNT & (mainPlaylist.ignoreFailCountPar << FCC_IFC_CNT_OFFSET));
    }
    reg.write(FCC_CSR, fccRegValue);

    // Parallel Playlist pointers
    reg.write(SEG_ORDER_PTR, SEG_ORDER_PTR_ADR & (mainPlaylist.loadAddress << SEG_ORDER_PTR_ADR_OFFSET));
    reg.write(SEG_ORDER_LEN, SEG_ORDER_LEN_EN_WE | SEG_ORDER_LEN_EN |
                             SEG_ORDER_LEN_LGTH_WE | (SEG_ORDER_LEN_LGTH & (mainPlaylist.segments.size() << SEG_ORDER_LEN_LGTH_OFFSET)));
    // Scan Playlist pointers
    if (!seq->scanPlaylistName.empty()) {
      Playlist const &scanPlaylist(seq->getPlaylist(seq->scanPlaylistName));
      reg.write(SCAN_SEG_ORDER_PTR, SCAN_SEG_ORDER_PTR_ADR & (scanPlaylist.loadAddress << SCAN_SEG_ORDER_PTR_ADR_OFFSET));
      int const scanChainNum(Segment::ScanChainNum[msk] & (scanPlaylist.segments.front()->data[Segment::ScanChainNum[iof]] >> Segment::ScanChainNum[off])); //TODO same NCH for all scan segments?
      reg.write(SCAN_SEG_ORDER_LEN, SCAN_SEG_ORDER_LEN_NCH_WE | (SCAN_SEG_ORDER_LEN_NCH & (scanChainNum << SCAN_SEG_ORDER_LEN_NCH_OFFSET)) |
                                    SCAN_SEG_ORDER_LEN_EN_WE | SCAN_SEG_ORDER_LEN_EN |
                                    SCAN_SEG_ORDER_LEN_LGTH_WE | (SCAN_SEG_ORDER_LEN_LGTH & (scanPlaylist.segments.size() << SCAN_SEG_ORDER_LEN_LGTH_OFFSET)));
    }

    // trig flags? TRIG_FLG_EN TRIG_FLG_GEN
    // VMC_GSF_CSR?
    // VGEN_CSR KAP bits set in setKAP/clearKAP
    reg.write(VGEN_CSR, VGEN_CSR_MODE_WE | VGEN_CSR_INIT_SEQ); // prime sequencer

    // TODO:  wait for idle state before priming.

    // wait for sequencer primed
    Core::HwStatus::ItemPtr patRunen(reg.getStatusItem("PAT_RUN_EN"));
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
    if (!isSim) {
      tag->append(Core::HwStatus::Event(patRunen, Core::HwStatus::IsSet), usPatRunEnTimeout);
      patRunens.push_back(patRunen);
      patKaps.push_back(reg.getStatusItem("KEEP_ALIVE"));
    }
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait(); // wait for pattern primed on all segments

  // check for prime timeout
  for (HwStatusItems::const_iterator str(patRunens.begin()), sEnd(patRunens.end()); str != sEnd; ++str)
    if ((*str)->isClear())
      COSMOS_THROW(Cosmos::RuntimeError, "Sequencer prime timeout", "Sequencer Prime did not complete.");

  if (isSendTrigger) {
    // validate KAP hw vs sw modes at primed state
    for (HwStatusItems::const_iterator str(patKaps.begin()), sEnd(patKaps.end()); str != sEnd; ++str) {
      Core::HwStatus::ItemPtr patKap(*str);
      if (isKAP != patKap->isSet()) {
        std::ostringstream detail;
        detail << "Hardware in " << ((patKap->isSet()) ? "KAP" : "normal") << " mode but Sequence setting is in " << ((isKAP) ? "KAP" : "normal") << " mode.";
        COSMOS_THROW(Cosmos::RuntimeError, "KAP mode mismatch", detail.str());
      }
    }

    eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
    // Generate pattern start/resume trigger
    PhxStartResumeBurst(isKAP);
    isKAP = isKAPNext;

    if (timeout != 0.0)
      waitForPatternDone(hwc, timeout);
  }
#ifdef MP1_DEBUG
  if (eventFolder)
    eventFolder->displayConfig(std::cout);
#endif
}

//Give control to user on when to wait for signle sequence pattern completion (not the whole burst)
// Call only if start() is called with timeout = 0.0 otherwise it is called by start()
//   hwc        - testerBus hardware context
//   timeout    - timeout for a single pattern execution (not a pattern burst)
void MP1DiagPatternLoader::waitForPatternDone(Core::HWContext &hwc, double timeout)
{
  Core::Resource const &rsrcs(hwc.getResource());
  if (rsrcs.empty())
    return;

  bool const isSim(Core::TesterBusIf().isSimMode());
  Core::Register &reg(hwc.getRegister());
  typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;
  HwStatusItems patRunens, patKaps;

  // wait for completion of sequence pattern run (not the whole pattern burst)
  for (Core::SegmentRsrcIter rtr(rsrcs); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    Core::HwStatus::ItemPtr patBusy(reg.getStatusItem("PAT_RUN_EN")); // do not rely on transient PAT_BUSY
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
    if (!isSim) {
        tag->append(Core::HwStatus::Event(patBusy, Core::HwStatus::IsClear), (int)(timeout * 1e6));
      patRunens.push_back(patBusy);
      patKaps.push_back(reg.getStatusItem("KEEP_ALIVE"));
    }
    hwc.usDelay() |= tag.get();
  }
  hwc.usDelay().wait(); // wait for clear of run_en bit (pat not busy) on all segments

  // Unregister the event folder, whether the pattern finished or timed out.
  PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
  eventFolder = 0;

  // check for pattern run timeout
  for (HwStatusItems::const_iterator str(patRunens.begin()), sEnd(patRunens.end()); str != sEnd; ++str)
    if ((*str)->isSet()) {
      std::ostringstream detail;
      detail << "Pattern execution timeout after " << timeout << " seconds.";
      COSMOS_THROW(Cosmos::RuntimeError, "Pattern execution timeout", detail.str());
    }

  // validate KAP hw vs sw modes after sequence pattern run (not the whole pattern burst)
  for (HwStatusItems::const_iterator str(patKaps.begin()), sEnd(patKaps.end()); str != sEnd; ++str) {
    Core::HwStatus::ItemPtr patKap(*str);
    if (isKAP != patKap->isSet()) {
      std::ostringstream detail;
      detail << "Hardware in " << ((patKap->isSet()) ? "KAP" : "normal") << " mode but Sequence setting is in " << ((isKAP) ? "KAP" : "normal") << " mode.";
      COSMOS_THROW(Cosmos::RuntimeError, "KAP mode mismatch", detail.str());
    }
  }
}

void MP1DiagPatternLoader::abort(Core::HWContext &hwc)
{
  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
  }
  isKAP = isKAPNext = false;
  PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
  eventFolder = 0;
}

void MP1DiagPatternLoader::setKAP(Core::HWContext &hwc, char const *patName)
{
  Pattern const *pat(0);
  for (PatternMap::const_iterator str(parser.patterns.begin()), sEnd(parser.patterns.end()); !pat && str != sEnd; ++str)
    if (str->second->name == patName)
      pat = str->second;
  if (!pat)
    COSMOS_THROW(Cosmos::ValueSyntax, "MP1 Pattern not found.", std::string("Cannot find Pattern ") + patName);
  if (pat->iosetOffset != IOS::KAPOffset)
    COSMOS_THROW(Cosmos::ValueSyntax, "Not a KAP MP1 Pattern.", std::string("Pattern ") + patName + " is not of type KAP.");

  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    reg.write(SEQ_GOTO_PTR_P, SEQ_GOTO_PTR_P_CNUM & (MP1DiagPatternParser::LabelAddress::JmpCacheIndexKAP << SEQ_GOTO_PTR_P_CNUM_OFFSET));
    reg.write(SEQ_GOTO_PTR, SEQ_GOTO_PTR_EN | (SEQ_GOTO_PTR_ADR & (pat->loadAddress << SEQ_GOTO_PTR_ADR_OFFSET)));
    reg.write(VGEN_CSR, VGEN_CSR_EN_KAP_WE | VGEN_CSR_EN_KAP);
    int numSeqVectors(pat->vectors.size() - 1);
    if (numSeqVectors < 0)
      numSeqVectors = 0;
    else
      numSeqVectors += pat->vectors.back()->numUserVectors >> 3;
    reg.write(JTC_KAP_SEG_LEN, JTC_KAP_SEG_LEN_VAL & (numSeqVectors << SEQ_GOTO_PTR_ADR_OFFSET));
  }
  isKAPNext = true;
}

void MP1DiagPatternLoader::clearKAP(Core::HWContext &hwc)
{
  // noop if was not in KAP mode

  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    reg.write(VGEN_CSR, VGEN_CSR_EN_KAP_WE | VGEN_CSR_EN_KAP & (VGEN_CSR_EN_KAP_RESET << VGEN_CSR_EN_KAP_OFFSET) | VGEN_CSR_MODE_WE | VGEN_CSR_KAP);
  }
  isKAPNext = false;
}

void MP1DiagPatternLoader::setFlag(Core::HWContext &hwc, int flag)
{
  if (flag < FLAG1 || flag >= FLAGMAX) {
    std::ostringstream detail;
    detail << "Invalid flag id " << flag << ". Available flag ids are " << FLAG1 << " to " << (FLAGMAX - 1);
    COSMOS_THROW(Cosmos::OutOfBounds, "setFlag: Flag Id out of bound", detail.str());
  }
  eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
  if (!eventFolder)
    COSMOS_THROW(Cosmos::RuntimeError, "setFlag: Pattern not running", "Pattern must be running to set flag");

  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    reg.write(SEQ_STAT_FLG_SET, SEQ_STAT_FLG_SET_VAL & (SEQ_STAT_FLG_VAL_VAL[flag]) << SEQ_STAT_FLG_SET_VAL_OFFSET);
  }
  eventFolder->getMessage(psTResm).generateEvent(hwc);
}

void MP1DiagPatternLoader::clearFlag(Core::HWContext &hwc, int flag)
{
  if (flag < FLAG1 || flag >= FLAGMAX) {
    std::ostringstream detail;
    detail << "Invalid flag id " << flag << ". Available flag ids are " << FLAG1 << " to " << (FLAGMAX - 1);
    COSMOS_THROW(Cosmos::OutOfBounds, "clearFlag: Flag Id out of bound", detail.str());
  }
  eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
  if (!eventFolder)
    COSMOS_THROW(Cosmos::RuntimeError, "clearFlag: Pattern not running", "Pattern must be running to clear flag");

  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SlotRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    Core::HWContext::ResourcePusher pushit(hwc, *rtr);
    reg.setResource(hwc.getResource());
    reg.write(SEQ_STAT_FLG_CLR, SEQ_STAT_FLG_CLR_VAL & (SEQ_STAT_FLG_VAL_VAL[flag]) << SEQ_STAT_FLG_CLR_VAL_OFFSET);
  }
  eventFolder->getMessage(psTResm).generateEvent(hwc);
}

// Implementation of setPeriod for internal use by diag pattern loader.
// Everybody else should call setPeriod()
void MP1DiagPatternLoader::trySetPeriod(Core::HWContext &hwc, double period, unsigned repDecRate)
{
	// This is similar to the logic of the PHX_PR_SET_PERIOD property in the
	// global_phx_digital driver, except that this code is MP1 specific, and
	// does not make any physical driver property calls (doing that would
	// create circular dependencies).
	MP1SetPeriod *mp1per = MP1SetPeriod::instance();
	// Moon Ref50 period in nsec.  The MP1 bit charts refer to this register as
	// TGEN_MOON_REF50_CNT, but it really counts at 100 MHz (period = 10 nsec).
	const double ref50_period = 10.0;

#if SHOW_SET_PERIOD_TIME
	Cosmos::CpuTickTime startTime;
#endif

	if (mp1per->doPipeAlign(hwc)) {
		// Setup for Pipe Stage alignment
		mp1per->setTxClockDivider(hwc, 8);
	}

#if SHOW_SET_PERIOD_TIME
	double txClockDivTime(Cosmos::CpuTickTime().time(startTime));
#endif

	unsigned int newPeriod = mp1per->setClockPeriod(hwc,
		1 /*numUI*/, period /*baseUI*/, repDecRate);

#if SHOW_SET_PERIOD_TIME
	double ddsTime(Cosmos::CpuTickTime().time(startTime));
	double ph1Time(Cosmos::CpuTickTime().time(startTime));
#endif

	// Load TX/RX training values (AKA bit cell alignment).
	mp1per->loadBitCellAlignment(newPeriod, hwc);

#if SHOW_SET_PERIOD_TIME
	double loadBitCellTime(Cosmos::CpuTickTime().time(startTime));
#endif

#if SHOW_SET_PERIOD_TIME
	double initMoonTime;
	double enableMsyncTime;
	double msyncTime;
	double coarseAlignTime;
	double fineAlignTime;
	double enableMsync2Time;
	double cleanupTime;
#endif
	// Align the moon counters, to ensure that periods are in sync across all
	// boards.
	int ref50_moon_cnt(0);
	int seq_moon_cnt(0);
	int moon_period(0);   // in nanosec
	mp1per->getMoonCounts(ref50_period, newPeriod, ref50_moon_cnt, seq_moon_cnt, moon_period);
	mp1per->initForMoonAlign(hwc, ref50_moon_cnt, seq_moon_cnt, moon_period);
#if SHOW_SET_PERIOD_TIME
	initMoonTime = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->enableMsync(hwc, DCV::moonMsync, true);
#if SHOW_SET_PERIOD_TIME
	enableMsyncTime = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->msync(hwc);  // start the moon counters
#if SHOW_SET_PERIOD_TIME
	msyncTime = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->moonAlignCoarse(newPeriod, hwc, moon_period);
#if SHOW_SET_PERIOD_TIME
	coarseAlignTime = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->moonAlignFine(newPeriod, hwc, moon_period);
#if SHOW_SET_PERIOD_TIME
	fineAlignTime = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->enableMsync(hwc, DCV::moonMsync, false);
#if SHOW_SET_PERIOD_TIME
	enableMsync2Time = Cosmos::CpuTickTime().time(startTime);
#endif

	mp1per->disablePhaseAdjustLoop(hwc);
	mp1per->cleanup(hwc);
#if SHOW_SET_PERIOD_TIME
	cleanupTime = Cosmos::CpuTickTime().time(startTime);
#endif

	// As of MPAT 1.4.18, a second Msync is no longer needed to setup for pattern start.


#if SHOW_SET_PERIOD_TIME
	double rxPipeTime(Cosmos::CpuTickTime().time(startTime));
	double txPipeTime(Cosmos::CpuTickTime().time(startTime));
#endif
	if (mp1per->doPipeAlign(hwc)) {
		// Main part of Pipe Stage alignment.
		// RX alignment.
		double freq = newPeriod * 10e-17; // Convert 1/10 fsec to seconds
		freq = (1.0/freq) * 8;
		mp1per->rxPipeAlignment(hwc, freq);
#if SHOW_SET_PERIOD_TIME
	rxPipeTime = (Cosmos::CpuTickTime().time(startTime));
#endif

		mp1per->txPipeAlignment(hwc, freq);
#if SHOW_SET_PERIOD_TIME
	txPipeTime = (Cosmos::CpuTickTime().time(startTime));
#endif
	}

#if SHOW_SET_PERIOD_TIME
	{
	using namespace std;
	cout << setw(9) << "ClkDiv" << setw(9) << "DDS"
	<< setw(9) << "BitCel" << setw(9)  << "initM"
	<< setw(9) << "enable" << setw(9)  << "Msync"
	<< setw(9) << "coarse" << setw(9)  << "fine"  << setw(9) << "enable"
	<< setw(9) << "clean"  << setw(9)  << "unreg"
	<< setw(9) << "rxPipe" << setw(9)  << "txPipe" << setw(9) << "Total "
	<< endl;
	cout << setw(8) << (txClockDivTime) * 1e6 << " ";
	cout << setw(8) << (ddsTime - txClockDivTime) * 1e6 << " ";
	cout << setw(8) << (loadBitCellTime - ddsTime) * 1e6 << " ";
	cout << setw(8) << (initMoonTime - loadBitCellTime ) * 1e6 << " ";
	cout << setw(8) << (enableMsyncTime - initMoonTime ) * 1e6 << " ";
	cout << setw(8) << (msyncTime - enableMsyncTime ) * 1e6 << " ";
	cout << setw(8) << (coarseAlignTime - msyncTime) * 1e6 << " ";
	cout << setw(8) << (fineAlignTime - coarseAlignTime) * 1e6 << " ";
	cout << setw(8) << (enableMsync2Time - fineAlignTime ) * 1e6 << " ";
	cout << setw(8) << (cleanupTime - enableMsync2Time ) * 1e6 << " ";
	cout << setw(8) << (rxPipeTime - cleanupTime) * 1e6 << " ";
	cout << setw(8) << (txPipeTime - rxPipeTime ) * 1e6 << " ";
	cout << setw(8) << (txPipeTime ) * 1e6 << " ";
	cout << endl;
	}
#endif
	
}

// Public interface to setPeriod (for diag clients)
void MP1DiagPatternLoader::setPeriod(Core::HWContext &hwc, double period, unsigned repDecRate)
{
	try {
		trySetPeriod(hwc, period, repDecRate);
	}
	catch (DCV::FlatLineException &e) {
		// If a FlatLineException occurs during pipe alignment (e.g.
		// the flat-lining condition) try again once.  If it fails again,
		// re-throw the exception and abort the diag.
#if defined(DEBUG)
		std::cout << "Caught FlatLineException " << e.what()
			<< " -- re-trying." << std::endl;
#endif
		trySetPeriod(hwc, period, repDecRate);
	}
}


void MP1DiagPatternLoader::setTxOffset(Core::HWContext &hwc, double txOffset)
{
  if ((txOffset < -10.0E-9) || (txOffset > 10.0E-9)) {
    // Since offsets are cumulative on successive writes to the register, this
    // range check is not foolproof, but it's better than nothing.
    std::ostringstream detail;
    detail << txOffset ;
    COSMOS_THROW(Cosmos::OutOfBounds, "setTxOffset: offset out of range [-10e-9 ... +10e-9] ", detail.str());
  }
  Core::Resource allClocksRsrcs("MP1_CLOCK");
	double const fraction = (txOffset >= 0) ? 0.5 : -0.5;

  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (PortRsrcIter pItr(hwc.getResource()); !pItr.atEnd(); ++pItr) {
    {
      Core::Resource dataRsrcs(*pItr);
      dataRsrcs -= allClocksRsrcs;
      Core::HWContext::ResourcePusher pushit(hwc, dataRsrcs);
      reg.setResource(hwc.getResource());
      reg.write(TX_T0_OFFSET_PE, TX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(txOffset / T0_OFFSET_LSB + fraction)) << TX_T0_OFFSET_PE_VAL_OFFSET));
    }
    {
      Core::Resource clockRsrcs(*pItr);
      clockRsrcs &= allClocksRsrcs;
      Core::HWContext::ResourcePusher pushit(hwc, clockRsrcs);
      reg.setResource(hwc.getResource());
      reg.write(TX_T0_OFFSET_PE, TX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(txOffset / T0_OFFSET_LSB + fraction)) << TX_T0_OFFSET_PE_VAL_OFFSET));
    }
  }  // for pItr

  // Check for a slip (change) in the MPAT I/O phasers.
  MP1SetPeriod *mp1per = MP1SetPeriod::instance();
  mp1per->check2UiSlip(hwc);
}

void MP1DiagPatternLoader::setRxOffset(Core::HWContext &hwc, double rxOffset)
{
  if ((rxOffset < -10.0E-9) || (rxOffset > 10.0E-9)) {
    std::ostringstream detail;
    detail << rxOffset ;
    COSMOS_THROW(Cosmos::OutOfBounds, "setRxOffset: offset out of range [-10e-9 ... +10e-9] ", detail.str());
  }
  Core::Resource allClocksRsrcs("MP1_CLOCK");
  Core::Resource allUserDataRsrcs(hwc.getResource());
	allUserDataRsrcs -= allClocksRsrcs;

  // write to hw
  Core::Register &reg(hwc.getRegister());
	double const fraction = (rxOffset >= 0) ? 0.5 : -0.5;
  for (PortRsrcIter pItr(allUserDataRsrcs); !pItr.atEnd(); ++pItr) {
    Core::Resource dataRsrcs(*pItr);
    Core::HWContext::ResourcePusher pushit(hwc, dataRsrcs);
    reg.setResource(hwc.getResource());
    reg.write(RX_T0_OFFSET_PE, RX_T0_OFFSET_PE_VAL & (static_cast<unsigned int>(static_cast<int>(rxOffset / T0_OFFSET_LSB + fraction)) << RX_T0_OFFSET_PE_VAL_OFFSET));
  }  // for pItr

  // Check for a slip (change) in the MPAT I/O phasers.
  MP1SetPeriod *mp1per = MP1SetPeriod::instance();
  mp1per->check2UiSlip(hwc);
}

