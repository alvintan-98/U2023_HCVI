/*************************************************************************\
* (c) Copyright 2012-2014, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// GX1 Diagnostic Pattern Loader

#include <cmath>

#include "GX1DiagPatternLoader.h"
#include "core/testerbus/eventbus/EventFolder.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "support_lib/phx_digital/phx_event_folder_manager.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/phx_digital/phx_global_digital.h"

using namespace LTXC;
using namespace LTXC::GX1DiagPatPsr;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

namespace {
  int const SEQ_STAT_FLG_VAL_TCI = 0x04;
  //int const SEQ_STAT_FLG_VAL_F1  = 0x20;
  //int const SEQ_STAT_FLG_VAL_F2  = 0x40;
  //int const SEQ_STAT_FLG_VAL_F3  = 0x80;
  PhxEventFolderMgr *eventFolderMgr(0);
  int const usPatRunEnTimeout(1000000); // 1s
  LTXC::Cosmos::PooledString psTResm("TestResume");

  int xlateLabel(const LabelMap &labels, const std::string &label) {
    char *endPtr;
    unsigned int addr(strtoul(label.c_str(), &endPtr, 0));
    if (label.size() != 0 && *endPtr == 0) {
      return addr; // Valid numeric conversion
    }
    else { // Not a valid number, try to resolve label
      LabelMap::const_iterator iter(labels.find(label));
      if (iter == labels.end()) {
	std::cout << "Unresolved pattern label: " << label << ", in sequence." << std::endl;
	return -1;
      }
      else
	return iter -> second;
    }
  }
  int _dfltTGFmtData[] = {0x21,0x29,0x14,0x16,0x10,0x12,0x11,0x11};
  Cosmos::ArrayOfInt dfltTGFmtData(_dfltTGFmtData,sizeof(_dfltTGFmtData)/sizeof(int),false);
  static const unsigned int patExecErr = VGEN_CSR_ADR_ERR | VGEN_CSR_CACHE_ERR | VGEN_CSR_FRM_ERR | VGEN_CSR_JSR_ERR | VGEN_CSR_RET_ERR | VGEN_CSR_LPH_ERR | VGEN_CSR_LPT_ERR  | VGEN_CSR_SEQ_ERR;
  typedef std::vector<Core::HwStatus::ItemPtr> HwStatusItems;
}

GX1DiagPatternLoader *GX1DiagPatternLoader::_instance(0);
bool GX1DiagPatternLoader::_g_disableUnregisterEvent(false);

GX1DiagPatternLoader *GX1DiagPatternLoader::instance(bool gDisableUnregisterEvent)
{
  if (!_instance) {
    _instance = new GX1DiagPatternLoader;
    eventFolderMgr = PhxEventFolderMgr::Instance();
  }
  _g_disableUnregisterEvent=gDisableUnregisterEvent;

  return _instance;
}

GX1DiagPatternLoader::GX1DiagPatternLoader() : parser(GX1DiagPatLoader::instance())
{
  _kapPresent = false;
  _patLoaded = false;
}

GX1DiagPatternLoader::~GX1DiagPatternLoader()
{
  PhxEventFolderMgr::Instance()->ClearDiagEvtFolderStacks();
}

// Parse the diag pattern file and load its setup to hw for the specified GX1 boards.
// It delegates the parsing to GX1DiagPatternParser.
void GX1DiagPatternLoader::load(const std::string &filename, const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  load(filename, hwc);
}

void GX1DiagPatternLoader::load(const std::string &filename, Core::HWContext &hwc)
{
  // parse
  parser.scanXmlFiles(filename);
  const TimingVec &timingBlk(parser.getTimingBlk());
  // write to hw
  Core::DmaAccessBuffer dmaBuff(hwc.getRegister());
  Cosmos::BitMask shiftMask;
  Cosmos::ArrayOfInt ltsaMap(64); // Default TS mapping, one to one
  for (int i(0);i < 64;i++)
    ltsaMap[i] = i;
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    int iterId(rtr.currIndex()%192);
    for (TimingVec::const_iterator tIter(timingBlk.begin());tIter != timingBlk.end();tIter++) {
      if ((*tIter) -> getSegment()[(iterId/64)+1]) { // Only if this segment is specified in the timing block
	for (Core::RsrcItemIter riter(*rtr); !riter.atEnd(); ++riter) { // All specified resource items within the segment
	  int relativeChan((*riter).getInstrRelativeId() % 64);
	  dmaBuff.setResource(*riter);
	  dmaBuff.write(TG_TIMESET_P, TG_TIMESET_P_ADR_WE); // Set memory pointer address to 0
	  dmaBuff.postDmaWrite(TG_DRV, (*tIter) -> getMarkerArray(relativeChan, MrkrDrive));
	  dmaBuff.write(TG_TIMESET_P, TG_TIMESET_P_ADR_WE); // Set memory pointer address to 0
	  dmaBuff.postDmaWrite(TG_STB, (*tIter) -> getMarkerArray(relativeChan, MrkrStrb));
	  dmaBuff.write(TG_TIMESET_P, TG_TIMESET_P_ADR_WE); // Set memory pointer address to 0
	  dmaBuff.postDmaWrite(TG_IOE, (*tIter) -> getMarkerArray(relativeChan, MrkrEna));
	}
	dmaBuff.setResource(*rtr); // Segment level
	    dmaBuff.write(TG_PERIOD_P, 0); // Set memory pointer address to 0
	dmaBuff.postDmaWrite(TG_PERIOD, (*tIter) -> getPeriodArray());
	dmaBuff.doDma();
	dmaBuff.clear();
      }
    }
  }
  const PatternVec &patternBlk(parser.getPatternVec());
  Cosmos::BitMask segPattUsed;
  _kapPresent = false;
  int lastVec[4] = {-8, -8, -8, -8};
  if (patternBlk.size()) {
    for (Core::SlotRsrcIter slIter(hwc.getResource());!slIter.atEnd();++slIter) {
      for (int i(0);i < 4;i++)
	lastVec[i] = -8;
      int iterIdx(1);
      for (Core::SegmentRsrcIter rtr(*slIter); !rtr.atEnd(); ++rtr,++iterIdx) {
      for (PatternVec::const_iterator vIter(patternBlk.begin());vIter != patternBlk.end();vIter++) {
	if ((*vIter) -> getSegment()[iterIdx]) { // Only if this segment is specified in the pattern block
	  int loadAddr = (*vIter) -> getLoadAddr();
	  if (loadAddr < 0)
	    loadAddr = ((lastVec[iterIdx] / 8) + 1) * 8; // Use the current end and align on next 8 vector boundary
	  segPattUsed |= (*vIter) -> getSegment();
	  lastVec[iterIdx] = loadAddr + ((*vIter) -> size() / 8) - 1;
	  parser.addPLabels((*vIter) -> getLabels(), iterIdx, loadAddr); // Add pattern labels to global label map (per segment)
	  Core::Register &jReg(hwc.getRegister());
	  jReg.setResource(*rtr);
	  if ((*vIter) -> isKap()) {
	    _kapPresent = true;
	    jReg.write(KAPVEC_PTR, loadAddr); // Load the location of the KAP in main PVG memory and enable it to prime
	    jReg.write(KAPVEC_LEN, ((*vIter) -> size() / 8) | KAPVEC_LEN_LGTH_WE | KAPVEC_LEN_EN | KAPVEC_LEN_EN_WE);
	  }
	  dmaBuff.setResource(*rtr);
	  dmaBuff.write(VLC_CSR, VLC_CSR_FLUSH);
	  dmaBuff.write(VMEM_PAGE, loadAddr / 67108864); // Pages are 64M vectors
	  dmaBuff.write(VMEM_DAT_P, (loadAddr % 67108864) * 8); // Remainder in a page based on 32 bit words
	  dmaBuff.postDmaWrite(VMEM_DAT, (**vIter));
	  dmaBuff.doDma();
	  dmaBuff.clear();
	}
      }
    }
  }
  }
  else
    std::cout << "No Pattern Blocks Found." << std::endl;
  const PaletteVec &paletteBlk(parser.getPatternPalette());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    int iterId(rtr.currIndex()%192);
    bool segExist(false);
    for (PaletteVec::const_iterator pIter(paletteBlk.begin());pIter != paletteBlk.end();++pIter) {
      if ((*pIter) -> getSegment()[(iterId/64)+1]) { // Only if this segment is specified in the pattern block
	segExist = true;
	for (Core::RsrcItemIter riter(*rtr); !riter.atEnd(); ++riter) { // All specified resource items within the segment
	  int relativeChan((*riter).getInstrRelativeId() % 64);
	  dmaBuff.setResource(*riter);
	  dmaBuff.write(TG_FMT_P, 0);
	  dmaBuff.postDmaWrite(TG_FMT, (*pIter) -> getPalette(relativeChan));
	  dmaBuff.doDma();
	  dmaBuff.clear();
	}
	break; // Skip rest of palette blocks since we already found one that supports this segment
      }
    }
    if (!segExist) { // No TG format defined for this segment, load the whole segment with the default.
      dmaBuff.setResource(*rtr);
      dmaBuff.write(TG_FMT_P, 0);
      dmaBuff.postDmaWrite(TG_FMT, dfltTGFmtData);
      dmaBuff.doDma();
      dmaBuff.clear();
    }
  }

  const SequenceMap &seqMap(parser.getSeqMap());
  for (Core::SlotRsrcIter slIter(hwc.getResource());!slIter.atEnd();++slIter) {
    int maxVec(0);
    for (int mIdx(0);mIdx < 4;mIdx++)
      if (lastVec[mIdx] > maxVec)
	maxVec = lastVec[mIdx];
    for (SequenceMap::const_iterator qIter(seqMap.begin());qIter != seqMap.end();qIter++) {
      GX1DiagSequenceBlk *sequenceBlk((*qIter).second);
      const SeqVec &mainVec(sequenceBlk -> getMainVec());
      int loadAddr;
      int seqSize(0);
      Cosmos::ArrayOfInt segArr;
      for (SeqVec::const_iterator seqIter(mainVec.begin());seqIter != mainVec.end();seqIter++) {
	const SegVec &segList((*seqIter) -> getSegList());
	loadAddr = (*seqIter) -> getLoadAddr();
	if (loadAddr < 0)
	  loadAddr = (((maxVec / 8) + 1) * 8); // Align on 8 vector boundary, put above all segments last usage
	seqSize += segList.size();
	segArr.resize(segList.size() * 4);
	maxVec += segList.size();
	int iterIdx(1);
	for (Core::SegmentRsrcIter rtr(*slIter); !rtr.atEnd(); ++rtr,iterIdx++) { // Repeat for each segment. Labels may be different per segment
	  if (segPattUsed[iterIdx]) { // Only if this segment is specified in the pattern blocks
	    int arrIdx(0);
	    for (SegVec::const_iterator segIter(segList.begin());segIter != segList.end();) {
	      GX1DiagSequenceSeg *thisSeg(*segIter);
	      segArr[arrIdx] = xlateLabel(parser.getPLabelMap(iterIdx), thisSeg -> getStartAddr());
	      thisSeg -> setStartVec(segArr[arrIdx++]);
	      segArr[arrIdx++] = thisSeg -> xlateSeg();
	      segArr[arrIdx] = xlateLabel(parser.getPLabelMap(iterIdx), thisSeg -> getEndAddr());
	      thisSeg -> setEndVec(segArr[arrIdx++]);
	      if (++segIter == segList.end())
		segArr[arrIdx++] = 0x0E000000;
	      else
		segArr[arrIdx++] = 0;
	    }
	    dmaBuff.setResource(*rtr);
	    dmaBuff.write(VLC_CSR, VLC_CSR_FLUSH);
	    dmaBuff.write(VMEM_PAGE, loadAddr / 67108864); // Pages are 64M vectors
	    dmaBuff.write(VMEM_DAT_P, (loadAddr % 67108864) * 8); // Remainder in a page based on 32 bit words
	    dmaBuff.postDmaWrite(VMEM_DAT, segArr);
	    dmaBuff.doDma();
	    dmaBuff.clear();
	  }
	}
      }
      sequenceBlk -> setMemAddr(loadAddr, seqSize);
    }
  }
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) { // Repeat for each segment. Flush STGPAT
    reg.setResource(*rtr);
    reg.write(VLC_CSR, VLC_CSR_FLUSH);
    reg.write(VMEM_DAT_P, 0); // Must do this or an attempt to read from VMEM_DAT will cause a read timeout
  }
  _patLoaded = true;

}

void GX1DiagPatternLoader::unloadPatterns(const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  unloadPatterns(hwc);
}

void GX1DiagPatternLoader::unloadPatterns(Core::HWContext &hwc)
{
  stop(hwc); // Make sure the pattern is stopped
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    reg.write(PVSOT_LEN, PVSOT_LEN_LGTH_WE); // Set number of segment table entries to 0 to disable burst
  }
  _patLoaded = false;
  if (!_g_disableUnregisterEvent){
    PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
  }
}

void GX1DiagPatternLoader::start(const std::string &seqName, const std::string &context, double timeout)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  start(seqName, hwc, timeout);
}

//   isSendTrigger - flag that is used to suppress pattern start/resume trigger event.
void GX1DiagPatternLoader::start(const std::string &seqName, Core::HWContext &hwc, double timeout, bool isSendTrigger, bool disableUnregisterEvent)
{
  const GX1DiagSequenceBlk &seqBlk(parser.getSeqBlk(seqName));
  Core::Register &reg(hwc.getRegister());
  bool const isSim(Core::TesterBusIf().isSimMode());
  HwStatusItems patRunens, levelBusys;
  if (!_patLoaded)
    COSMOS_THROW(Cosmos::RuntimeError, "Start attempted but no pattern loaded", "");

  Cosmos::CpuTickTime rstStart;
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setRegisterBus((*rtr).getRegisterBus());
    unsigned int patStat = reg.read(VGEN_CSR);
    if (patStat & (patExecErr-VGEN_CSR_SEQ_ERR))  { // don't check for the Sequencer errors yet. Will check after the pattern start.
      std::stringstream detail;
      detail << "While executing sequence " << seqName << ", VGEN_CSR value = 0x" << std::hex << patStat << std::dec << " for resource " << (*rtr);
      std::cout << "While executing sequence " << seqName << ", VGEN_CSR got error " << std::hex << patStat << std::dec << std::endl;
      reg.write(VGEN_CSR, patExecErr);
	  unsigned int dummy(0);
      COSMOS_THROW(Cosmos::RuntimeError, "Pattern execution generated errors, _ERR FLAGS, ", detail.str());
    }
    // Check the lower 5 bits for a valid state in Stg Pat.
    unsigned int stateChk = patStat & 0x1F;  
    switch (stateChk) {
      // See if it's any of the 9 valid states.
    case(0):	// IDLE
    case(8):	// PRIME	
    case(1):	// PRIMED	
    case(3):	// RUN	
    case(17):	// DONE 	
    case(20):	// KAP
    case(12):	// KAP_PRIME	
    case(5):	// KAP_EXIT
    case(16):	// KAP_STOP
      break;
    default:
    // Oops... guess not!
    std::stringstream detail;
    detail << "VGEN_CSR value = 0x" << std::hex << patStat << std::dec << " for resource " << (*rtr);
    reg.write(VGEN_CSR, patExecErr);
    COSMOS_THROW(Cosmos::RuntimeError, "Pattern execution generated errors, INVALID STATE (bits 0-5), ",
		 detail.str());
    }
    if (!(patStat & VGEN_CSR_KAP)) { // Don't reset the PE PIPE when in KAP
      reg.setResource(*rtr); // All segment resources
      reg.write(GLBL_CTRL, GLBL_CTRL_PIPERST);
    }

    reg.waitForTag(reg.getTag(0));
    
    Core::HwStatus::ItemPtr reset(rtr.getRegisterBus().getStatusItem("LEVEL_BUSY").get());
    Core::HwStatus::TagPtr resetTag = reg.getTag(0).get();
    if (!isSim) {
      resetTag->append(Core::HwStatus::Event(reset, Core::HwStatus::IsClear), 10000); 
      levelBusys.push_back(reset);
    }
    hwc.usDelay() |= resetTag.get();
  }
  hwc.usDelay().wait();

  {
    int errs(0);
  for (HwStatusItems::const_iterator str(levelBusys.begin()), sEnd(levelBusys.end()); str != sEnd; ++str)
          if ((*str)->isSet()) errs++;

      if (errs) {
          Cosmos::CpuTickTime rstEnd;
          std::stringstream detail;
          detail<<"Sequencer failed to reset.  Waited "<<Cosmos::SecondsValue(rstEnd.time(rstStart))
                <<" checked "<<levelBusys.size()<<" segments, "<<errs<<" failed.";
          COSMOS_THROW(Cosmos::RuntimeError, "Levels still busy after reset", detail.str());
      }
  }

  const SeqVec &mainVec(seqBlk.getMainVec());
  for (Core::SlotRsrcIter slIter(hwc.getResource());!slIter.atEnd();++slIter) {
    int iterIdx(1);
    for (Core::SegmentRsrcIter rtr(*slIter); !rtr.atEnd(); ++rtr,++iterIdx) {
      reg.setResource(*rtr);
      reg.write(VGEN_CSR, patExecErr); // Clear any state machine error flags
      reg.write(PVSOT_PTR, seqBlk.getMemAddr()); // Load parallel vector segment order table start address
      reg.write(PVSOT_LEN, seqBlk.getLength() | PVSOT_LEN_LGTH_WE | PVSOT_LEN_EN | PVSOT_LEN_EN_WE); // Set number of segment table entries and prime it.
      reg.write(SEQ_GOTO_PTR_P,0); // Initialize the JMP table hydrant pointer to 0
      int loadAddr;
      std::set<unsigned int> jmpCache; // Place to record usage of JMP blocks
      const LabelMap &labelMap(parser.getPLabelMap(iterIdx));
      const jmpTargetVec &segJmpMap(parser.getJmpList(iterIdx));
      for (SeqVec::const_iterator sequenceIter(mainVec.begin());sequenceIter != mainVec.end();sequenceIter++) {
	const SegVec &segList((*sequenceIter) -> getSegList());
	for (SegVec::const_iterator segmentIter(segList.begin());segmentIter != segList.end();segmentIter++) {
	  for (jmpTargetVec::const_iterator jmpIter(segJmpMap.begin());jmpIter != segJmpMap.end();jmpIter++) {
	    LabelMap::const_iterator myLabel(labelMap.find((*jmpIter).first)); // Find resolved label
	    if (myLabel == labelMap.end())
	      COSMOS_THROW(Cosmos::RuntimeError, "Cannot resolve JMP label", (*jmpIter).first);
	    int labelAddr(myLabel->second);
	    if (labelAddr  >= (*segmentIter) -> getStartVec() && labelAddr <= (*segmentIter) -> getEndVec()) {
	      unsigned int jmpVec = (*jmpIter).second + labelAddr;
	      unsigned int jmpAddr = ((jmpVec/8)*64)+49+((jmpVec%8)*2);
	      reg.write(VLC_CSR, VLC_CSR_FLUSH); // Flush to prevent read timeout
	      reg.write(VMEM_PAGE, jmpAddr / 67108864); // Pages are 64M vectors
	      reg.write(VMEM_DAT_P, jmpAddr);
	      unsigned int jmpOp(reg.read(VMEM_DAT) & 0xFFF00000);
	      if ((jmpOp & 0x1F00000) == Vector::JSR) // JSR requires two blocks
		jmpOp |= (reg.read(SEQ_GOTO_PTR_P) << 8) | (labelAddr & 0x3F);
	      else
		jmpOp |= (reg.read(SEQ_GOTO_PTR_P) << 8) | (labelAddr & 0x7);
	      if (jmpCache.insert(labelAddr & 0xFFFFFFF8).second) {
		reg.write(SEQ_GOTO_PTR, (labelAddr & 0xFFFFFFF8) | SEQ_GOTO_PTR_EN);
	      }
	      if ((jmpOp & 0x1F00000) == Vector::JSR) { // JSR requires two blocks
		if (jmpCache.size() < 32) {
		  if (jmpCache.insert((labelAddr+128) & 0xFFFFFFF8).second) {
		    reg.write(SEQ_GOTO_PTR, ((labelAddr+128) & 0xFFFFFFF8) | SEQ_GOTO_PTR_EN);
		  }
		}
	      }
	      reg.write(VMEM_DAT_P, jmpAddr);
	      reg.write(VMEM_DAT, jmpOp);
	      reg.write(VLC_CSR, VLC_CSR_FLUSH); // Must flush after writing
	      if (jmpCache.size() >= 32) {
		std::cout << "Number of JMP/JSR targets exceeds 32" << std::endl;
		break;
	      }
	    }
	  }
	}
      }
      for (unsigned int i(reg.read(SEQ_GOTO_PTR_P)); i < 32;i++) // Clear out unused entries
	reg.write(SEQ_GOTO_PTR, 0);
      reg.write(VGEN_CSR, VGEN_CSR_MODE_WE | VGEN_CSR_INIT_SEQ | VGEN_CSR_KAP | VGEN_CSR_EN_KAP_WE | (_kapPresent ? VGEN_CSR_EN_KAP : 0));
      Core::HwStatus::ItemPtr patRunen(reg.getStatusItem("PAT_RUN_EN"));
      Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
      if (!isSim) {
	tag->append(Core::HwStatus::Event(patRunen, Core::HwStatus::IsSet), usPatRunEnTimeout);
	patRunens.push_back(patRunen);
      }
      hwc.usDelay() |= tag.get();
    }
  }
  hwc.usDelay().wait(); // wait for pattern primed on all segments

  // check for prime timeout
  for (HwStatusItems::const_iterator str(patRunens.begin()), sEnd(patRunens.end()); str != sEnd; ++str)
    if ((*str)->isClear()){
      for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
        int slot = segItr.getSlotId();
        int chNum = segItr.getFirstResourceItem().getInstrRelativeId();
        reg.setResource(*segItr);
        unsigned int vmcPrimeDbg = reg.read(VMC_PRIME_DBG); 
        unsigned int statusReg = reg.read(STATUS);
        unsigned int vgenCsr = reg.read(VGEN_CSR); 

        std::cout << " Sequencer prime timeout; VMC_PRIME_DBG= 0x"<< std::hex  <<vmcPrimeDbg
                  <<",  STATUS= 0x"  << statusReg <<", VGEN_CSR = 0x"  <<  vgenCsr
                  << std::dec <<",  Slot= "  << slot <<", Chan = "  << chNum << std::endl;
      }
 
      COSMOS_THROW(Cosmos::RuntimeError, "Sequencer prime timeout", "Sequencer failed to prime.");
    }
  patRunens.clear();
  Core::EventFolder const *eventFolder(0);
  if ( isSendTrigger) {
    bool isKAP((reg.read(VGEN_CSR) & (VGEN_CSR_RUN_EN | VGEN_CSR_KAP)) == (VGEN_CSR_RUN_EN | VGEN_CSR_KAP));
    eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
    if (eventFolder) {
      PhxStartResumeBurst(isKAP);
    }
    else {
      for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
        reg.setResource(*rtr);
        reg.write(VGEN_CSR, 1<<12); // Start the main pattern without using events
        std::cout << "Event manager not available, using manual start. Note, segments not starting in sync." << std::endl;
      }
    }
  }

  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setRegisterBus((*rtr).getRegisterBus());
    unsigned int patStat = reg.read(VGEN_CSR);
    if ((patStat & VGEN_CSR_SEQ_ERR)==VGEN_CSR_SEQ_ERR) {
      std::stringstream detail;
      detail << "After executing sequence " << seqName << ", VGEN_CSR value = 0x" << std::hex << patStat << std::dec << " for resource " << (*rtr);
      std::cout << "While executing sequence " << seqName << ", VGEN_CSR got error " << std::hex << patStat << std::dec << std::endl;
      reg.write(VGEN_CSR, patExecErr);
      unsigned int dummy(0);
      COSMOS_THROW(Cosmos::RuntimeError, "Pattern execution generated errors, _ERR FLAGS, ", detail.str());
    }
  }
 
  waitDone(hwc, timeout, disableUnregisterEvent);
#ifdef GX1_DEBUG
  if (eventFolder) eventFolder->displayConfig(std::cout);
#endif
}

void GX1DiagPatternLoader::resume(const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  resume(hwc);
}

void GX1DiagPatternLoader::resume(Core::HWContext &hwc)
{
  Core::EventFolder const *eventFolder = PhxEventFolderMgr::Instance()->registerDiagEventFolder();
  if (eventFolder) {
    eventFolder->getMessage(psTResm).generateEvent(hwc);
  }
  else {
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
      reg.setResource(*rtr);
      reg.write(VGEN_CSR, 1<<12); // Start the main pattern without using events
      std::cout << "Event manager not available, using manual resume. Note, segments not resuming in sync." << std::endl;
    }
  }
}

void GX1DiagPatternLoader::waitDone(const std::string &context, double timeout)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  waitDone(hwc, timeout);
}

void GX1DiagPatternLoader::waitDone(Core::HWContext &hwc, double timeout, bool disableUnregisterEvent)
{
  HwStatusItems patRunens;
  Core::Register &reg(hwc.getRegister());
  bool const isSim(Core::TesterBusIf().isSimMode());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    Core::HwStatus::ItemPtr patRunen(reg.getStatusItem("PAT_RUN_EN"));
    Core::HwStatus::TagPtr tag(reg.getTag(0)); // setResource must be called prior
    if (!isSim) {
      tag->append(Core::HwStatus::Event(patRunen, Core::HwStatus::IsClear), static_cast<unsigned int>(static_cast<int>(timeout * 1000000.0)));
      patRunens.push_back(patRunen);
    }
    hwc.usDelay() |= tag.get();
  }
  if (timeout > 0.0) {
    hwc.usDelay().wait(); // wait for pattern to finish if non-zero timeout
    // Unregister the event folder, whether the pattern completed or timed out.
    if ((!disableUnregisterEvent) && (!_g_disableUnregisterEvent)){
      PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
    }

    // check for execution timeout
    for (HwStatusItems::const_iterator str(patRunens.begin()), sEnd(patRunens.end()); str != sEnd; ++str) {
      if ((*str)->isSet()) {
        std::ostringstream detail;
        detail << "Waited " << timeout << " seconds.";
        COSMOS_THROW(Cosmos::RuntimeError, "Sequencer execution timeout", detail.str());
      }
    }
  }
}

void GX1DiagPatternLoader::stop(const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  stop(hwc);
}

void GX1DiagPatternLoader::stop(Core::HWContext &hwc)
{
  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    //if (timeout) // if timeout, force HALT
    reg.write(VGEN_CSR, VGEN_CSR_CPU_HALT);
    unsigned int patStat = reg.read(VGEN_CSR);
    if (patStat & (patExecErr-VGEN_CSR_SEQ_ERR))
      std::cout << "Pattern execution generated errors on resource " << *rtr << ", VGEN_CSR = 0x" << std::hex << (patStat&patExecErr) << std::dec << std::endl;
  }
  if (!_g_disableUnregisterEvent){
    PhxEventFolderMgr::Instance()->unregisterDiagEventFolder();
  }
}

void GX1DiagPatternLoader::setFlag(unsigned int flags, const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  setFlag(flags, hwc);
}

void GX1DiagPatternLoader::setFlag(unsigned int flags, Core::HWContext &hwc)
{
  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    //if (timeout) // if timeout, force HALT
    reg.write(SEQ_STAT_FLG_SET, flags & 0xFF);
  }
  resume(hwc);
}

void GX1DiagPatternLoader::clearFlag(unsigned int flags, const std::string &context)
{
  Core::HWContext hwc;
  Core::Resource rsrc(context);
  Core::HWContext::ResourcePusher push(hwc, rsrc);
  clearFlag(flags, hwc);
}

void GX1DiagPatternLoader::clearFlag(unsigned int flags, Core::HWContext &hwc)
{
  // write to hw
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter rtr(hwc.getResource()); !rtr.atEnd(); ++rtr) {
    reg.setResource(*rtr);
    //if (timeout) // if timeout, force HALT
    reg.write(SEQ_STAT_FLG_CLR, flags & 0xFF);
  }
  resume(hwc);
}

